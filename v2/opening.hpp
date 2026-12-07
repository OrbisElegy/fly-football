#ifndef V2_OPENING_HPP
#define V2_OPENING_HPP

// ---------------------------------------------------------------------------
// v2/opening.hpp  — original kickoff-attack specialist (own kickoff)
//
// Integrates with v2/controller.hpp (mask bit 1) for both players every step.
//
// Policy:
//   On the own-kickoff frame, search for a CERTAIN GOAL (all opponents
//   physically blocked from the entire trajectory by exact engine reachability).
//   If found: override p.kx/p.ky for idx==0, leave p.tx/p.ty and all other
//   fields untouched so the FlyWire controller manages movement normally.
//   For idx==1 (keeper) on that frame: zero the kick only (keeper is not at the
//   ball and would never kick anyway; prevents a spurious kick override).
//   If no certain goal: leave the entire plan unchanged (base plan is better).
//   No post-kickoff movement override of any kind.
//
// Opponent kickoff: no override.
// ---------------------------------------------------------------------------

#include <cmath>
#include <vector>

namespace opening_impl {
using soccer::i64;

constexpr double W        = 12000.0;
constexpr double H        =  8000.0;
constexpr double GY0      =  3000.0;
constexpr double GY1      =  5000.0;
constexpr double KICK_MAX = 800.0;
constexpr double KICK_REACH = 500.0;
constexpr int    FLIGHT   = 60;    // ball trajectory horizon for snipe search
constexpr double POST_SAFE = 10.0; // predict_ball is exact; only need to clear the posts

// Exact player max displacement from rest in k steps (pf_n=9, pf_d=10, acc=40).
// Uses soccer::tdiv (truncation toward zero) to match engine exactly.
static inline double player_max_disp(int k) {
    static double tab[FLIGHT + 2] = {};
    static bool ready = false;
    if (!ready) {
        soccer::i64 x = 0, v = 0;
        for (int t = 1; t <= FLIGHT + 1; ++t) {
            v += 40;
            x += v;
            v = soccer::tdiv(v * 9, 10);
            tab[t] = static_cast<double>(x);
        }
        ready = true;
    }
    if (k < 0) return 0.0;
    if (k > FLIGHT + 1) k = FLIGHT + 1;
    return tab[k];
}

inline const soccer::Config& kcfg() {
    static const soccer::Config c;
    return c;
}

inline double clampd(double v, double lo, double hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

// Minimum clearance of body at rest (ox,oy) from every step of path[0..gstep-1].
// Positive = body cannot physically reach the ball at any step (unblockable).
inline double min_clearance_rest(const std::vector<soccer::BallPt>& path,
                                 int gstep, double ox, double oy) {
    double m = 1e9;
    const int n = int(path.size());
    for (int k = 1; k <= gstep && k <= n; ++k) {
        const auto& q = path[size_t(k - 1)];
        const double dx = double(q.x) - ox;
        const double dy = double(q.y) - oy;
        const double dist = std::hypot(dx, dy);
        // block threshold: max displacement + kick reach (no extra pad to stay exact)
        const double clr = dist - player_max_disp(k) - KICK_REACH;
        if (clr < m) m = clr;
    }
    return m;
}

struct Shot {
    int  kx = 0, ky = 0;
    bool found = false;
    double margin = -1e9;
    int  gstep = 0;
};

// Search all kick vectors from (bx,by) with bodies at rest.
// Returns the best CERTAIN GOAL (both opponents blocked from entire flight).
inline Shot find_certain_goal(const Frame& f) {
    const Body* fw  = &f.p[2];
    const Body* gk  = &f.p[3];
    if (fw->x > gk->x) { const Body* tmp = fw; fw = gk; gk = tmp; }

    Shot best;
    double best_score = -1e18;

    const double bx = f.bx, by = f.by;

    auto try_kick = [&](int kx, int ky) {
        // Clamp must be a no-op for valid kicks.
        soccer::i64 ikx = kx, iky = ky;
        soccer::clamp_len(ikx, iky, 800);
        if (ikx != kx || iky != ky) return;
        if (kx * kx + ky * ky < 60000) return; // too slow

        std::vector<soccer::BallPt> path;
        const int goal = soccer::predict_ball(kcfg(),
            i64(std::lround(bx)), i64(std::lround(by)),
            kx, ky, FLIGHT, path);
        if (goal != 1) return;
        const int gs = int(path.size());
        if (gs < 1) return;

        const double cy = double(path[size_t(gs - 1)].y);
        if (cy < GY0 + POST_SAFE || cy > GY1 - POST_SAFE) return;

        // Our own bodies must not block the ball.
        const double m_self = std::min(
            min_clearance_rest(path, gs, f.p[0].x, f.p[0].y),
            min_clearance_rest(path, gs, f.p[1].x, f.p[1].y));
        if (m_self <= 0.0) return;

        // Both opponents must be blocked.
        const double m_fw = min_clearance_rest(path, gs, fw->x, fw->y);
        if (m_fw <= 0.0) return;
        const double m_gk = min_clearance_rest(path, gs, gk->x, gk->y);
        if (m_gk <= 0.0) return;

        const double mmin = std::min(m_fw, m_gk);
        // Score: maximise margin and post cushion, prefer faster goals.
        const double post = std::min(cy - GY0, GY1 - cy);
        const double score = mmin * 2.0 + clampd(post - POST_SAFE, 0.0, 400.0)
                           - double(gs) * 20.0;
        if (!best.found || score > best_score) {
            best_score = score;
            best.kx = kx;
            best.ky = ky;
            best.found = true;
            best.margin = mmin;
            best.gstep = gs;
        }
    };

    // Dense direct aim at goal opening.
    // 7-unit step in aim_y (finer than before) across multiple speeds.
    for (double aim_y = GY0 + POST_SAFE; aim_y <= GY1 - POST_SAFE + 0.5; aim_y += 7.0) {
        const double dx = 12300.0 - bx, dy = aim_y - by;
        const double n  = std::hypot(dx, dy);
        if (n < 1.0) continue;
        for (double speed : {800.0, 775.0, 750.0, 725.0, 700.0, 670.0,
                              640.0, 610.0, 580.0, 550.0, 520.0, 490.0, 460.0}) {
            const int kx = int(std::lround(speed * dx / n));
            const int ky = int(std::lround(speed * dy / n));
            try_kick(kx, ky);
        }
    }

    // Also try every integer direction at full speed near the corners (ky in -100..100).
    // This finds diagonal snipes that the coarse aim_y grid misses.
    for (int ky = -110; ky <= 110; ++ky) {
        // Build kx from kx^2 + ky^2 = 800^2, round to nearest int.
        const double kxd = std::sqrt(800.0*800.0 - double(ky)*double(ky));
        const int kx = int(std::lround(kxd));
        if (kx * kx + ky * ky > 640001) continue; // over limit
        try_kick(kx, ky);
        // also try kx-1 (rounding may put kx^2+ky^2 just above 800^2)
        try_kick(kx - 1, ky);
    }

    // Top-wall bank shots (20-unit steps, more speeds).
    for (double wx = 6000.0; wx <= 11650.0; wx += 20.0) {
        const double dx = wx - bx, dy = 150.0 - by;
        const double n  = std::hypot(dx, dy);
        if (n < 1.0) continue;
        for (double speed : {800.0, 760.0, 720.0, 680.0, 640.0, 600.0, 560.0}) {
            const int kx = int(std::lround(speed * dx / n));
            const int ky = int(std::lround(speed * dy / n));
            try_kick(kx, ky);
        }
    }

    // Bottom-wall bank shots.
    for (double wx = 6000.0; wx <= 11650.0; wx += 20.0) {
        const double dx = wx - bx, dy = (H - 150.0) - by;
        const double n  = std::hypot(dx, dy);
        if (n < 1.0) continue;
        for (double speed : {800.0, 760.0, 720.0, 680.0, 640.0, 600.0, 560.0}) {
            const int kx = int(std::lround(speed * dx / n));
            const int ky = int(std::lround(speed * dy / n));
            try_kick(kx, ky);
        }
    }

    // Double-bank: top wall then side wall (rare but clears keeper hiding low).
    // Aim well beyond the right wall so the ball bounces twice.
    for (double wy = 500.0; wy <= 1800.0; wy += 100.0) {
        const double dx = 12200.0 - bx, dy = wy - by;
        const double n  = std::hypot(dx, dy);
        if (n < 1.0) continue;
        for (double speed : {800.0, 760.0}) {
            const int kx = int(std::lround(speed * dx / n));
            const int ky = int(std::lround(speed * dy / n));
            try_kick(kx, ky);
        }
    }
    for (double wy = H - 1800.0; wy <= H - 500.0; wy += 100.0) {
        const double dx = 12200.0 - bx, dy = wy - by;
        const double n  = std::hypot(dx, dy);
        if (n < 1.0) continue;
        for (double speed : {800.0, 760.0}) {
            const int kx = int(std::lround(speed * dx / n));
            const int ky = int(std::lround(speed * dy / n));
            try_kick(kx, ky);
        }
    }

    return best;
}

// Choose a possession-retaining kick when no certain goal exists:
// a gentle backward-angled touch that our striker (nearest body) wins
// against their forward. Returns false if even this is unsafe.
inline bool self_pass(const Frame& f, int& out_kx, int& out_ky) {
    const Body* fw = &f.p[2];
    const Body* gk = &f.p[3];
    if (fw->x > gk->x) { const Body* t = fw; fw = gk; gk = t; }
    const Body& me = f.p[0];

    bool best_found = false;
    double best_score = -1e18;
    int bkx = 0, bky = 0;

    for (int kx = -16; kx <= -6; kx += 2) {
        for (int ky = -10; ky <= 10; ky += 5) {
            if (kx * kx + ky * ky < 40) continue;
            std::vector<soccer::BallPt> path;
            soccer::predict_ball(kcfg(),
                i64(std::lround(f.bx)), i64(std::lround(f.by)),
                kx, ky, 60, path);
            // final ball position (path stops when ball stops)
            const auto& e = path.back();
            const double sx = double(e.x), sy = double(e.y);
            // must stay in our half, away from the forward's column
            if (sx < 3800.0 || sx > 6300.0) continue;
            // race: our striker (starts at ball) vs their forward
            const double d_me  = std::hypot(me.x - sx, me.y - sy);
            const double d_fw  = std::hypot(fw->x - sx, fw->y - sy);
            if (d_me + 400.0 >= d_fw) continue;  // striker must win clearly
            const double score = (d_fw - d_me) - std::abs(sy - 4000.0) * 0.02;
            if (!best_found || score > best_score) {
                best_found = true;
                best_score = score;
                bkx = kx; bky = ky;
            }
        }
    }
    if (best_found) { out_kx = bkx; out_ky = bky; }
    return best_found;
}

// Our kickoff: p[0] adjacent to ball, all at rest, ball at centre.
inline bool is_our_kickoff(const Frame& f) {
    if (f.p[0].cd != 0) return false;
    if (std::abs(f.bvx) + std::abs(f.bvy) > 0.5) return false;
    if (std::abs(f.bx - W * 0.5) > 60.0) return false;
    if (std::abs(f.by - H * 0.5) > 660.0) return false;
    for (int i = 0; i < 4; ++i)
        if (std::abs(f.p[i].vx) + std::abs(f.p[i].vy) > 1.0) return false;
    const double dx = f.p[0].x - f.bx;
    const double dy = f.p[0].y - f.by;
    return std::hypot(dx, dy) <= KICK_REACH + 12.0;
}

} // namespace opening_impl

struct Opening {
    void adjust(const Frame& f, Plan& p) {
        using namespace opening_impl;

        if (!is_our_kickoff(f)) return;

        if (f.idx == 1) {
            // Keeper is not at ball — ensure no spurious kick is sent.
            p.kx = 0;
            p.ky = 0;
            return;
        }

        // idx==0: search for a certain goal.
        const Shot s = find_certain_goal(f);
        if (s.found) {
            p.kx = s.kx;
            p.ky = s.ky;
            // Do NOT touch p.tx, p.ty, or p.msg — let the base controller
            // handle movement naturally after the kick.
        }
        // If nothing found: leave entire plan unchanged.
    }
};

#endif  // V2_OPENING_HPP
