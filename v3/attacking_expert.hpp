#pragma once
/*
 * v3/attacking_expert.hpp — Open-Play Attacking & Transition Expert for FlyWire 2v2 Soccer.
 *
 * Architecture:
 *   1. Original FlyWire Neural-Motor Inverse Adapter (FlyMotorInverse):
 *      Maintains a synchronized shadow copy of the 512-cell FlyWire MotorCircuit and solves
 *      for Plan{tx, ty} targets so that the downstream unmodified FlyWire connectome motor
 *      outputs accurate full-sprint, braking, settle, and 1-step collision accelerations.
 *   2. Original Canonical 2-Player Joint Coordinator, Role Arbitrator, Minimax Goalkeeper,
 *      4-Tier Exact Diving Save, Joint 2P Kickoff Blocker, Weak-Side Off-Ball Support, and
 *      1-Step Exact soccer::Game::step Contact / Smother / Shot-Lane Clearance Search
 *      (informed by open physical analyses from meow-ai-arena notes).
 *   3. Multi-Touch Ball-Release & 50/50 Kick-Contest Subsystem (namespace release_core):
 *      Adapted and upgraded with FlyWire reach calibration, observed-acceleration opponent GK
 *      blending, and 1-deg unstoppable post/chamfer laser checks from the MIT-licensed
 *      hand-coded ball-release planner in meow-ai-arena (soccer-train/control/gpt-6.2-astra/player.cpp).
 *
 * MIT License Notice for adapted ball-release component:
 *   Copyright (c) 2026 meow-ai-arena contributors
 *   Permission is hereby granted, free of charge, to any person obtaining a copy
 *   of this software and associated documentation files (the "Software"), to deal
 *   in the Software without restriction, including without limitation the rights
 *   to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *   copies of the Software, and to permit persons to whom the Software is
 *   furnished to do so, subject to the following conditions:
 *   The above copyright notice and this permission notice shall be included in all
 *   copies or substantial portions of the Software.
 *   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *   AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *   LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *   OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *   SOFTWARE.
 */

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace attacking_expert_ns {

constexpr int W = 12000, H = 8000, MID = 4000, HORIZON = 56, MAX_SIM = 64;
constexpr double PI = 3.14159265358979323846;

struct V {
    double x = 0.0, y = 0.0;
    V operator+(V o) const { return {x + o.x, y + o.y}; }
    V operator-(V o) const { return {x - o.x, y - o.y}; }
    V operator*(double k) const { return {x * k, y * k}; }
    double sq() const { return x * x + y * y; }
    double len() const { return std::sqrt(x * x + y * y); }
    V unit() const {
        double d = len();
        return d > 1e-6 ? V{x / d, y / d} : V{0.0, 0.0};
    }
};

inline double clampd(double v, double lo, double hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

struct Kick {
    int x = 0, y = 0;
};

struct PState {
    V pos{}, vel{};
    int cd = 0;
};

struct BallI {
    int x = 0, y = 0, vx = 0, vy = 0;
    V pos() const { return {double(x), double(y)}; }
};

inline Kick capped_kick(int x, int y) {
    long long d2 = 1LL * x * x + 1LL * y * y;
    if (d2 > 640000LL) {
        int d = int(std::sqrt(double(d2)));
        if (d > 800) {
            x = x * 800 / d;
            y = y * 800 / d;
        }
        while (1LL * x * x + 1LL * y * y > 640000LL) {
            if (std::abs(x) >= std::abs(y)) x += (x > 0 ? -1 : 1);
            else y += (y > 0 ? -1 : 1);
        }
    }
    return {x, y};
}

inline Kick vector_kick(V d, int power) {
    power = std::clamp(power, 0, 800);
    double l = d.len();
    if (l < 1e-6 || power <= 0) return {0, 0};
    int x = int(std::lround(d.x / l * power));
    int y = int(std::lround(d.y / l * power));
    return capped_kick(x, y);
}

inline V clamp_acc(V f) {
    double l = f.len();
    if (l > 40.0) f = f * (40.0 / l);
    int ax = int(std::lround(f.x));
    int ay = int(std::lround(f.y));
    while (ax * ax + ay * ay > 1600) {
        if (std::abs(ax) >= std::abs(ay)) ax += (ax > 0 ? -1 : 1);
        else ay += (ay > 0 ? -1 : 1);
    }
    return {double(ax), double(ay)};
}

inline V full_acc(V dir) {
    double l = dir.len();
    if (l < 1e-6) return {0.0, 0.0};
    return clamp_acc(dir * (40.0 / l));
}

template <int A, int B>
inline void ball_corner(BallI& s, int c) {
    int pen = 212 - (A * s.x + B * s.y - c);
    if (pen <= 0) return;
    s.x += A * ((pen + 1) / 2);
    s.y += B * ((pen + 1) / 2);
    int dot = A * s.vx + B * s.vy;
    if (dot < 0) {
        s.vx -= 9 * dot * A / 10;
        s.vy -= 9 * dot * B / 10;
    }
}

inline int ball_walls_and_friction(BallI& s) {
    if (s.y >= 3000 && s.y <= 5000) {
        if (s.x < 0) return -1;
        if (s.x > W) return 1;
    } else {
        if (s.x < 150) { s.x = 150; if (s.vx < 0) s.vx = -4 * s.vx / 5; }
        if (s.x > W - 150) { s.x = W - 150; if (s.vx > 0) s.vx = -4 * s.vx / 5; }
    }
    if (s.y < 150) { s.y = 150; if (s.vy < 0) s.vy = -4 * s.vy / 5; }
    if (s.y > H - 150) { s.y = H - 150; if (s.vy > 0) s.vy = -4 * s.vy / 5; }
    if (s.x < 1220 || s.x > W - 1220) {
        ball_corner<1, 1>(s, 1000);
        ball_corner<-1, 1>(s, 1000 - W);
        ball_corner<1, -1>(s, 1000 - H);
        ball_corner<-1, -1>(s, 1000 - W - H);
    }
    s.vx = s.vx * 97 / 100;
    s.vy = s.vy * 97 / 100;
    return 0;
}

inline int advance_ball(BallI& s) {
    s.x += s.vx;
    s.y += s.vy;
    return ball_walls_and_friction(s);
}

// Precomputed read-only kinematics and lookup tables (initialized once during step 0).
struct StaticTables {
    soccer::Config cfg{};
    soccer::Wall walls[8]{};
    int nwalls = 0;
    std::array<double, MAX_SIM + 1> glide{};
    std::array<double, MAX_SIM + 1> R_exact{};
    std::array<double, MAX_SIM + 1> R_fly{};
    std::array<double, MAX_SIM + 1> R_opp{};
    std::array<double, MAX_SIM + 1> travel_39{};
    std::array<double, 4001> stop_v{};
    std::array<double, 45> flight_sq{};
    std::array<V, 360> heading{};
    std::array<V, 360> full_run{};
    Kick polar[801][360]{};

    StaticTables() {
        nwalls = soccer::make_walls(cfg, walls);
        for (int n = 1, v = 800, dist = 0; n < int(flight_sq.size()); ++n, v = v * 97 / 100) {
            dist += v;
            flight_sq[n] = double(dist) * double(dist);
        }
        long long rv = 0, rp = 0;
        for (int t = 1; t <= MAX_SIM; ++t) {
            glide[t] = 1.0 + 0.9 * glide[t - 1];
            travel_39[t] = travel_39[t - 1] + 39.0 * glide[t];
            rv += 40;
            rp += rv;
            rv = (rv * 9) / 10;
            R_exact[t] = double(rp);
            R_opp[t] = double(rp) + 4.0;
        }
#if defined(FLY_INC_) && !defined(COLLECT_MOTORS)
        {
            MotorCircuit mc{};
            double x = 3000.0, y = 4000.0, vx = 0.0, vy = 0.0;
            R_fly[0] = 0.0;
            for (int t = 1; t <= MAX_SIM; ++t) {
                Frame f{};
                f.p[0] = {x, y, vx, vy, 0};
                Plan p{x + 4.0 * vx + 2400.0, y + 4.0 * vy, 0, 0, 0};
                std::array<float, MotorCircuit::WIDTH> feat{};
                mc.step(motor_sensors(f, p), feat);
                auto acc = motor_readout(feat, false);
                vx += acc[0];
                x += vx;
                vx = double(int(vx * 9) / 10);
                R_fly[t] = (x - 3000.0) * 0.992;
            }
        }
#else
        for (int t = 1; t <= MAX_SIM; ++t) R_fly[t] = R_exact[t] * 0.978;
#endif
        std::array<int, 420> stop_after{};
        for (int v0 = 1; v0 < 420; ++v0) {
            int v = v0, d = 0;
            while (v > 0) {
                int mv = std::max(0, v - 40);
                d += mv;
                v = (mv * 9) / 10;
            }
            stop_after[v0] = d;
        }
        std::array<int, 420> total_stop{};
        for (int vm = 1; vm < 420; ++vm) {
            int vn = (vm * 9) / 10;
            total_stop[vm] = vm + stop_after[vn];
        }
        int cur_v = 0;
        for (int d = 0; d <= 4000; ++d) {
            while (cur_v + 1 < 400 && total_stop[cur_v + 1] <= d) ++cur_v;
            stop_v[d] = double(cur_v);
        }

        for (int i = 0; i < 360; ++i) {
            heading[i] = {std::cos(i * PI / 180.0), std::sin(i * PI / 180.0)};
            full_run[i] = clamp_acc(heading[i] * 40.0);
            for (int spd : {65, 135, 185, 205, 210, 230, 275, 315, 350, 400, 410, 420,
                            435, 458, 520, 535, 600, 625, 650, 665, 670, 712, 765, 800}) {
                polar[spd][i] = vector_kick(heading[i], spd);
            }
        }
    }
};

inline const StaticTables& tab() {
    static const StaticTables instance{};
    return instance;
}

// Original FlyWire shadow-connectome inverse steering adapter.
struct FlyMotorInverse {
#if defined(FLY_INC_) && !defined(COLLECT_MOTORS)
    MotorCircuit shadow{};
    int last_t = -999;

    void sync(const Frame& f) {
        if (f.t == 0) {
            shadow.reset();
            last_t = -1;
        } else if (f.t != last_t + 1) {
            shadow.reset();
            Plan warm{f.p[0].x + 5.0 * f.p[0].vx, f.p[0].y + 5.0 * f.p[0].vy, 0, 0, 0};
            std::array<float, MotorCircuit::WIDTH> feat{};
            shadow.step(motor_sensors(f, warm), feat);
        }
    }

    std::array<int, 2> probe(const Frame& f, double tx, double ty) const {
        MotorCircuit tmp = shadow;
        Plan p{tx, ty, 0, 0, 0};
        std::array<float, MotorCircuit::WIDTH> feat{};
        tmp.step(motor_sensors(f, p), feat);
        return motor_readout(feat, false);
    }

    void apply(const Frame& f, V acc_des, Plan& out) {
        sync(f);
        const auto& me = f.p[0];
        double mag = acc_des.len();
        if (mag > 40.0) {
            acc_des = acc_des * (40.0 / mag);
            mag = 40.0;
        }
        double bx = me.x + 4.0 * me.vx;
        double by = me.y + 4.0 * me.vy;
        double best_tx = bx, best_ty = by, best_err = 1e18;

        auto test = [&](double tx, double ty) {
            auto a = probe(f, tx, ty);
            double dx = double(a[0]) - acc_des.x;
            double dy = double(a[1]) - acc_des.y;
            double e = dx * dx + dy * dy;
            if (e < best_err) {
                best_err = e;
                best_tx = tx;
                best_ty = ty;
            }
        };

        if (mag < 1.0) {
            test(bx, by);
            for (double k : {0.0, 2.0, 3.5, 5.5}) test(me.x + k * me.vx, me.y + k * me.vy);
            for (int a = 0; a < 8; ++a) {
                double ang = a * PI / 4.0;
                test(bx + 48.0 * std::cos(ang), by + 48.0 * std::sin(ang));
            }
        } else if (mag >= 38.0) {
            double ang0 = std::atan2(acc_des.y, acc_des.x);
            for (double dist : {1850.0, 2600.0}) {
                for (int da = -2; da <= 2; ++da) {
                    double ang = ang0 + da * 0.085;
                    test(bx + dist * std::cos(ang), by + dist * std::sin(ang));
                }
            }
        } else {
            double ang0 = std::atan2(acc_des.y, acc_des.x);
            for (double r : {mag * 1.8, mag * 3.75, mag * 6.5, mag * 11.5, mag * 18.5, mag * 28.0}) {
                for (int da = -1; da <= 1; ++da) {
                    double ang = ang0 + da * 0.095;
                    test(bx + r * std::cos(ang), by + r * std::sin(ang));
                }
            }
        }

        if (best_err > 2.0) {
            double rx = best_tx - bx, ry = best_ty - by;
            double r = std::hypot(rx, ry);
            if (r > 18.0) {
                double ang = std::atan2(ry, rx);
                for (double dr : {0.78, 1.0, 1.28}) {
                    for (double da : {-0.045, 0.045}) {
                        test(bx + (r * dr) * std::cos(ang + da),
                             by + (r * dr) * std::sin(ang + da));
                    }
                }
            }
        }

        out.tx = best_tx;
        out.ty = best_ty;
        std::array<float, MotorCircuit::WIDTH> feat{};
        shadow.step(motor_sensors(f, out), feat);
        last_t = f.t;
    }
#else
    void apply(const Frame& f, V acc_des, Plan& out) {
        const auto& me = f.p[0];
        double mag = acc_des.len();
        if (mag > 40.0) {
            acc_des = acc_des * (40.0 / mag);
            mag = 40.0;
        }
        double scale = (mag >= 38.5) ? (2400.0 / mag) : 3.75;
        out.tx = me.x + 4.0 * me.vx + acc_des.x * scale;
        out.ty = me.y + 4.0 * me.vy + acc_des.y * scale;
    }
#endif
};

// Exact stopping-table arrival controller and drift-compensated interceptor.
inline V steer_arrive(const PState& p, V target) {
    const auto& T = tab();
    V e = target - p.pos;
    double d = e.len();
    V next_e = target - (p.pos + p.vel);
    double next_d = next_e.len();
    if (d < 8.0 && p.vel.len() <= 40.0) return clamp_acc(next_e);
    if (next_d <= 40.0 && d < 65.0) return clamp_acc(next_e);
    if (d < 1.0) return clamp_acc(p.vel * -1.0);
    int di = int(clampd(d, 0.0, 4000.0));
    double v_des = (d > 4000.0) ? 391.0 : T.stop_v[di];
    if (d > 1400.0) v_des = 400.0;
    return clamp_acc(e * (v_des / d) - p.vel);
}

inline V steer_intercept(const PState& p, V target, int steps) {
    if (steps <= 0) return full_acc(target - p.pos);
    long long x = std::llround(p.pos.x), y = std::llround(p.pos.y);
    long long vx = std::llround(p.vel.x), vy = std::llround(p.vel.y);
    int n = std::min(steps, MAX_SIM);
    for (int k = 0; k < n; ++k) {
        x += vx;
        y += vy;
        vx = (vx * 9) / 10;
        vy = (vy * 9) / 10;
    }
    V err{target.x - double(x), target.y - double(y)};
    return (steps == 1) ? clamp_acc(err) : full_acc(err);
}

inline void clamp_body_pos(V& q, double margin = 305.0) {
    q.x = clampd(q.x, margin, W - margin);
    q.y = clampd(q.y, margin, H - margin);
    double c = 1000.0 + margin * 1.42;
    if (q.x + q.y < c) { double s = 0.5 * (c - (q.x + q.y)); q.x += s; q.y += s; }
    if ((W - q.x) + q.y < c) { double s = 0.5 * (c - ((W - q.x) + q.y)); q.x -= s; q.y += s; }
    if (q.x + (H - q.y) < c) { double s = 0.5 * (c - (q.x + (H - q.y))); q.x += s; q.y -= s; }
    if ((W - q.x) + (H - q.y) < c) { double s = 0.5 * (c - ((W - q.x) + (H - q.y))); q.x -= s; q.y -= s; }
}

inline void compute_player_drift(const PState& p, int max_steps, std::array<V, MAX_SIM + 1>& out) {
    const auto& T = tab();
    soccer::i64 x = std::llround(p.pos.x), y = std::llround(p.pos.y);
    soccer::i64 vx = std::llround(p.vel.x), vy = std::llround(p.vel.y);
    out[0] = {double(x), double(y)};
    for (int k = 1; k <= max_steps; ++k) {
        x += vx;
        y += vy;
        if (x < 1310 || x > W - 1310 || y < 1310 || y > H - 1310) {
            soccer::wall_collide(T.walls, T.nwalls, 3000, 5000, false, 300, 0, 1, x, y, vx, vy);
        }
        vx = soccer::tdiv(vx * 9, 10);
        vy = soccer::tdiv(vy * 9, 10);
        out[k] = {double(x), double(y)};
    }
}

struct Route {
    std::array<BallI, HORIZON + 1> state{};
    int end = HORIZON;
    int goal = 0;
    int bounces = 0;

    void predict(BallI b, int max_k = HORIZON) {
        state[0] = b;
        end = max_k;
        goal = 0;
        bounces = 0;
        for (int k = 1; k <= max_k; ++k) {
            int bvx_prev = b.vx, bvy_prev = b.vy;
            goal = advance_ball(b);
            if (!goal && (std::abs(b.vx) > std::abs(bvx_prev) || std::abs(b.vy) > std::abs(bvy_prev) ||
                          (b.vx * bvx_prev < 0) || (b.vy * bvy_prev < 0))) {
                ++bounces;
            }
            state[k] = b;
            if (goal) {
                end = k;
                break;
            }
        }
    }
};

struct Intercept {
    int t = HORIZON + 12;
    int t_touch = HORIZON + 12;
    V point{};
    V touch_pt{};
    double gap = 1e9;
    int aim = HORIZON;
};

// Adapted and FlyWire-calibrated multi-touch ball-release & kick-contest planner.
namespace release_core {

struct BodyI {
    int x = 0, y = 0, vx = 0, vy = 0;
};

inline void shorten_vec(int& x, int& y, int m) {
    long long d2 = 1LL * x * x + 1LL * y * y;
    if (d2 <= 1LL * m * m) return;
    int d = int(std::sqrt(double(d2)));
    x = x * m / d;
    y = y * m / d;
}

inline void wall_body(BodyI& b) {
    if (b.x < 300) { b.x = 300; if (b.vx < 0) b.vx = 0; }
    if (b.x > W - 300) { b.x = W - 300; if (b.vx > 0) b.vx = 0; }
    if (b.y < 300) { b.y = 300; if (b.vy < 0) b.vy = 0; }
    if (b.y > H - 300) { b.y = H - 300; if (b.vy > 0) b.vy = 0; }
    if (b.x < 1430 || b.x > W - 1430) {
        auto corner = [&](int a, int c_sign, int c) {
            int pen = 424 - (a * b.x + c_sign * b.y - c);
            if (pen <= 0) return;
            b.x += a * ((pen + 1) / 2);
            b.y += c_sign * ((pen + 1) / 2);
            int dot = a * b.vx + c_sign * b.vy;
            if (dot < 0) {
                b.vx -= dot * a / 2;
                b.vy -= dot * c_sign / 2;
            }
        };
        corner(1, 1, 1000);
        corner(-1, 1, 1000 - W);
        corner(1, -1, 1000 - H);
        corner(-1, -1, 1000 - W - H);
    }
}

inline void resolve_bodies(const BodyI moved[4], BodyI z[4]) {
    int px[4]{}, py[4]{}, dvx[4]{}, dvy[4]{};
    for (int i = 0; i < 4; ++i) {
        for (int j = i + 1; j < 4; ++j) {
            long long dx = moved[j].x - moved[i].x, dy = moved[j].y - moved[i].y;
            long long d2 = dx * dx + dy * dy;
            if (d2 >= 360000LL) continue;
            if (d2 == 0) {
                dx = (i < 2 && j >= 2) ? 1 : 0;
                dy = (dx == 0) ? 1 : 0;
                d2 = 1;
            }
            long long d = int(std::sqrt(double(d2)));
            long long pen = 600 - d;
            long long ox = (pen * dx) / (2 * d), oy = (pen * dy) / (2 * d);
            px[i] -= int(ox); py[i] -= int(oy);
            px[j] += int(ox); py[j] += int(oy);
            long long rvx = moved[j].vx - moved[i].vx, rvy = moved[j].vy - moved[i].vy;
            long long dot = rvx * dx + rvy * dy;
            if (dot < 0) {
                long long jx = (3 * dot * dx) / (4 * d2), jy = (3 * dot * dy) / (4 * d2);
                dvx[i] += int(jx); dvy[i] += int(jy);
                dvx[j] -= int(jx); dvy[j] -= int(jy);
            }
        }
    }
    for (int i = 0; i < 4; ++i) {
        z[i] = {moved[i].x + px[i], moved[i].y + py[i], moved[i].vx + dvx[i], moved[i].vy + dvy[i]};
        wall_body(z[i]);
    }
}

inline void push_ball(BallI& b, const BallI& before, const BodyI& body) {
    long long dx = before.x - body.x, dy = before.y - body.y;
    long long d2 = dx * dx + dy * dy;
    if (d2 >= 202500LL) return;
    if (!d2) { dy = 1; d2 = 1; }
    long long d = int(std::sqrt(double(d2)));
    long long pen = 451 - d;
    b.x += int(pen * dx / d);
    b.y += int(pen * dy / d);
    long long dot = (before.vx - body.vx) * dx + (before.vy - body.vy) * dy;
    if (dot < 0) {
        b.vx -= int(3 * dot * dx / (2 * d2));
        b.vy -= int(3 * dot * dy / (2 * d2));
    }
}

inline double smooth_chance(double x) {
    x = clampd(0.5 + 0.5 * x, 0.0, 1.0);
    return x * x * (3.0 - 2.0 * x);
}

struct Offer {
    Kick k{};
    double base = -1e9, shot = -1e9, safe = 0.0;
    int receiver = -1, at = HORIZON;
    V point{};
};

struct Choice {
    Kick kick{};
    double value = -1e9;
    V run{};
    int receiver = -1, delay = 0;
    V receiving_point{};
    int receiving_time = 0;
};

struct ContestOut {
    Kick kick{}, net{};
    V run{};
    bool both = false;
};

struct Recovery {
    soccer::Game game{};
    int owner = -1, at = 0;
    double finish = 0.0;
    std::array<V, 4> accel{};
};

struct FirstFrameSlot {
    int key = -1;
    BodyI bodies[4]{};
};

// Per-instance release engine (no mutable globals).
struct Engine {
    PState p[4]{};
    V last_accel[4]{};
    V support_hint[2]{};
    bool has_support_hint[2]{false, false};
    V reach_center[4][HORIZON + 1]{};
    V anticipated[4][HORIZON + 1]{};
    BallI ball{};
    int tick = 0, remaining = 1200, score = 0, against = 0;
    bool kickoff = false, deadline = false;
    double protect = 0.0, urgency = 0.0;
    int rollout_frames = 0;
    std::array<FirstFrameSlot, 128> frame_cache{};

    void clear_cache() {
        for (auto& s : frame_cache) s.key = -1;
    }

    double own_travel(int t) const {
        return tab().R_fly[std::clamp(t, 0, MAX_SIM)];
    }

    double opp_travel(int t) const {
        return tab().R_opp[std::clamp(t, 0, MAX_SIM)];
    }

    void rebuild_reach() {
        clear_cache();
        const auto& T = tab();
        for (int i = 0; i < 4; ++i) {
            for (int t = 0; t <= HORIZON; ++t) {
                V c = p[i].pos + p[i].vel * T.glide[t];
                V nxt = c + last_accel[i] * (0.75 * T.glide[t]);
                anticipated[i][t] = {clampd(nxt.x, 300.0, W - 300.0), clampd(nxt.y, 300.0, H - 300.0)};
                reach_center[i][t] = {clampd(c.x, 300.0, W - 300.0), clampd(c.y, 300.0, H - 300.0)};
            }
        }
    }

    double gap(int i, int t, V q, int lag = 0) const {
        int s = std::max(0, t - lag);
        double tr = (i < 2) ? own_travel(s) : opp_travel(s);
        return (q - reach_center[i][t]).len() - tr - 500.0;
    }

    double enemy_gap(int i, int t, V q, bool body_block) const {
        double reach_r = body_block ? 450.0 : 500.0;
        double d1 = (q - anticipated[i][t]).len() - opp_travel(std::max(0, t - 1)) - reach_r;
        double d0 = (q - reach_center[i][t]).len() - opp_travel(t) - reach_r;
        return 0.62 * d1 + 0.38 * d0;
    }

    Intercept intercept_route(const Route& path, int i, int cd) const {
        Intercept best{HORIZON + 12, HORIZON + 12, path.state[path.end].pos(), path.state[path.end].pos(), 1e9, path.end};
        for (int t = 0; t <= path.end; ++t) {
            V q = path.state[t].pos();
            double d_body = (q - reach_center[i][t]).len() - ((i < 2) ? own_travel(t) : opp_travel(t)) - 450.0;
            if (best.t_touch > HORIZON && d_body <= 0.0) {
                best.t_touch = t;
                best.touch_pt = q;
            }
            double d = gap(i, t, q);
            if (t >= cd && d <= 0.0) {
                best.t = t;
                best.point = q;
                best.gap = d;
                best.aim = t;
                if (best.t_touch > t) { best.t_touch = t; best.touch_pt = q; }
                return best;
            }
            if (d < best.gap) {
                best.point = q;
                best.gap = d;
                best.aim = t;
            }
        }
        return best;
    }

    void first_touch(BallI& b, int shooter, V own_a) {
        int ix = std::clamp(int(std::lround(own_a.x)), -40, 40);
        int iy = std::clamp(int(std::lround(own_a.y)), -40, 40);
        int key = ((shooter & 3) << 14) | ((ix + 40) << 7) | (iy + 40);
        auto& slot = frame_cache[unsigned(key * 2654435761u) & 127u];
        if (slot.key != key) {
            BodyI moved[4];
            for (int i = 0; i < 4; ++i) {
                int ax = (i == shooter) ? ix : int(std::lround(last_accel[i].x));
                int ay = (i == shooter) ? iy : int(std::lround(last_accel[i].y));
                shorten_vec(ax, ay, 40);
                int vx = int(std::lround(p[i].vel.x)) + ax;
                int vy = int(std::lround(p[i].vel.y)) + ay;
                moved[i] = {int(std::lround(p[i].pos.x)) + vx, int(std::lround(p[i].pos.y)) + vy, vx, vy};
            }
            resolve_bodies(moved, slot.bodies);
            slot.key = key;
        }
        BallI before = b;
        for (const auto& body : slot.bodies) push_ball(b, before, body);
    }

    void outgoing_route(Route& path, BallI b, int shooter, V run) {
        path.end = HORIZON;
        path.goal = 0;
        path.state[0] = b;
        for (int t = 1; t <= HORIZON; ++t) {
            b.x += b.vx;
            b.y += b.vy;
            if (t == 1) first_touch(b, shooter, run);
            path.goal = ball_walls_and_friction(b);
            path.state[t] = b;
            if (path.goal) {
                path.end = t;
                return;
            }
        }
    }

    V kick_run(int i, Kick k) const {
        return clamp_acc(ball.pos() + V{double(k.x), double(k.y)} * 4.0 - p[i].pos - p[i].vel * 3.6);
    }

    double time_cost(V q, int rem) const {
        if (!deadline) return 0.0;
        if (rem <= 0) return 0.85;
        double dx = std::max(0.0, double(W) - q.x);
        double dy = std::max(0.0, std::abs(q.y - MID) - 960.0);
        double d2 = dx * dx + dy * dy;
        const auto& fsq = tab().flight_sq;
        int n = std::min(rem, int(fsq.size()) - 1);
        if (d2 <= fsq[std::max(1, n - 2)]) return 0.0;
        if (d2 > fsq[n]) return 0.72;
        return 0.24;
    }

    double handover(V q) const {
        double x = clampd(q.x / double(W), 0.0, 1.0);
        double back = 1.0 - x;
        double center = 1.0 - std::min(1.0, std::abs(q.y - MID) / 3600.0);
        double exposed = (std::min(p[0].pos.x, p[1].pos.x) > 5600.0) ? 0.16 : 0.0;
        return 0.14 * x - 0.34 - 0.31 * back * back - 0.08 * center * back - exposed;
    }

    double field_value(V q, int owner, int t) const {
        double x = q.x / double(W);
        double y_pen = std::abs(q.y - MID) / 4000.0;
        double base = 0.28 + 0.36 * x - 0.055 * y_pen - time_cost(q, remaining - t);
        // Quick goal-cone openness check at receiving spot
        double best_lane = -500.0;
        for (int gy : {3120, 4000, 4880}) {
            V g{double(W + 120), double(gy)};
            V dir = (g - q).unit();
            double len = (g - q).len();
            double clear = 2500.0;
            for (int e = 2; e < 4; ++e) {
                V ec = anticipated[e][std::min(t, HORIZON)];
                V rel = ec - q;
                double along = rel.x * dir.x + rel.y * dir.y;
                if (along < -300.0 || along > len + 200.0) continue;
                double perp = std::abs(rel.x * dir.y - rel.y * dir.x) - 0.22 * std::max(0.0, along);
                clear = std::min(clear, perp);
            }
            best_lane = std::max(best_lane, clear);
        }
        if (q.x > 5200.0) base += 0.22 * smooth_chance((best_lane - 380.0) / 850.0);
        (void)owner;
        return base;
    }

    double rate_finish(int shooter, Kick k, V run, bool strict_unstoppable = false) {
        Route path;
        BallI b = ball;
        b.vx = k.x;
        b.vy = k.y;
        outgoing_route(path, b, shooter, run);
        if (path.goal != 1) return -1e9;
        if (deadline && path.end > remaining) return -0.5;

        double min_clear = 1e9, min_raw = 1e9;
        double mate_min = 1e9;
        int mate = shooter ^ 1;
        for (int t = 1; t <= path.end; ++t) {
            V q = path.state[t].pos();
            if (t <= 8) {
                double dm = (q - reach_center[mate][t]).len() - (t == 1 ? 0.0 : 120.0);
                mate_min = std::min(mate_min, dm);
            }
            bool cross = (t == path.end);
            // Once ball.x > W, an opponent clamped to x <= W-300 pushes dx > 0 (deeper into net)
            // and can only deflect wide near the very edge of a post when x < W+115.
            if (cross && (q.x >= W + 115.0 || (q.y >= 3115.0 && q.y <= 4885.0))) continue;
            double cross_rad = 345.0;
            for (int e = 2; e < 4; ++e) {
                double c_blend = cross
                    ? ((q - anticipated[e][t]).len() - opp_travel(std::max(0, t - 1)) - cross_rad)
                    : enemy_gap(e, t, q, false);
                double r_raw = (q - reach_center[e][t]).len() - opp_travel(t) - (cross ? cross_rad : 500.0);
                min_clear = std::min(min_clear, c_blend);
                min_raw = std::min(min_raw, r_raw);
            }
        }
        if (mate_min < 435.0) return -0.4;
        if (strict_unstoppable) {
            if (min_raw <= 14.0 || min_clear <= 14.0) return -1e9;
            return 1.22 + 0.00025 * std::min(min_raw, 600.0) - 0.0045 * path.end;
        }
        double eff = 0.65 * min_clear + 0.35 * min_raw;
        bool empty_our_net = std::min(p[0].pos.x, p[1].pos.x) > 5800.0;
        if (empty_our_net && eff < -15.0) eff -= 140.0;
        double p_goal = smooth_chance((eff + 55.0) / 235.0);
        if (min_raw > 12.0 && min_clear > 8.0) p_goal = std::max(p_goal, 0.965 + 0.03 * smooth_chance(min_raw / 180.0));
        V stop_pt = path.state[std::min(path.end, 6)].pos();
        double val = p_goal * (1.16 - 0.0042 * path.end) + (1.0 - p_goal) * handover(stop_pt);
        return val;
    }

    Choice shooting_options(int shooter) {
        Choice best;
        V default_run = full_acc(V{double(W - ball.x), double(MID - ball.y)});
        auto try_shot = [&](Kick k, bool strict_only = false) {
            if (!k.x && !k.y) return;
            V r = kick_run(shooter, k);
            double v = rate_finish(shooter, k, r, strict_only);
            if (v > best.value) best = {k, v, r};
        };

        // 1. Kickoff ultra-fine sniper scan (post-hugging + mirror banks)
        int y_step = kickoff ? 26 : 68;
        for (int y = 3016; y <= 4984; y += y_step) {
            for (int spd : {800, 765, 712, 644}) {
                if (kickoff && spd < 765) continue;
                try_shot(vector_kick({double(W + 65 - ball.x), double(y - ball.y)}, spd));
                if (spd >= 712) {
                    try_shot(vector_kick({double(W + 65 - ball.x), 150.0 - ball.y - (y - 150.0) / 0.8}, spd));
                    try_shot(vector_kick({double(W + 65 - ball.x), 7850.0 - ball.y + (7850.0 - y) / 0.8}, spd));
                }
            }
        }

        // 2. Unstoppable-only 1-deg near-post wall-tunnel & 2-deg 45-chamfer laser sweep (from ctl-neon physical insight)
        if (ball.x > 6600) {
            for (double post_y : {3000.0, 5000.0}) {
                double base_ang = std::atan2(post_y - ball.y, double(W - ball.x)) * 180.0 / PI;
                for (int da = -8; da <= 8; ++da) {
                    double rad = (base_ang + da * 1.0) * PI / 180.0;
                    try_shot(vector_kick({std::cos(rad), std::sin(rad)}, 800), true);
                }
            }
            for (double cy : {600.0, 7400.0}) {
                double c_ang = std::atan2(cy - ball.y, double(11400 - ball.x)) * 180.0 / PI;
                for (int da = -7; da <= 7; ++da) {
                    double rad = (c_ang + da * 2.0) * PI / 180.0;
                    try_shot(vector_kick({std::cos(rad), std::sin(rad)}, 800), true);
                }
            }
        }

        // 3. Local angular refinement around best shot found so far
        if (best.value > 0.35 && (best.kick.x || best.kick.y)) {
            double ang0 = std::atan2(double(best.kick.y), double(best.kick.x));
            int mag0 = std::clamp(int(std::lround(std::hypot(best.kick.x, best.kick.y))), 620, 800);
            double step_rad = (kickoff ? 0.25 : 0.40) * PI / 180.0;
            for (int d = -5; d <= 5; ++d) {
                if (d == 0) continue;
                double a = ang0 + d * step_rad;
                try_shot(vector_kick({std::cos(a), std::sin(a)}, mag0));
            }
        }
        (void)default_run;
        return best;
    }

    Choice run_out_clock(int shooter) {
        Choice best;
        if (score <= against || remaining > 36) return best;
        const auto& T = tab();
        for (int a = 0; a < 360; a += 6) {
            Kick k = T.polar[800][a];
            Route path;
            BallI b = ball; b.vx = k.x; b.vy = k.y;
            outgoing_route(path, b, shooter, kick_run(shooter, k));
            if (path.goal == -1) continue;
            if (path.goal == 1 && path.end <= remaining) {
                double v = rate_finish(shooter, k, kick_run(shooter, k));
                if (v > 1.05 && v + 0.4 > best.value) best = {k, v + 0.4, kick_run(shooter, k)};
                continue;
            }
            int opp_t = HORIZON + 5;
            for (int e = 2; e < 4; ++e) opp_t = std::min(opp_t, intercept_route(path, e, p[e].cd).t);
            V q = path.state[std::min(opp_t, path.end)].pos();
            int rem_after = remaining - opp_t;
            if (rem_after <= 1 || (rem_after < 28 && time_cost(V{W - q.x, q.y}, rem_after) > 0.65)) {
                double v = 1.45 + 0.00002 * q.x + 0.01 * std::min(opp_t, 40);
                if (v > best.value) best = {k, v, kick_run(shooter, k)};
            }
        }
        return best;
    }

    double kick_value(Kick k, int shooter, Offer& off) {
        off.k = k;
        off.shot = -1e9;
        off.receiver = -1;
        off.safe = 0.0;
        V run = kick_run(shooter, k);
        Route path;
        BallI b = ball; b.vx = k.x; b.vy = k.y;
        outgoing_route(path, b, shooter, run);

        if (path.goal == 1) {
            off.shot = rate_finish(shooter, k, run);
            off.base = off.shot;
            return off.base;
        }

        Intercept it0 = intercept_route(path, shooter, 6);
        Intercept it1 = intercept_route(path, shooter ^ 1, std::max(1, p[shooter ^ 1].cd));
        int us_who = (it0.t < it1.t || (it0.t == it1.t && it0.gap < it1.gap)) ? shooter : (shooter ^ 1);
        const Intercept& us = (us_who == shooter) ? it0 : it1;

        int e0 = intercept_route(path, 2, std::max(1, p[2].cd)).t;
        int e1 = intercept_route(path, 3, std::max(1, p[3].cd)).t;
        int them_t = std::min(e0, e1);

        if (path.goal == -1) {
            if (us.t < path.end - 1 && us.t + 2 < them_t) {
                off.base = handover(us.point) - 0.35;
            } else {
                off.base = -1.85;
            }
            return off.base;
        }

        // Penalize passing straight into a cooling-down teammate body in first 3 ticks
        int mate = shooter ^ 1;
        double body_pen = 0.0;
        if (p[mate].cd > 1) {
            for (int t = 1; t <= std::min(3, path.end); ++t) {
                double dm = (path.state[t].pos() - reach_center[mate][t]).len();
                if (dm < 465.0) body_pen += 0.28 * (465.0 - dm) / 465.0;
            }
        }

        if (us.t > HORIZON && them_t > HORIZON) {
            V end_q = path.state[path.end].pos();
            off.base = 0.45 * field_value(end_q, us_who, path.end) - body_pen;
            return off.base;
        }

        double margin = double(std::min(them_t, HORIZON + 4) - std::min(us.t, HORIZON + 4));
        // Also evaluate continuous enemy gap at our receive tick
        if (us.t <= path.end) {
            double eg = std::min(enemy_gap(2, us.t, us.point, false), enemy_gap(3, us.t, us.point, false));
            margin = 0.65 * margin + 0.35 * clampd(eg / 190.0, -6.0, 8.0);
        }
        double p_safe = smooth_chance((margin - 0.75) / 3.4);
        off.safe = p_safe;
        if (us.t <= HORIZON && p_safe > 0.25) {
            off.receiver = us_who;
            off.at = us.t;
            off.point = us.point;
        }
        V lose_q = path.state[std::min(them_t, path.end)].pos();
        double v_own = field_value(us.point, us_who, std::min(us.t, HORIZON));
        // Kickoff anti-passivity: avoid pure vertical wall taps or blind back-passes when forward breakthroughs exist
        if (kickoff) {
            if (us.point.x < 5200.0) v_own -= 0.14;
            else if (us.point.x > 6600.0 && p_safe > 0.58) v_own += 0.08;
        }
        double val = p_safe * v_own + (1.0 - p_safe) * handover(lose_q)
                   - 0.0038 * std::min(us.t, them_t) + 0.008 * clampd(margin, -8.0, 8.0) - body_pen;
        off.base = val;
        return val;
    }

    soccer::Game snapshot() const {
        soccer::Game g{};
        g.t = tick;
        g.last_kick_t = tick;
        g.score[0] = score;
        g.score[1] = against;
        g.bx = ball.x; g.by = ball.y; g.bvx = ball.vx; g.bvy = ball.vy;
        for (int i = 0; i < 4; ++i) {
            g.px[i] = std::llround(p[i].pos.x);
            g.py[i] = std::llround(p[i].pos.y);
            g.pvx[i] = std::llround(p[i].vel.x);
            g.pvy[i] = std::llround(p[i].vel.y);
            g.cd[i] = p[i].cd;
        }
        return g;
    }

    static PState read_player(const soccer::Game& g, int i) {
        return {{double(g.px[i]), double(g.py[i])}, {double(g.pvx[i]), double(g.pvy[i])}, int(g.cd[i])};
    }

    int forecast_step(soccer::Game& g, const soccer::Action act[4]) {
        ++rollout_frames;
        int s0 = int(g.score[0]), s1 = int(g.score[1]);
        soccer::Action sim_act[4];
        for (int i = 0; i < 4; ++i) sim_act[i] = act[i];
        g.step(sim_act);
        if (g.score[0] > s0) return 0;
        if (g.score[1] > s1) return 1;
        return -1;
    }

    void install(const soccer::Game& g, const std::array<V, 4>& acc) {
        ball = {int(g.bx), int(g.by), int(g.bvx), int(g.bvy)};
        for (int i = 0; i < 4; ++i) {
            p[i] = read_player(g, i);
            last_accel[i] = acc[i];
        }
        rebuild_reach();
    }

    double finish_value(const soccer::Game& g, int who) const {
        const auto& T = tab();
        PState pl[4];
        for (int i = 0; i < 4; ++i) pl[i] = read_player(g, i);
        BallI b0{int(g.bx), int(g.by), int(g.bvx), int(g.bvy)};
        if (b0.x < 3400) return 0.0;
        double best = 0.0;
        auto aim = [&](double ty) {
            Kick k = vector_kick({double(W + 65 - b0.x), ty - double(b0.y)}, 800);
            BallI s = b0; s.vx = k.x; s.vy = k.y;
            double min_c = 1e9;
            for (int t = 1; t <= 32; ++t) {
                int goal = advance_ball(s);
                V q = s.pos();
                bool can_block = (goal != 1) || (q.x < W + 115.0 && (q.y < 3115.0 || q.y > 4885.0));
                if (can_block) {
                    double r_blk = (goal == 1) ? 345.0 : 500.0;
                    for (int e = 2; e < 4; ++e) {
                        V ec = pl[e].pos + pl[e].vel * T.glide[t];
                        ec.x = clampd(ec.x, 300.0, W - 300.0);
                        ec.y = clampd(ec.y, 300.0, H - 300.0);
                        double c = (q - ec).len() - T.R_opp[t] - r_blk;
                        min_c = std::min(min_c, c);
                    }
                }
                if (goal != 0) {
                    if (goal == 1) {
                        double pg = smooth_chance((min_c + 45.0) / 225.0);
                        best = std::max(best, pg * (1.14 - 0.004 * t));
                    }
                    return;
                }
            }
        };
        for (int y = 3060; y <= 4940; y += 188) {
            aim(double(y));
            aim(150.0 - (y - 150.0) / 0.8);
            aim(7850.0 + (7850.0 - y) / 0.8);
        }
        (void)who;
        return best;
    }

    double continuation(const Offer& off, int shooter, const soccer::Game& initial,
                        Recovery* out_rec = nullptr, bool conservative_def = false) {
        if (out_rec) out_rec->owner = -1;
        if (off.receiver < 0) return off.base;
        const auto& T = tab();
        soccer::Game g = initial;
        int horizon = std::min(28, off.at + 4);
        int recv = off.receiver;
        V run0 = kick_run(shooter, off.k);

        for (int step = 0; step < horizon; ++step) {
            soccer::Action act[4]{};
            V bpos{double(g.bx), double(g.by)};
            int opp_chaser = 2;
            {
                PState z2 = read_player(g, 2), z3 = read_player(g, 3);
                double d2 = (z2.pos + z2.vel * 3.5 - off.point).sq();
                double d3 = (z3.pos + z3.vel * 3.5 - off.point).sq();
                opp_chaser = (d2 <= d3) ? 2 : 3;
            }
            std::array<V, 4> applied{};
            for (int i = 0; i < 4; ++i) {
                PState z = read_player(g, i);
                V a{};
                if (step == 0 && i == shooter) {
                    a = run0;
                    act[i].kx = off.k.x;
                    act[i].ky = off.k.y;
                } else if (i == recv) {
                    int rem_t = std::max(1, off.at - step);
                    a = steer_intercept(z, (step <= off.at) ? off.point : bpos + V{double(g.bvx), double(g.bvy)}, rem_t);
                } else if (i < 2) {
                    double gx = clampd(0.24 * bpos.x + 250.0, 480.0, 4200.0);
                    double gy = clampd(MID + (bpos.y - MID) * gx / std::max(900.0, bpos.x), 2400.0, 5600.0);
                    a = steer_arrive(z, {gx, gy});
                } else if (step == 0 && !conservative_def) {
                    a = last_accel[i];
                } else if (i == opp_chaser) {
                    int rem_t = std::max(1, off.at - step);
                    a = steer_intercept(z, (step <= off.at) ? off.point : bpos + V{double(g.bvx), double(g.bvy)}, rem_t);
                } else {
                    double dist = W - bpos.x;
                    double depth = conservative_def ? clampd(0.11 * dist + 140.0, 360.0, 1250.0)
                                                    : clampd(0.17 * dist + 180.0, 440.0, 2100.0);
                    V home{W - depth, clampd(MID + (bpos.y - MID) * depth / std::max(900.0, dist), 2600.0, 5400.0)};
                    a = clamp_acc((home - z.pos) * 0.16 - z.vel * 0.92);
                }
                applied[i] = a;
                // Opponent actions in Game::step are in Team B's mirrored perspective (x inverted)!
                act[i].ax = int(std::lround(i < 2 ? a.x : -a.x));
                act[i].ay = int(std::lround(a.y));
            }
            int goal = forecast_step(g, act);
            if (goal >= 0) return (goal == 0) ? (1.14 - 0.004 * (step + 1)) : -1.25;

            V q{double(g.bx), double(g.by)};
            int us_kicker = -1, opp_kicker = -1;
            double opp_near = 1e9;
            for (int i = 0; i < 4; ++i) {
                PState z = read_player(g, i);
                double d = (z.pos - q).len();
                if (i >= 2) opp_near = std::min(opp_near, d);
                if (z.cd == 0 && d <= 500.0) {
                    if (i < 2 && us_kicker < 0) us_kicker = i;
                    if (i >= 2 && opp_kicker < 0) opp_kicker = i;
                }
            }
            if (us_kicker >= 0 || opp_kicker >= 0) {
                if (us_kicker >= 0 && opp_kicker < 0) {
                    double fv = finish_value(g, us_kicker);
                    double pos_v = 0.34 + 0.34 * (q.x / double(W)) - 0.045 * std::abs(q.y - MID) / 4000.0
                                 + 0.08 * clampd((opp_near - 500.0) / 900.0, 0.0, 1.0)
                                 - time_cost(q, remaining - (step + 1));
                    if (out_rec) {
                        out_rec->game = g;
                        out_rec->owner = us_kicker;
                        out_rec->at = step + 1;
                        out_rec->finish = fv;
                        out_rec->accel = applied;
                    }
                    return std::max(pos_v, 0.98 * fv) - 0.0035 * (step + 1);
                }
                if (us_kicker >= 0 && opp_kicker >= 0) {
                    return 0.5 * field_value(q, us_kicker, step + 1) + 0.5 * handover(q);
                }
                return handover(q);
            }
        }
        (void)T;
        return off.base - 0.08;
    }

    double following_play(const Recovery& rec) {
        int owner = rec.owner;
        double best = rec.finish * 1.05 - 0.04;
        if (best > 0.98) return best;
        const auto& T = tab();
        Offer options[112];
        int count = 0;
        auto sample = [&](Kick k) {
            if (count >= 112 || (!k.x && !k.y)) return;
            Offer& o = options[count++];
            o.k = k;
            o.base = kick_value(k, owner, o);
            best = std::max(best, o.shot);
        };
        int stride = (rollout_frames > 360) ? 30 : 20;
        for (int power : {205, 350, 535, 800}) {
            for (int a = 0; a < 360; a += stride) sample(T.polar[power][a]);
        }
        PState mate = p[owner ^ 1];
        for (int n : {6, 12, 18}) {
            V d = mate.pos + mate.vel * T.glide[n] - ball.pos();
            sample(vector_kick(d, int(clampd(d.len() / (0.93 * n), 110.0, 800.0))));
        }
        std::sort(options, options + count, [](const Offer& a, const Offer& b) { return a.base > b.base; });
        int lim = (rollout_frames > 460) ? 0 : ((rollout_frames > 320) ? 1 : 2);
        V tested[2]{};
        int nt = 0;
        for (int j = 0; j < count && nt < lim; ++j) {
            const Offer& o = options[j];
            if (o.receiver < 0 || o.safe < 0.36) continue;
            bool dup = false;
            for (int u = 0; u < nt; ++u) if ((tested[u] - o.point).sq() < 950.0 * 950.0) dup = true;
            if (dup) continue;
            tested[nt++] = o.point;
            best = std::max(best, 0.30 * o.base + 0.70 * continuation(o, owner, rec.game));
        }
        return (count > 0) ? std::max(best, 0.78 * options[0].base - 0.03) : best;
    }

    void consider_carries(int who, const soccer::Game& initial, Choice& pick) {
        if (pick.value > 1.01 || kickoff) return;
        for (int i = 2; i < 4; ++i) {
            if (p[i].cd == 0 && (p[i].pos - ball.pos()).sq() <= 290000.0) return;
        }
        const auto& T = tab();
        V best_run{};
        double best = pick.value;
        static constexpr int angles[10] = {0, 30, 60, 95, 140, 180, 220, 265, 300, 330};
        for (int mode = 0; mode < 11; ++mode) {
            if (rollout_frames > 520) break;
            soccer::Game g = initial;
            V first{};
            double nearest = 1e6;
            for (int n = 1; n <= 6; ++n) {
                if (deadline && n >= remaining) break;
                V q{double(g.bx), double(g.by)}, bv{double(g.bvx), double(g.bvy)};
                PState carrier = read_player(g, who);
                V drive = (mode < 10) ? T.full_run[angles[mode]]
                                      : clamp_acc(q + bv * 2.6 - carrier.pos - carrier.vel * 2.6);
                if (n == 1) first = drive;
                soccer::Action act[4]{};
                act[who].ax = int(std::lround(drive.x));
                act[who].ay = int(std::lround(drive.y));
                int front = ((read_player(g, 2).pos - q).sq() <= (read_player(g, 3).pos - q).sq()) ? 2 : 3;
                for (int i = 0; i < 4; ++i) {
                    if (i == who) continue;
                    PState z = read_player(g, i);
                    V a{};
                    if (n == 1) a = last_accel[i];
                    else if (i == front) a = clamp_acc(q + bv * 3.4 - z.pos - z.vel * 3.7);
                    else {
                        double dist = (i < 2) ? q.x : (W - q.x);
                        double depth = clampd(160.0 + 0.16 * dist, 420.0, 1950.0);
                        V home{(i < 2) ? depth : (W - depth), MID + (q.y - MID) * depth / std::max(950.0, dist)};
                        a = clamp_acc((home - z.pos) * 0.15 - z.vel * 0.92);
                    }
                    act[i].ax = int(std::lround(i < 2 ? a.x : -a.x));
                    act[i].ay = int(std::lround(a.y));
                }
                int goal = forecast_step(g, act);
                if (goal >= 0) {
                    if (goal == 0 && nearest > 90.0 && 1.08 - 0.005 * n > best) {
                        best = 1.08 - 0.005 * n;
                        best_run = first;
                    }
                    break;
                }
                q = {double(g.bx), double(g.by)};
                bool challenged = false;
                for (int i = 2; i < 4; ++i) {
                    PState z = read_player(g, i);
                    if (z.cd == 0 && (z.pos - q).sq() <= 250000.0) challenged = true;
                    nearest = std::min(nearest, enemy_gap(i, n, q, false));
                }
                if (challenged || nearest < -360.0) break;
                carrier = read_player(g, who);
                if ((q - carrier.pos).sq() > 250000.0) continue;
                double s = finish_value(g, who);
                double fld = 0.38 + (q.x - 6000.0) * 0.000042 - time_cost(q, remaining - n);
                double safety = smooth_chance((nearest + 135.0) / 500.0);
                double v = safety * std::max(fld, 0.97 * s - 0.03) + (1.0 - safety) * handover(q) - 0.012 * n - 0.04;
                if (v > best) {
                    best = v;
                    best_run = first;
                }
            }
        }
        if (best > pick.value) pick = {{0, 0}, best, best_run};
    }

    Choice select_kick(int shooter) {
        rollout_frames = 0;
        const auto& T = tab();

        // 0. If ball is already flying into opponent goal unstoppably, let it roll in!
        Choice flowing;
        if (ball.vx != 0 || ball.vy != 0) {
            Route fl;
            fl.predict(ball);
            if (fl.goal == 1 && (!deadline || fl.end <= remaining)) {
                for (int ang = 0; ang < 360; ang += 45) {
                    V a = T.full_run[ang];
                    double v = rate_finish(shooter, {ball.vx, ball.vy}, a) + 0.005;
                    if (v > flowing.value) flowing = {{0, 0}, v, a};
                }
                if (flowing.value > 1.09) return flowing;
            }
        }

        // 1. Late-game clock-killing clearance when protecting a lead
        Choice clr = run_out_clock(shooter);
        if (clr.value > 1.40) return clr;

        // 2. Direct, mirror-bank, and 1-deg unstoppable laser shots
        Choice direct = shooting_options(shooter);
        if (direct.value > 1.075) return direct;

        // 3. Broad pass / self-pass / bank-pass candidate generation
        Offer offers[640];
        int size = 0;
        Choice pick = direct;
        auto add_offer = [&](Kick k) {
            if (size >= 640 || (!k.x && !k.y)) return;
            Offer& o = offers[size++];
            o.k = k;
            o.base = kick_value(k, shooter, o);
            if (o.shot > pick.value) pick = {k, o.shot, kick_run(shooter, k)};
        };

        for (int a = 0; a < 360; a += 3) add_offer(T.polar[800][a]);
        for (int spd : {665, 535, 435, 350, 275, 205, 135}) {
            for (int a = 0; a < 360; a += 10) add_offer(T.polar[spd][a]);
        }

        // Targeted passes to self, teammate inertia, and our OffBallSupport target pocket (direct + sidewall bank)
        for (int r = 0; r < 2; ++r) {
            V gdir = (V{double(W), double(MID)} - p[r].pos).unit();
            V perp{-gdir.y, gdir.x};
            int near_e = ((p[r].pos - p[2].pos).sq() <= (p[r].pos - p[3].pos).sq()) ? 2 : 3;
            V away = (p[r].pos - p[near_e].pos).unit();
            V dirs[5] = {gdir, (gdir + perp * 0.85).unit(), (gdir - perp * 0.85).unit(),
                         p[r].vel.unit(), (gdir + away * 1.15).unit()};
            for (int n : {6, 9, 13, 18, 23}) {
                double g_ball = (1.0 - std::pow(0.97, n)) / 0.03;
                for (V d : dirs) {
                    V q = p[r].pos + p[r].vel * T.glide[n] + d * (0.80 * own_travel(n) + 320.0);
                    q.x = clampd(q.x, 260.0, 11740.0);
                    q.y = clampd(q.y, 260.0, 7740.0);
                    for (int bank = 0; bank <= int(n >= 13); ++bank) {
                        double wall = (ball.y + q.y < H) ? 150.0 : 7850.0;
                        double ty = bank ? (wall + (wall - q.y) / 0.8) : q.y;
                        V delta{q.x - ball.x, ty - ball.y};
                        if (delta.len() > g_ball * 850.0) continue;
                        V v = delta * (1.0 / g_ball) + delta.unit() * (0.31 * n);
                        add_offer(capped_kick(int(std::lround(v.x)), int(std::lround(v.y))));
                    }
                }
                if (has_support_hint[r]) {
                    V q = support_hint[r];
                    for (int bank = 0; bank <= 1; ++bank) {
                        double wall = (ball.y + q.y < H) ? 150.0 : 7850.0;
                        double ty = bank ? (wall + (wall - q.y) / 0.8) : q.y;
                        V delta{q.x - ball.x, ty - ball.y};
                        if (delta.len() <= g_ball * 830.0) {
                            V v = delta * (1.0 / g_ball) + delta.unit() * (0.31 * n);
                            add_offer(capped_kick(int(std::lround(v.x)), int(std::lround(v.y))));
                        }
                    }
                }
            }
        }

        if (pick.value > 1.065) return pick;

        std::sort(offers, offers + size, [](const Offer& a, const Offer& b) { return a.base > b.base; });
        constexpr int WIDTH = 12;
        Offer plans[WIDTH];
        Recovery leaves[WIDTH];
        double ratings[WIDTH]{};
        int used = 0;
        soccer::Game initial = snapshot();

        for (int j = 0; j < size && used < WIDTH; ++j) {
            const Offer& o = offers[j];
            if (o.receiver < 0 || o.safe < 0.32) continue;
            bool dup = false;
            for (int u = 0; u < used; ++u) {
                if (plans[u].receiver == o.receiver && (plans[u].point - o.point).sq() < 760.0 * 760.0 &&
                    std::abs(plans[u].at - o.at) < 6) {
                    dup = true;
                    break;
                }
            }
            if (dup) continue;
            plans[used] = o;
            ratings[used] = 0.24 * o.base + 0.76 * continuation(o, shooter, initial, &leaves[used], false);
            ++used;
        }

        std::array<V, 4> orig_acc;
        for (int i = 0; i < 4; ++i) orig_acc[i] = last_accel[i];
        bool was_ko = kickoff;

        int order[WIDTH];
        for (int j = 0; j < used; ++j) order[j] = j;
        std::sort(order, order + used, [&](int a, int b) { return ratings[a] > ratings[b]; });

        // Conservative defender cross-check on top 6 plans
        Recovery alt_rec[WIDTH];
        double alt_rating[WIDTH]{}, robust[WIDTH]{};
        int shortlist = std::min(used, 6);
        for (int rank = 0; rank < shortlist; ++rank) {
            int j = order[rank];
            alt_rating[j] = 0.24 * plans[j].base + 0.76 * continuation(plans[j], shooter, initial, &alt_rec[j], true);
            robust[j] = 0.67 * ratings[j] + 0.33 * alt_rating[j] - 0.075 * std::abs(ratings[j] - alt_rating[j]);
        }
        std::sort(order, order + shortlist, [&](int a, int b) { return robust[a] > robust[b]; });

        // 2nd/3rd touch following_play evaluation on top 4 plans
        for (int rank = 0; rank < std::min(shortlist, 4); ++rank) {
            int j = order[rank];
            const Offer& o = plans[j];
            const Recovery& rec = leaves[j];
            auto eval_branch = [&](const Recovery& st, double v) {
                if (st.owner < 0 || rollout_frames > 480) return v;
                kickoff = false;
                install(st.game, st.accel);
                double after = following_play(st);
                double prob = 0.32 + 0.68 * o.safe;
                double longer = prob * (0.05 + 0.91 * after) + (1.0 - prob) * handover(ball.pos()) - 0.0035 * st.at;
                v = 0.35 * v + 0.65 * longer;
                double retain = 0.32 + 0.32 * o.safe + 0.006 * std::min(st.at, 25) + 0.000006 * ball.x;
                if (ball.x < 2300) retain -= 0.13;
                return (1.0 - 0.58 * protect) * v + 0.58 * protect * retain;
            };
            double prim = eval_branch(rec, ratings[j]);
            double alt = alt_rating[j];
            if (alt_rec[j].owner >= 0 && rank < 2) alt = eval_branch(alt_rec[j], alt);
            else if (rec.owner >= 0 && alt_rec[j].owner == rec.owner) alt += 0.70 * (prim - ratings[j]);
            double v = 0.68 * prim + 0.32 * alt - 0.065 * std::abs(prim - alt);
            if (v > pick.value) {
                int rcv = (rec.owner >= 0) ? rec.owner : o.receiver;
                int at = (rec.owner >= 0) ? rec.at : o.at;
                pick = {o.k, v, {}, rcv, at};
                if (rcv == (shooter ^ 1) && o.receiver == rcv) {
                    pick.receiving_point = o.point;
                    pick.receiving_time = o.at;
                }
            }
        }

        kickoff = was_ko;
        install(initial, orig_acc);
        pick.run = kick_run(shooter, pick.kick);
        if (pick.value < -1.0 && size > 0) {
            pick = {offers[0].k, offers[0].base, kick_run(shooter, offers[0].k)};
        }
        consider_carries(shooter, initial, pick);
        return (flowing.value > pick.value) ? flowing : pick;
    }

    // 50/50 simultaneous kick contest minimax
    ContestOut contest(int who, int opponent) {
        const auto& T = tab();
        struct Hyp { Kick k; double w; };
        Hyp enemy[8]{};
        int nh = 0;
        auto add_h = [&](Kick k, double w) {
            for (int n = 0; n < nh; ++n) {
                int dx = enemy[n].k.x - k.x, dy = enemy[n].k.y - k.y;
                if (dx * dx + dy * dy < 140 * 140) { enemy[n].w += w; return; }
            }
            if (nh < 8) enemy[nh++] = {k, w};
        };
        add_h(vector_kick(V{0.0, double(MID)} - ball.pos(), 800), 2.4);
        add_h(vector_kick(V{0.0, 3150.0} - ball.pos(), 800), 1.3);
        add_h(vector_kick(V{0.0, 4850.0} - ball.pos(), 800), 1.3);
        add_h({-800, 0}, 1.5);
        add_h({-580, -545}, 0.7);
        add_h({-580, 545}, 0.7);
        int opp_mate = opponent ^ 1;
        add_h(vector_kick(p[opp_mate].pos - ball.pos(), 650), 0.9);
        add_h({0, 0}, 0.55);

        bool both_us = (p[who ^ 1].cd == 0 && (p[who ^ 1].pos - ball.pos()).sq() <= 250000.0);
        int us_cnt = both_us ? 2 : 1;
        bool both_opp = (p[opp_mate].cd == 0 && (p[opp_mate].pos - ball.pos()).sq() <= 250000.0);
        int opp_cnt = both_opp ? 2 : 1;

        int saved_cd_mate = p[who ^ 1].cd;
        int saved_cd_opp = p[opponent].cd;
        int saved_cd_opp2 = p[opp_mate].cd;
        if (both_us) p[who ^ 1].cd = 6;

        double best = -1e9;
        ContestOut res{};
        auto eval_own = [&](Kick own) {
            double avg = 0.0, tot = 0.0, worst = 2.0;
            Kick likely{};
            for (int n = 0; n < nh; ++n) {
                Kick e = enemy[n].k;
                bool fires = (e.x != 0 || e.y != 0);
                p[opponent].cd = fires ? 6 : 0;
                if (both_opp) p[opp_mate].cd = fires ? 6 : 0;
                Kick net = capped_kick(us_cnt * own.x + opp_cnt * e.x, us_cnt * own.y + opp_cnt * e.y);
                if (n == 0) likely = net;
                Offer o;
                double v = kick_value(net, who, o) + 0.09 * (double(net.x) / 800.0);
                if (ball.vx == 0 && ball.vy == 0 && std::abs(net.y) > 160 && net.x > 80) v += 0.04; // break static deadlock
                worst = std::min(worst, v);
                avg += enemy[n].w * v;
                tot += enemy[n].w;
            }
            double caution = 0.24 + 0.22 * clampd((6500.0 - ball.x) / 6500.0, 0.0, 1.0);
            double sc = (1.0 - caution) * (avg / tot) + caution * worst;
            if (sc > best) {
                best = sc;
                res = {own, likely, kick_run(who, likely), both_us};
            }
        };

        for (int pwr : {435, 650, 800}) {
            for (int ang = 0; ang < 360; ang += 12) eval_own(T.polar[pwr][ang]);
        }
        for (int n = 0; n < std::min(nh, 4); ++n) {
            Kick e = enemy[n].k;
            for (int y : {3120, 4000, 4880}) {
                Kick want = vector_kick({double(W + 140 - ball.x), double(y - ball.y)}, 800);
                eval_own(capped_kick((want.x - opp_cnt * e.x) / us_cnt, (want.y - opp_cnt * e.y) / us_cnt));
            }
        }

        p[who ^ 1].cd = saved_cd_mate;
        p[opponent].cd = saved_cd_opp;
        p[opp_mate].cd = saved_cd_opp2;
        return res;
    }
};

} // namespace release_core

// Original Continuous Minimax Goalkeeper, 4-Tier Diving Save, Joint 2P Kickoff Defense & Off-Ball Coordinator.
struct TeamBrain {
    PState prev_p[4]{};
    V obs_acc[4]{};
    bool has_prev = false;
    int last_tick = -999;
    int last_primary = 0;
    int pass_receiver = -1;
    int pass_until = -1;
    V pass_dest{};
    release_core::Engine rel{};

    // 1. Joint 2-Player Opponent-Kickoff Defense (front presser x rear keeper minimax)
    bool solve_opp_kickoff_defense(const PState pl[4], BallI ball, V out_acc[2]) const {
        const auto& T = tab();
        struct Threat {
            std::array<V, 26> pts{};
            int len = 0;
        };
        std::array<Threat, 24> rays{};
        int nr = 0;
        auto add_ray = [&](Kick k) {
            if (nr >= 24) return;
            BallI s = ball; s.vx = k.x; s.vy = k.y;
            Threat th{};
            for (int t = 1; t <= 25; ++t) {
                int g = advance_ball(s);
                th.pts[t - 1] = s.pos();
                if (g != 0) {
                    if (g == -1) { th.len = t; rays[nr++] = th; }
                    return;
                }
            }
        };
        static constexpr int post_ys[15] = {3008, 3035, 3075, 3130, 3220, 3420, 3700, 4000,
                                            4300, 4580, 4780, 4870, 4925, 4965, 4992};
        for (int y : post_ys) add_ray(vector_kick({-double(ball.x) - 50.0, double(y - ball.y)}, 800));
        for (int y : {3150, 3600, 4000, 4400, 4850}) {
            add_ray(vector_kick({-double(ball.x) - 50.0, 150.0 - ball.y - (y - 150.0) / 0.8}, 800));
            add_ray(vector_kick({-double(ball.x) - 50.0, 7850.0 - ball.y + (7850.0 - y) / 0.8}, 800));
        }
        if (nr == 0) return false;

        // Front player (pl[0] at x=4500): 11 angles; Back player (pl[1] at x=2000): 36 angles + zero
        double base_ang0 = std::atan2(double(ball.y) - pl[0].pos.y, double(ball.x) - pl[0].pos.x);
        std::array<V, 11> cand0{};
        for (int i = 0; i < 11; ++i) {
            double a = base_ang0 + (i - 5) * 0.24;
            cand0[i] = clamp_acc({40.0 * std::cos(a), 40.0 * std::sin(a)});
        }
        std::array<V, 37> cand1{};
        cand1[0] = {0.0, 0.0};
        for (int i = 0; i < 36; ++i) cand1[i + 1] = T.full_run[i * 10];

        // Only pre-crossing frames (1 <= t < rays[r].len, where ball.x >= 0) allow real saves!
        double best_worst = -1e18, best_sum = -1e18;
        V best0 = cand0[5], best1 = cand1[0];
        for (V a0 : cand0) {
            std::array<double, 24> clear0{};
            for (int r = 0; r < nr; ++r) {
                double best_c = -1e9;
                int last_save_t = std::max(1, rays[r].len - 1);
                for (int t = 1; t <= last_save_t; ++t) {
                    V c0 = pl[0].pos + a0 * T.glide[t];
                    double rad = T.R_fly[t - 1] + 494.0;
                    best_c = std::max(best_c, rad - (rays[r].pts[t - 1] - c0).len());
                }
                clear0[r] = best_c;
            }
            for (V a1 : cand1) {
                double worst = 1e9, sum = 0.0;
                for (int r = 0; r < nr; ++r) {
                    double c = clear0[r];
                    int last_save_t = std::max(1, rays[r].len - 1);
                    for (int t = 1; t <= last_save_t; ++t) {
                        V c1 = pl[1].pos + a1 * T.glide[t];
                        double rad = T.R_fly[t - 1] + 494.0;
                        c = std::max(c, rad - (rays[r].pts[t - 1] - c1).len());
                    }
                    worst = std::min(worst, c);
                    sum += std::min(c, 210.0);
                }
                if (worst > best_worst + 0.5 || (std::abs(worst - best_worst) <= 0.5 && sum > best_sum)) {
                    best_worst = worst;
                    best_sum = sum;
                    best0 = a0;
                    best1 = a1;
                }
            }
        }
        out_acc[0] = best0;
        out_acc[1] = best1;
        return true;
    }

    // 2. 4-Tier Exact Diving Save when ball is flying into our goal (path.goal == -1)
    bool compute_diving_save(const PState& gk, const Route& path, V& out_acc, int& save_tick) const {
        const auto& T = tab();
        std::array<V, MAX_SIM + 1> drift{};
        compute_player_drift(gk, std::min(path.end, MAX_SIM), drift);
        // path.state[path.end] ALREADY has x < 0 (goal scored!). Real saves must happen at k <= path.end - 1!
        int last_in = path.end - 1;

        // Tier 1: Comfortable kick-save before crossing x = 0 (R_fly + 485, slightly goal-side)
        for (int k = std::max(1, gk.cd); k <= last_in; ++k) {
            V b = path.state[k].pos();
            if ((b - drift[k]).len() <= T.R_fly[k] + 485.0) {
                V aim{std::max(280.0, b.x - 80.0), b.y};
                if ((aim - drift[k]).len() > T.R_fly[k] + 485.0) aim = b;
                out_acc = steer_intercept(gk, aim, k);
                save_tick = k;
                return true;
            }
        }
        // Tier 2: Max-reach legal kick-save before crossing x = 0 (R_fly + 499)
        for (int k = std::max(1, gk.cd); k <= last_in; ++k) {
            V b = path.state[k].pos();
            if ((b - drift[k]).len() <= T.R_fly[k] + 499.0) {
                out_acc = steer_intercept(gk, b, k);
                save_tick = k;
                return true;
            }
        }
        // Tier 3: Safe in-field body block before crossing x = 0 (R_fly + 440, b.x >= 120)
        for (int k = 1; k <= last_in; ++k) {
            V b = path.state[k].pos();
            if (b.x < 120.0) continue;
            V aim{std::max(300.0, b.x - 85.0), b.y};
            if ((aim - drift[k]).len() <= T.R_fly[k] + 355.0) {
                out_acc = steer_intercept(gk, aim, k);
                save_tick = k;
                return true;
            }
            if ((b - drift[k]).len() <= T.R_fly[k] + 440.0) {
                out_acc = steer_intercept(gk, b, k);
                save_tick = k;
                return true;
            }
        }
        // Edge-post deflection on crossing frame only if near post edge
        if (path.end >= 1) {
            V bc = path.state[path.end].pos();
            if (bc.x > -110.0 && (bc.y < 3115.0 || bc.y > 4885.0)) {
                V post_aim{305.0, (bc.y < MID) ? 3130.0 : 4870.0};
                if ((post_aim - drift[path.end]).len() <= T.R_fly[path.end] + 150.0) {
                    out_acc = steer_intercept(gk, post_aim, path.end);
                    save_tick = path.end;
                    return true;
                }
            }
        }
        // Tier 4: Perpendicular min-deficit dive across pre-crossing frames that never moves forward away from goal!
        double best_def = 1e18;
        int best_k = std::max(1, last_in);
        for (int k = 1; k <= last_in; ++k) {
            V b = path.state[k].pos();
            if (b.x > drift[k].x + 70.0 && k < last_in) continue;
            double deficit = (b - drift[k]).len() - (T.R_fly[k] + 498.0);
            if (deficit < best_def) {
                best_def = deficit;
                best_k = k;
            }
        }
        V b_goal = (last_in >= 1) ? path.state[best_k].pos() : path.state[path.end].pos();
        V goal_aim{std::max(305.0, std::min(b_goal.x, drift[best_k].x + 40.0)), clampd(b_goal.y, 2940.0, 5060.0)};
        out_acc = steer_intercept(gk, goal_aim, best_k);
        save_tick = HORIZON + 10;
        return false;
    }

    // 3. Dense-Post Phase-Cliff-Safe Continuous Minimax Goalkeeper (with weak-side cross discipline)
    V solve_minimax_goalkeeper(const PState& gk, V origin, int t_until_shot, V fallback_guard,
                               bool opp_threat, V lurker_pos) const {
        const auto& T = tab();
        t_until_shot = std::max(0, t_until_shot);

        // Fast shot-cone retreat if keeper was caught upfield (x > 2650) after an attacking transition
        if (gk.pos.x > 2650.0 && origin.x < gk.pos.x + 1600.0) {
            double cone_x = clampd(0.16 * std::max(400.0, origin.x), 380.0, 1450.0);
            double cone_y = clampd(MID + (origin.y - MID) * cone_x / std::max(700.0, origin.x), 3050.0, 4950.0);
            return steer_intercept(gk, {cone_x, cone_y}, std::clamp(t_until_shot, 2, 10));
        }

        if (t_until_shot > 19 || origin.x < 90.0) return steer_arrive(gk, fallback_guard);

        struct ThreatRay {
            std::array<V, 32> pts{};
            int len = 0;
            bool is_bank = false;
            Kick init_k{};
        };
        std::array<ThreatRay, 40> rays{};
        int nr = 0;
        auto add_threat = [&](Kick k, bool bank, bool dedup) {
            if (nr >= 40 || (!k.x && !k.y)) return;
            BallI s{int(std::lround(origin.x)), int(std::lround(origin.y)), k.x, k.y};
            ThreatRay tr{};
            for (int n = 1; n <= 31; ++n) {
                int g = advance_ball(s);
                tr.pts[n - 1] = s.pos();
                if (!g) continue;
                if (g != -1) return;
                if (dedup) {
                    for (int j = 0; j < nr; ++j) {
                        int dx = k.x - rays[j].init_k.x, dy = k.y - rays[j].init_k.y;
                        if (dx * dx + dy * dy < 48 * 48 && std::abs(n - rays[j].len) <= 1) return;
                    }
                }
                tr.len = n;
                tr.is_bank = bank;
                tr.init_k = k;
                rays[nr++] = tr;
                return;
            }
        };

        // 15 dense post-edge direct rays (eliminating the 160-unit extreme post-angle blindspot)
        static constexpr int post_ys[15] = {3008, 3032, 3068, 3115, 3180, 3330, 3580, 4000,
                                            4420, 4670, 4820, 4885, 4932, 4968, 4992};
        for (int y : post_ys) add_threat(vector_kick({-origin.x - 45.0, double(y) - origin.y}, 800), false, true);

        // Top & bottom mirror bank shots
        for (int y = 3080; y <= 4920; y += 230) {
            add_threat(vector_kick({-origin.x - 45.0, 150.0 - origin.y - (y - 150.0) / 0.8}, 800), true, true);
            add_threat(vector_kick({-origin.x - 45.0, 7850.0 - origin.y + (7850.0 - y) / 0.8}, 800), true, true);
        }

        // Near-post wall-tunneling (3 deg) & 45-chamfer double-bounce sweep (5 deg) when opponent is in striking half
        if (origin.x < 4600.0) {
            for (double py : {3000.0, 5000.0}) {
                double ang0 = std::atan2(py - origin.y, -origin.x) * 180.0 / PI;
                for (int da = -4; da <= 4; ++da) {
                    double rad = (ang0 + da * 3.0) * PI / 180.0;
                    add_threat(vector_kick({std::cos(rad), std::sin(rad)}, 800), false, true);
                }
            }
        }
        if (origin.x < 3900.0) {
            for (double cy : {550.0, 7450.0}) {
                double ang0 = std::atan2(cy - origin.y, 550.0 - origin.x) * 180.0 / PI;
                for (int da = -3; da <= 3; ++da) {
                    double rad = (ang0 + da * 5.0) * PI / 180.0;
                    add_threat(vector_kick({std::cos(rad), std::sin(rad)}, 800), true, true);
                }
            }
        }

        if (nr == 0) return steer_arrive(gk, fallback_guard);

        auto score_keeper_state = [&](const PState& at_shot, V ref_guard) -> double {
            std::array<V, 32> centers{};
            for (int j = 0; j < 32; ++j) {
                V c = at_shot.pos + at_shot.vel * T.glide[j];
                centers[j] = {clampd(c.x, 300.0, W - 300.0), clampd(c.y, 300.0, H - 300.0)};
            }
            double worst_danger = -1e18, sum_danger = 0.0;
            double cliff_x = std::min(360.0, origin.x * 0.46);
            for (int r = 0; r < nr; ++r) {
                const auto& tr = rays[r];
                double best_save_margin = -1e9;
                if (tr.len == 1) {
                    // 1-step point-blank shot: keeper must already sit on the origin -> goal-mouth segment
                    V g_pt{0.0, clampd(tr.pts[0].y, 3000.0, 5000.0)};
                    V seg = g_pt - origin;
                    double sl2 = std::max(1.0, seg.sq());
                    double u = clampd(((centers[0].x - origin.x) * seg.x + (centers[0].y - origin.y) * seg.y) / sl2, 0.0, 1.0);
                    V proj = origin + seg * u;
                    best_save_margin = 435.0 - (centers[0] - proj).len();
                } else {
                    // Only pre-crossing frames j < tr.len - 1 (where q.x >= 0) allow genuine saves!
                    for (int j = 0; j < tr.len - 1; ++j) {
                        V q = tr.pts[j];
                        int cd_rem = std::max(0, at_shot.cd - j);
                        double rad = T.R_fly[j] + ((cd_rem == 0) ? 492.0 : 442.0);
                        double m = rad - (centers[j] - q).len();
                        if (j + 2 == tr.len && q.x > 0.0 && q.x < cliff_x) {
                            m -= (cliff_x - q.x) * 1.15;
                        }
                        best_save_margin = std::max(best_save_margin, m);
                    }
                    // Tiny post-edge body deflection allowance on crossing frame
                    V qc = tr.pts[tr.len - 1];
                    if (qc.x > -110.0 && (qc.y < 3110.0 || qc.y > 4890.0)) {
                        double m = T.R_fly[tr.len - 1] + 325.0 - (centers[tr.len - 1] - qc).len();
                        best_save_margin = std::max(best_save_margin, m);
                    }
                }
                double capped = std::min(best_save_margin, 165.0);
                double danger = (capped < 0.0) ? (-2.25 * capped) : (-1.0 * capped);
                if (tr.is_bank) danger = 0.90 * danger - 18.0;
                worst_danger = std::max(worst_danger, danger);
                sum_danger += danger;
            }
            return 0.67 * worst_danger + 0.33 * (sum_danger / nr)
                 + 0.034 * (at_shot.pos + at_shot.vel * 3.0 - ref_guard).len()
                 + 0.044 * at_shot.vel.len();
        };

        auto simulate_to_shot = [&](V target_pt, V& first_acc) -> PState {
            PState z = gk;
            // t_until_shot approach steps + 1 blind step while opponent executes the kick!
            int sim_n = t_until_shot + 1;
            for (int u = 0; u < sim_n; ++u) {
                V a = steer_arrive(z, target_pt);
                if (u == 0) first_acc = a;
                z.vel = z.vel + a;
                z.pos = z.pos + z.vel;
                if (z.pos.x < 300.0 || z.pos.x > W - 300.0) z.vel.x = 0.0;
                if (z.pos.y < 300.0 || z.pos.y > H - 300.0) z.vel.y = 0.0;
                z.pos.x = clampd(z.pos.x, 300.0, W - 300.0);
                z.pos.y = clampd(z.pos.y, 300.0, H - 300.0);
                z.vel = {double(int(z.vel.x * 9) / 10), double(int(z.vel.y * 9) / 10)};
                if (z.cd > 0) --z.cd;
            }
            return z;
        };

        V best_pt = fallback_guard;
        V best_acc = steer_arrive(gk, fallback_guard);
        double best_loss = 1e18;
        auto try_pt = [&](V pt) {
            clamp_body_pos(pt, 305.0);
            V a0{};
            PState z = simulate_to_shot(pt, a0);
            double loss = score_keeper_state(z, fallback_guard);
            if (loss < best_loss) {
                best_loss = loss;
                best_pt = pt;
                best_acc = a0;
            }
        };

        try_pt(fallback_guard);
        try_pt(gk.pos);
        bool cross_threat = (lurker_pos.x < 5600.0 && std::abs(lurker_pos.y - origin.y) > 1350.0);
        double max_step_x = cross_threat ? 980.0 : 2200.0;
        double y_lo = cross_threat ? 2680.0 : 2150.0;
        double y_hi = cross_threat ? 5320.0 : 5850.0;
        // Crease step-out & shot-cone candidates
        for (double x : {315.0, 480.0, 760.0, 1180.0, 1640.0, 2200.0}) {
            if (x > max_step_x || x > origin.x * 0.80) continue;
            double y = MID + (origin.y - MID) * x / std::max(380.0, origin.x);
            for (double dy : {-580.0, -250.0, 0.0, 250.0, 580.0}) {
                try_pt({x, clampd(y + dy, y_lo, y_hi)});
            }
        }
        // Explicit near-post corner seal points when opponent attacks from steep wing angles
        if (origin.y < 2900.0) {
            try_pt({325.0, 3060.0});
            if (!cross_threat) try_pt({460.0, 2920.0});
        } else if (origin.y > 5100.0) {
            try_pt({325.0, 4940.0});
            if (!cross_threat) try_pt({460.0, 5080.0});
        }
        // Angle-bisector crease points for steep angles
        if (origin.x < 5400.0) {
            V bis = (V{0.0, 3000.0} - origin).unit() + (V{0.0, 5000.0} - origin).unit();
            if (bis.x < -0.01) {
                for (double x : {315.0, 580.0, 980.0, 1450.0}) {
                    if (x > max_step_x || x > origin.x * 0.76) continue;
                    double y = origin.y + (x - origin.x) * (bis.y / bis.x);
                    try_pt({x, clampd(y, y_lo, y_hi)});
                }
            }
        }

        // Two-stage continuous coordinate saddle refinement (±165, ±75)
        for (double step : {165.0, 75.0}) {
            V center = best_pt;
            for (int dx = -1; dx <= 1; ++dx) {
                for (int dy = -1; dy <= 1; ++dy) {
                    if (dx == 0 && dy == 0) continue;
                    try_pt({center.x + dx * step, center.y + dy * step});
                }
            }
        }

        // Short-horizon (t_until_shot <= 6) velocity-aware direct acceleration minimax
        if (opp_threat && t_until_shot <= 6 && origin.x < 7200.0) {
            V cand_accs[19];
            cand_accs[0] = best_acc;
            cand_accs[1] = {0.0, 0.0};
            cand_accs[2] = clamp_acc(gk.vel * -1.0); // full brake
            for (int i = 0; i < 16; ++i) cand_accs[3 + i] = T.full_run[(i * 360) / 16];

            double best_dir_loss = 1e18;
            V chosen_acc = best_acc;
            int sim_n = t_until_shot + 1;
            for (V a0 : cand_accs) {
                PState z = gk;
                for (int u = 0; u < sim_n; ++u) {
                    V a = (u == 0) ? a0 : steer_arrive(z, best_pt);
                    z.vel = z.vel + a;
                    z.pos = z.pos + z.vel;
                    if (z.pos.x < 300.0 || z.pos.x > W - 300.0) z.vel.x = 0.0;
                    if (z.pos.y < 300.0 || z.pos.y > H - 300.0) z.vel.y = 0.0;
                    z.pos.x = clampd(z.pos.x, 300.0, W - 300.0);
                    z.pos.y = clampd(z.pos.y, 300.0, H - 300.0);
                    z.vel = {double(int(z.vel.x * 9) / 10), double(int(z.vel.y * 9) / 10)};
                    if (z.cd > 0) --z.cd;
                }
                double loss = score_keeper_state(z, best_pt) + 0.015 * (a0 - best_acc).len();
                if (loss < best_dir_loss) {
                    best_dir_loss = loss;
                    chosen_acc = a0;
                }
            }
            return chosen_acc;
        }

        return best_acc;
    }

    // 4. Counter-Attack-Aware Weak-Side Off-Ball Support Target Finder
    V find_support_pocket(int carrier, const Intercept it[4], V guard_pos) const {
        const auto& T = tab();
        int runner = carrier ^ 1;
        int f_t = it[carrier].t;
        if (f_t > 18 || std::min(it[2].t, it[3].t) < f_t + 2) return guard_pos;
        V source = it[carrier].point;

        // Counter-attack exposure from opponent last-man forward position & velocity
        double opp2_x = rel.p[2].pos.x + 3.5 * rel.p[2].vel.x;
        double opp3_x = rel.p[3].pos.x + 3.5 * rel.p[3].vel.x;
        double last_man_x = std::max(opp2_x, opp3_x); // closer to 12000 = deeper in their own goal
        // If both opponents pushed forward (last_man_x < 7800), carrier has a breakaway -> runner stays safer!
        double exposure_ratio = clampd((8200.0 - last_man_x) / 3600.0, 0.0, 1.0) * (1.0 - 0.55 * rel.urgency);

        double base_x = clampd(2200.0 + 0.68 * source.x, 3200.0, 9500.0);
        base_x = base_x * (1.0 - rel.protect) + clampd(1100.0 + 0.48 * source.x, 2200.0, 6400.0) * rel.protect;
        double weak_y = (source.y < 3600.0) ? 5350.0 : ((source.y > 4400.0) ? 2650.0 :
                        ((rel.p[3].pos.y > MID) ? 2650.0 : 5350.0));
        V nominal{base_x, weak_y};

        V best_pt = nominal;
        double best_score = -1e18;
        auto eval_pocket = [&](V cand) {
            clamp_body_pos(cand, 380.0);
            int arrive_t = std::clamp(int((cand - rel.p[runner].pos).len() / 330.0) + 2, 5, 20);
            int pass_d = std::max(5, arrive_t - f_t);
            double g_ball = (1.0 - std::pow(0.97, pass_d)) / 0.03;
            V delta = cand - source;
            double req_spd = delta.len() / g_ball;
            if (req_spd < 110.0 || req_spd > 795.0) return;

            // Pass lane clearance vs both opponents
            double min_pass_m = 1e9;
            for (int j = 1; j <= pass_d; ++j) {
                V q = source + delta * (((1.0 - std::pow(0.97, j)) / 0.03) / g_ball);
                int tk = std::min(HORIZON, f_t + j);
                double d2 = (q - rel.anticipated[2][tk]).len() - T.R_opp[j] - 485.0;
                double d3 = (q - rel.anticipated[3][tk]).len() - T.R_opp[j] - 485.0;
                min_pass_m = std::min({min_pass_m, d2, d3});
            }
            double p_pass = release_core::smooth_chance((min_pass_m + 75.0) / 680.0);

            // One-timer shooting lane quality from cand
            double shot_lane = -1e6;
            for (int gy : {3100, 4000, 4900}) {
                V g{double(W + 120), double(gy)};
                V dir = (g - cand).unit();
                double clear = 2600.0;
                int tk = std::min(HORIZON, f_t + pass_d);
                for (int e = 2; e < 4; ++e) {
                    V rel_e = rel.anticipated[e][tk] - cand;
                    double along = rel_e.x * dir.x + rel_e.y * dir.y;
                    if (along < -300.0 || along > (g - cand).len() + 200.0) continue;
                    clear = std::min(clear, std::abs(rel_e.x * dir.y - rel_e.y * dir.x) - 0.18 * std::max(0.0, along));
                }
                shot_lane = std::max(shot_lane, clear);
            }
            double atk_val = 0.30 + 0.000060 * cand.x + 0.28 * release_core::smooth_chance((shot_lane - 420.0) / 950.0);
            double overcommit = std::max(0.0, std::min(cand.x, source.x) - 0.46 * source.x - 850.0);
            double risk = 0.00014 * overcommit * (1.0 + rel.protect + 0.8 * exposure_ratio);
            double sc = p_pass * atk_val - (1.0 - p_pass) * 0.30 - risk - 0.000035 * (cand - nominal).len();
            if (sc > best_score) {
                best_score = sc;
                best_pt = cand;
            }
        };

        eval_pocket(nominal);
        for (double ox : {-2200.0, -400.0, 1300.0, 2900.0}) {
            double x = clampd(source.x + ox, 1600.0, 10800.0);
            for (double y : {1750.0, 2950.0, 4000.0, 5050.0, 6250.0}) {
                eval_pocket({x, y});
            }
        }

        double pullback = 0.38 * exposure_ratio;
        return best_pt * (1.0 - pullback) + guard_pos * pullback;
    }

    // 5. Joint 1-Step Imminent Opponent-Release Defense (when t_opp == 0 and we cannot kick)
    void defend_imminent_release(int opp_kicker, int chaser, V moves[2]) {
        const auto& T = tab();
        struct Threat {
            std::array<V, 24> pts{};
            int len = 0;
            int goal = 0;
            double base_risk = 0.0;
            Kick k{};
        };
        Threat pool[96];
        int np = 0;

        auto eval_risk = [&](const Threat& th, V a0, V a1) -> double {
            double margin = 1e6, best_v = -0.35;
            int check_len = (th.goal == -1 && th.len > 1) ? (th.len - 1) : th.len;
            for (int j = 0; j < check_len; ++j) {
                int t = j + 1;
                V q = (th.goal == -1 && th.len == 1) ? (rel.ball.pos() * 0.5 + V{0.0, clampd(th.pts[0].y, 3000.0, 5000.0)} * 0.5)
                                                     : th.pts[j];
                V c0 = rel.p[0].pos + (rel.p[0].vel + a0) * T.glide[t];
                V c1 = rel.p[1].pos + (rel.p[1].vel + a1) * T.glide[t];
                c0 = {clampd(c0.x, 300.0, W - 300.0), clampd(c0.y, 300.0, H - 300.0)};
                c1 = {clampd(c1.x, 300.0, W - 300.0), clampd(c1.y, 300.0, H - 300.0)};
                double d = std::sqrt(std::min((q - c0).sq(), (q - c1).sq()));
                margin = std::min(margin, d - T.R_fly[j] - 492.0);
            }
            if (th.goal == -1) {
                double pg = release_core::smooth_chance((margin + 95.0) / 560.0);
                best_v = std::max(best_v, pg * (1.15 - 0.002 * th.len) - (1.0 - pg) * 0.12);
            } else if (th.len > 0) {
                V end_q = th.pts[th.len - 1];
                double prob = release_core::smooth_chance((margin + 120.0) / 600.0);
                double ctrl = 0.28 + 0.000038 * (W - end_q.x);
                best_v = std::max(best_v, prob * ctrl - (1.0 - prob) * 0.18);
            }
            return best_v;
        };

        auto add_k = [&](Kick k) {
            if (np >= 96 || (!k.x && !k.y)) return;
            Threat& th = pool[np];
            th.k = k;
            BallI s = rel.ball; s.vx = k.x; s.vy = k.y;
            for (int n = 1; n <= 24; ++n) {
                s.x += s.vx; s.y += s.vy;
                if (n == 1) rel.first_touch(s, opp_kicker, rel.last_accel[opp_kicker]);
                th.goal = ball_walls_and_friction(s);
                th.pts[th.len++] = s.pos();
                if (th.goal != 0) break;
            }
            th.base_risk = eval_risk(th, moves[0], moves[1]);
            ++np;
        };

        for (int bank = -1; bank <= 1; ++bank) {
            double wall = (bank < 0) ? 150.0 : 7850.0;
            for (int y = 2700; y <= 5300; y += 260) {
                double to = bank ? (wall + (wall - y) / 0.8) : double(y);
                add_k(vector_kick({-double(rel.ball.x) - 120.0, to - rel.ball.y}, 800));
            }
        }
        for (int a = 0; a < 360; a += 12) add_k(T.polar[800][a]);
        for (int spd : {275, 520}) for (int a = 0; a < 360; a += 30) add_k(T.polar[spd][a]);

        std::sort(pool, pool + np, [](const Threat& a, const Threat& b) { return a.base_risk > b.base_risk; });
        int top_n = std::min(np, 24);
        if (top_n == 0) return;

        for (int who : {chaser, chaser ^ 1}) {
            V base = moves[who], best_a = base;
            double best_loss = 1e18;
            auto test_a = [&](V cand) {
                V a0 = (who == 0) ? cand : moves[0];
                V a1 = (who == 1) ? cand : moves[1];
                double mx = -1e9, wsum = 0.0, wtot = 0.0;
                for (int u = 0; u < top_n; ++u) {
                    double r = eval_risk(pool[u], a0, a1);
                    mx = std::max(mx, r);
                    double w = 1.0 / (3.0 + u);
                    wsum += w * r;
                    wtot += w;
                }
                double loss = 0.62 * mx + 0.38 * (wsum / wtot) + 0.00025 * (cand - base).len();
                if (loss < best_loss) {
                    best_loss = loss;
                    best_a = cand;
                }
            };
            test_a(base);
            test_a({0.0, 0.0});
            for (int d = 0; d < 360; d += 24) test_a(T.full_run[d]);
            moves[who] = best_a;
        }
    }

    // 6. Exact 1-Step soccer::Game::step Contact Move Verification & Friendly Shot-Lane Clearance
    V verify_contact_move(int who, V planned) const {
        const auto& T = tab();
        V next_ball = rel.ball.pos() + V{double(rel.ball.vx), double(rel.ball.vy)};
        V next_body = rel.p[who].pos + rel.p[who].vel;
        if ((next_ball - next_body).sq() > 690.0 * 690.0) return planned;
        for (int e = 2; e < 4; ++e) {
            if (rel.p[e].cd == 0 && (rel.p[e].pos - rel.ball.pos()).sq() <= 250000.0) return planned;
        }

        soccer::Game init_g = rel.snapshot();
        soccer::Action act[4]{};
        for (int i = 0; i < 4; ++i) {
            act[i].ax = int(std::lround(i < 2 ? rel.last_accel[i].x : -rel.last_accel[i].x));
            act[i].ay = int(std::lround(rel.last_accel[i].y));
        }

        V best_a = planned;
        double best_v = -1e18;
        auto test_a = [&](V a) {
            soccer::Game g = init_g;
            act[who].ax = int(std::lround(a.x));
            act[who].ay = int(std::lround(a.y));
            int s0 = int(g.score[0]), s1 = int(g.score[1]);
            g.step(act);
            double val = 0.0;
            if (g.score[0] > s0) val = 8.5;
            else if (g.score[1] > s1) val = -8.5;
            else {
                BallI b{int(g.bx), int(g.by), int(g.bvx), int(g.bvy)};
                PState z[4];
                for (int i = 0; i < 4; ++i) z[i] = release_core::Engine::read_player(g, i);
                double t_arr[4] = {30.0, 30.0, 30.0, 30.0};
                V pts[4] = {b.pos(), b.pos(), b.pos(), b.pos()};
                int line = 0, ends = 0;
                for (int j = 0; j <= 26; ++j) {
                    for (int i = 0; i < 4; ++i) {
                        V c = z[i].pos + z[i].vel * T.glide[j];
                        c = {clampd(c.x, 300.0, W - 300.0), clampd(c.y, 300.0, H - 300.0)};
                        double tr = (i < 2) ? T.R_fly[j] : T.R_opp[j];
                        double d = (b.pos() - c).len() - tr - 500.0;
                        if (t_arr[i] > 29.0 && j >= z[i].cd && d <= 0.0) {
                            t_arr[i] = j - 0.42 * clampd(-d / 330.0, 0.0, 1.0);
                            pts[i] = b.pos();
                        }
                    }
                    line = advance_ball(b);
                    ends = j + 1;
                    if (line != 0 || (t_arr[0] < 29.0 && t_arr[1] < 29.0 && t_arr[2] < 29.0 && t_arr[3] < 29.0)) break;
                }
                int ours = (t_arr[0] <= t_arr[1]) ? 0 : 1;
                double us = t_arr[ours], op = std::min(t_arr[2], t_arr[3]);
                val = 0.54 * clampd((op - us) / 5.0, -1.0, 1.0) - 0.026 * std::min(us, 20.0) + 0.000045 * pts[ours].x;
                if (us <= 0.0 && op > 0.0) val += 0.78 + ((op > 1.5) ? 0.48 * rel.finish_value(g, ours) : 0.0);
                if (op <= 0.0 && us > 0.0) val -= 0.80;
                if (line == -1 && us >= ends) val -= 3.2;
                if (line == 1 && op >= ends) val += 3.0;
            }
            val -= 0.0018 * (a - planned).len();
            if (val > best_v) {
                best_v = val;
                best_a = a;
            }
        };

        test_a(planned);
        test_a({0.0, 0.0});
        for (int a = 0; a < 360; a += 20) test_a(T.full_run[a]);
        return best_a;
    }

    V clear_friendly_shot_lane(int who, const Route& path, V nominal) const {
        if (path.goal != 1 || path.end > 26) return nominal;
        for (int j = 1; j < path.end; ++j) {
            for (int e = 2; e < 4; ++e) {
                if (rel.gap(e, j, path.state[j].pos()) < 85.0) return nominal;
            }
        }
        auto min_dist = [&](V a) {
            PState z = rel.p[who];
            double md = 1e6;
            for (int n = 1; n <= std::min(8, path.end); ++n) {
                V acc = (n <= 3) ? a : V{0.0, 0.0};
                z.vel = z.vel + acc;
                z.pos = z.pos + z.vel;
                z.pos.x = clampd(z.pos.x, 300.0, W - 300.0);
                z.pos.y = clampd(z.pos.y, 300.0, H - 300.0);
                z.vel = z.vel * 0.9;
                md = std::min(md, (path.state[n].pos() - z.pos).len());
            }
            return md;
        };
        double best = min_dist(nominal);
        if (best > 565.0) return nominal;
        const auto& T = tab();
        V take = nominal;
        for (int ang = 0; ang < 360; ang += 24) {
            V a = T.full_run[ang];
            double v = std::min(650.0, min_dist(a)) - 0.38 * (a - nominal).len();
            if (v > best) {
                best = v;
                take = a;
            }
        }
        return take;
    }

    // Master per-tick canonical decision
    void decide(const Frame& f, V& out_acc, Kick& out_kick, int& out_msg) {
        if (f.t == 0) {
            has_prev = false;
            last_primary = 0;
            pass_receiver = -1;
            pass_until = -1;
        }

        // 1. Canonical player ordering: 0 = seat 0, 1 = seat 1, 2 = opp 0, 3 = opp 1
        PState cur[4];
        for (int i = 0; i < 4; ++i) {
            const auto& b = f.p[i < 2 ? (i ^ f.idx) : i];
            cur[i] = {{b.x, b.y}, {b.vx, b.vy}, b.cd};
        }
        BallI ball{int(std::lround(f.bx)), int(std::lround(f.by)),
                   int(std::lround(f.bvx)), int(std::lround(f.bvy))};

        bool is_kickoff = (ball.x == 6000 && ball.vx == 0 && ball.vy == 0 &&
                           cur[0].vel.sq() + cur[2].vel.sq() == 0.0 &&
                           cur[1].pos.x == 2000.0 && cur[3].pos.x == 10000.0 &&
                           (cur[0].pos.x == 4500.0 || cur[0].pos.x == 5500.0));
        if (is_kickoff) {
            pass_receiver = -1;
            pass_until = -1;
        }

        // 2. Measure opponent/friendly last-step accelerations and blend 50/50 for moving opponent GK
        for (int i = 0; i < 4; ++i) {
            if (has_prev && f.t == last_tick + 1 && !is_kickoff) {
                V a = cur[i].pos - prev_p[i].pos - prev_p[i].vel;
                obs_acc[i] = (a.sq() < 43.0 * 43.0) ? a : V{0.0, 0.0};
            } else {
                obs_acc[i] = {0.0, 0.0};
            }
            prev_p[i] = cur[i];
            rel.p[i] = cur[i];
        }
        has_prev = true;
        last_tick = f.t;

        // 50/50 observed-acceleration + smart-crease heuristic for moving opponent GK (ctl-neon v17 validated principle)
        int opp_gk = (cur[3].pos.x >= cur[2].pos.x) ? 3 : 2;
        int opp_pr = 5 - opp_gk;
        rel.last_accel[0] = obs_acc[0];
        rel.last_accel[1] = obs_acc[1];
        rel.last_accel[opp_pr] = (cur[opp_pr].vel.len() > 20.0) ? obs_acc[opp_pr] : full_acc(ball.pos() - cur[opp_pr].pos);
        {
            V gk_home{11480.0, clampd(MID + 0.42 * (ball.y - MID), 3050.0, 4950.0)};
            V heur_gk = steer_arrive(cur[opp_gk], gk_home);
            if (std::abs(cur[opp_gk].vel.x) + std::abs(cur[opp_gk].vel.y) > 25.0) {
                rel.last_accel[opp_gk] = clamp_acc(obs_acc[opp_gk] * 0.5 + heur_gk * 0.5);
            } else {
                rel.last_accel[opp_gk] = heur_gk;
            }
        }

        rel.ball = ball;
        rel.tick = f.t;
        rel.remaining = f.left;
        rel.score = f.my;
        rel.against = f.opp;
        rel.kickoff = is_kickoff;
        rel.deadline = (f.left <= 40 && f.my <= f.opp);
        rel.protect = (f.my > f.opp) ? clampd((760.0 - f.left) / 600.0 + 0.28 * (f.my - f.opp - 1), 0.0, 1.0) : 0.0;
        rel.urgency = (f.my < f.opp) ? clampd((390.0 - f.left) / 320.0, 0.0, 1.0) : 0.0;
        rel.rebuild_reach();

        // 3. Opponent kickoff special joint minimax block
        if (is_kickoff && cur[0].pos.x == 4500.0) {
            V ko_acc[2]{};
            if (solve_opp_kickoff_defense(cur, ball, ko_acc)) {
                out_acc = ko_acc[f.idx];
                out_kick = {0, 0};
                out_msg = 10 + f.idx;
                return;
            }
        }

        Route path;
        path.predict(ball);
        Intercept it[4];
        for (int i = 0; i < 4; ++i) it[i] = rel.intercept_route(path, i, cur[i].cd);

        // Precompute off-ball support pocket hint so ball-release search can target our runner's future pocket!
        rel.has_support_hint[0] = rel.has_support_hint[1] = false;
        {
            int pre_c = (it[0].t <= it[1].t) ? 0 : 1;
            int pre_o = (it[2].t <= it[3].t) ? 2 : 3;
            if (it[pre_c].t + 2 <= it[pre_o].t && it[pre_c].t <= 16) {
                V g_pos{clampd(0.22 * it[pre_o].point.x + 220.0, 440.0, 3200.0), MID};
                rel.support_hint[pre_c ^ 1] = find_support_pocket(pre_c, it, g_pos);
                rel.has_support_hint[pre_c ^ 1] = true;
            }
        }

        // 4. Ball-release / 50-50 kick contest if either teammate can legally kick right now
        auto can_kick_now = [&](int i) {
            return cur[i].cd == 0 && (cur[i].pos - ball.pos()).sq() <= 250000.0;
        };
        int shooter = -1;
        if (can_kick_now(0)) shooter = 0;
        if (can_kick_now(1) && (shooter < 0 || cur[1].pos.x < cur[0].pos.x)) shooter = 1;

        Kick team_kick[2] = {{0, 0}, {0, 0}};
        V shooter_run{};
        V recv_immediate_run{};
        bool has_recv_immediate = false;

        if (shooter >= 0) {
            int opp_k = can_kick_now(2) ? 2 : (can_kick_now(3) ? 3 : -1);
            release_core::Choice shot;
            Kick expected{};
            bool both = false;
            if (opp_k >= 0) {
                auto c = rel.contest(shooter, opp_k);
                shot = {c.kick, 0.0, c.run};
                expected = c.net;
                both = c.both;
            } else {
                shot = rel.select_kick(shooter);
                expected = shot.kick;
            }
            shooter_run = shot.run;
            team_kick[shooter] = shot.kick;
            if (both) team_kick[shooter ^ 1] = shot.kick;

            if (shot.receiver == (shooter ^ 1) && shot.receiving_time > 0 && (shot.kick.x || shot.kick.y)) {
                pass_receiver = shot.receiver;
                pass_until = f.t + shot.receiving_time;
                pass_dest = shot.receiving_point;
                recv_immediate_run = steer_intercept(cur[pass_receiver], pass_dest, shot.receiving_time);
                has_recv_immediate = true;
            } else if (shot.kick.x || shot.kick.y) {
                pass_receiver = -1;
                pass_until = -1;
            }

            if (shot.kick.x || shot.kick.y) {
                BallI out_b = ball;
                out_b.vx = expected.x;
                out_b.vy = expected.y;
                rel.outgoing_route(path, out_b, shooter, shooter_run);
                for (int i = 0; i < 4; ++i) {
                    int cd = (i == shooter || (i < 2 && both) || i == opp_k) ? 6 : cur[i].cd;
                    it[i] = rel.intercept_route(path, i, cd);
                }
            }
        } else if (can_kick_now(2) || can_kick_now(3)) {
            pass_receiver = -1;
            pass_until = -1;
        }

        // 5. Dynamic hysteresis role arbitration (chaser vs keeper/support)
        int opp_lead = (it[2].t < it[3].t || (it[2].t == it[3].t && it[2].gap < it[3].gap)) ? 2 : 3;
        int opp_min_t = it[opp_lead].t;
        int my_min_t = std::min(it[0].t, it[1].t);

        V threat_pt = it[opp_lead].point;
        double guard_x = clampd(0.20 * threat_pt.x + 200.0, 430.0, 2700.0);
        if (my_min_t + 4 < opp_min_t) guard_x = clampd(0.36 * threat_pt.x, 650.0, 4400.0);
        double guard_y = clampd(MID + (threat_pt.y - MID) * guard_x / std::max(950.0, threat_pt.x), 2820.0, 5180.0);
        V guard{guard_x, guard_y};

        double w_goal = (opp_min_t + 2 < my_min_t) ? 0.65 : 0.16;
        auto role_cost = [&](int prim) {
            int sec = prim ^ 1;
            double c = 170.0 * std::min(it[prim].t, HORIZON + 4) + 0.08 * std::max(0.0, it[prim].gap);
            c += w_goal * (cur[sec].pos + cur[sec].vel * 3.5 - guard).len();
            if (prim != last_primary) c += 175.0;
            // Anti-abandonment: don't pull the last goal-line defender out to midfield when not winning race
            if (cur[prim].pos.x < 1700.0 && cur[sec].pos.x > 3200.0 && it[prim].t >= opp_min_t - 1 &&
                it[prim].point.x > 2600.0) {
                c += 2100.0;
            }
            return c;
        };
        int chaser = (role_cost(0) <= role_cost(1)) ? 0 : 1;

        // Maintain locked pass receiver during pass flight if still viable
        if (path.goal == 0 && pass_receiver >= 0 && f.t <= pass_until &&
            it[pass_receiver].t <= it[chaser].t + 3 && it[pass_receiver].t <= opp_min_t + 1) {
            chaser = pass_receiver;
        } else if (f.t > pass_until) {
            pass_receiver = -1;
        }
        last_primary = chaser;
        int secondary = chaser ^ 1;

        // 6. Emergency incoming goal diving-save override!
        bool real_incoming_goal = (path.goal == -1) && !(can_kick_now(2) || can_kick_now(3)) &&
                                  (path.end <= opp_min_t + 1 || path.end <= 12);
        V team_acc[2]{};
        bool saved_assigned[2]{false, false};
        if (real_incoming_goal) {
            V save_sec{}, save_prim{};
            int t_sec = 999, t_prim = 999;
            bool ok_sec = compute_diving_save(cur[secondary], path, save_sec, t_sec);
            bool ok_prim = compute_diving_save(cur[chaser], path, save_prim, t_prim);
            if (ok_sec) {
                team_acc[secondary] = save_sec;
                saved_assigned[secondary] = true;
                if (ok_prim && t_prim + 2 < t_sec) {
                    team_acc[chaser] = save_prim;
                    saved_assigned[chaser] = true;
                }
            } else if (ok_prim) {
                team_acc[chaser] = save_prim;
                saved_assigned[chaser] = true;
                team_acc[secondary] = save_sec;
                saved_assigned[secondary] = true;
            } else {
                team_acc[secondary] = save_sec;
                team_acc[chaser] = save_prim;
                saved_assigned[0] = saved_assigned[1] = true;
            }
        }

        // 7. Compute positional moves for chaser and secondary (support vs minimax goalkeeper)
        double advantage = double(opp_min_t - it[chaser].t);
        V support_pt = guard;
        if (path.goal >= 0 && advantage >= 2.0 && it[chaser].t <= 18) {
            support_pt = find_support_pocket(chaser, it, guard);
        }

        for (int i = 0; i < 2; ++i) {
            if (saved_assigned[i]) continue;
            if (i == chaser) {
                if (shooter < 0 && pass_receiver == i && f.t <= pass_until && path.goal == 0) {
                    int rem_t = std::clamp(pass_until - f.t + 1, 1, 25);
                    team_acc[i] = steer_intercept(cur[i], pass_dest, rem_t);
                } else if (!real_incoming_goal && opp_min_t + 1 < it[i].t) {
                    // Goal-side contain / far-post cutback interception when opponent clearly beats our chaser
                    V goal_own{0.0, clampd(threat_pt.y, 3150.0, 4850.0)};
                    V inward = (goal_own - threat_pt).unit();
                    bool red_zone = (threat_pt.x < 2600.0);
                    double offset = red_zone ? 370.0 : ((cur[i].pos.x > threat_pt.x + 250.0) ? 660.0 : 410.0);
                    V contain_pt = threat_pt + inward * offset;
                    clamp_body_pos(contain_pt, 330.0);
                    int lurker = 5 - opp_lead;
                    V lurk_fut = cur[lurker].pos + cur[lurker].vel * 3.0;
                    bool gk_covers_carrier = (cur[secondary].pos.x < 1950.0 &&
                        std::abs(cur[secondary].pos.y - clampd(threat_pt.y, 2850.0, 5150.0)) < 1250.0);
                    if (gk_covers_carrier && (cur[i].pos - threat_pt).len() > 1300.0 &&
                        std::abs(threat_pt.y - lurk_fut.y) > 1350.0 && lurk_fut.x < 4300.0) {
                        V lurk_in = (V{0.0, double(MID)} - lurk_fut).unit();
                        contain_pt = threat_pt * 0.32 + (lurk_fut + lurk_in * 340.0) * 0.68;
                        contain_pt.x = clampd(contain_pt.x, 450.0, 3600.0);
                        contain_pt.y = clampd(contain_pt.y, 1750.0, 6250.0);
                    }
                    int h_step = red_zone ? std::clamp(opp_min_t, 1, 9) : std::clamp(opp_min_t + 2, 2, 20);
                    team_acc[i] = ((contain_pt - cur[i].pos).len() < 420.0)
                                ? steer_arrive(cur[i], contain_pt)
                                : steer_intercept(cur[i], contain_pt, h_step);
                } else {
                    // Direct drift-compensated intercept; curve slightly behind ball when we have big head start
                    V aim_pt = it[i].point;
                    if (it[i].t >= 2 && it[i].t + 3 <= opp_min_t && aim_pt.x < 10800.0) {
                        V to_goal = (V{double(W), double(MID)} - aim_pt).unit();
                        V behind = aim_pt - to_goal * 210.0;
                        clamp_body_pos(behind, 320.0);
                        if ((behind - rel.reach_center[i][it[i].t]).len() <= tab().R_fly[it[i].t] + 240.0) {
                            aim_pt = behind;
                        }
                    }
                    team_acc[i] = steer_intercept(cur[i], aim_pt, std::max(1, it[i].aim));
                }
            } else {
                // Secondary player: blend between minimax goalkeeper and attacking weak-side support
                double rel_blend = (path.goal == 0 && it[chaser].t <= 16)
                                 ? clampd((advantage - 2.2) / 5.5, 0.0, 1.0) : 0.0;
                rel_blend *= (1.0 - 0.55 * rel.protect);
                if (rel_blend >= 0.96) {
                    team_acc[i] = steer_arrive(cur[i], support_pt);
                } else {
                    bool opp_imminent = (opp_min_t <= it[chaser].t + 1);
                    int lurker = 5 - opp_lead;
                    V lurk_pos = cur[lurker].pos + cur[lurker].vel * 3.0;
                    V gk_move = solve_minimax_goalkeeper(cur[i], threat_pt, opp_min_t, support_pt, opp_imminent, lurk_pos);
                    if (rel_blend > 0.02) {
                        V sup_move = steer_arrive(cur[i], support_pt);
                        team_acc[i] = clamp_acc(gk_move * (1.0 - rel_blend) + sup_move * rel_blend);
                    } else {
                        team_acc[i] = gk_move;
                    }
                }
            }
        }

        // 8. Joint 1-step defense when opponent can kick RIGHT NOW
        if (shooter < 0 && opp_min_t == 0) {
            defend_imminent_release(opp_lead, chaser, team_acc);
        }

        // 9. Apply shooter run, tick-0 telepathic receiver launch, 1-step contact search, and friendly lane clear
        int seat = f.idx;
        V my_acc = team_acc[seat];
        if (seat == shooter) {
            my_acc = shooter_run;
        } else if (has_recv_immediate && seat == pass_receiver && !real_incoming_goal) {
            my_acc = recv_immediate_run;
        } else if (shooter < 0) {
            my_acc = verify_contact_move(seat, my_acc);
        }
        if (seat != shooter) {
            my_acc = clear_friendly_shot_lane(seat, path, my_acc);
        }

        out_acc = my_acc;
        out_kick = team_kick[seat];
        if (pass_receiver >= 0 && pass_until >= f.t) {
            int delay = std::clamp(pass_until - f.t, 1, 31);
            out_msg = 128 | ((pass_receiver & 1) << 5) | delay;
        } else {
            out_msg = chaser + 1;
        }
    }
};

} // namespace attacking_expert_ns

struct AttackingExpert {
    attacking_expert_ns::TeamBrain brain{};
    attacking_expert_ns::FlyMotorInverse motor_inv{};

    void adjust(const Frame& f, Plan& target) {
        if (f.t == 0) {
            brain = {};
            motor_inv = {};
        }
        attacking_expert_ns::V acc{};
        attacking_expert_ns::Kick kick{};
        int msg = 0;
        brain.decide(f, acc, kick, msg);
        motor_inv.apply(f, acc, target);
        target.kx = kick.x;
        target.ky = kick.y;
        target.msg = msg;
    }
};
