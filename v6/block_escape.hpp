#pragma once
#include <algorithm>
#include <cmath>

// Generic obstacle-tangent route to escape defender body screening via FlyWire motor readout.
struct ScreenEscape {
    int lock_side = 0;
    int lock_opp = -1;
    int lock_until = -1;
    int flip_cd = -100;
    int stuck_ticks = 0;
    int last_t = -1;
    int last_my = 0;
    int last_opp = 0;

    static double wall_clearance(double x, double y) {
        constexpr double W = 12000.0, H = 8000.0, C = 1000.0, RP = 300.0;
        constexpr double INV_SQRT2 = 0.7071067811865475;
        double d = std::min({x, W - x, y, H - y});
        d = std::min(d, (x + y - C) * INV_SQRT2);
        d = std::min(d, ((W - x) + y - C) * INV_SQRT2);
        d = std::min(d, (x + (H - y) - C) * INV_SQRT2);
        d = std::min(d, ((W - x) + (H - y) - C) * INV_SQRT2);
        return d - RP;
    }

    void reset() {
        lock_side = 0;
        lock_opp = -1;
        lock_until = -1;
        flip_cd = -100;
        stuck_ticks = 0;
    }

    bool route(const Frame& f, Plan& p) {
        if (!f.t || f.t < last_t || f.my != last_my || f.opp != last_opp ||
            (f.bx == 6000.0 && f.bvx == 0.0 && f.bvy == 0.0 &&
             f.p[0].vx == 0.0 && f.p[0].vy == 0.0)) {
            reset();
        }
        last_t = f.t;
        last_my = f.my;
        last_opp = f.opp;

        // Never override an active kick.
        if (p.kx || p.ky) {
            stuck_ticks = 0;
            return false;
        }

        const Body& me = f.p[0];
        const double d_ball = std::hypot(f.bx - me.x, f.by - me.y);

        // Do not dodge away when already on the ball or about to intercept/save it in 1-2 ticks.
        if (d_ball <= 580.0) {
            reset();
            return false;
        }
        const double b1x = f.bx + f.bvx, b1y = f.by + f.bvy;
        const double b2x = f.bx + 1.97 * f.bvx, b2y = f.by + 1.97 * f.bvy;
        const double d_b1 = std::hypot(b1x - (me.x + me.vx), b1y - (me.y + me.vy));
        const double d_b2 = std::hypot(b2x - (me.x + 1.9 * me.vx), b2y - (me.y + 1.9 * me.vy));
        if (d_b1 <= 540.0 || d_b2 <= 540.0) {
            reset();
            return false;
        }

        // Preserve two-opponent wall/corner pin defense and PinRelease routes (all 8 walls incl. chamfers).
        const double ball_wall_gap = wall_clearance(f.bx, f.by) + 150.0;
        if (ball_wall_gap <= 290.0 && d_ball < 1750.0 &&
            std::hypot(f.p[2].x - f.bx, f.p[2].y - f.by) < 600.0 &&
            std::hypot(f.p[3].x - f.bx, f.p[3].y - f.by) < 600.0) {
            reset();
            return false;
        }

        // Geometric target vector (position space, immune to self-induced velocity feedback)
        // and intended acceleration vector encoded in Plan p.
        const double gx = p.tx - me.x;
        const double gy = p.ty - me.y;
        const double gd = std::hypot(gx, gy);
        const double rx = gx - 4.0 * me.vx;
        const double ry = gy - 4.0 * me.vy;
        const double rm = std::hypot(rx, ry);
        if (rm < 110.0 || gd < 160.0) {
            if (f.t > lock_until) reset();
            else stuck_ticks = std::max(0, stuck_ticks - 1);
            return false;
        }

        // Use geometric direction when Plan p is a field target; if p.tx/ty is far out-of-bounds
        // (velocity-compensated sprint point), fall back to intended acceleration direction.
        const bool in_field_target = (p.tx >= -200.0 && p.tx <= 12200.0 && p.ty >= -200.0 && p.ty <= 8200.0);
        const double ux = (in_field_target && gd >= 220.0) ? (gx / gd) : (rx / rm);
        const double uy = (in_field_target && gd >= 220.0) ? (gy / gd) : (ry / rm);
        const double ax_u = rx / rm;
        const double ay_u = ry / rm;

        // Detect an opponent physically obstructing our intended path.
        int blk = -1;
        double best_score = 1e18;
        for (int j = 2; j <= 3; ++j) {
            const Body& op = f.p[j];
            const double ox = op.x - me.x;
            const double oy = op.y - me.y;
            const double d = std::hypot(ox, oy);
            if (d < 1.0 || d > 860.0) continue;

            const double ex = ox / d;
            const double ey = oy / d;
            const double cos_g = ex * ux + ey * uy;
            const double cos_a = ex * ax_u + ey * ay_u;
            const double proj_g = ox * ux + oy * uy;
            const double perp_g = std::abs(ox * (-uy) + oy * ux);
            const double closing = (me.vx - op.vx) * ex + (me.vy - op.vy) * ey;

            // Never orbit around an opponent who is strictly BEHIND our field target!
            if (in_field_target && gd < proj_g - 60.0) continue;

            // Skip if we reach the ball strictly before encountering this opponent.
            const double b_proj = (f.bx - me.x) * ux + (f.by - me.y) * uy;
            if (d_ball < d - 90.0 && b_proj > 0.72 * d_ball) continue;

            const bool is_locked = (j == lock_opp && f.t <= lock_until);
            const bool hard_block = (d <= 675.0 && (cos_g > 0.34 || (cos_g > 0.15 && cos_a > 0.42)));
            const bool active_hold = (is_locked && d <= 715.0 && cos_g > 0.25 && perp_g < 615.0);
            const bool imminent_hit = (d <= 840.0 && proj_g > 160.0 && perp_g < 595.0 &&
                                       closing > 45.0 && (!in_field_target || gd > proj_g - 60.0));
            if (!hard_block && !active_hold && !imminent_hit) continue;

            double sc = d - (is_locked ? 120.0 : 0.0);
            if (sc < best_score) {
                best_score = sc;
                blk = j;
            }
        }

        if (blk < 0) {
            if (f.t > lock_until) reset();
            else stuck_ticks = std::max(0, stuck_ticks - 1);
            return false;
        }

        const Body& op = f.p[blk];
        const Body& oth = f.p[blk == 2 ? 3 : 2];
        const double ox = op.x - me.x;
        const double oy = op.y - me.y;
        const double d = std::max(1.0, std::hypot(ox, oy));
        const double ex = ox / d;
        const double ey = oy / d;

        const bool same_lock = (blk == lock_opp && lock_side != 0 && f.t <= lock_until);
        const double prog_v = me.vx * ux + me.vy * uy;
        if (same_lock && d <= 645.0 && prog_v < 70.0) {
            ++stuck_ticks;
        } else if (!same_lock) {
            stuck_ticks = (d <= 645.0 && prog_v < 70.0) ? 1 : 0;
        } else {
            stuck_ticks = std::max(0, stuck_ticks - 1);
        }

        // Compute wall clearance and geometric preference for both bypass sides around the blocker.
        double side_score[2]{};
        double side_wall[2]{};
        double side_align[2]{};
        const int sides[2] = {-1, 1};
        const bool def_shot = (me.x < 4200.0 && f.bvx < -120.0);
        for (int idx = 0; idx < 2; ++idx) {
            const int s = sides[idx];
            const double tx = -s * ey;
            const double ty = s * ex;

            const double op_px = op.x + 1.5 * op.vx;
            const double op_py = op.y + 1.5 * op.vy;
            const double wp_x = op_px + 710.0 * tx;
            const double wp_y = op_py + 710.0 * ty;
            const double mid_x = me.x + 480.0 * tx;
            const double mid_y = me.y + 480.0 * ty;
            const double wc = std::min(wall_clearance(wp_x, wp_y), wall_clearance(mid_x, mid_y));
            side_wall[idx] = wc;

            // Alignment with geometric target direction u (immune to velocity feedback).
            const double align = ux * tx + uy * ty;
            side_align[idx] = align;
            // Relative tangential velocity (going against blocker's lateral drift).
            const double rel_vt = (me.vx - op.vx) * tx + (me.vy - op.vy) * ty;
            const double d_oth = std::hypot(wp_x - oth.x, wp_y - oth.y);

            double sc = 700.0 * align + 1.4 * rel_vt;
            if (wc < 140.0) sc -= (140.0 - wc) * 6.0;
            if (wc < -20.0) sc -= 2200.0;
            if (d_oth < 800.0) sc -= (800.0 - d_oth) * 1.3;
            // When defending an incoming shot on our goal, prefer goal-side bypass if wall space is open.
            if (def_shot && wc > 160.0) {
                sc -= 220.0 * tx;
            }
            side_score[idx] = sc;
        }

        int chosen = 0;
        if (same_lock) {
            chosen = lock_side;
            const int cur_i = (lock_side == 1) ? 1 : 0;
            const int opp_i = 1 - cur_i;
            // Switch sides only if current side is wall-blocked, points strongly backward, or
            // genuinely stalled against an active tracker while the opposite side is open.
            if (side_wall[cur_i] < 15.0 && side_wall[opp_i] > 220.0 && f.t >= flip_cd) {
                chosen = -lock_side;
                flip_cd = f.t + 10;
                stuck_ticks = 0;
            } else if (d > 640.0 && side_align[cur_i] < -0.25 && side_align[opp_i] > 0.25 &&
                       side_wall[opp_i] > 160.0 && f.t >= flip_cd) {
                chosen = -lock_side;
                flip_cd = f.t + 8;
                stuck_ticks = 0;
            } else if (stuck_ticks >= 9 && side_wall[opp_i] > 200.0 && f.t >= flip_cd) {
                const double cur_tx = -lock_side * ey;
                const double cur_ty = lock_side * ex;
                const double op_follow = op.vx * cur_tx + op.vy * cur_ty;
                if (op_follow > 55.0) {
                    chosen = -lock_side;
                    flip_cd = f.t + 14;
                    stuck_ticks = 0;
                }
            }
        } else {
            chosen = (side_score[1] >= side_score[0]) ? 1 : -1;
        }

        lock_side = chosen;
        lock_opp = blk;
        // Short 2-tick bridge so a brand-new encounter after clearing never reuses a stale side.
        lock_until = f.t + 2;

        // Smooth obstacle-tangent escape direction with minimal radial peel-off only on hard overlap.
        const double tx = -chosen * ey;
        const double ty = chosen * ex;
        constexpr double R_SAFE = 685.0;
        double c_rad = 0.0, c_tan = 1.0;
        if (d > R_SAFE) {
            c_tan = std::clamp(R_SAFE / d, 0.0, 1.0);
            c_rad = std::sqrt(std::max(0.0, 1.0 - c_tan * c_tan));
        } else if (d <= 612.0) {
            c_rad = -0.08;
            c_tan = 0.9968;
        }

        const double esc_x = c_rad * ex + c_tan * tx;
        const double esc_y = c_rad * ey + c_tan * ty;

        // Desired velocity along escape tangent: cancels inward collision speed without retreating.
        const double des_vx = 390.0 * esc_x;
        const double des_vy = 390.0 * esc_y;
        const double ax = des_vx - me.vx;
        const double ay = des_vy - me.vy;
        const double am = std::hypot(ax, ay);
        const double gain = (am > 1e-6) ? (2100.0 / am) : 0.0;

        p.tx = me.x + 4.0 * me.vx + ax * gain;
        p.ty = me.y + 4.0 * me.vy + ay * gain;
        return true;
    }
};
