// Convert the shared trajectory file to real or shuffled neural population activity.
#include <algorithm>
#include "../src/fly.inc"
#include "../src/motor_circuit.inc"
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 3) return 2;
    std::ifstream input(argv[1], std::ios::binary);
    std::ofstream output(argv[2], std::ios::binary);
    if (!input || !output) return 2;
    const std::int32_t width = MotorCircuit::WIDTH;
    output.write(reinterpret_cast<const char*>(&width), sizeof(width));
    std::array<MotorCircuit, 2> players{};
    std::array<float,20> row;
    std::uint64_t count = 0;
    while (input.read(reinterpret_cast<char*>(row.data()), sizeof(row))) {
        const int idx = int(row[0]);
        if (idx < 0 || idx > 1) return 2;
        auto& net = players[idx];
        if (row[1] == 0) net.reset();
        std::array<float,16> x{};
        std::copy_n(row.begin()+2, x.size(), x.begin());
        std::array<float,MotorCircuit::WIDTH> features{};
        net.step(x, features);
        output.write(reinterpret_cast<const char*>(features.data()), sizeof(features));
        output.write(reinterpret_cast<const char*>(&row[18]), 2*sizeof(float));
        ++count;
    }
    if (!count || input.gcount() || !input.eof() || !output.flush()) return 1;
    std::cout << count << " rows, " << width << " neural channels\n";
}
