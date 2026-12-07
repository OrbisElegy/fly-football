// Parameter sweep for the FlyWire reservoir readout, using the real wiring from
// src/fly.inc. The dynamics here mirror FlyCircuit::step exactly, but take leak
// and gains from the command line so they can be varied without regenerating.
//
//   g++ -std=c++17 -O2 scripts/tune_fly.cpp -o tunefly && ./tunefly
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <vector>

#include "../src/fly.inc"

namespace {

struct Rng {
    std::uint32_t state = 0x12345678u;
    float next() {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        return 2.0f * float(state >> 8) / 16777215.0f - 1.0f;
    }
    std::array<float, 16> sample() {
        std::array<float, 16> x{};
        for (auto& value : x) value = next();
        return x;
    }
};

struct Knobs {
    float leak;
    float sense;
    float project;
    bool expose_projected;
};

// Produces the feature vector for one step, appending to `state`.
void advance(const Knobs& knobs, std::array<float, fly::kCells>& state, const std::array<float, 16>& x,
             std::array<float, fly::FlyCircuit::WIDTH>& out) {
    const auto& graph = fly::graph();
    const auto& p = fly::params();
    static std::array<float, fly::kCells> current{};

    current.fill(0.0f);
    for (int cell = 0; cell < fly::kCells; ++cell) {
        const float rate = state[cell];
        if (rate == 0.0f) continue;
        for (int edge = graph.offset[cell]; edge < graph.offset[cell + 1]; ++edge)
            current[graph.synapse[edge].target] += rate * float(graph.synapse[edge].count);
    }

    std::array<float, fly::kCells> drive{};
    for (int cell = 0; cell < fly::kCells; ++cell) drive[cell] = p.bias[cell] + p.gain[cell] * current[cell];
    for (int cell = 0; cell < 8; ++cell) drive[cell] += knobs.sense * x[cell];
    for (int slot = 0; slot < fly::kProjected; ++slot) {
        float mixed = 0.0f;
        for (int channel = 0; channel < 16; ++channel) mixed += p.projection[slot][channel] * x[channel];
        drive[p.projected[slot]] += knobs.project * mixed;
    }
    for (int cell = 0; cell < fly::kCells; ++cell)
        state[cell] += knobs.leak * (std::tanh(drive[cell]) - state[cell]);

    if (knobs.expose_projected) {
        for (int cell = 0; cell < 16; ++cell) out[cell] = state[cell];
        for (int slot = 0; slot < 32; ++slot) out[16 + slot] = state[p.projected[slot]];
        for (int group = 0; group < 32; ++group) {
            const int begin = 16 + (496 * group) / 32;
            const int end = 16 + (496 * (group + 1)) / 32;
            float sum = 0.0f;
            for (int cell = begin; cell < end; ++cell) sum += state[cell];
            out[48 + group] = sum / float(end - begin);
        }
    } else {
        for (int cell = 0; cell < 16; ++cell) out[cell] = state[cell];
        for (int group = 0; group < 62; ++group) {
            float sum = 0.0f;
            const int begin = 16 + 8 * group;
            for (int cell = begin; cell < begin + 8; ++cell) sum += state[cell];
            out[16 + group] = 0.125f * sum;
        }
        float total = 0.0f, magnitude = 0.0f;
        for (int cell = 0; cell < fly::kCells; ++cell) {
            total += state[cell];
            magnitude += std::fabs(state[cell]);
        }
        out[78] = total / float(fly::kCells);
        out[79] = magnitude / float(fly::kCells);
    }
}

double evaluate(const Knobs& knobs, bool verbose) {
    const int samples = 3000;
    const int train = samples * 3 / 4;
    const int width = fly::FlyCircuit::WIDTH;
    const int inputs = 16;

    Rng rng;
    std::vector<std::array<float, 16>> xs(samples);
    std::vector<std::array<float, width>> features(samples);

    std::array<float, fly::kCells> state{};
    for (int i = 0; i < samples; ++i) {
        if (i % 200 == 0) state.fill(0.0f);
        xs[i] = rng.sample();
        advance(knobs, state, xs[i], features[i]);
    }

    const int dim = width + 1;
    std::vector<double> gram(dim * dim, 0.0), rhs(dim * inputs, 0.0);
    std::vector<double> row(dim);
    for (int i = 0; i < train; ++i) {
        row[0] = 1.0;
        for (int k = 0; k < width; ++k) row[k + 1] = double(features[i][k]);
        for (int p = 0; p < dim; ++p) {
            for (int q = 0; q < dim; ++q) gram[p * dim + q] += row[p] * row[q];
            for (int t = 0; t < inputs; ++t) rhs[p * inputs + t] += row[p] * double(xs[i][t]);
        }
    }
    for (int p = 0; p < dim; ++p) gram[p * dim + p] += 1e-3;

    for (int col = 0; col < dim; ++col) {
        int pivot = col;
        for (int r = col + 1; r < dim; ++r)
            if (std::fabs(gram[r * dim + col]) > std::fabs(gram[pivot * dim + col])) pivot = r;
        if (pivot != col) {
            for (int k = 0; k < dim; ++k) std::swap(gram[col * dim + k], gram[pivot * dim + k]);
            for (int t = 0; t < inputs; ++t) std::swap(rhs[col * inputs + t], rhs[pivot * inputs + t]);
        }
        const double diagonal = gram[col * dim + col];
        if (std::fabs(diagonal) < 1e-12) continue;
        for (int r = 0; r < dim; ++r) {
            if (r == col) continue;
            const double factor = gram[r * dim + col] / diagonal;
            if (factor == 0.0) continue;
            for (int k = col; k < dim; ++k) gram[r * dim + k] -= factor * gram[col * dim + k];
            for (int t = 0; t < inputs; ++t) rhs[r * inputs + t] -= factor * rhs[col * inputs + t];
        }
    }
    std::vector<double> weights(dim * inputs, 0.0);
    for (int p = 0; p < dim; ++p) {
        const double diagonal = gram[p * dim + p];
        if (std::fabs(diagonal) < 1e-12) continue;
        for (int t = 0; t < inputs; ++t) weights[p * inputs + t] = rhs[p * inputs + t] / diagonal;
    }

    double signal = 0.0, residual = 0.0;
    double worst = 1.0;
    for (int t = 0; t < inputs; ++t) {
        double channel_signal = 0.0, channel_residual = 0.0;
        for (int i = train; i < samples; ++i) {
            row[0] = 1.0;
            for (int k = 0; k < width; ++k) row[k + 1] = double(features[i][k]);
            double predicted = 0.0;
            for (int p = 0; p < dim; ++p) predicted += row[p] * weights[p * inputs + t];
            channel_signal += double(xs[i][t]) * double(xs[i][t]);
            const double error = predicted - double(xs[i][t]);
            channel_residual += error * error;
        }
        signal += channel_signal;
        residual += channel_residual;
        worst = std::min(worst, 1.0 - channel_residual / std::max(channel_signal, 1e-12));
    }
    if (verbose) std::printf("  worst single channel R^2 = %.4f\n", worst);
    return 1.0 - residual / signal;
}

}  // namespace

int main() {
    std::printf("baseline (leak 0.5, sense 2.0, project 1.5), current layout: R^2 = %.4f\n",
                evaluate({0.5f, 2.0f, 1.5f, false}, true));
    std::printf("baseline, layout that exposes the projected cells:     R^2 = %.4f\n",
                evaluate({0.5f, 2.0f, 1.5f, true}, true));

    std::printf("\nsweep, current layout (leak, sense, project) -> R^2\n");
    double best = -1.0;
    Knobs best_knobs{0.5f, 2.0f, 1.5f, false};
    for (float leak : {0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f})
        for (float sense : {0.8f, 1.2f, 1.6f, 2.0f, 2.5f})
            for (float project : {1.0f, 1.5f, 2.0f, 2.5f, 3.0f}) {
                const double r2 = evaluate({leak, sense, project, false}, false);
                if (r2 > best) {
                    best = r2;
                    best_knobs = {leak, sense, project, false};
                }
                if (r2 > 0.88)
                    std::printf("  leak %.1f sense %.1f project %.1f -> %.4f\n", leak, sense, project, r2);
            }
    std::printf("best current layout: leak %.1f sense %.1f project %.1f -> %.4f\n",
                best_knobs.leak, best_knobs.sense, best_knobs.project, best);

    std::printf("\nsweep, exposing the projected cells\n");
    double best_exposed = -1.0;
    Knobs best_exposed_knobs{0.5f, 2.0f, 1.5f, true};
    for (float leak : {0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f})
        for (float sense : {0.8f, 1.2f, 1.6f, 2.0f, 2.5f})
            for (float project : {1.0f, 1.5f, 2.0f, 2.5f, 3.0f}) {
                const double r2 = evaluate({leak, sense, project, true}, false);
                if (r2 > best_exposed) {
                    best_exposed = r2;
                    best_exposed_knobs = {leak, sense, project, true};
                }
                if (r2 > best + 0.01)
                    std::printf("  leak %.1f sense %.1f project %.1f -> %.4f\n", leak, sense, project, r2);
            }
    std::printf("best exposed layout: leak %.1f sense %.1f project %.1f -> %.4f\n",
                best_exposed_knobs.leak, best_exposed_knobs.sense, best_exposed_knobs.project, best_exposed);
    return 0;
}
