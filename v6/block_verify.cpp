#define main submission_main
#include "entry.cpp"
#undef main

#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Snapshot {
    soccer::Game g;
    std::array<soccer::Action, 4> action{};
    int kickoff = -1, goal = -1;
};

static std::vector<Snapshot> read_replay(const char* path) {
    std::ifstream input(path);
    std::vector<Snapshot> replay(1201);
    std::string line;
    while (std::getline(input, line)) {
        std::istringstream s(line);
        std::string token;
        s >> token;
        if (token == "S") {
            int t;
            s >> t;
            auto& g = replay[t].g;
            g.t = g.last_kick_t = t;
            s >> g.score[0] >> g.score[1] >> g.bx >> g.by >> g.bvx >> g.bvy;
            for (int i = 0; i < 4; ++i)
                s >> g.px[i] >> g.py[i] >> g.pvx[i] >> g.pvy[i] >> g.cd[i];
        } else if (token == "EV") {
            int t, side;
            std::string kind;
            s >> t >> kind >> side;
            if (kind == "kickoff") replay[t].kickoff = side;
            if (kind == "goal") replay[t].goal = side;
        } else if (!token.empty() && std::isdigit(static_cast<unsigned char>(token[0]))) {
            char divider;
            int t = std::stoi(token);
            for (auto& a : replay[t].action)
                s >> divider >> a.ax >> a.ay >> a.kx >> a.ky >> a.msg;
        }
    }
    for (int t = 1; t <= 1200; ++t)
        for (int j = 0; j < 4; ++j)
            replay[t].g.msg[j] = replay[t - 1].action[j].msg;
    return replay;
}

static soccer::Action active_screen_action(const soccer::Game& g, int opp_p, int target_us_p,
                                           int opp_team, int mode) {
    // Active body-blocking opponent controller: tries to stay directly between target_us_p and
    // our goal mouth (if screening a keeper/defender) or the ball (if screening a chaser).
    const double ux = double(g.px[target_us_p]);
    const double uy = double(g.py[target_us_p]);
    const double uvx = double(g.pvx[target_us_p]);
    const double uvy = double(g.pvy[target_us_p]);
    const double ox = double(g.px[opp_p]);
    const double oy = double(g.py[opp_p]);
    const double ovx = double(g.pvx[opp_p]);
    const double ovy = double(g.pvy[opp_p]);

    // Anchor to block toward: either our goal center or the ball.
    const double us_goal_x = (opp_team == 1) ? 0.0 : 12000.0;
    const double d_ball_u = std::hypot(double(g.bx) - ux, double(g.by) - uy);
    double ax_ref = double(g.bx), ay_ref = double(g.by);
    if (d_ball_u > 2800.0 && std::abs(ux - us_goal_x) < 4200.0) {
        // Keeper/goal-cover screen: block between us_player and goal-mouth/shot line!
        ax_ref = 0.65 * us_goal_x + 0.35 * double(g.bx);
        ay_ref = 0.65 * 4000.0 + 0.35 * double(g.by);
    }

    const double lead = (mode == 2) ? 4.0 : 1.5;
    const double upx = ux + lead * uvx;
    const double upy = uy + lead * uvy;
    double dx = ax_ref - upx, dy = ay_ref - upy;
    double dn = std::max(1.0, std::hypot(dx, dy));
    // Desired blocking spot: 605 units from us_player toward anchor.
    const double tx = std::clamp(upx + 605.0 * dx / dn, 300.0, 11700.0);
    const double ty = std::clamp(upy + 605.0 * dy / dn, 300.0, 7700.0);

    double cmd_x = (tx - ox) * 0.32 + (uvx - ovx) * 0.55;
    double cmd_y = (ty - oy) * 0.32 + (uvy - ovy) * 0.55;
    double n = std::hypot(cmd_x, cmd_y);
    if (n > 40.0) {
        cmd_x = cmd_x * 40.0 / n;
        cmd_y = cmd_y * 40.0 / n;
    }
    int flip = (opp_team == 1) ? -1 : 1;
    soccer::Action a{};
    a.ax = std::lround(flip * cmd_x);
    a.ay = std::lround(cmd_y);
    // Also kick toward our goal if the screener happens to touch the ball.
    if (!g.cd[opp_p] && std::hypot(double(g.bx - g.px[opp_p]), double(g.by - g.py[opp_p])) <= 500.0) {
        double kx = us_goal_x - double(g.bx), ky = 4000.0 - double(g.by);
        double kn = std::max(1.0, std::hypot(kx, ky));
        a.kx = std::lround(flip * 799.0 * kx / kn);
        a.ky = std::lround(799.0 * ky / kn);
    }
    return a;
}

struct EpCase {
    std::string id, bot, cat;
    std::string path;
    int seat, ui, oi, t0, t1, goal_t, goal_side; // goal_side: 1=THEM, 0=US, -1=none
};

struct EpMetrics {
    int winner = -1; // seat of winner, or -1
    int contact_ticks = 0;
    int push_ticks = 0;
    int screen_used = 0;
    int us_kicks = 0;
    int clear_tick = -1; // first tick after t0 with d(ui,oi) > 740
    double min_ball_d = 1e9;
    double avg_speed_screened = 0.0;
};

static EpMetrics run_episode(const std::vector<Snapshot>& replay, const EpCase& c,
                             const MatchPlayer warmed[2], bool enable_escape, int opp_mode,
                             bool trace = false) {
    const int us_seat = c.seat;
    const int op_seat = 1 - us_seat;
    const int start_t = std::max(0, c.t0 - 12);
    int end_t = std::min(1200, std::max(c.t1 + 42, c.goal_t > 0 ? c.goal_t + 6 : c.t1 + 42));
    for (int t = start_t + 1; t < end_t; ++t) {
        if (replay[t].kickoff >= 0 && t > c.t0) {
            end_t = std::min(1200, t + 12);
            break;
        }
    }

    MatchPlayer team[2] = {warmed[0], warmed[1]};
    g_screen_escape_enabled = enable_escape;
    soccer::Game g = replay[start_t].g;
    g.last_kick_t = start_t;

    EpMetrics m{};
    const int ui_p = 2 * us_seat + c.ui;
    const int oi_p = 2 * op_seat + c.oi;
    const int o2_p = 2 * op_seat + (1 - c.oi);
    double sum_spd = 0.0;
    int cnt_spd = 0;
    bool had_contact = false;

    for (int t = start_t; t < end_t; ++t) {
        std::array<soccer::Action, 4> acts{};
        if (t < int(replay.size())) acts = replay[t].action;

        // If replay already had a goal/kickoff while our live game didn't, opponents switch to active play.
        bool replay_reset = false;
        for (int k = start_t + 1; k <= t && k < int(replay.size()); ++k) {
            if (replay[k].kickoff >= 0) { replay_reset = true; break; }
        }

        if (opp_mode == 3 && t >= c.t0 - 2 && !replay_reset && t < int(replay.size())) {
            // Mode 3: Exact Replay-Relative Reactive Screener!
            // Reproduces 100% of real replay on baseline; when we dodge, screener actively tracks
            // our live position to maintain the exact real-world blocking offset (ref_oi - ref_ui)!
            const auto& ref = replay[t].g;
            int flip = (op_seat == 1) ? -1 : 1;
            double ex_o = double(g.px[ui_p] + (ref.px[oi_p] - ref.px[ui_p]) - g.px[oi_p]);
            double ey_o = double(g.py[ui_p] + (ref.py[oi_p] - ref.py[ui_p]) - g.py[oi_p]);
            double evx_o = double((g.pvx[ui_p] - ref.pvx[ui_p]) - (g.pvx[oi_p] - ref.pvx[oi_p]));
            double evy_o = double((g.pvy[ui_p] - ref.pvy[ui_p]) - (g.pvy[oi_p] - ref.pvy[oi_p]));
            double ax1 = flip * acts[oi_p].ax + 0.30 * ex_o + 0.45 * evx_o;
            double ay1 = acts[oi_p].ay + 0.30 * ey_o + 0.45 * evy_o;
            double n1 = std::max(1.0, std::hypot(ax1, ay1) / 40.0);
            acts[oi_p].ax = std::lround(flip * ax1 / n1);
            acts[oi_p].ay = std::lround(ay1 / n1);

            double dx = double(ref.px[o2_p] + g.bx - ref.bx - g.px[o2_p]);
            double dy = double(ref.py[o2_p] + g.by - ref.by - g.py[o2_p]);
            double ax2 = flip * acts[o2_p].ax + 0.24 * dx + 0.30 * double(ref.pvx[o2_p] - g.pvx[o2_p]);
            double ay2 = acts[o2_p].ay + 0.24 * dy + 0.30 * double(ref.pvy[o2_p] - g.pvy[o2_p]);
            double n2 = std::max(1.0, std::hypot(ax2, ay2) / 40.0);
            acts[o2_p].ax = std::lround(flip * ax2 / n2);
            acts[o2_p].ay = std::lround(ay2 / n2);
        } else if ((opp_mode == 1 || opp_mode == 2) && t >= c.t0 - 2) {
            // Screener oi actively tracks our screened player ui!
            acts[oi_p] = active_screen_action(g, oi_p, ui_p, op_seat, opp_mode);
            // Other opponent o2 uses feedback-adjusted replay action (tracks ball offset).
            if (!replay_reset && t < int(replay.size())) {
                const auto& ref = replay[t].g;
                int flip = (op_seat == 1) ? -1 : 1;
                double dx = double(ref.px[o2_p] + g.bx - ref.bx - g.px[o2_p]);
                double dy = double(ref.py[o2_p] + g.by - ref.by - g.py[o2_p]);
                double ax = flip * acts[o2_p].ax + 0.24 * dx + 0.30 * double(ref.pvx[o2_p] - g.pvx[o2_p]);
                double ay = acts[o2_p].ay + 0.24 * dy + 0.30 * double(ref.pvy[o2_p] - g.pvy[o2_p]);
                double norm = std::max(1.0, std::hypot(ax, ay) / 40.0);
                acts[o2_p].ax = std::lround(flip * ax / norm);
                acts[o2_p].ay = std::lround(ay / norm);
            }
        }
        if (replay_reset) {
            // Replay ended this possession (e.g., we saved the shot!); let opponents chase ball simply.
            for (int op_i = 0; op_i < 2; ++op_i) {
                int p = 2 * op_seat + op_i;
                if (opp_mode > 0 && p == oi_p) continue;
                int flip = (op_seat == 1) ? -1 : 1;
                double dx = double(g.bx - g.px[p]) - 4.0 * double(g.pvx[p]);
                double dy = double(g.by - g.py[p]) - 4.0 * double(g.pvy[p]);
                double n = std::max(1.0, std::hypot(dx, dy));
                acts[p].ax = std::lround(flip * 40.0 * dx / n);
                acts[p].ay = std::lround(40.0 * dy / n);
                acts[p].kx = acts[p].ky = 0;
                if (!g.cd[p] && std::hypot(double(g.bx - g.px[p]), double(g.by - g.py[p])) <= 500.0) {
                    double gx = (op_seat == 1 ? 0.0 : 12000.0) - double(g.bx);
                    double gy = 4000.0 - double(g.by);
                    double gn = std::max(1.0, std::hypot(gx, gy));
                    acts[p].kx = std::lround(flip * 799.0 * gx / gn);
                    acts[p].ky = std::lround(799.0 * gy / gn);
                }
            }
        }

        for (int j = 0; j < 2; ++j) {
            int p = 2 * us_seat + j;
            Frame f = to_frame(g.observe(p));
            g_last_screen_used = false;
            acts[p] = team[j].act(f);
            if (g_last_screen_used) ++m.screen_used;
            if ((acts[p].kx || acts[p].ky) && !f.p[0].cd &&
                std::hypot(f.p[0].x - f.bx, f.p[0].y - f.by) <= 500.0) {
                ++m.us_kicks;
            }
        }

        if (t >= c.t0) {
            double d_uo = std::hypot(double(g.px[ui_p] - g.px[oi_p]), double(g.py[ui_p] - g.py[oi_p]));
            double d_ub = std::hypot(double(g.px[ui_p] - g.bx), double(g.py[ui_p] - g.by));
            m.min_ball_d = std::min(m.min_ball_d, d_ub);
            if (d_uo <= 620.0) {
                ++m.contact_ticks;
                had_contact = true;
            }
            if (d_uo <= 640.0) {
                int flip = (us_seat == 1) ? -1 : 1;
                double uax = flip * double(acts[ui_p].ax);
                double uay = double(acts[ui_p].ay);
                double am = std::hypot(uax, uay);
                if (am > 10.0) {
                    double dot = (double(g.px[oi_p] - g.px[ui_p]) * uax +
                                  double(g.py[oi_p] - g.py[ui_p]) * uay) / (std::max(1.0, d_uo) * am);
                    if (dot > 0.25) ++m.push_ticks;
                }
            }
            if (had_contact && m.clear_tick < 0 && d_uo > 740.0) {
                m.clear_tick = t - c.t0;
            }
            sum_spd += std::hypot(double(g.pvx[ui_p]), double(g.pvy[ui_p]));
            ++cnt_spd;
        }
        if (trace) {
            double d_uo = std::hypot(double(g.px[ui_p] - g.px[oi_p]), double(g.py[ui_p] - g.py[oi_p]));
            double d_ub = std::hypot(double(g.px[ui_p] - g.bx), double(g.py[ui_p] - g.by));
            std::cout << "  t=" << t << " en=" << enable_escape
                      << " b=(" << g.bx << "," << g.by << "," << g.bvx << "," << g.bvy << ")"
                      << " u=(" << g.px[ui_p] << "," << g.py[ui_p] << "," << g.pvx[ui_p] << "," << g.pvy[ui_p] << ")"
                      << " act=(" << acts[ui_p].ax << "," << acts[ui_p].ay << ")"
                      << " o=(" << g.px[oi_p] << "," << g.py[oi_p] << "," << g.pvx[oi_p] << "," << g.pvy[oi_p] << ")"
                      << " duo=" << int(d_uo) << " dub=" << int(d_ub)
                      << " esc=" << g_last_screen_used << "\n";
        }

        int goal = g.step(acts.data());
        if (goal >= 0) {
            if (trace) std::cout << "  GOAL at t=" << t << " winner=" << goal << " (us=" << us_seat << ")\n";
            m.winner = goal;
            break;
        }
    }
    m.avg_speed_screened = cnt_spd > 0 ? sum_spd / cnt_spd : 0.0;
    return m;
}

static int run_exact_check(const char* replay_path, int seat) {
    auto replay = read_replay(replay_path);
    g_screen_escape_enabled = false;
    MatchPlayer team[2]{};
    int mismatches = 0;
    for (int t = 0; t < 1200; ++t) {
        for (int j = 0; j < 2; ++j) {
            int p = 2 * seat + j;
            auto a = team[j].act(to_frame(replay[t].g.observe(p)));
            auto ref = replay[t].action[p];
            if (a.ax != ref.ax || a.ay != ref.ay || a.kx != ref.kx || a.ky != ref.ky || a.msg != ref.msg) {
                ++mismatches;
            }
        }
    }
    std::cout << "EXACT " << replay_path << " seat=" << seat << " mismatches=" << mismatches << "\n";
    return mismatches;
}

static void run_selfplay(int num_seeds) {
    int wins = 0, draws = 0, losses = 0, gf = 0, ga = 0;
    long long trig_ticks = 0, tot_ticks = 0;
    std::vector<double> base_ms, cand_ms;
    base_ms.reserve(num_seeds * 2 * 2400);
    cand_ms.reserve(num_seeds * 2 * 2400);

    for (int s = 0; s < num_seeds; ++s) {
        uint64_t seed = 1000003ULL + uint64_t(s) * 999983ULL;
        for (int cand_seat : {0, 1}) {
            soccer::Game g(soccer::Config(), seed, 0, false);
            MatchPlayer bot[4]{};
            for (int t = 0; t < 1200; ++t) {
                soccer::Action acts[4]{};
                for (int p = 0; p < 4; ++p) {
                    bool is_cand = (p / 2 == cand_seat);
                    g_screen_escape_enabled = is_cand;
                    g_last_screen_used = false;
                    Frame f = to_frame(g.observe(p));
                    auto t0 = std::chrono::steady_clock::now();
                    acts[p] = bot[p].act(f);
                    auto t1 = std::chrono::steady_clock::now();
                    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
                    if (is_cand) {
                        cand_ms.push_back(ms);
                        if (g_last_screen_used) ++trig_ticks;
                        ++tot_ticks;
                    } else {
                        base_ms.push_back(ms);
                    }
                }
                g.step(acts);
            }
            int cg = int(g.score[cand_seat]);
            int bg = int(g.score[1 - cand_seat]);
            gf += cg;
            ga += bg;
            if (cg > bg) ++wins;
            else if (cg == bg) ++draws;
            else ++losses;
        }
    }
    std::sort(base_ms.begin(), base_ms.end());
    std::sort(cand_ms.begin(), cand_ms.end());
    auto pct = [](const std::vector<double>& v, double p) {
        return v[std::min(v.size() - 1, size_t(v.size() * p))];
    };
    std::cout << std::fixed << std::setprecision(4)
              << "SELFPLAY games=" << (num_seeds * 2)
              << " W=" << wins << " D=" << draws << " L=" << losses
              << " GF=" << gf << " GA=" << ga
              << " trig=" << trig_ticks << "/" << tot_ticks
              << " (" << (100.0 * trig_ticks / std::max(1LL, tot_ticks)) << "%)"
              << " base_p50=" << pct(base_ms, 0.50) << " base_p99=" << pct(base_ms, 0.99) << " base_max=" << base_ms.back()
              << " cand_p50=" << pct(cand_ms, 0.50) << " cand_p99=" << pct(cand_ms, 0.99) << " cand_max=" << cand_ms.back()
              << "\n";
}

static void run_screen_match(int num_seeds) {
    // Full 1200-step paired-seed matches against a live screening opponent:
    // Opponent runs V5 MatchPlayer, EXCEPT whenever opponent's off-ball player (farther from ball)
    // is not chasing/kicking and ball is in attacking half, it actively screens our goalkeeper/back player!
    auto play_suite = [&](bool cand_escape) {
        int wins = 0, draws = 0, losses = 0, gf = 0, ga = 0;
        long long contact_t = 0, push_t = 0, trig_t = 0;
        for (int s = 0; s < num_seeds; ++s) {
            uint64_t seed = 20261207ULL + uint64_t(s) * 7919ULL;
            for (int us_seat : {0, 1}) {
                const int op_seat = 1 - us_seat;
                soccer::Game g(soccer::Config(), seed, 0, false);
                MatchPlayer bot[4]{};
                for (int t = 0; t < 1200; ++t) {
                    soccer::Action acts[4]{};
                    // Identify opponent's off-ball player and our deeper defender.
                    int op0 = 2 * op_seat, op1 = 2 * op_seat + 1;
                    int us0 = 2 * us_seat, us1 = 2 * us_seat + 1;
                    double dop0 = std::hypot(double(g.bx - g.px[op0]), double(g.by - g.py[op0]));
                    double dop1 = std::hypot(double(g.bx - g.px[op1]), double(g.by - g.py[op1]));
                    int screener = (dop0 > dop1) ? op0 : op1;
                    double us_goal_x = (us_seat == 0) ? 0.0 : 12000.0;
                    int keeper = (std::abs(double(g.px[us0]) - us_goal_x) < std::abs(double(g.px[us1]) - us_goal_x)) ? us0 : us1;
                    bool op_attacking = (op_seat == 0) ? (g.bx > 4500) : (g.bx < 7500);

                    for (int p = 0; p < 4; ++p) {
                        bool is_us = (p / 2 == us_seat);
                        g_screen_escape_enabled = is_us ? cand_escape : false;
                        g_last_screen_used = false;
                        acts[p] = bot[p].act(to_frame(g.observe(p)));
                        if (is_us && g_last_screen_used) ++trig_t;
                    }
                    // Override opponent's off-ball player with active goalkeeper screening when attacking!
                    if (op_attacking && std::hypot(double(g.bx - g.px[screener]), double(g.by - g.py[screener])) > 1400.0) {
                        acts[screener] = active_screen_action(g, screener, keeper, op_seat, 1);
                    }
                    double d_sk = std::hypot(double(g.px[screener] - g.px[keeper]), double(g.py[screener] - g.py[keeper]));
                    if (d_sk <= 620.0) ++contact_t;
                    if (d_sk <= 640.0) {
                        int flip = (us_seat == 1) ? -1 : 1;
                        double uax = flip * double(acts[keeper].ax), uay = double(acts[keeper].ay);
                        double am = std::hypot(uax, uay);
                        if (am > 10.0) {
                            double dot = (double(g.px[screener] - g.px[keeper]) * uax +
                                          double(g.py[screener] - g.py[keeper]) * uay) / (std::max(1.0, d_sk) * am);
                            if (dot > 0.25) ++push_t;
                        }
                    }
                    g.step(acts);
                }
                int ug = int(g.score[us_seat]), og = int(g.score[op_seat]);
                gf += ug; ga += og;
                if (ug > og) ++wins; else if (ug == og) ++draws; else ++losses;
            }
        }
        std::cout << "SCREEN_MATCH escape=" << cand_escape
                  << " games=" << (num_seeds * 2)
                  << " W=" << wins << " D=" << draws << " L=" << losses
                  << " GF=" << gf << " GA=" << ga << " GD=" << (gf - ga)
                  << " contact=" << contact_t << " push=" << push_t << " trig=" << trig_t << "\n";
    };
    play_suite(false);
    play_suite(true);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: block_verify --exact <replay> <seat> | --episodes <list> | --selfplay <n>\n";
        return 2;
    }
    std::string mode = argv[1];
    if (mode == "--exact" && argc >= 4) {
        return run_exact_check(argv[2], std::stoi(argv[3])) == 0 ? 0 : 1;
    }
    if (mode == "--selfplay" && argc >= 3) {
        run_selfplay(std::stoi(argv[2]));
        return 0;
    }
    if (mode == "--screen-match" && argc >= 3) {
        run_screen_match(std::stoi(argv[2]));
        return 0;
    }
    if ((mode == "--episodes" || mode == "--trace") && argc >= 3) {
        std::ifstream in(argv[2]);
        std::vector<EpCase> cases;
        EpCase c;
        while (in >> c.id >> c.bot >> c.cat >> c.path >> c.seat >> c.ui >> c.oi >> c.t0 >> c.t1 >> c.goal_t >> c.goal_side) {
            cases.push_back(c);
        }
        std::string filter_id = (mode == "--trace" && argc >= 4) ? argv[3] : "";
        int filter_t0 = (mode == "--trace" && argc >= 5) ? std::stoi(argv[4]) : -1;
        int filter_m = (mode == "--trace" && argc >= 6) ? std::stoi(argv[5]) : 1;

        std::string last_path;
        std::vector<Snapshot> replay;
        MatchPlayer warm_bot[2]{};
        int warm_t = 0;

        for (const auto& ec : cases) {
            if (!filter_id.empty() && (ec.id != filter_id || (filter_t0 >= 0 && ec.t0 != filter_t0))) continue;
            const int start_t = std::max(0, ec.t0 - 12);
            if (ec.path != last_path || start_t < warm_t) {
                replay = read_replay(ec.path.c_str());
                last_path = ec.path;
                warm_bot[0] = MatchPlayer{};
                warm_bot[1] = MatchPlayer{};
                warm_t = 0;
            }
            g_screen_escape_enabled = false;
            for (; warm_t < start_t; ++warm_t) {
                for (int j = 0; j < 2; ++j) {
                    warm_bot[j].act(to_frame(replay[warm_t].g.observe(2 * ec.seat + j)));
                }
            }
            if (mode == "--trace") {
                std::cout << "=== TRACE OFF " << ec.id << " t0=" << ec.t0 << " mode=" << filter_m << " ===\n";
                run_episode(replay, ec, warm_bot, false, filter_m, true);
                std::cout << "=== TRACE ON " << ec.id << " t0=" << ec.t0 << " mode=" << filter_m << " ===\n";
                run_episode(replay, ec, warm_bot, true, filter_m, true);
                continue;
            }
            for (int om : {0, 1, 2, 3}) {
                auto off = run_episode(replay, ec, warm_bot, false, om, false);
                auto on = run_episode(replay, ec, warm_bot, true, om, false);
                auto outcome_str = [&](int w) {
                    if (w < 0) return "NONE";
                    return (w == ec.seat) ? "US" : "THEM";
                };
                std::cout << ec.id << ' ' << ec.bot << ' ' << ec.cat << ' ' << ec.seat << ' '
                          << ec.t0 << ' ' << ec.t1 << ' ' << om << ' '
                          << outcome_str(off.winner) << ' ' << outcome_str(on.winner) << ' '
                          << off.contact_ticks << ' ' << on.contact_ticks << ' '
                          << off.push_ticks << ' ' << on.push_ticks << ' '
                          << off.us_kicks << ' ' << on.us_kicks << ' '
                          << off.clear_tick << ' ' << on.clear_tick << ' '
                          << int(off.min_ball_d) << ' ' << int(on.min_ball_d) << ' '
                          << int(off.avg_speed_screened) << ' ' << int(on.avg_speed_screened) << ' '
                          << on.screen_used << "\n";
            }
        }
        return 0;
    }
    return 2;
}
