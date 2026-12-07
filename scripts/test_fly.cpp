// Isolated checks for src/fly.inc. Not part of the player build.
//
//   g++ -std=c++17 -O2 scripts/test_fly.cpp -o flytest && ./flytest
//   g++ -std=c++17 -O2 -DFLY_SHUFFLE scripts/test_fly.cpp -o flytest_shuffled && ./flytest_shuffled
//
// Verifies the packed graph decodes to the expected shape, that FlyCircuit is
// deterministic and reset-clean, and that the sixteen inputs can be recovered
// from the eighty outputs by a plain linear readout. With --dump it writes
// every (input, feature) pair so the reconstruction can be refitted in Python.
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../src/fly.inc"
#include "../src/motor_circuit.inc"

namespace {

int failures = 0;

void check(bool condition, const char* what) {
    if (!condition) {
        std::printf("FAIL  %s\n", what);
        ++failures;
    } else {
        std::printf("ok    %s\n", what);
    }
}

// xorshift so the test harness has its own reproducible stream.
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

}  // namespace

int main(int argc, char** argv) {
    const bool dump = argc > 1 && std::strcmp(argv[1], "--dump") == 0;

    // ---- packed graph shape ------------------------------------------------
    const fly::Graph& g = fly::graph();
    check(fly::kCells == 512, "512 cells");
    check(fly::kSynapses == 12824, "12824 synapses");
    check(fly::kPackedLength == 6 * fly::kSynapses, "packed table is 6 chars per synapse");
    check(g.offset[0] == 0, "offset table starts at zero");
    check(g.offset[fly::kCells] == fly::kSynapses, "offset table ends at the synapse count");

    int out_degree_total = 0;
    for (int cell = 0; cell < fly::kCells; ++cell) out_degree_total += fly::kOutDegree[cell];
    check(out_degree_total == fly::kSynapses, "out-degrees sum to the synapse count");

    bool targets_in_range = true;
    int positive = 0, negative = 0;
    for (int index = 0; index < fly::kSynapses; ++index) {
        if (g.synapse[index].target >= fly::kCells) targets_in_range = false;
        if (g.synapse[index].count > 0) ++positive;
        if (g.synapse[index].count < 0) ++negative;
    }
    check(targets_in_range, "every postsynaptic index is inside the cell range");
    check(positive == 5782 && negative == 7042, "signed synapse split is 5782 / 7042");

    // Every decoded weight must round-trip to the integer count exactly.
    bool weights_exact = true;
    for (int index = 0; index < fly::kSynapses; ++index) {
        const float weight = float(g.synapse[index].count) * fly::kMvPerSynapse;
        if (std::round(weight / fly::kMvPerSynapse) != float(g.synapse[index].count)) weights_exact = false;
    }
    check(weights_exact, "weights reconstruct exactly from integer counts");

    // ---- circuit behaviour -------------------------------------------------
    MotorCircuit circuit;
    circuit.reset();
    std::array<float, MotorCircuit::WIDTH> first{}, again{};

    Rng rng;
    const auto probe_input = rng.sample();
    circuit.step(probe_input, first);
    circuit.step(probe_input, again);
    bool finite = true, bounded = true;
    for (float value : first) {
        if (!std::isfinite(value)) finite = false;
        if (std::fabs(value) > fly::kSynapticGain + 0.0001f) bounded = false;
    }
    check(finite, "outputs are finite");
    check(bounded, "normalized current stays within its gain bound");

    // Two fresh circuits fed the same history must agree exactly.
    MotorCircuit a, b;
    a.reset();
    b.reset();
    std::array<float, MotorCircuit::WIDTH> out_a{}, out_b{};
    bool deterministic = true;
    for (int step = 0; step < 50; ++step) {
        const auto x = rng.sample();
        a.step(x, out_a);
        b.step(x, out_b);
        for (int k = 0; k < MotorCircuit::WIDTH; ++k)
            if (std::memcmp(&out_a[k], &out_b[k], sizeof(float)) != 0) deterministic = false;
    }
    check(deterministic, "two circuits on the same history are bit-identical");

    // reset() must fully forget the past.
    MotorCircuit dirty;
    dirty.reset();
    std::array<float, MotorCircuit::WIDTH> scratch{};
    for (int step = 0; step < 40; ++step) dirty.step(rng.sample(), scratch);
    dirty.reset();
    std::array<float, MotorCircuit::WIDTH> after_reset{};
    std::array<float, 16> zeros{};
    dirty.step(zeros, after_reset);

    MotorCircuit fresh;
    fresh.reset();
    std::array<float, MotorCircuit::WIDTH> fresh_out{};
    fresh.step(zeros, fresh_out);
    check(std::memcmp(after_reset.data(), fresh_out.data(), sizeof(float) * fresh_out.size()) == 0,
          "reset() returns to the from-rest state");

    // The reservoir must actually respond to its input.
    MotorCircuit c;
    c.reset();
    std::array<float, MotorCircuit::WIDTH> quiet{}, loud{};
    std::array<float, 16> zero_input{};
    std::array<float, 16> one_input{};
    one_input.fill(0.9f);
    c.step(zero_input, quiet);
    c.reset();
    c.step(one_input, loud);
    float separation = 0.0f;
    for (int k = 0; k < MotorCircuit::WIDTH; ++k) separation += std::fabs(quiet[k] - loud[k]);
    check(separation > 1.0f, "silence and full drive give clearly different features");

    // ---- input reconstruction ---------------------------------------------
    // Fit x ~= M * features on half the samples and score on the other half.
    const int samples = 3000;
    const int inputs = 16;
    const int width = MotorCircuit::WIDTH;
    std::vector<std::array<float, 16>> xs(samples);
    std::vector<std::array<float, MotorCircuit::WIDTH>> features(samples);

    MotorCircuit rec;
    rec.reset();
    for (int i = 0; i < samples; ++i) {
        if (i % 200 == 0) rec.reset();
        xs[i] = rng.sample();
        rec.step(xs[i], features[i]);
    }

    if (dump) {
        std::FILE* out = std::fopen("features.bin", "wb");
        if (!out) {
            std::printf("FAIL  could not open features.bin\n");
            return 1;
        }
        for (int i = 0; i < samples; ++i) {
            std::fwrite(xs[i].data(), sizeof(float), 16, out);
            std::fwrite(features[i].data(), sizeof(float), width, out);
        }
        std::fclose(out);
        std::printf("dumped %d samples to features.bin\n", samples);
    }

    const int train = samples * 3 / 4;
    // Ridge regression by normal equations on the augmented feature vector.
    const int dim = width + 1;
    std::vector<double> gram(dim * dim, 0.0), rhs(dim * inputs, 0.0);
    for (int i = 0; i < train; ++i) {
        double row[81];
        row[0] = 1.0;
        for (int k = 0; k < width; ++k) row[k + 1] = double(features[i][k]);
        for (int p = 0; p < dim; ++p) {
            for (int q = 0; q < dim; ++q) gram[p * dim + q] += row[p] * row[q];
            for (int t = 0; t < inputs; ++t) rhs[p * inputs + t] += row[p] * double(xs[i][t]);
        }
    }
    for (int p = 0; p < dim; ++p) gram[p * dim + p] += 1e-3;  // ridge

    // Gaussian elimination with partial pivoting.
    for (int col = 0; col < dim; ++col) {
        int pivot = col;
        for (int row = col + 1; row < dim; ++row)
            if (std::fabs(gram[row * dim + col]) > std::fabs(gram[pivot * dim + col])) pivot = row;
        if (pivot != col) {
            for (int k = 0; k < dim; ++k) std::swap(gram[col * dim + k], gram[pivot * dim + k]);
            for (int t = 0; t < inputs; ++t) std::swap(rhs[col * inputs + t], rhs[pivot * inputs + t]);
        }
        const double diagonal = gram[col * dim + col];
        if (std::fabs(diagonal) < 1e-12) continue;
        for (int row = 0; row < dim; ++row) {
            if (row == col) continue;
            const double factor = gram[row * dim + col] / diagonal;
            if (factor == 0.0) continue;
            for (int k = col; k < dim; ++k) gram[row * dim + k] -= factor * gram[col * dim + k];
            for (int t = 0; t < inputs; ++t) rhs[row * inputs + t] -= factor * rhs[col * inputs + t];
        }
    }
    std::vector<double> weights(dim * inputs, 0.0);
    for (int p = 0; p < dim; ++p) {
        const double diagonal = gram[p * dim + p];
        if (std::fabs(diagonal) < 1e-12) continue;
        for (int t = 0; t < inputs; ++t) weights[p * inputs + t] = rhs[p * inputs + t] / diagonal;
    }

    double signal = 0.0, residual = 0.0;
    for (int i = train; i < samples; ++i) {
        double row[81];
        row[0] = 1.0;
        for (int k = 0; k < width; ++k) row[k + 1] = double(features[i][k]);
        for (int t = 0; t < inputs; ++t) {
            double predicted = 0.0;
            for (int p = 0; p < dim; ++p) predicted += row[p] * weights[p * inputs + t];
            signal += double(xs[i][t]) * double(xs[i][t]);
            const double error = predicted - double(xs[i][t]);
            residual += error * error;
        }
    }
    const double r2 = 1.0 - residual / signal;
    std::printf("held-out input reconstruction R^2 = %.4f (rmse %.4f)\n", r2, std::sqrt(residual / (samples - train) / inputs));
    check(r2 > 0.9, "inputs are linearly reconstructible from the features");

    if (failures == 0) std::printf("\nall checks passed\n");
    else std::printf("\n%d check(s) failed\n", failures);
    return failures == 0 ? 0 : 1;
}
