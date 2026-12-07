#ifndef TACTICS_INC_INCLUDED
#define TACTICS_INC_INCLUDED

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

#include "soccer.hpp"

struct Body {
    double x, y, vx, vy;
    int cd;
};

struct Frame {
    int idx, t, left, my, opp, msg;
    double bx, by, bvx, bvy;
    std::array<Body, 4> p;
};

struct Plan {
    double tx, ty;
    int kx, ky, msg;
};

namespace tactics_detail {

constexpr double W = 12000.0;
constexpr double H = 8000.0;
constexpr double GOAL_Y0 = 3000.0;
constexpr double GOAL_Y1 = 5000.0;
constexpr double GOAL_YC = 4000.0;
constexpr double CHAMFER = 1000.0;
constexpr double RP = 300.0;
constexpr double RB = 150.0;
constexpr double COLL_R = RP + RB;  // 450.0
constexpr double KICK_REACH = 500.0;
constexpr double KICK_MAX = 800.0;
constexpr double ACC_MAX = 40.0;
constexpr int KICK_CD = 5;
constexpr int MAX_PRED = 56;
constexpr int KICK_PRED = 46;

struct Vec2 {
    double x, y;
};

inline double clampd(double v, double lo, double hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

inline double dist2(double ax, double ay, double bx, double by) {
    const double dx = ax - bx;
    const double dy = ay - by;
    return dx * dx + dy * dy;
}

inline double dist(double ax, double ay, double bx, double by) {
    return std::hypot(ax - bx, ay - by);
}

inline Vec2 normalize(double x, double y) {
    const double n = std::hypot(x, y);
    if (n <= 1e-9) return {1.0, 0.0};
    return {x / n, y / n};
}

// Clamp a point safely inside the chamfered octagonal arena with wall clearance `margin`.
inline Vec2 clamp_arena(double x, double y, double margin = RP + 30.0) {
    x = clampd(x, margin, W - margin);
    y = clampd(y, margin, H - margin);
    // 45-degree corner chamfers: a*x + b*y >= c + margin * sqrt(2)
    const double diag_m = margin * 1.4142135623730951;
    // Top-left: x + y >= CHAMFER + diag_m
    {
        const double pen = (CHAMFER + diag_m) - (x + y);
        if (pen > 0.0) {
            x += 0.5 * pen;
            y += 0.5 * pen;
        }
    }
    // Top-right: -x + y >= CHAMFER - W + diag_m  =>  W - x + y >= CHAMFER + diag_m
    {
        const double pen = (CHAMFER + diag_m) - ((W - x) + y);
        if (pen > 0.0) {
            x -= 0.5 * pen;
            y += 0.5 * pen;
        }
    }
    // Bottom-left: x + (H - y) >= CHAMFER + diag_m
    {
        const double pen = (CHAMFER + diag_m) - (x + (H - y));
        if (pen > 0.0) {
            x += 0.5 * pen;
            y -= 0.5 * pen;
        }
    }
    // Bottom-right: (W - x) + (H - y) >= CHAMFER + diag_m
    {
        const double pen = (CHAMFER + diag_m) - ((W - x) + (H - y));
        if (pen > 0.0) {
            x -= 0.5 * pen;
            y -= 0.5 * pen;
        }
    }
    x = clampd(x, margin, W - margin);
    y = clampd(y, margin, H - margin);
    return {x, y};
}

// Precomputed exact player kinematics tables (immutable, deterministic, reset-safe).
struct KinematicsTable {
    std::array<double, MAX_PRED + 1> r_acc{};  // max displacement from rest with |a|=40
    std::array<double, MAX_PRED + 1> c_vel{};  // coasting multiplier sum_{j=0}^{k-1} 0.9^j
    soccer::Config cfg{};
    soccer::Wall walls[8]{};
    int nwalls = 0;

    KinematicsTable() {
        nwalls = soccer::make_walls(cfg, walls);
        soccer::i64 x = 0, v = 0;
        double p = 1.0;
        r_acc[0] = 0.0;
        c_vel[0] = 0.0;
        for (int k = 1; k <= MAX_PRED; ++k) {
            v += cfg.acc_max;
            x += v;
            v = soccer::tdiv(v * cfg.pf_n, cfg.pf_d);
            r_acc[k] = static_cast<double>(x);
            c_vel[k] = c_vel[k - 1] + p;
            p *= static_cast<double>(cfg.pf_n) / static_cast<double>(cfg.pf_d);
        }
    }
};

inline const KinematicsTable& ktab() {
    static const KinematicsTable tbl;
    return tbl;
}

struct BallTraj {
    std::array<soccer::BallPt, MAX_PRED + 1> pt{};
    int len = 0;       // valid indices: 0..len (pt[0] is current state)
    int outcome = 0;   // +1 right goal (us), -1 left goal (opp), 0 none
    int goal_step = 0; // step index in 1..len if outcome != 0
};

// Stack-allocated exact replica of soccer::predict_ball (zero heap allocations).
inline void predict_ball_exact(soccer::i64 bx, soccer::i64 by, soccer::i64 bvx, soccer::i64 bvy,
                               int n_steps, BallTraj& out) {
    const auto& kt = ktab();
    const auto& cf = kt.cfg;
    const soccer::i64 gy0 = cf.gy0();
    const soccer::i64 gy1 = cf.gy1();
    if (n_steps > MAX_PRED) n_steps = MAX_PRED;

    out.pt[0] = {bx, by, bvx, bvy};
    out.len = 0;
    out.outcome = 0;
    out.goal_step = 0;

    soccer::i64 x = bx, y = by, vx = bvx, vy = bvy;
    for (int k = 1; k <= n_steps; ++k) {
        x += vx;
        y += vy;
        if (gy0 <= y && y <= gy1 && (x < 0 || x > cf.w)) {
            out.pt[k] = {x, y, 0, 0};
            out.len = k;
            out.outcome = (x > cf.w) ? 1 : -1;
            out.goal_step = k;
            return;
        }
        soccer::wall_collide(kt.walls, kt.nwalls, gy0, gy1, true, cf.rb, cf.e_wall_n, cf.e_wall_d, x, y, vx, vy);
        vx = soccer::tdiv(vx * cf.bf_n, cf.bf_d);
        vy = soccer::tdiv(vy * cf.bf_n, cf.bf_d);
        out.pt[k] = {x, y, vx, vy};
        out.len = k;
        if (vx == 0 && vy == 0) break;
    }
}

inline const soccer::BallPt& traj_at(const BallTraj& tr, int k) {
    return tr.pt[k <= tr.len ? k : tr.len];
}

struct InterceptInfo {
    int step = MAX_PRED + 1;
    double frac_time = MAX_PRED + 1.0;
    double margin = -1e9;  // reach + r_acc[k] - dist_need (positive => reachable)
    double x = W * 0.5;
    double y = GOAL_YC;
};

// Compute earliest step k in [min_step, max_step] where player b can be within `reach` of tr.pt[k].
inline InterceptInfo find_intercept(const Body& b, const BallTraj& tr, double reach,
                                    int min_step, int max_step) {
    const auto& kt = ktab();
    if (max_step > MAX_PRED) max_step = MAX_PRED;
    if (tr.outcome != 0 && max_step >= tr.goal_step) max_step = tr.goal_step - 1;

    InterceptInfo best;
    for (int k = std::max(0, min_step); k <= max_step; ++k) {
        const auto& bp = traj_at(tr, k);
        const double cx = clampd(b.x + b.vx * kt.c_vel[k], RP, W - RP);
        const double cy = clampd(b.y + b.vy * kt.c_vel[k], RP, H - RP);
        const double d = dist(cx, cy, static_cast<double>(bp.x), static_cast<double>(bp.y));
        const double cap = kt.r_acc[k] + reach;
        if (d <= cap) {
            best.step = k;
            best.margin = cap - d;
            best.x = static_cast<double>(bp.x);
            best.y = static_cast<double>(bp.y);
            // Smooth fractional time tie-breaker in [k - 0.99, k]
            const double prev_cap = (k > 0) ? (kt.r_acc[k - 1] + reach) : reach;
            const double span = std::max(1.0, cap - prev_cap);
            const double frac = clampd((d - prev_cap) / span, 0.0, 1.0);
            best.frac_time = (k == 0) ? (d / std::max(1.0, reach) * 0.25) : ((k - 1) + frac);
            return best;
        }
    }
    // Not reachable within max_step: return fallback time estimate using end of trajectory.
    const int k_ref = std::max(0, max_step);
    const auto& bp = traj_at(tr, k_ref);
    const double cx = b.x + b.vx * kt.c_vel[k_ref];
    const double cy = b.y + b.vy * kt.c_vel[k_ref];
    const double d = dist(cx, cy, static_cast<double>(bp.x), static_cast<double>(bp.y));
    const double rem = std::max(0.0, d - (kt.r_acc[k_ref] + reach));
    best.step = MAX_PRED + 1;
    best.frac_time = static_cast<double>(k_ref) + rem / 390.0;
    best.margin = -rem;
    best.x = static_cast<double>(bp.x);
    best.y = static_cast<double>(bp.y);
    return best;
}

// Emergency save finder: uses full KICK_REACH when k >= cd, and prefers solid/kick saves over grazing touches.
inline InterceptInfo find_best_save(const Body& b, const BallTraj& tr) {
    const auto& kt = ktab();
    InterceptInfo best;
    if (tr.outcome != -1) return best;
    const int lim = tr.goal_step - 1;
    double best_q = -1e18;
    for (int k = 0; k <= lim; ++k) {
        const auto& bp = traj_at(tr, k);
        const double cx = b.x + b.vx * kt.c_vel[k];
        const double cy = b.y + b.vy * kt.c_vel[k];
        const double d = dist(cx, cy, static_cast<double>(bp.x), static_cast<double>(bp.y));
        const bool can_kick = (k >= b.cd);
        const double reach = can_kick ? (KICK_REACH - 12.0) : (COLL_R - 18.0);
        const double cap = kt.r_acc[k] + reach;
        if (d <= cap) {
            const double margin = cap - d;
            // Quality: strongly prefer kick-saves and solid body-center saves (margin >= 100) over edge grazes,
            // while still preferring earlier saves when solid.
            double q = (can_kick ? 350.0 : 0.0) + std::min(margin, 180.0) * 1.4 - k * 32.0;
            if (bp.x < 320) q -= 120.0;
            if (q > best_q) {
                best_q = q;
                best.step = k;
                best.margin = margin;
                best.x = static_cast<double>(bp.x);
                best.y = static_cast<double>(bp.y);
                const double prev_cap = (k > 0) ? (kt.r_acc[k - 1] + reach) : reach;
                const double span = std::max(1.0, cap - prev_cap);
                const double frac = clampd((d - prev_cap) / span, 0.0, 1.0);
                best.frac_time = (k == 0) ? (d / std::max(1.0, reach) * 0.25) : ((k - 1) + frac);
            }
        }
    }
    return best;
}

// Minimum clearance an opponent has from reaching trajectory before limit_step (positive = opponent cannot reach).
inline double min_opp_clearance(const Body& opp, const BallTraj& tr, double reach,
                                int start_step, int limit_step, int& first_block_step) {
    const auto& kt = ktab();
    double min_clr = 1e9;
    first_block_step = MAX_PRED + 1;
    for (int k = std::max(1, start_step); k <= limit_step; ++k) {
        const auto& bp = traj_at(tr, k);
        const double cx = clampd(opp.x + opp.vx * kt.c_vel[k], RP, W - RP);
        const double cy = clampd(opp.y + opp.vy * kt.c_vel[k], RP, H - RP);
        const double d = dist(cx, cy, static_cast<double>(bp.x), static_cast<double>(bp.y));
        const double eff_reach = (k >= opp.cd) ? std::max(reach, KICK_REACH) : reach;
        const double clr = d - (kt.r_acc[k] + eff_reach);
        if (clr < min_clr) min_clr = clr;
        if (clr <= 0.0 && first_block_step > MAX_PRED) {
            first_block_step = k;
        }
    }
    return min_clr;
}

// Quantize a desired kick vector (dx, dy) at `speed` (<= KICK_MAX) into exact integer (kx, ky).
inline std::array<int, 2> make_kick_vec(double dx, double dy, double speed) {
    const double n = std::hypot(dx, dy);
    if (n <= 1e-6 || speed <= 0.5) return {0, 0};
    speed = clampd(speed, 1.0, KICK_MAX);
    int kx = static_cast<int>(std::llround(dx / n * speed));
    int ky = static_cast<int>(std::llround(dy / n * speed));
    if (kx == 0 && ky == 0) {
        kx = (dx >= 0.0) ? 1 : -1;
    }
    const long long max2 = 800LL * 800LL;
    while (1LL * kx * kx + 1LL * ky * ky > max2) {
        if (std::abs(kx) >= std::abs(ky)) kx += (kx > 0 ? -1 : 1);
        else ky += (ky > 0 ? -1 : 1);
    }
    return {kx, ky};
}

// Evaluate a single candidate kick (kx, ky), where (0, 0) means no kick.
inline double eval_kick_single(const Frame& f, int kx, int ky, bool is_kick,
                               soccer::i64 bx0, soccer::i64 by0,
                               soccer::i64 bvx0, soccer::i64 bvy0,
                               bool opp_immediate_threat) {
    soccer::i64 kvx = bvx0, kvy = bvy0;
    if (is_kick) {
        kvx = kx;
        kvy = ky;
        soccer::clamp_len(kvx, kvy, 800);
    }

    // Immediate step-1 position of ball before collisions.
    const double bx1 = static_cast<double>(bx0 + kvx);
    const double by1 = static_cast<double>(by0 + kvy);

    // Check step-1 self-block and teammate-block.
    const double me1x = f.p[0].x + f.p[0].vx;
    const double me1y = f.p[0].y + f.p[0].vy;
    const double d_self1 = dist(bx1, by1, me1x, me1y);
    double immediate_pen = 0.0;
    if (d_self1 < COLL_R + 25.0) {
        // Ball slams into our own body on step 1!
        immediate_pen -= (d_self1 < COLL_R - 10.0) ? 16000.0 : 8000.0;
    }

    const double mate1x = f.p[1].x + f.p[1].vx;
    const double mate1y = f.p[1].y + f.p[1].vy;
    const double d_mate1 = dist(bx1, by1, mate1x, mate1y);

    // Simulate ball trajectory.
    BallTraj tr;
    predict_ball_exact(bx0, by0, kvx, kvy, KICK_PRED, tr);

    // Never allow own goal!
    if (tr.outcome == -1) {
        return -900000.0 + tr.goal_step * 500.0;
    }

    const int scan_lim = (tr.outcome == 1) ? (tr.goal_step - 1) : std::min(KICK_PRED, tr.len + 12);
    int opp_blk2 = MAX_PRED + 1, opp_blk3 = MAX_PRED + 1;
    const double clr2 = min_opp_clearance(f.p[2], tr, COLL_R + 15.0, 1, std::max(1, scan_lim), opp_blk2);
    const double clr3 = min_opp_clearance(f.p[3], tr, COLL_R + 15.0, 1, std::max(1, scan_lim), opp_blk3);
    const int t_opp = std::min(opp_blk2, opp_blk3);
    const double min_clr = std::min(clr2, clr3);

    // Step-1 opponent point-blank body block check (extra sharp penalty).
    for (int j = 2; j <= 3; ++j) {
        const double ox1 = f.p[j].x + f.p[j].vx;
        const double oy1 = f.p[j].y + f.p[j].vy;
        const double do1 = dist(bx1, by1, ox1, oy1);
        if (do1 < COLL_R + 40.0) {
            immediate_pen -= (do1 < COLL_R) ? 18000.0 : 9500.0;
        }
    }

    // Check teammate and self future reach along trajectory.
    const int self_min_k = is_kick ? (KICK_CD + 1) : std::max(1, f.p[0].cd);
    const InterceptInfo mate_int = find_intercept(f.p[1], tr, KICK_REACH - 25.0, std::max(1, f.p[1].cd), KICK_PRED);
    const InterceptInfo self_int = find_intercept(f.p[0], tr, KICK_REACH - 25.0, self_min_k, KICK_PRED);
    const double t_us = std::min(mate_int.frac_time, self_int.frac_time);

    // Bonus/penalty if teammate accidentally blocks a goal-bound shot on step 1..2.
    if (tr.outcome == 1 && d_mate1 < COLL_R + 30.0) {
        immediate_pen -= 14000.0;
    }

    double score = immediate_pen;

    // 1. DIRECT OR BANK GOAL SCORING!
    if (tr.outcome == 1) {
        if (t_opp > tr.goal_step) {
            // Unblockable goal! Prefer faster shots and wider opponent clearance.
            const double clr_bonus = clampd(min_clr, 0.0, 1200.0) * 14.0;
            // Slight preference for staying inside posts (away from 3000/5000 edges).
            const double gy = static_cast<double>(tr.pt[tr.goal_step].y);
            const double post_margin = std::min(gy - GOAL_Y0, GOAL_Y1 - gy);
            const double post_bonus = clampd(post_margin, 0.0, 450.0) * 3.0;
            score += 120000.0 - tr.goal_step * 550.0 + clr_bonus + post_bonus;
            if (!is_kick) score += 2500.0;  // Already going in cleanly: don't touch it!
            return score;
        } else {
            // Opponent might intercept before goal_step.
            const auto& blk_pt = traj_at(tr, t_opp);
            const double bx_blk = static_cast<double>(blk_pt.x);
            const double by_blk = static_cast<double>(blk_pt.y);
            // If blocked deep in opponent box and opponent barely stretches (min_clr close to 0),
            // this is still a dangerous shot / rebound generator; if easily covered, prefer a pass or dribble!
            if (t_opp >= 3 && bx_blk > 8200.0) {
                const double stretch = clampd(min_clr + 280.0, 0.0, 280.0) * 32.0;
                const double mate_reb = std::max(0.0, 3000.0 - dist(f.p[1].x, f.p[1].y, bx_blk, by_blk)) * 2.2;
                const double base_blk = (min_clr > -140.0) ? 17500.0 : 11500.0;
                score += base_blk + stretch + mate_reb - (tr.goal_step - t_opp) * 650.0 + bx_blk * 0.7;
            } else {
                // Easily blocked early in flight — avoid firing into an opponent's chest!
                score += 1500.0 + bx_blk * 0.55 + t_opp * 450.0 + min_clr * 4.5;
            }
            if (!is_kick && !opp_immediate_threat) score += 400.0;
            return score;
        }
    }

    // 2. NON-SCORING TRAJECTORY: evaluate possession, rebounds/crosses, passes, dribbles, clears.
    const int ref_k = std::min({t_opp <= KICK_PRED ? t_opp : KICK_PRED,
                                mate_int.step <= KICK_PRED ? mate_int.step : KICK_PRED,
                                self_int.step <= KICK_PRED ? self_int.step : KICK_PRED,
                                tr.len});
    const auto& ref_pt = traj_at(tr, std::max(1, ref_k));
    const double rx = static_cast<double>(ref_pt.x);
    const double ry = static_cast<double>(ref_pt.y);

    // Possession advantage: negative if opponents win clearly, positive if we win.
    const double t_them = (t_opp <= KICK_PRED) ? static_cast<double>(t_opp) : static_cast<double>(KICK_PRED + 4);
    const double poss_adv = t_them - t_us;  // > 0 means we reach first

    // Field position value of where ball is next contested/received.
    double pos_val = rx * 1.15;
    // Near opponent goal, central slot is gold; near own goal, central box is deadly!
    const double dy_center = std::abs(ry - GOAL_YC);
    if (rx > 8000.0) {
        pos_val += std::max(0.0, 2200.0 - dy_center) * 1.1;
    } else if (rx < 3800.0) {
        // Danger zone in front of our own goal!
        pos_val -= std::max(0.0, 2400.0 - dy_center) * (poss_adv < 1.0 ? 3.2 : 1.0);
        if (poss_adv < 0.0) pos_val -= (3800.0 - rx) * 2.5;
    }

    score += pos_val;

    if (poss_adv > 0.5) {
        // We retain possession!
        score += 6500.0 + clampd(poss_adv, 0.0, 14.0) * 650.0;

        // Teammate slot pass / rebound cross bonus!
        if (mate_int.frac_time <= self_int.frac_time && mate_int.step <= 28) {
            const double mx = mate_int.x;
            const double my = mate_int.y;
            if (mx > bx0 + 450.0 && mx > 6200.0) {
                score += 4800.0 + std::max(0.0, 2200.0 - std::abs(my - GOAL_YC)) * 1.6;
                // Extra bonus if teammate receives in the scoring slot with space from opponents!
                if (mx > 8000.0 && std::abs(my - GOAL_YC) < 2300.0) {
                    const double opp_sep = std::min(dist(mx, my, f.p[2].x, f.p[2].y),
                                                    dist(mx, my, f.p[3].x, f.p[3].y));
                    score += 4200.0 + clampd(opp_sep - 900.0, 0.0, 2200.0) * 1.5;
                }
            }
        }

        // Self-dribble / tap-ahead bonus: advancing cleanly into shooting range!
        if (self_int.frac_time < mate_int.frac_time && self_int.step <= 22 && self_int.x > bx0 + 350.0) {
            score += 2200.0 + clampd(self_int.x - static_cast<double>(bx0), 0.0, 2500.0) * 0.7;
        }
    } else {
        // Opponents reach first: heavily prefer pushing ball FAR upfield and away from our goal!
        score += clampd(poss_adv, -15.0, 0.5) * 450.0;
        if (bx0 < 4500) {
            // Defensive clear mode: getting the ball out of our half is top priority!
            score += (rx - static_cast<double>(bx0)) * 1.8;
            if (rx > 5500.0) score += 5000.0;
            if (rx < 3200.0 && std::abs(ry - GOAL_YC) < 2000.0) score -= 14000.0;
        }
    }

    // Check if ball passes dangerously close to our own goal mouth even without scoring.
    for (int k = 1; k <= std::min(tr.len, 18); ++k) {
        if (tr.pt[k].x < 1600 && std::abs(tr.pt[k].y - 4000) < 1600) {
            score -= 8000.0;
            break;
        }
    }

    // Score-aware late-game defense bias: when leading late, prefer safe clears over risky dribbles.
    if (f.my > f.opp && f.left < 200 && bx0 < 5500 && rx > 6500.0) {
        score += 3500.0;
    }

    // Cooldown conservation for no-kick: don't waste cd=5 if no-kick is nearly as good and no opponent is close.
    if (!is_kick) {
        if (opp_immediate_threat) {
            score -= 5500.0;  // Under immediate pressure: kick decisively!
        } else {
            score += 900.0;   // Free space: keep cooldown unless a kick is clearly better.
        }
    }

    return score;
}

// Choose optimal kick vector (kx, ky) when in kick range and cd == 0.
inline std::array<int, 2> choose_kick(const Frame& f) {
    const Body& me = f.p[0];
    if (me.cd > 0) return {0, 0};

    const soccer::i64 bx0 = std::llround(f.bx);
    const soccer::i64 by0 = std::llround(f.by);
    const soccer::i64 bvx0 = std::llround(f.bvx);
    const soccer::i64 bvy0 = std::llround(f.bvy);
    const soccer::i64 mx0 = std::llround(me.x);
    const soccer::i64 my0 = std::llround(me.y);
    const soccer::i64 ddx = bx0 - mx0;
    const soccer::i64 ddy = by0 - my0;
    if (ddx * ddx + ddy * ddy > 500LL * 500LL) return {0, 0};

    // Detect if an opponent can kick on this EXACT tick (50/50 contest) or is very close.
    bool opp_5050 = false;
    bool opp_near = false;
    for (int j = 2; j <= 3; ++j) {
        const soccer::i64 ox = std::llround(f.p[j].x);
        const soccer::i64 oy = std::llround(f.p[j].y);
        const soccer::i64 od2 = (bx0 - ox) * (bx0 - ox) + (by0 - oy) * (by0 - oy);
        if (od2 <= 500LL * 500LL && f.p[j].cd == 0) opp_5050 = true;
        if (od2 <= 950LL * 950LL) opp_near = true;
    }

    // Hypothetical opponent 50/50 shot toward our goal center (0, 4000).
    const auto opp_shot = make_kick_vec(0.0 - f.bx, GOAL_YC - f.by, KICK_MAX);

    // Build curated candidate list on the stack (no heap allocations).
    std::array<std::array<int, 2>, 56> cands{};
    int nc = 0;
    auto add_cand = [&](int kx, int ky) {
        if (nc >= 56) return;
        for (int i = 0; i < nc; ++i) {
            if (cands[i][0] == kx && cands[i][1] == ky) return;
        }
        cands[nc++] = {kx, ky};
    };

    // 0) No-kick option.
    add_cand(0, 0);

    // 1) Direct shots across opponent goal mouth [3060..4940] (13 fine-grained angles).
    static constexpr double GOAL_Y_AIMS[13] = {
        3060.0, 3190.0, 3340.0, 3500.0, 3660.0, 3830.0, 4000.0,
        4170.0, 4340.0, 4500.0, 4660.0, 4810.0, 4940.0
    };
    for (double gy : GOAL_Y_AIMS) {
        auto kv = make_kick_vec(W - f.bx, gy - f.by, KICK_MAX);
        add_cand(kv[0], kv[1]);
    }

    // 2) Top & bottom wall bank shots (restitution-adjusted mirror with e_wall = 0.8).
    static constexpr double BANK_Y_AIMS[4] = {3250.0, 3680.0, 4320.0, 4750.0};
    for (double gy : BANK_Y_AIMS) {
        // Top wall mirror (ball bounces at y = RB = 150)
        const double ty_top = RB - (gy - RB) / 0.8;
        auto kv_top = make_kick_vec(W - f.bx, ty_top - f.by, KICK_MAX);
        add_cand(kv_top[0], kv_top[1]);
        // Bottom wall mirror (ball bounces at y = H - RB = 7850)
        const double wall_bot = H - RB;
        const double ty_bot = wall_bot + (wall_bot - gy) / 0.8;
        auto kv_bot = make_kick_vec(W - f.bx, ty_bot - f.by, KICK_MAX);
        add_cand(kv_bot[0], kv_bot[1]);
    }

    // 3) Corner chamfer bank shots / rebound crosses into opponent slot (4 angles).
    static constexpr Vec2 CHAMFER_AIMS[4] = {
        {11220.0, 420.0}, {11550.0, 740.0},
        {11220.0, 7580.0}, {11550.0, 7260.0}
    };
    for (const auto& pt : CHAMFER_AIMS) {
        auto kv = make_kick_vec(pt.x - f.bx, pt.y - f.by, KICK_MAX);
        add_cand(kv[0], kv[1]);
    }

    // 4) Teammate passes, lead passes & slot crosses (5 options).
    {
        const Body& mate = f.p[1];
        const Vec2 lead = clamp_arena(mate.x + mate.vx * 5.0 + 450.0, mate.y + mate.vy * 5.0, RB + 100.0);
        const Vec2 slot = clamp_arena(clampd(mate.x + 800.0, 8400.0, 10600.0),
                                      clampd(0.65 * mate.y + 0.35 * GOAL_YC, 2700.0, 5300.0), RB + 100.0);
        auto p1 = make_kick_vec(mate.x - f.bx, mate.y - f.by, 620.0);
        auto p2 = make_kick_vec(mate.x - f.bx, mate.y - f.by, KICK_MAX);
        auto p3 = make_kick_vec(lead.x - f.bx, lead.y - f.by, 660.0);
        auto p4 = make_kick_vec(lead.x - f.bx, lead.y - f.by, KICK_MAX);
        auto p5 = make_kick_vec(slot.x - f.bx, slot.y - f.by, 740.0);
        add_cand(p1[0], p1[1]);
        add_cand(p2[0], p2[1]);
        add_cand(p3[0], p3[1]);
        add_cand(p4[0], p4[1]);
        add_cand(p5[0], p5[1]);
    }

    // 5) Wide clears & escape angles (for breaking blocks / defensive clears).
    static constexpr double CLEAR_ANGLES[10] = {
        -1.55, -1.22, -0.88, -0.52, -0.22, 0.22, 0.52, 0.88, 1.22, 1.55
    };
    for (double ang : CLEAR_ANGLES) {
        auto kv = make_kick_vec(std::cos(ang), std::sin(ang), KICK_MAX);
        add_cand(kv[0], kv[1]);
    }

    // 6) Controlled forward dribbles / tap-aheads into open space away from defenders.
    {
        const double d_o2 = dist(f.bx, f.by, f.p[2].x, f.p[2].y);
        const double d_o3 = dist(f.bx, f.by, f.p[3].x, f.p[3].y);
        const double near_oy = (d_o2 <= d_o3) ? f.p[2].y : f.p[3].y;
        const double open_side = (near_oy >= f.by) ? -1.0 : 1.0;
        auto d1 = make_kick_vec(1.0, 0.0, 470.0);
        auto d2 = make_kick_vec(1.0, 0.36 * open_side, 500.0);
        auto d3 = make_kick_vec(1.0, 0.68 * open_side, 580.0);
        auto d4 = make_kick_vec(1.0, -0.32 * open_side, 480.0);
        auto d5 = make_kick_vec(1.0, 0.20 * open_side, 640.0);
        add_cand(d1[0], d1[1]);
        add_cand(d2[0], d2[1]);
        add_cand(d3[0], d3[1]);
        add_cand(d4[0], d4[1]);
        add_cand(d5[0], d5[1]);
    }

    double best_score = -1e18;
    std::array<int, 2> best_k = {0, 0};

    for (int i = 0; i < nc; ++i) {
        const int kx = cands[i][0];
        const int ky = cands[i][1];
        const bool is_kick = (kx != 0 || ky != 0);

        double sc = eval_kick_single(f, kx, ky, is_kick, bx0, by0, bvx0, bvy0, opp_near || opp_5050);

        // On a 50/50 duel where opponent can simultaneously kick, blend with the combined-kick outcome!
        if (opp_5050) {
            if (!is_kick) {
                // Not kicking on a 50/50 lets opponent take a free 800-speed shot!
                const double sc_opp_free = eval_kick_single(f, opp_shot[0], opp_shot[1], true,
                                                            bx0, by0, bvx0, bvy0, true);
                sc = 0.25 * sc + 0.75 * sc_opp_free - 12000.0;
            } else {
                soccer::i64 sx = static_cast<soccer::i64>(kx) + static_cast<soccer::i64>(opp_shot[0]);
                soccer::i64 sy = static_cast<soccer::i64>(ky) + static_cast<soccer::i64>(opp_shot[1]);
                soccer::clamp_len(sx, sy, 800);
                const double sc_comb = eval_kick_single(f, static_cast<int>(sx), static_cast<int>(sy),
                                                        (sx != 0 || sy != 0), bx0, by0, bvx0, bvy0, true);
                sc = 0.60 * sc + 0.40 * sc_comb;
            }
        }

        if (sc > best_score) {
            best_score = sc;
            best_k = {kx, ky};
        }
    }

    return best_k;
}

// Compute symmetrical primary-role cost for any player on our team (lower => better Primary/Chaser).
inline double role_cost(const Body& b, const BallTraj& tr, const InterceptInfo& bi,
                        const InterceptInfo& save_i) {
    // Emergency save mode: if ball is heading into our goal, whoever can save it takes Primary!
    if (tr.outcome == -1) {
        if (save_i.step < tr.goal_step) {
            // Prefer earlier clean save; kicking save slightly preferred over body-block.
            const double cd_pen = (save_i.step < b.cd) ? 0.6 : 0.0;
            return save_i.frac_time + cd_pen;
        }
        return 100.0 + dist(b.x, b.y, 400.0, static_cast<double>(tr.pt[tr.goal_step].y)) / 400.0;
    }

    double cost = bi.frac_time;

    // Cooldown penalty if player arrives before being able to kick.
    if (bi.step < b.cd) {
        cost += static_cast<double>(b.cd - bi.step) * 0.55;
    }

    // Goal-side penalty: approaching from ahead of the ball (x > ball.x) risks own-goal deflections
    // and wastes time wrapping around, whereas a goal-side teammate can strike cleanly forward.
    if (b.x > bi.x + 220.0) {
        const double over = clampd((b.x - bi.x - 220.0) / 1000.0, 0.0, 1.5);
        const double def_mult = (bi.x < 5500.0) ? 4.2 : 2.4;
        cost += def_mult * (0.6 + over);
    }

    return cost;
}

// Exact-acceleration target encoder for teacher_move:
// Given desired unit acceleration direction `dir`, returns (tx, ty) at distance 2000 from `me`
// such that teacher_move(dx, dy, vx, vy) produces exact acceleration 40 * dir without double-cancelling velocity.
inline Vec2 exact_accel_target(const Body& me, Vec2 dir) {
    constexpr double V_MAX = 400.0;
    double vx = me.vx;
    double vy = me.vy;
    const double v2 = vx * vx + vy * vy;
    if (v2 > 390.0 * 390.0) {
        const double s = 390.0 / std::sqrt(v2);
        vx *= s;
        vy *= s;
    }
    const double b_dot = vx * dir.x + vy * dir.y;
    const double disc = std::max(0.0, b_dot * b_dot + V_MAX * V_MAX - (vx * vx + vy * vy));
    const double k = -b_dot + std::sqrt(disc);
    const double gx = vx + k * dir.x;
    const double gy = vy + k * dir.y;
    const double gn = std::hypot(gx, gy);
    const double scale = (gn > 1e-6) ? (2000.0 / gn) : 0.0;
    return {me.x + gx * scale, me.y + gy * scale};
}

// Project a sprint-through target so teacher_move maintains full acceleration toward (aim_x, aim_y).
inline Vec2 sprint_target(const Body& me, double aim_x, double aim_y, double min_lead = 1750.0) {
    const double dx = aim_x - me.x;
    const double dy = aim_y - me.y;
    const double d = std::hypot(dx, dy);
    if (d <= 1e-6) return {aim_x, aim_y};
    if (d >= min_lead) return {aim_x, aim_y};
    const double scale = min_lead / d;
    const double tx = clampd(me.x + dx * scale, -1500.0, W + 1500.0);
    const double ty = clampd(me.y + dy * scale, -1500.0, H + 1500.0);
    return {tx, ty};
}

// Compute best open shooting target on opponent goal given opponent positions.
inline Vec2 best_open_goal_spot(const Frame& f, double bx, double by) {
    static constexpr double Y_CANDS[5] = {3200.0, 3550.0, 4000.0, 4450.0, 4800.0};
    double best_y = GOAL_YC;
    double best_score = -1e18;
    for (double gy : Y_CANDS) {
        const Vec2 dir = normalize(W - bx, gy - by);
        const double seg_len = dist(bx, by, W, gy);
        double min_perp = 1e9;
        for (int j = 2; j <= 3; ++j) {
            const double rx = f.p[j].x - bx;
            const double ry = f.p[j].y - by;
            const double proj = rx * dir.x + ry * dir.y;
            if (proj > -200.0 && proj < seg_len + 300.0) {
                const double perp = std::abs(rx * (-dir.y) + ry * dir.x);
                if (perp < min_perp) min_perp = perp;
            }
        }
        // Mild preference for closer/central targets if clearance is tied.
        const double sc = std::min(min_perp, 1600.0) - std::abs(gy - GOAL_YC) * 0.12;
        if (sc > best_score) {
            best_score = sc;
            best_y = gy;
        }
    }
    return {W, best_y};
}

// Compute shot-cone defensive goalkeeper/cover position against threat at (bx_ref, by_ref).
inline Vec2 compute_goal_cover(const Frame& f, const BallTraj& tr,
                               double bx_ref, double by_ref,
                               const Body& primary, bool is_kickoff_def) {
    if (is_kickoff_def) {
        // Pure vertical centering on kickoff tick 0 so zero acceleration is wasted moving backward!
        const double x_gk = clampd(f.p[0].x, 1400.0, 2200.0);
        const double y_mid = GOAL_YC + (by_ref - GOAL_YC) * (x_gk / std::max(1000.0, bx_ref));
        const double y_clamped = clampd(y_mid, GOAL_Y0 + 350.0, GOAL_Y1 - 350.0);
        if (std::abs(y_clamped - f.p[0].y) > 90.0) {
            return exact_accel_target(f.p[0], {0.0, (y_clamped > f.p[0].y) ? 1.0 : -1.0});
        }
        return clamp_arena(x_gk, y_clamped);
    }

    // Depth scales smoothly with ball x: tight near goal line when ball is deep, stepping out as ball advances.
    double x_gk = 420.0;
    if (bx_ref < 2400.0) {
        // Keep tightly anchored near goal mouth when ball is in our corner or box!
        x_gk = (std::abs(by_ref - GOAL_YC) > 1500.0) ? 430.0 : clampd(bx_ref * 0.25, 360.0, 640.0);
    } else if (bx_ref < 6500.0) {
        x_gk = 640.0 + (bx_ref - 2400.0) * 0.35;
    } else {
        x_gk = 2075.0 + (bx_ref - 6500.0) * 0.30;
    }
    x_gk = clampd(x_gk, 360.0, 3600.0);

    // Late-game lead protection: stay slightly deeper.
    if (f.my > f.opp && f.left < 200) {
        x_gk = std::min(x_gk, 2400.0);
    }

    // Base y lies on the shot-cone bisector from (bx_ref, by_ref) to our goal center (0, 4000).
    const double t_line = clampd(x_gk / std::max(200.0, bx_ref), 0.0, 1.0);
    double y_gk = GOAL_YC + (by_ref - GOAL_YC) * t_line;

    // If ball is actively moving leftward toward our goal, blend toward where ball crosses x = x_gk.
    if (f.bvx < -80.0) {
        for (int k = 1; k <= tr.len; ++k) {
            if (tr.pt[k].x <= x_gk) {
                const double by_cross = static_cast<double>(tr.pt[k].y);
                if (by_cross >= GOAL_Y0 - 900.0 && by_cross <= GOAL_Y1 + 900.0) {
                    y_gk = 0.35 * y_gk + 0.65 * clampd(by_cross, GOAL_Y0 + 180.0, GOAL_Y1 - 180.0);
                }
                break;
            }
        }
    }

    // If Primary is actively blocking one side of the shot cone near the ball, shade slightly to cover the exposed post!
    if (primary.x < bx_ref && primary.x > x_gk + 200.0 && dist(primary.x, primary.y, bx_ref, by_ref) < 1600.0) {
        const double t_p = (primary.x - x_gk) / std::max(1.0, bx_ref - x_gk);
        const double line_y_at_p = y_gk + (by_ref - y_gk) * t_p;
        const double p_off = primary.y - line_y_at_p;
        if (std::abs(p_off) < 700.0) {
            // Primary shields one side; shade slightly to the opposite side (up to 220 units).
            y_gk -= clampd(p_off * 0.35, -220.0, 220.0);
        }
    }

    // Clamp keeper y tightly to goal mouth protection band when ball is in our half.
    const double y_pad = (bx_ref < 5500.0) ? 160.0 : 450.0;
    y_gk = clampd(y_gk, GOAL_Y0 - (bx_ref < 5500.0 ? -y_pad : 500.0),
                  GOAL_Y1 + (bx_ref < 5500.0 ? -y_pad : 500.0));

    return clamp_arena(x_gk, y_gk);
}

// Compute compact 1-byte teammate coordination message (0..255).
inline int encode_msg(bool is_primary, bool kicked, double tx, double ty) {
    const int qx = static_cast<int>(clampd(std::floor(tx / (W / 8.0)), 0.0, 7.0));
    const int qy = static_cast<int>(clampd(std::floor(ty / (H / 8.0)), 0.0, 7.0));
    return (is_primary ? 1 : 0) | (kicked ? 2 : 0) | ((qx & 7) << 2) | ((qy & 7) << 5);
}

}  // namespace tactics_detail

// Pure velocity-tracking / optimal-braking teacher controller.
// STRICTLY uses only dx = p.tx - f.p[0].x, dy = p.ty - f.p[0].y, and f.p[0].vx, f.p[0].vy.
inline std::array<int, 2> teacher_move(const Frame& f, const Plan& p) {
    const double dx = p.tx - f.p[0].x;
    const double dy = p.ty - f.p[0].y;
    const double vx = f.p[0].vx;
    const double vy = f.p[0].vy;

    constexpr double A_MAX = 40.0;
    constexpr double V_MAX = 400.0;
    constexpr double A_EFF = 75.0;  // Calibrated to exact discrete stopping curve with friction 9/10

    const double d = std::hypot(dx, dy);
    double des_vx = 0.0;
    double des_vy = 0.0;
    if (d > 1e-6) {
        double v_des = std::sqrt(2.0 * A_EFF * d + A_EFF * A_EFF) - A_EFF;
        if (v_des > V_MAX) v_des = V_MAX;
        const double scale = v_des / d;
        des_vx = dx * scale;
        des_vy = dy * scale;
    }

    double ax = des_vx - vx;
    double ay = des_vy - vy;
    const double an = std::hypot(ax, ay);
    if (an > A_MAX) {
        const double s = A_MAX / an;
        ax *= s;
        ay *= s;
    }

    int iax = static_cast<int>(std::llround(ax));
    int iay = static_cast<int>(std::llround(ay));
    while (iax * iax + iay * iay > 1600) {
        if (std::abs(iax) >= std::abs(iay)) iax += (iax > 0 ? -1 : 1);
        else iay += (iay > 0 ? -1 : 1);
    }
    return {iax, iay};
}

// Stateless, deterministic, reset-safe 2v2 soccer tactical planner.
inline Plan plan(const Frame& f) {
    using namespace tactics_detail;

    const Body& me = f.p[0];
    const Body& mate = f.p[1];
    const Body& opp0 = f.p[2];
    const Body& opp1 = f.p[3];

    // 1. Exact ball trajectory prediction (zero heap allocation).
    BallTraj tr;
    const soccer::i64 bx0 = std::llround(f.bx);
    const soccer::i64 by0 = std::llround(f.by);
    const soccer::i64 bvx0 = std::llround(f.bvx);
    const soccer::i64 bvy0 = std::llround(f.bvy);
    predict_ball_exact(bx0, by0, bvx0, bvy0, MAX_PRED, tr);

    // 2. Kick decision (exact multi-option evaluation: direct, bank, chamfer, pass, clear, dribble).
    const auto kv = choose_kick(f);
    const bool will_kick = (kv[0] != 0 || kv[1] != 0);

    // If we are kicking this tick, predict the POST-KICK trajectory for our own movement positioning!
    BallTraj tr_move = tr;
    if (will_kick) {
        soccer::i64 kvx = kv[0], kvy = kv[1];
        soccer::clamp_len(kvx, kvy, 800);
        predict_ball_exact(bx0, by0, kvx, kvy, MAX_PRED, tr_move);
    }

    // 3. Intercept analysis for all 4 players on the CURRENT trajectory (symmetrical for role assignment!).
    const InterceptInfo int_me = find_intercept(me, tr, KICK_REACH - 20.0, 0, MAX_PRED);
    const InterceptInfo int_mate = find_intercept(mate, tr, KICK_REACH - 20.0, 0, MAX_PRED);
    const InterceptInfo int_opp0 = find_intercept(opp0, tr, KICK_REACH, 0, MAX_PRED);
    const InterceptInfo int_opp1 = find_intercept(opp1, tr, KICK_REACH, 0, MAX_PRED);

    // Emergency save reachability (uses full KICK_REACH when k >= cd, prefers solid saves).
    InterceptInfo save_me, save_mate;
    if (tr.outcome == -1) {
        save_me = find_best_save(me, tr);
        save_mate = find_best_save(mate, tr);
    }

    // 4. 100% Symmetrical role assignment (both idx=0 and idx=1 compute identical roles!).
    const double cost_me = role_cost(me, tr, int_me, save_me);
    const double cost_mate = role_cost(mate, tr, int_mate, save_mate);
    bool is_primary = false;
    if (std::abs(cost_me - cost_mate) > 1e-6) {
        is_primary = (cost_me < cost_mate);
    } else {
        is_primary = (f.idx == 0);
    }

    const InterceptInfo& int_prim = is_primary ? int_me : int_mate;
    const Body& prim_body = is_primary ? me : mate;
    const InterceptInfo& int_opp = (int_opp0.frac_time <= int_opp1.frac_time) ? int_opp0 : int_opp1;

    // Detect opponent kickoff setup (stationary ball at center, opponent right behind it).
    const bool is_opp_kickoff = (std::abs(f.bx - W * 0.5) < 5.0 && std::abs(f.bvx) < 1.0 && std::abs(f.bvy) < 1.0 &&
                                 (dist(opp0.x, opp0.y, f.bx, f.by) <= KICK_REACH + 20.0 ||
                                  dist(opp1.x, opp1.y, f.bx, f.by) <= KICK_REACH + 20.0) &&
                                 dist(me.x, me.y, f.bx, f.by) > KICK_REACH + 100.0 &&
                                 dist(mate.x, mate.y, f.bx, f.by) > KICK_REACH + 100.0);

    // Check if our goal-bound shot is unobstructed.
    bool unobstructed_our_goal = false;
    if (tr_move.outcome == 1) {
        int b2 = MAX_PRED + 1, b3 = MAX_PRED + 1;
        min_opp_clearance(opp0, tr_move, COLL_R + 20.0, 1, std::max(1, tr_move.goal_step - 1), b2);
        min_opp_clearance(opp1, tr_move, COLL_R + 20.0, 1, std::max(1, tr_move.goal_step - 1), b3);
        if (std::min(b2, b3) > tr_move.goal_step) {
            unobstructed_our_goal = true;
        }
    }

    Vec2 target = {me.x, me.y};

    // 5. Movement Intent Planning -> (tx, ty)
    if (unobstructed_our_goal) {
        // Ball is scoring unobstructed! Stay clear of its corridor and hold safe follow-up / cover.
        double sx = is_primary ? clampd(f.bx - 900.0, 3500.0, 9200.0) : clampd(f.bx * 0.45, 1800.0, 5200.0);
        double sy = GOAL_YC;
        // Sidestep if currently near the ball's path ahead of it.
        const Vec2 bdir = normalize(static_cast<double>(tr_move.pt[0].vx), static_cast<double>(tr_move.pt[0].vy));
        const double rx = me.x - f.bx;
        const double ry = me.y - f.by;
        const double proj = rx * bdir.x + ry * bdir.y;
        const double perp = rx * (-bdir.y) + ry * bdir.x;
        if (proj > -100.0 && std::abs(perp) < 620.0) {
            const double side = (perp >= 0.0) ? 1.0 : -1.0;
            sx = me.x + (-bdir.y) * side * 900.0;
            sy = me.y + bdir.x * side * 900.0;
        }
        target = clamp_arena(sx, sy);
    } else if (tr.outcome == -1 && !will_kick) {
        // EMERGENCY: Ball is heading into OUR goal!
        if (is_primary) {
            if (save_me.step < tr.goal_step) {
                // Aim dead-center on tight dives; only shift slightly goal-side when we have spare margin.
                const double x_shift = (save_me.margin > 140.0) ? 75.0 : 0.0;
                const double aim_x = clampd(save_me.x - x_shift, RP + 15.0, W - RP - 15.0);
                const double aim_y = save_me.y;
                if (save_me.step >= 1) {
                    const auto& kt = ktab();
                    const double cx = me.x + me.vx * kt.c_vel[save_me.step];
                    const double cy = me.y + me.vy * kt.c_vel[save_me.step];
                    const Vec2 dir = normalize(aim_x - cx, aim_y - cy);
                    target = exact_accel_target(me, dir);
                } else {
                    target = exact_accel_target(me, normalize(aim_x - me.x, aim_y - me.y));
                }
            } else {
                // Desperation dive to the goal-line crossing point!
                const double gy = clampd(static_cast<double>(tr.pt[tr.goal_step].y), GOAL_Y0 + 150.0, GOAL_Y1 - 150.0);
                target = exact_accel_target(me, normalize((RP + 25.0) - me.x, gy - me.y));
            }
        } else {
            // Secondary covers goal line right behind Primary / rebound post!
            const double gy = clampd(static_cast<double>(tr.pt[tr.goal_step].y), GOAL_Y0 + 180.0, GOAL_Y1 - 180.0);
            const Vec2 gk = clamp_arena(400.0, gy);
            if (dist(me.x, me.y, gk.x, gk.y) > 650.0) {
                target = exact_accel_target(me, normalize(gk.x - me.x, gk.y - me.y));
            } else {
                target = gk;
            }
        }
    } else if (is_primary) {
        // PRIMARY ROLE (Chaser / Interceptor / Attacker)
        if (is_opp_kickoff) {
            // Cover the corner LEFT EXPOSED by our goalkeeper (mate)!
            const double y_mid_gk = GOAL_YC + (f.by - GOAL_YC) * (mate.x / std::max(1000.0, f.bx));
            const double open_goal_y = (mate.y > y_mid_gk + 100.0) ? (GOAL_Y0 + 280.0)
                                     : (mate.y < y_mid_gk - 100.0) ? (GOAL_Y1 - 280.0)
                                                                    : GOAL_YC;
            const double y_blk = open_goal_y + (f.by - open_goal_y) * (me.x / std::max(1000.0, f.bx));
            if (std::abs(y_blk - me.y) > 80.0) {
                target = exact_accel_target(me, {0.0, (y_blk > me.y) ? 1.0 : -1.0});
            } else {
                target = clamp_arena(me.x - 150.0, y_blk);
            }
        } else if (will_kick) {
            // We are kicking right now: follow up smoothly into attack or cover rebound!
            const InterceptInfo fol = find_intercept(me, tr_move, KICK_REACH - 40.0, KICK_CD + 1, 30);
            if (fol.step <= 24 && fol.x > f.bx + 200.0) {
                target = sprint_target(me, fol.x - 180.0, fol.y, 1650.0);
            } else {
                // Recover toward goal-side / slot support after a shot or clear.
                const double rx = clampd(f.bx + (tr_move.pt[std::min(tr_move.len, 10)].x - f.bx) * 0.4, 2400.0, 9600.0);
                const double ry = clampd(0.5 * f.by + 0.5 * GOAL_YC, 1600.0, 6400.0);
                target = clamp_arena(rx, ry);
            }
        } else if (int_opp.frac_time + 2.2 < int_me.frac_time && int_opp.step <= 24) {
            // Opponent clearly reaches the ball first -> shadow & cut off their shot/advance lane!
            const double ox_b = int_opp.x;
            const double oy_b = int_opp.y;
            const Vec2 to_goal = normalize(0.0 - ox_b, GOAL_YC - oy_b);
            const double standoff = (ox_b < 4500.0) ? 720.0 : 950.0;
            const Vec2 blk = clamp_arena(ox_b + to_goal.x * standoff, oy_b + to_goal.y * standoff);
            if (dist(me.x, me.y, blk.x, blk.y) > 900.0) {
                target = sprint_target(me, blk.x, blk.y, 1750.0);
            } else {
                target = blk;
            }
        } else {
            // We win or contest the intercept!
            const double ix = int_me.x;
            const double iy = int_me.y;
            const Vec2 goal_aim = best_open_goal_spot(f, ix, iy);
            const Vec2 atk_dir = normalize(goal_aim.x - ix, goal_aim.y - iy);

            // Check if we are on the WRONG side of the ball (ahead of ball toward opp goal)
            // and risk slamming it back toward our own goal.
            const bool wrong_side = (me.x > ix + 180.0) && (std::abs(me.y - iy) < 620.0) &&
                                    (dist(me.x, me.y, ix, iy) < 2200.0);
            if (wrong_side) {
                // Wrap cleanly around the ball on the roomier side so we get goal-side!
                double side = (me.y >= iy) ? 1.0 : -1.0;
                if (iy < 1200.0) side = 1.0;
                else if (iy > H - 1200.0) side = -1.0;
                const Vec2 wrap = clamp_arena(ix - 460.0, iy + side * 620.0);
                target = sprint_target(me, wrap.x, wrap.y, 1700.0);
            } else {
                // Approach slightly behind the ball along the strike line to goal.
                const bool tight_race = (int_me.frac_time >= int_opp.frac_time - 3.5);
                const double back_off = tight_race ? 160.0 : 270.0;
                const Vec2 strike_pt = clamp_arena(ix - atk_dir.x * back_off, iy - atk_dir.y * back_off);
                const double d_strike = dist(me.x, me.y, strike_pt.x, strike_pt.y);

                // If racing or far from the ball, use exact coast-compensated acceleration!
                if (tight_race || d_strike > 750.0 || int_me.step >= 3) {
                    if (int_me.step >= 2 && int_me.step <= 28) {
                        const auto& kt = ktab();
                        const double cx = me.x + me.vx * kt.c_vel[int_me.step];
                        const double cy = me.y + me.vy * kt.c_vel[int_me.step];
                        const double need = dist(cx, cy, strike_pt.x, strike_pt.y);
                        if (need > 120.0) {
                            const Vec2 dir = normalize(strike_pt.x - cx, strike_pt.y - cy);
                            target = exact_accel_target(me, dir);
                        } else {
                            target = strike_pt;
                        }
                    } else {
                        target = sprint_target(me, strike_pt.x, strike_pt.y, 1750.0);
                    }
                } else {
                    target = strike_pt;
                }
            }
        }
    } else {
        // SECONDARY ROLE (Defensive Shot Coverage / Midfield Anchor / Slot Rebounder)
        const bool we_have_poss = (int_prim.frac_time + 1.2 < int_opp.frac_time);
        const double bx_ref = we_have_poss ? int_prim.x : int_opp.x;
        const double by_ref = we_have_poss ? int_prim.y : int_opp.y;

        // Check if an opponent is lurking behind our Primary (counter-attack threat!).
        const double deepest_opp_x = std::min(opp0.x, opp1.x);
        const bool urgent_def = is_opp_kickoff || (!we_have_poss && bx_ref < 6800.0) ||
                                (bx_ref < 4600.0) || (f.bvx < -220.0 && f.bx < 7800.0);

        if (urgent_def) {
            target = compute_goal_cover(f, tr, bx_ref, by_ref, prim_body, is_opp_kickoff);
            // Sprint back urgently if we are out of position!
            if (dist(me.x, me.y, target.x, target.y) > 950.0 && (me.x > target.x + 500.0 || !we_have_poss)) {
                target = sprint_target(me, target.x, target.y, 1800.0);
            }
        } else if (we_have_poss && bx_ref >= 7400.0 && !(f.my > f.opp && f.left < 180)) {
            // OFFENSIVE SUPPORT / BACK-POST REBOUNDER WITH COUNTER-SHOT PROTECTION!
            // Stay close enough to the central defense corridor to stop full-field counter-clears,
            // only pushing high into the slot when Primary has clear uncontested possession.
            const bool clear_poss = (int_prim.frac_time + 3.5 < int_opp.frac_time);
            double y_sup = GOAL_YC;
            if (std::abs(by_ref - GOAL_YC) > 900.0) {
                const double opp_wing = (by_ref >= GOAL_YC) ? -1.0 : 1.0;
                y_sup = GOAL_YC + opp_wing * (clear_poss ? 1050.0 : 750.0);
            } else {
                const double opp_avg_y = 0.5 * (opp0.y + opp1.y);
                y_sup = (opp_avg_y >= GOAL_YC) ? (GOAL_YC - 900.0) : (GOAL_YC + 900.0);
            }
            double x_sup = clear_poss
                               ? clampd(bx_ref - 2700.0, 4800.0, 7800.0)
                               : clampd(bx_ref - 3600.0, 3800.0, 6600.0);
            // Trailing late? Push higher into the box!
            if (f.my < f.opp && f.left < 240) {
                x_sup = clampd(bx_ref - 1700.0, 5800.0, 9000.0);
            }
            // Don't leave an opponent completely unguarded behind us if they're deep in our half.
            if (deepest_opp_x < 5500.0) {
                x_sup = std::min(x_sup, std::max(3000.0, deepest_opp_x + 900.0));
            }
            target = clamp_arena(x_sup, y_sup);
        } else {
            // MIDFIELD DEFENSIVE ANCHOR: lie on exact shot-cone ray from (0,4000) to (bx_ref,by_ref)
            // to seal long-range snipes while intercepting clearances!
            const Vec2 gk = compute_goal_cover(f, tr, bx_ref, by_ref, prim_body, false);
            double x_mid = clampd(bx_ref - 3600.0, gk.x, 5000.0);
            if (f.my < f.opp && f.left < 240) {
                x_mid = clampd(bx_ref - 2400.0, 2800.0, 6800.0);
            }
            const double cone_ratio = clampd(x_mid / std::max(1000.0, bx_ref), 0.15, 0.72);
            const double y_mid = GOAL_YC + (by_ref - GOAL_YC) * cone_ratio;
            target = clamp_arena(x_mid, y_mid);
        }

        // Anti-bunching: keep Secondary clear of Primary's intercept zone unless defending right on goal line.
        if (target.x > 1200.0) {
            const double d_pm = dist(target.x, target.y, int_prim.x, int_prim.y);
            if (d_pm < 1450.0) {
                const Vec2 away = normalize(target.x - int_prim.x, target.y - int_prim.y);
                target = clamp_arena(int_prim.x + away.x * 1500.0, int_prim.y + away.y * 1500.0);
            }
        }
    }

    // Final finite safety guard on (tx, ty).
    if (!std::isfinite(target.x)) target.x = me.x;
    if (!std::isfinite(target.y)) target.y = me.y;

    Plan out;
    out.tx = target.x;
    out.ty = target.y;
    out.kx = kv[0];
    out.ky = kv[1];
    out.msg = encode_msg(is_primary, will_kick, out.tx, out.ty);
    return out;
}

#endif  // TACTICS_INC_INCLUDED
