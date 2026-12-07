#pragma once
// v2 open-play attacking planner.
//
// Every kick the striker could make this step is rolled forward with the exact
// integer ball physics.  Each roll is scored as a race: who (us or them) can put a
// body on the ball first, with how much time to spare, and what the winner can do
// from that spot.  When a team-mate (or the kicker himself, for soft self-passes)
// wins the race, a follow-up shot search is run from the receiving point against
// opponents that are assumed to have spent the waiting time closing the shooting
// lane.  Acceleration is never produced here; only the kick vector and, for the
// supporting runner, the movement target that the existing motor circuit follows.
#include "soccer.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>

namespace atk {

constexpr int H = 56;          // look-ahead in steps
constexpr double GX = 12000;   // attacked goal line
constexpr double GY = 4000;    // goal centre

#ifdef ATTACK_TUNING
inline double knob(const char* k, double d) { const char* r = std::getenv(k); return r ? std::atof(r) : d; }
#define ATK_KNOB(n, d) double n = knob("ATK_" #n, d)
#else
#define ATK_KNOB(n, d) double n = d
#endif

struct Knobs {
    ATK_KNOB(r_opp, 440);      // opponent control radius on top of its acceleration disc
    ATK_KNOB(r_us, 400);       // our control radius
    ATK_KNOB(acc_opp, 39.0);   // assumed per-step acceleration of opponents
    ATK_KNOB(acc_us, 36.0);    // ours (the motor circuit is not perfect)
    ATK_KNOB(k_race, 0.55);    // logistic slope of the possession race (per step)
    ATK_KNOB(m_race, 1.0);     // steps of head start we want before trusting a race
    ATK_KNOB(k_shot, 0.75);    // logistic slope of shot success vs keeper margin
    ATK_KNOB(b_shot, -0.5);    // shot margin bias (steps)
    ATK_KNOB(lane, 0.75);      // fraction of its reach an opponent spends closing a lane
    ATK_KNOB(own0, 0.07);      // value of a loose ball we own, base
    ATK_KNOB(own1, 0.18);      // ... per unit of field progress
    ATK_KNOB(own_y, 0.05);     // ... penalty for distance from the centre line
    ATK_KNOB(shot_w, 0.85);    // weight of follow-up shot value when we receive
    ATK_KNOB(lose0, 0.11);     // cost of losing the ball, base
    ATK_KNOB(lose1, 0.10);     // ... extra cost when lost near our goal
    ATK_KNOB(t_cost, 0.002);   // per step cost of slow plays
    ATK_KNOB(body, 0.6);       // penalty for kicking into a body on the first steps
    ATK_KNOB(enable_v1, 0);    // 1 = keep the v1 kick when ours is not better (debug)
    ATK_KNOB(min_speed, 160);  // softest kick considered
    ATK_KNOB(opp_lag, 0);      // reaction delay granted to opponents (steps)
    ATK_KNOB(keep_v1, 0.0);    // our kick must beat v1's kick by this much
    ATK_KNOB(marg, 0.005);     // linear reward per step of race margin
};
inline const Knobs K{};

struct Pt { double x, y; };

struct Roll {
    std::array<Pt, H + 1> p;
    int len = 0;   // valid indices 0..len-1 ; after len-1 the ball rests
    int goal = 0;  // +1 into the attacked goal at index len-1, -1 into ours
    Pt at(int t) const { return p[std::min(t, len - 1)]; }
};

struct Physics {
    soccer::Config cfg{};
    soccer::Wall walls[8];
    int nw = 0;
    std::array<double, H + 1> coast{}, grow{};
    Physics() {
        nw = soccer::make_walls(cfg, walls);
        double residual = 1, speed = 0;
        for (int t = 1; t <= H; ++t) {
            coast[t] = coast[t - 1] + residual;
            residual *= 0.9;
            speed = 0.9 * speed + 1.0;
            grow[t] = grow[t - 1] + speed;   // displacement under unit acceleration
        }
    }
    void roll(int64_t x, int64_t y, int64_t vx, int64_t vy, Roll& r, int n = H) const {
        r.p[0] = {double(x), double(y)};
        r.len = 1;
        r.goal = 0;
        const int64_t gy0 = cfg.gy0(), gy1 = cfg.gy1();
        for (int k = 1; k <= n; ++k) {
            x += vx; y += vy;
            if (gy0 <= y && y <= gy1 && (x < 0 || x > cfg.w)) {
                r.p[k] = {double(x), double(y)};
                r.len = k + 1;
                r.goal = x > cfg.w ? 1 : -1;
                return;
            }
            soccer::wall_collide(walls, nw, gy0, gy1, true, cfg.rb, cfg.e_wall_n, cfg.e_wall_d, x, y, vx, vy);
            vx = soccer::tdiv(vx * cfg.bf_n, cfg.bf_d);
            vy = soccer::tdiv(vy * cfg.bf_n, cfg.bf_d);
            r.p[k] = {double(x), double(y)};
            r.len = k + 1;
            if (vx == 0 && vy == 0) return;
        }
    }
};
inline const Physics phys{};

inline double sigmoid(double z) { return 1.0 / (1.0 + std::exp(-z)); }

// A body that can move with bounded acceleration: centre after t steps of coasting
// plus a disc of reachable displacement.
struct Mover {
    double x, y, vx, vy, r, acc;
    double cx(int t) const { return x + vx * phys.coast[t]; }
    double cy(int t) const { return y + vy * phys.coast[t]; }
    double reach(int t) const { return r + acc * phys.grow[t]; }
    // First index in [from, n) where the roll is inside the reachable disc.
    int first(const Roll& b, int from, int lag = 0) const {
        for (int t = from; t <= H; ++t) {
            const Pt q = b.at(t);
            const int s = std::max(0, t - lag);
            const double dx = q.x - cx(t), dy = q.y - cy(t), rr = r + acc * phys.grow[s];
            if (dx * dx + dy * dy <= rr * rr) return t;
            if (t >= b.len - 1 && b.goal) return H + 1;   // ball already in the net
        }
        return H + 1;
    }
};

struct Planner {
    const Frame* f = nullptr;
    Mover me{}, mate{}, opp[2]{};
    Roll tmp{};

    static double progress(Pt q) {
        return K.own1 * std::clamp(q.x / GX, 0.0, 1.0) - K.own_y * std::abs(q.y - GY) / 4000.0;
    }
    double lose_value(Pt q) const {
        const double back = 1.0 - std::clamp(q.x / GX, 0.0, 1.0);
        return progress(q) - K.lose0 - K.lose1 * back * back;
    }
    double own_value(Pt q) const { return progress(q) + K.own0; }

    // Opponent after t0 steps, having used part of its reach to close the lane from q.
    Mover anticipate(const Mover& o, Pt q, int t0) const {
        Mover a = o;
        if (t0 <= 0) return a;
        t0 = std::min(t0, H);
        double cx = o.cx(t0), cy = o.cy(t0);
        // nearest point of segment q -> goal centre
        const double sx = GX - q.x, sy = GY - q.y, ss = sx * sx + sy * sy;
        double u = ss > 1 ? ((cx - q.x) * sx + (cy - q.y) * sy) / ss : 0;
        u = std::clamp(u, 0.0, 1.0);
        const double bx = q.x + u * sx, by = q.y + u * sy;
        const double dx = bx - cx, dy = by - cy, d = std::hypot(dx, dy);
        const double step = std::min(d, K.lane * o.acc * phys.grow[t0]);
        if (d > 1e-6) { cx += dx / d * step; cy += dy / d * step; }
        a.x = cx; a.y = cy;
        const double keep = std::pow(0.9, t0);
        a.vx = o.vx * keep * 0.3; a.vy = o.vy * keep * 0.3;
        return a;
    }

    // Value of a full-speed shot from q after t0 steps (t0 = 0 means right now).
    double shot_value(Pt q, int t0) {
        if (q.x < 3000) return -1;
        Mover o[2] = {anticipate(opp[0], q, t0), anticipate(opp[1], q, t0)};
        double best = -1;
        auto aim = [&](double ax, double ay) {
            const double dx = ax - q.x, dy = ay - q.y, n = std::hypot(dx, dy);
            if (n < 1) return;
            int64_t kx = std::llround(799.0 * dx / n), ky = std::llround(799.0 * dy / n);
            phys.roll(int64_t(q.x), int64_t(q.y), kx, ky, tmp);
            if (tmp.goal <= 0) return;
            const int end = tmp.len - 1;
            int them = H + 1;
            for (auto& m : o) them = std::min(them, m.first(tmp, 1));
            const double margin = std::clamp(double(them - end), -12.0, 10.0);
            const double pg = sigmoid(K.k_shot * (margin + K.b_shot));
            const double v = pg + (1 - pg) * lose_value(tmp.at(std::min(them, end))) - K.t_cost * (end + t0);
            best = std::max(best, v);
        };
        for (int y = 3150; y <= 4850; y += 170) {
            aim(GX + 80, y);
            aim(GX + 80, 150 - (y - 150) / 0.8);           // off the top wall
            aim(GX + 80, 7850 + (7850 - y) / 0.8);         // off the bottom wall
        }
        return best;
    }

    double receive_value(Pt q, int t) {
        double v = own_value(q);
        if (q.x > 5500) v = std::max(v, K.shot_w * shot_value(q, t));
        return v;
    }

    // Score one kick vector.
    double evaluate(int64_t kx, int64_t ky) {
        Roll r;
        phys.roll(int64_t(f->bx), int64_t(f->by), kx, ky, r);
        // Kicking straight through a body in the first steps is unpredictable.
        double pen = 0;
        for (int i = 0; i < 4; ++i) {
            const auto& b = f->p[i];
            for (int t = 1; t <= 2; ++t) {
                const Pt q = r.at(t);
                const double d = std::hypot(q.x - b.x - b.vx * phys.coast[t], q.y - b.y - b.vy * phys.coast[t]);
                if (d < 470) pen += K.body * (470 - d) / 470 * (i >= 2 ? 0.5 : 1.0);
            }
        }
        const int end = r.len - 1;
        const int t_me = me.first(r, 6);
        const int t_mate = mate.first(r, std::max(1, f->p[1].cd ? 1 : 1));
        const int us = std::min(t_me, t_mate);
        const int lag = int(K.opp_lag);
        int them = std::min(opp[0].first(r, 1, lag), opp[1].first(r, 1, lag));
        double v;
        if (r.goal > 0) {
            const double margin = std::clamp(double(them - end), -12.0, 10.0);
            const double pg = sigmoid(K.k_shot * (margin + K.b_shot));
            v = pg + (1 - pg) * lose_value(r.at(std::min(them, end))) - K.t_cost * end;
        } else if (r.goal < 0) {
            const double pu = sigmoid(K.k_race * (end - us - K.m_race));
            v = -2.0 * (1 - pu);
        } else {
            if (us > H && them > H) {
                v = own_value(r.at(end)) * 0.3;
            } else {
                const double pu = sigmoid(K.k_race * (std::min(them, H + 4) - std::min(us, H + 4) - K.m_race));
                const Pt qu = r.at(us), qt = r.at(them);
                const double vu = pu > 0.05 ? receive_value(qu, us) : 0;
                v = pu * vu + (1 - pu) * lose_value(qt) - K.t_cost * std::min(us, them)
                    + K.marg * std::clamp(double(them - us), -12.0, 12.0);
            }
        }
        return v - pen;
    }

    bool choose(const Frame& fr, int& kx, int& ky, double& best) {
        f = &fr;
        const auto& p = fr.p;
        me = {p[0].x, p[0].y, p[0].vx, p[0].vy, K.r_us, K.acc_us};
        mate = {p[1].x, p[1].y, p[1].vx, p[1].vy, K.r_us, K.acc_us};
        for (int j = 0; j < 2; ++j) opp[j] = {p[2 + j].x, p[2 + j].y, p[2 + j].vx, p[2 + j].vy, K.r_opp, K.acc_opp};
        best = -1e9;
        const auto t0 = std::chrono::steady_clock::now();
        auto consider = [&](double dx, double dy, double speed) {
            const double n = std::hypot(dx, dy);
            if (n < 1e-9) return;
            int64_t x = std::llround(speed * dx / n), y = std::llround(speed * dy / n);
            while (x * x + y * y > 640000) { x -= (x > 0) - (x < 0); y -= (y > 0) - (y < 0); }
            if (!x && !y) return;
            const double v = evaluate(x, y);
            if (v > best) { best = v; kx = int(x); ky = int(y); }
        };
        for (int y = 3100; y <= 4900; y += 120) {
            const double dx = GX + 80 - fr.bx;
            consider(dx, y - fr.by, 800);
            consider(dx, 150 - fr.by - (y - 150) / 0.8, 800);
            consider(dx, 7850 - fr.by + (7850 - y) / 0.8, 800);
        }
        static const double speeds[] = {800, 600, 450, 330, 240, 170};
        for (double s : speeds) {
            if (s < K.min_speed) break;
            for (int j = 0; j < 64; ++j) {
                const double a = 6.283185307179586 * j / 64;
                consider(std::cos(a), std::sin(a), s);
            }
            if (std::chrono::steady_clock::now() - t0 > std::chrono::microseconds(5000)) break;
        }
        return best > -1e8;
    }
};

}  // namespace atk

struct Attack {
    atk::Planner planner{};
    void adjust(const Frame& f, Plan& p) {
        const auto& me = f.p[0];
        if (me.cd || std::hypot(f.bx - me.x, f.by - me.y) > 500) return;
        if (f.bvx == 0 && f.bvy == 0 && f.bx == 6000) return;   // kick-off belongs to the opening
        int kx = 0, ky = 0;
        double v = 0;
        if (planner.choose(f, kx, ky, v)) {
            if (atk::K.enable_v1 > 0 && (p.kx || p.ky) && planner.evaluate(p.kx, p.ky) + atk::K.keep_v1 >= v) return;
#ifdef ATTACK_DEBUG
            std::fprintf(stderr, "t%d i%d b(%.0f,%.0f) v(%.0f,%.0f) me(%.0f,%.0f) mate(%.0f,%.0f) o(%.0f,%.0f) o(%.0f,%.0f) | ours %d,%d %.3f | v1 %d,%d %.3f\n",
                         f.t, f.idx, f.bx, f.by, f.bvx, f.bvy, me.x, me.y, f.p[1].x, f.p[1].y, f.p[2].x, f.p[2].y, f.p[3].x, f.p[3].y,
                         kx, ky, v, p.kx, p.ky, (p.kx || p.ky) ? planner.evaluate(p.kx, p.ky) : 0.0);
#endif
            p.kx = kx; p.ky = ky;
        }
    }
};
