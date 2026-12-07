// counter.cpp — v4 player program: situational counter bot.
// Same process protocol as kit/template.cpp (2 processes per team, IDX 0/1).
// #include "soccer.hpp" for exact physics; decisions in counter.hpp (ctr::CounterBot).

#include <iostream>
#include <string>

#include "soccer.hpp"
#include "counter.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string magic;
    long long ver = 0;
    if (!(std::cin >> magic >> ver)) return 0;

    soccer::Config cf;
    long long msg_max, idx, step_ms, first_ms;
    std::cin >> cf.w >> cf.h >> cf.goal >> cf.chamfer >> cf.rp >> cf.rb
             >> cf.acc_max >> cf.pf_n >> cf.pf_d >> cf.bf_n >> cf.bf_d
             >> cf.kick_max >> cf.kick_reach >> cf.kick_cooldown
             >> cf.e_wall_n >> cf.e_wall_d >> cf.e_ball_n >> cf.e_ball_d
             >> cf.e_pp_n >> cf.e_pp_d
             >> cf.steps >> cf.stall >> msg_max
             >> idx >> step_ms >> first_ms;
    cf.msg_max = msg_max;

    const ctr::CounterProfile prof = ctr::CounterProfile::load();
    ctr::CounterBot bot(cf, prof);

    soccer::Obs o;
    o.idx = int(idx);
    while (std::cin >> o.t >> o.left >> o.my_score >> o.opp_score >> o.mate_msg
                    >> o.bx >> o.by >> o.bvx >> o.bvy) {
        for (auto& p : o.pl) std::cin >> p.x >> p.y >> p.vx >> p.vy >> p.cd;
        const ctr::CounterBot::Out a = bot.act(o);
        std::cout << a.ax << ' ' << a.ay << ' ' << a.kx << ' ' << a.ky << ' ' << a.msg << '\n';
    }
    return 0;
}
