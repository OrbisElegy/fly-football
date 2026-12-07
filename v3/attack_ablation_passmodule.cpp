// Ablation baseline: src/field.inc + v2/pass_module.hpp (release-only) + FlyWire motor.
#include "../src/controller.hpp"
#include "../v2/pass_module.hpp"
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string header;
    for (int line = 0; line < 7; ++line)
        if (!std::getline(std::cin, header)) return 0;
    int index = 0;
    if (!(std::istringstream(header) >> index) || index < 0 || index > 1) return 1;

    MotorCircuit circuit{};
    PassModule pass_mod{};
    soccer::Obs o{};
    o.idx = index;
    while (std::cin >> o.t >> o.left >> o.my_score >> o.opp_score >> o.mate_msg
                    >> o.bx >> o.by >> o.bvx >> o.bvy) {
        for (auto& p : o.pl)
            if (!(std::cin >> p.x >> p.y >> p.vx >> p.vy >> p.cd)) return 1;
        Frame f{};
        f.idx = index;
        f.t = int(o.t);
        f.left = int(o.left);
        f.my = int(o.my_score);
        f.opp = int(o.opp_score);
        f.msg = int(o.mate_msg);
        f.bx = double(o.bx);
        f.by = double(o.by);
        f.bvx = double(o.bvx);
        f.bvy = double(o.bvy);
        for (int i = 0; i < 4; ++i) {
            const auto& b = o.pl[i];
            f.p[i] = {double(b.x), double(b.y), double(b.vx), double(b.vy), int(b.cd)};
        }
        Plan target = plan(f);
        pass_mod.adjust(f, target);
        if (o.t == 0) circuit.reset();
        std::array<float, MotorCircuit::WIDTH> features{};
        circuit.step(motor_sensors(f, target), features);
        const auto acc = motor_readout(features, false);
        std::cout << acc[0] << ' ' << acc[1] << ' ' << target.kx << ' ' << target.ky << ' ' << target.msg << '\n'
                  << std::flush;
    }
    return 0;
}
