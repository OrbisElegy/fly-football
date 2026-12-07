// Timing probe with a fixed, untrained sensor and motor mapping.
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

// EMBED_GRAPH

struct Network {
    std::array<float, cell_count> voltage{}, conductance{};
    std::array<int, cell_count> refractory_until{};
    std::array<std::vector<int>, 18> delayed;
    std::vector<int> fired;
    int tick = 0;
    const float vd = std::exp(-0.1 / 20), gd = std::exp(-0.1 / 5);
    const float gain = (double(vd) - gd) / 3.0;

    std::array<int, 8> decide(const std::array<bool, 8>& sensors) {
        std::array<int, 8> outputs{};
        for (int substep = 0; substep < 100; ++substep, ++tick) {
            fired.clear();
            for (int n = 0; n < cell_count; ++n) {
                voltage[n] = voltage[n] * vd + conductance[n] * gain;
                conductance[n] *= gd;
                if (substep == 0 && n < 8 && sensors[n]) voltage[n] += 68.75f;
                if (voltage[n] > 7) fired.push_back(n);
            }
            auto& arriving = delayed[tick % delayed.size()];
            for (int n : arriving) {
                for (int e = offsets[n]; e < offsets[n + 1]; ++e) {
                    auto edge = edges[e];
                    if (tick >= refractory_until[edge.target])
                        conductance[edge.target] += edge.weight;
                }
            }
            for (int n : fired) {
                if (n >= 8 && n < 16) ++outputs[n - 8];
                voltage[n] = conductance[n] = 0;
                refractory_until[n] = tick + (n < 8 ? 0 : 22);
            }
            arriving.swap(fired);
        }
        return outputs;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string line;
    for (int i = 0; i < 7; ++i)
        if (!std::getline(std::cin, line)) return 0;
    Network network;
    int turn, left, own, opp, msg, bx, by, vx, vy;
    struct Player { int x, y, vx, vy, cd; };
    std::array<Player, 4> p{};
    while (std::cin >> turn >> left >> own >> opp >> msg >> bx >> by >> vx >> vy) {
        for (auto& a : p)
            if (!(std::cin >> a.x >> a.y >> a.vx >> a.vy >> a.cd)) return 1;
        auto out = network.decide({bx > p[0].x, bx < p[0].x, by > p[0].y, by < p[0].y,
                                   vx >= 0, vy >= 0, p[0].cd == 0, p[1].x > p[0].x});
        std::cout << 40 * (out[0] - out[1]) << ' ' << 40 * (out[2] - out[3])
                  << ' ' << 800 * (out[6] > 0) << ' ' << 160 * (out[5] - out[4])
                  << ' ' << std::min(out[7], 255) << std::endl;
    }
}
