// counter.hpp — v4 situational counter (2v2 soccer, rules v1)
//
// Opponent profile (plan-N / pro-family, as seen in arena bots):
//   - Attacker chases ball path, kicks by enumerating 16-32 directions × power
//     levels, scored by opponent separation + ball-X advance.
//   - Defender parks at x ≈ W-1000 (their view), y clamped 3100..4900, speed
//     capped ~350/step by their hold_post dampening.
//   - Both add a counter-kick vector when we are also in kick reach ("contest").
//   - No explicit second-touch run: their support player positions ~1800 behind
//     the ball, not forward onto the ball path.
//
// Counter tactics (all from legal ball/player state only):
//   T1 far-post shot  — shoot the goal corner farther from the parked keeper.
//                        Keeper is wrong-footed: needs 900+ units, capped at 351/step.
//   T2 wall-bounce    — aim above/below the actual goal opening so the ball reflects
//                        off the top/bottom wall behind the keeper's committed position.
//                        Their planner scores the straight predict_ball trajectory; the
//                        bounce changes the crossing point after they commit.
//   T3 cooldown press — the moment an opponent's cd > 0 (locked for kick_cooldown
//                        steps), sprint to the next reachable point on the ball path.
//   T4 contest-cancel — when an opponent is in kick reach too, model their counter
//                        vector (ball → their goal, kick_max) and choose our vector
//                        so the clamped sum still lands in our preferred direction.
//   T5 step-up support — after we launch the ball deep, the off-ball player walks
//                         to midfield for the wall-pass return rather than holding deep.
//
// CounterProfile holds observed keeper geometry; the replay analyzer
// (runs/v4/counter_analyze.py) writes counter_profile.txt with updated values.

#pragma once
#include "soccer.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>
#include <vector>

namespace ctr {

using soccer::i64;

struct Body { i64 x, y, vx, vy, cd; };
inline Body bd(const soccer::PlayerView& p) { return {p.x, p.y, p.vx, p.vy, p.cd}; }

// ------------------------------------------------------------------ profile

struct CounterProfile {
    // All in "attacker-right" field coords.
    i64 keeper_ylo = 3100, keeper_yhi = 4900;  // opponent keeper patrol band
    i64 keeper_vmax = 351;   // their keeper's per-step speed cap (hold_post mode)
    bool contest = true;     // do they add counter-kick vectors on simultaneous reach?
    int lock = 5;            // opponent kick cooldown (steps we can press uncontested)

    // Parse a single "COUNTER_PROFILE k=v ..." line.
    void parse(const char* line) {
        const char* p = line;
        auto skip = [&]() { while (*p == ' ' || *p == '\t') ++p; };
        while (*p) {
            skip();
            char key[32] = {};
            int ki = 0;
            while (*p && *p != '=' && *p != ' ') key[ki++] = *p++;
            if (*p != '=') { while (*p && *p != ' ') ++p; continue; }
            ++p;
            const long long v = std::strtoll(p, const_cast<char**>(&p), 10);
            if (std::strcmp(key, "keeper_ylo") == 0) keeper_ylo = v;
            else if (std::strcmp(key, "keeper_yhi") == 0) keeper_yhi = v;
            else if (std::strcmp(key, "keeper_vmax") == 0) keeper_vmax = v;
            else if (std::strcmp(key, "contest") == 0) contest = v != 0;
            else if (std::strcmp(key, "lock") == 0) lock = int(v);
        }
    }

    // Try to load counter_profile.txt from cwd. Silently ignores missing file.
    static CounterProfile load() {
        CounterProfile pr;
        std::FILE* f = std::fopen("counter_profile.txt", "r");
        if (!f) return pr;
        char buf[256];
        while (std::fgets(buf, sizeof buf, f)) {
            if (std::strncmp(buf, "COUNTER_PROFILE", 15) == 0)
                pr.parse(buf + 15);
        }
        std::fclose(f);
        return pr;
    }
};

// ------------------------------------------------------------------ physics

struct Phys {
    soccer::Config cf;
    soccer::Wall walls[8];
    int nw = 0;
    i64 travel[96];  // travel[k] = max distance from rest in k steps

    explicit Phys(const soccer::Config& c) : cf(c) {
        nw = soccer::make_walls(cf, walls);
        travel[0] = 0;
        i64 spd = 0;
        for (int k = 1; k < 96; ++k) {
            spd = spd * cf.pf_n / cf.pf_d + cf.acc_max;
            travel[k] = travel[k - 1] + spd;
        }
    }

    static i64 d2(i64 x1, i64 y1, i64 x2, i64 y2) {
        const i64 dx = x1 - x2, dy = y1 - y2;
        return dx * dx + dy * dy;
    }

    void step_body(Body& b, i64 tx, i64 ty) const {
        i64 ax = tx - b.x, ay = ty - b.y;
        soccer::clamp_len(ax, ay, cf.acc_max);
        b.vx += ax; b.vy += ay;
        b.x  += b.vx; b.y  += b.vy;
        soccer::wall_collide(walls, nw, cf.gy0(), cf.gy1(), false,
                             cf.rp, 0, 1, b.x, b.y, b.vx, b.vy);
        b.vx = b.vx * cf.pf_n / cf.pf_d;
        b.vy = b.vy * cf.pf_n / cf.pf_d;
    }

    bool reach_in(Body b, i64 tx, i64 ty, int steps, i64 rad) const {
        if (steps <= 0) return d2(b.x, b.y, tx, ty) <= rad * rad;
        const int sk = steps < 96 ? steps : 95;
        const i64 maxd = travel[sk] + 300;
        if (d2(b.x, b.y, tx, ty) > maxd * maxd) return false;
        for (int s = 0; s < steps; ++s) step_body(b, tx, ty);
        return d2(b.x, b.y, tx, ty) <= rad * rad;
    }

    void scale_to(i64& x, i64& y, i64 L) const {
        const i64 len = soccer::isqrt(x * x + y * y);
        if (len <= 0) { x = L; y = 0; return; }
        x = x * L / len;
        y = y * L / len;
    }
};

// ------------------------------------------------------------------ kick candidate

struct KC { i64 vx, vy; };

// ------------------------------------------------------------------ bot

class CounterBot {
public:
    CounterBot(const soccer::Config& c, const CounterProfile& pr)
        : ph(c), cf(c), prof(pr) {
        static const i64 Ex[16] = {1000,924,707,383,0,-383,-707,-924,
                                   -1000,-924,-707,-383,0,383,707,924};
        static const i64 Ey[16] = {0,383,707,924,1000,924,707,383,
                                    0,-383,-707,-924,-1000,-924,-707,-383};
        for (int i = 0; i < 16; ++i) { DX[i] = Ex[i]; DY[i] = Ey[i]; }
    }

    struct Out { i64 ax, ay, kx, ky, msg; };

    Out act(const soccer::Obs& o) {
        const i64 W = cf.w, H = cf.h;
        const Body me   = bd(o.pl[0]);
        const Body mate = bd(o.pl[1]);
        const Body oA   = bd(o.pl[2]);
        const Body oB   = bd(o.pl[3]);

        // ---- ball path (no-player physics, same input as opponents use) ----
        path.clear();
        const int bg = soccer::predict_ball(cf, o.bx, o.by, o.bvx, o.bvy, 80, raw);
        path.push_back({o.bx, o.by});
        for (const auto& pt : raw) path.push_back({pt.x, pt.y});
        const int bn = int(path.size());

        // ---- ETAs ----
        const int e_me   = eta_to_ball(me,   bn);
        const int e_mate = eta_to_ball(mate, bn);
        const int e_oA   = eta_to_ball(oA,   bn);
        const int e_oB   = eta_to_ball(oB,   bn);
        (void)e_oA; (void)e_oB;

        // their keeper = opponent with larger x (closer to their goal = right side)
        const Body& keeper  = (oA.x > oB.x) ? oA : oB;
        const Body& oStriker = (oA.x > oB.x) ? oB : oA;

        // T3 press window
        const bool opp_locked = (oA.cd > 0 || oB.cd > 0);
        const int  lock_steps  = int(std::max(oA.cd, oB.cd));

        // ---- role split ----
        bool primary = (e_me < e_mate) || (e_me == e_mate && o.idx == 0);
        // when both are far away and ball is in our half, the already-forward player goes
        if (o.bx < W / 3 && e_me > 8 && e_mate > 8)
            primary = (me.x >= mate.x);

        const i64 reach2  = cf.kick_reach * cf.kick_reach;
        const bool in_range = (me.cd == 0 && Phys::d2(me.x, me.y, o.bx, o.by) <= reach2);

        // ---- kick selection ----
        i64 kx = 0, ky = 0;
        bool shot = false;

        if (in_range && (primary || e_me == 0)) {
            // T4 contest: model the opponent's simultaneous counter vector
            i64 ox = 0, oy = 0;
            bool contest = false;
            if (prof.contest) {
                const Body* opps[2] = {&oA, &oB};
                for (int i = 0; i < 2; ++i) {
                    if (opps[i]->cd <= 0 &&
                        Phys::d2(opps[i]->x, opps[i]->y, o.bx, o.by) <= reach2) {
                        // their standard counter kick: ball → their goal center
                        i64 dx = -o.bx, dy = H / 2 - o.by;  // "their" goal is at x=0 from our view
                        ph.scale_to(dx, dy, cf.kick_max);
                        ox += dx; oy += dy;
                        contest = true;
                    }
                }
            }

            // T1 far-post: corner farther from keeper's current y
            const i64 gtop = cf.gy0() + 90;
            const i64 gbot = cf.gy1() - 90;
            const i64 far_y = (keeper.y < H / 2) ? gbot : gtop;
            const i64 near_y = (far_y == gbot) ? gtop : gbot;

            cands.clear();
            // direct goal shots — far post, near post, center
            add_goal(W + 150, far_y,  o.bx, o.by);
            add_goal(W + 150, near_y, o.bx, o.by);
            add_goal(W + 150, H / 2,  o.bx, o.by);
            // T2 wall-bounce: aim past the top wall so the ball reflects in
            //   above goal: aim y = -(H - far_y); below: aim y = H + (H - far_y)
            add_goal(W + 150, -(H - far_y),     o.bx, o.by);
            add_goal(W + 150,  H + (H - far_y), o.bx, o.by);
            // 16 dirs × 3 power levels (carry / pass)
            const i64 pows[3] = {cf.kick_max * 3 / 8, cf.kick_max * 7 / 10, cf.kick_max};
            for (int p = 0; p < 3; ++p)
                for (int d = 0; d < 16; ++d) {
                    i64 vx = DX[d], vy = DY[d];
                    ph.scale_to(vx, vy, pows[p]);
                    cands.push_back({vx, vy});
                }
            // pass to mate's projected position
            {
                const i64 lx = mate.x + mate.vx * 4 + 600;
                const i64 ly = mate.y + mate.vy * 4;
                i64 vx = lx - o.bx, vy = ly - o.by;
                if (vx != 0 || vy != 0) {
                    ph.scale_to(vx, vy, cf.kick_max * 9 / 10);
                    cands.push_back({vx, vy});
                }
            }

            long long best_sc = std::numeric_limits<long long>::min();
            for (const KC& c : cands) {
                if (c.vx == 0 && c.vy == 0) continue;
                // apply contest offset on the total velocity the engine sees
                i64 vx = c.vx, vy = c.vy;
                if (contest) {
                    vx += ox; vy += oy;
                    soccer::clamp_len(vx, vy, cf.kick_max);
                    if (vx == 0 && vy == 0) continue;
                }
                kick_path.clear();
                const int res = soccer::predict_ball(cf, o.bx, o.by, vx, vy, 75, kick_raw);
                if (kick_raw.empty()) continue;
                for (const auto& pt : kick_raw) kick_path.push_back({pt.x, pt.y});
                const int G = int(kick_path.size());

                long long sc;
                bool is_shot = false;
                if (res == -1) {
                    sc = -8000000000000LL;  // own goal
                } else if (res == 1) {
                    // T1/T2: check if keeper or striker can save
                    const Pt& last = kick_path[G - 1];
                    const bool saved = ph.reach_in(keeper,  last.x, last.y, G, cf.kick_reach) ||
                                       ph.reach_in(oStriker, last.x, last.y, G, cf.kick_reach);
                    if (!saved) {
                        is_shot = true;
                        sc = 6000000000000LL - i64(G) * 2000000LL;
                    } else {
                        sc = -100000000000LL;
                    }
                } else {
                    // possession score: our intercept time vs theirs, ball x advance
                    int t_opp = 99, t_mine = 99, t_mate2 = 99;
                    const int lim = std::min(G, 24);
                    for (int t = 1; t <= lim; ++t) {
                        const Pt& q = kick_path[t - 1];
                        if (t_opp  == 99 && (ph.reach_in(oA,   q.x, q.y, t, cf.kick_reach) ||
                                             ph.reach_in(oB,   q.x, q.y, t, cf.kick_reach))) t_opp  = t;
                        if (t_mine == 99 &&  ph.reach_in(me,   q.x, q.y, t, cf.kick_reach))  t_mine = t;
                        if (t_mate2== 99 &&  ph.reach_in(mate, q.x, q.y, t, cf.kick_reach))  t_mate2= t;
                    }
                    const int t_us = std::min(t_mine, t_mate2);
                    const int nx   = std::min(G, 16) - 1;
                    sc = i64(kick_path[nx].x) * 1800000LL;
                    sc += i64(std::min(t_opp, 25)) * 400000000LL;
                    if (t_us < t_opp && c.vx > 100)   sc += 2600000000000LL;
                    else if (t_opp < t_us)              sc -= 700000000000LL;
                    if (c.vx < 100)                     sc -= 3000000000000LL;
                    // penalise corner-death
                    const Pt& ep = kick_path[nx];
                    if (ep.x > W - 2200 &&
                        (ep.y < cf.gy0() + 200 || ep.y > cf.gy1() - 200))
                        sc -= 1500000000LL;
                }
                if (sc > best_sc) {
                    best_sc = sc;
                    kx = c.vx; ky = c.vy;
                    shot = is_shot;
                }
            }
        }

        // ---- movement ----
        // goal-line crossing of current ball path (threat check)
        int cross_t = 99;
        i64 cross_y = H / 2;
        for (int t = 0; t < bn; ++t) {
            if (path[t].x <= 1500 && path[t].y >= 2700 && path[t].y <= 5300) {
                cross_t = t;
                cross_y = path[t].y;
                break;
            }
        }

        i64 tx, ty;
        if (shot) {
            // step clear so we don't re-intercept our own shot
            const i64 sign = (me.y <= o.by) ? -1 : 1;
            tx = me.x;
            ty = me.y + sign * 650;
        } else if (primary) {
            // T3: use the press window while opponent is locked
            int t = e_me;
            if (opp_locked && lock_steps > 0) {
                const int lim2 = std::min(bn - 1, lock_steps + 2);
                for (int k = 1; k <= lim2; ++k) {
                    if (ph.reach_in(me, path[k].x, path[k].y, k, cf.kick_reach)) {
                        t = k;
                        break;
                    }
                }
            }
            if (t >= 31) t = std::min(14, bn - 1);
            t = std::max(0, std::min(t, bn - 1));
            tx = path[t].x;
            ty = path[t].y;
            if (bg != -1) tx -= 150;  // don't overshoot the ball
        } else if (bg == -1 || cross_t < 28 || o.bvx < -150) {
            // defend: cover the goal-line crossing point
            tx = 1000;
            ty = cross_t < 90 ? cross_y : H / 2;
            ty = std::max(i64(3080), std::min(i64(4920), ty));
        } else if (o.bx > W * 62 / 100 && o.bvx > 250) {
            // T5: attacker launched deep; step up for wall-pass return
            tx = std::min(o.bx + 1200, W - 1600);
            ty = H / 2 + (o.by < H / 2 ? 1500LL : -1500LL);
        } else {
            // mid-block: position on ball-to-goal line, stay compact
            tx = 2000;
            ty = H / 2 + (o.by - H / 2) / 4;
            ty = std::max(i64(3100), std::min(i64(4900), ty));
        }
        tx = std::max(i64(400), std::min(W - 400, tx));
        ty = std::max(i64(400), std::min(H - 400, ty));

        i64 ax = tx - me.x, ay = ty - me.y;
        soccer::clamp_len(ax, ay, cf.acc_max);

        // msg: bit5-6 = role (0 attack, 1 defend, 2 step-up), bit0-4 = ETA
        const int role = primary ? 0 : (tx > 3000 ? 2 : 1);
        const int eta5 = std::min(e_me, 31);
        return {ax, ay, kx, ky, i64((role << 5) | eta5)};
    }

private:
    struct Pt { i64 x, y; };

    int eta_to_ball(const Body& b, int bn) const {
        const i64 R2 = cf.kick_reach * cf.kick_reach;
        if (b.cd <= 0 && Phys::d2(b.x, b.y, path[0].x, path[0].y) <= R2) return 0;
        const int start = int(b.cd > 0 ? b.cd : 1);
        for (int t = start; t < std::min(bn, 34); ++t)
            if (ph.reach_in(b, path[t].x, path[t].y, t, cf.kick_reach)) return t;
        return 31;
    }

    void add_goal(i64 gx, i64 gy, i64 bx, i64 by) {
        i64 vx = gx - bx, vy = gy - by;
        if (vx == 0 && vy == 0) return;
        ph.scale_to(vx, vy, cf.kick_max);
        cands.push_back({vx, vy});
    }

    Phys ph;
    soccer::Config cf;
    CounterProfile prof;
    i64 DX[16], DY[16];
    std::vector<KC> cands;
    std::vector<soccer::BallPt> raw, kick_raw;
    std::vector<Pt> path, kick_path;
};

}  // namespace ctr
