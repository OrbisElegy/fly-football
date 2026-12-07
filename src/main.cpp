#include "controller.hpp"
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string header;
    for (int line = 0; line < 7; ++line)
        if (!std::getline(std::cin, header)) return 0;
    int index;
    if (!(std::istringstream(header) >> index) || index < 0 || index > 1) return 1;
    Controller player{};
    soccer::Obs o{};
    o.idx = index;
    while (std::cin >> o.t >> o.left >> o.my_score >> o.opp_score >> o.mate_msg
                    >> o.bx >> o.by >> o.bvx >> o.bvy) {
        for (auto& p : o.pl)
            if (!(std::cin >> p.x >> p.y >> p.vx >> p.vy >> p.cd)) return 1;
        const auto a = player.act(o, index, 0);
        std::cout << a.ax << ' ' << a.ay << ' ' << a.kx << ' ' << a.ky << ' ' << a.msg << '\n' << std::flush;
    }
    return 0;
}
