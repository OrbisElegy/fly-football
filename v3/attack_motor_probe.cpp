// Probe FlyWire motor inverse control: mapping desired (ax, ay) -> Plan(tx, ty).
#include "../src/controller.hpp"
#include <chrono>
#include <cmath>
#include <cstdio>

struct FlyMotorInverse {
    MotorCircuit shadow{};
    int last_t = -999;

    void sync(const Frame& f) {
        if (f.t == 0) {
            shadow.reset();
            last_t = -1;
        } else if (f.t != last_t + 1) {
            // If expert was inactive for some ticks, reset and warm 1 tick along current velocity
            shadow.reset();
            Plan warm{f.p[0].x + 5.0 * f.p[0].vx, f.p[0].y + 5.0 * f.p[0].vy, 0, 0, 0};
            std::array<float, MotorCircuit::WIDTH> feat{};
            shadow.step(motor_sensors(f, warm), feat);
        }
    }

    std::array<int, 2> eval_candidate(const Frame& f, double tx, double ty) const {
        MotorCircuit tmp = shadow;
        Plan p{tx, ty, 0, 0, 0};
        std::array<float, MotorCircuit::WIDTH> feat{};
        tmp.step(motor_sensors(f, p), feat);
        return motor_readout(feat, false);
    }

    void steer(const Frame& f, double ax_des, double ay_des, Plan& out, std::array<int, 2>* predicted = nullptr) {
        sync(f);
        const auto& me = f.p[0];
        double mag = std::hypot(ax_des, ay_des);
        if (mag > 40.0) {
            ax_des *= 40.0 / mag;
            ay_des *= 40.0 / mag;
            mag = 40.0;
        }

        double best_tx = me.x + 4.0 * me.vx;
        double best_ty = me.y + 4.0 * me.vy;
        double best_err = 1e18;
        std::array<int, 2> best_acc{0, 0};

        auto try_pt = [&](double tx, double ty) {
            auto acc = eval_candidate(f, tx, ty);
            double dx = acc[0] - ax_des, dy = acc[1] - ay_des;
            double err = dx * dx + dy * dy;
            if (err < best_err) {
                best_err = err;
                best_tx = tx;
                best_ty = ty;
                best_acc = acc;
            }
        };

        if (mag < 1.0) {
            // Search near zero-residual and opposite-velocity compensation
            try_pt(me.x + 4.0 * me.vx, me.y + 4.0 * me.vy);
            for (double k : {0.0, 2.0, 3.5, 4.5, 6.0}) {
                try_pt(me.x + k * me.vx, me.y + k * me.vy);
            }
            for (int a = 0; a < 8; ++a) {
                double ang = a * 3.141592653589793 / 4.0;
                try_pt(me.x + 4.0 * me.vx + 45.0 * std::cos(ang), me.y + 4.0 * me.vy + 45.0 * std::sin(ang));
            }
        } else if (mag >= 38.5) {
            double ang0 = std::atan2(ay_des, ax_des);
            for (double dist : {1800.0, 2600.0}) {
                for (int da = -2; da <= 2; ++da) {
                    double ang = ang0 + da * 0.085; // ~4.9 deg steps
                    try_pt(me.x + 4.0 * me.vx + dist * std::cos(ang),
                           me.y + 4.0 * me.vy + dist * std::sin(ang));
                }
            }
        } else {
            double ang0 = std::atan2(ay_des, ax_des);
            // Analytical teacher scale: scale = 40 / max(150, r) -> for mag < 40, r = 150 * (mag/40)? Wait:
            // In teacher_move, scale = 40 / max(150, r), acc = r * scale = 40 * r / 150 (for r <= 150) => r = 3.75 * mag!
            // Wait: in motor_sensors, rx/700 and dx/600 saturate slower! So test wider scales!
            for (double r : {mag * 3.75, mag * 8.0, mag * 14.0, mag * 22.0}) {
                for (int da = -1; da <= 1; ++da) {
                    double ang = ang0 + da * 0.12;
                    try_pt(me.x + 4.0 * me.vx + r * std::cos(ang),
                           me.y + 4.0 * me.vy + r * std::sin(ang));
                }
            }
        }

        // 1 round fine local refinement around best_tx, best_ty if error > 1.5
        if (best_err > 2.25) {
            double rx = best_tx - (me.x + 4.0 * me.vx);
            double ry = best_ty - (me.y + 4.0 * me.vy);
            double r = std::hypot(rx, ry);
            double ang = std::atan2(ry, rx);
            if (r > 20.0) {
                for (double dr : {0.75, 1.0, 1.3}) {
                    for (double da : {-0.05, 0.05}) {
                        try_pt(me.x + 4.0 * me.vx + (r * dr) * std::cos(ang + da),
                               me.y + 4.0 * me.vy + (r * dr) * std::sin(ang + da));
                    }
                }
            }
        }

        out.tx = best_tx;
        out.ty = best_ty;
        std::array<float, MotorCircuit::WIDTH> feat{};
        shadow.step(motor_sensors(f, out), feat);
        last_t = f.t;
        if (predicted) *predicted = best_acc;
    }
};

int main() {
    auto t0 = std::chrono::steady_clock::now();
    double sum_full_err = 0, sum_part_err = 0, sum_zero_err = 0;
    int n_full = 0, n_part = 0, n_zero = 0;
    int total_calls = 0;

    for (int trial = 0; trial < 200; ++trial) {
        MotorCircuit real_motor{};
        FlyMotorInverse inv{};
        double x = 3000 + (trial * 37) % 6000;
        double y = 1500 + (trial * 53) % 5000;
        double vx = ((trial * 19) % 500) - 250;
        double vy = ((trial * 29) % 500) - 250;
        for (int t = 0; t < 15; ++t) {
            Frame f{};
            f.t = t;
            f.p[0] = {x, y, vx, vy, 0};
            double mag = (t % 3 == 0) ? 40.0 : ((t % 3 == 1) ? 0.0 : double((t * 7 + trial * 11) % 36 + 2));
            double ang = ((trial * 13 + t * 47) % 360) * 3.141592653589793 / 180.0;
            double ax_des = mag * std::cos(ang), ay_des = mag * std::sin(ang);

            Plan p{};
            std::array<int, 2> pred{};
            inv.steer(f, ax_des, ay_des, p, &pred);
            ++total_calls;

            if (t == 0) real_motor.reset();
            std::array<float, MotorCircuit::WIDTH> feat{};
            real_motor.step(motor_sensors(f, p), feat);
            auto real_acc = motor_readout(feat, false);

            double err = std::hypot(real_acc[0] - ax_des, real_acc[1] - ay_des);
            if (mag >= 39.0) { sum_full_err += err; ++n_full; }
            else if (mag < 1.0) { sum_zero_err += err; ++n_zero; }
            else { sum_part_err += err; ++n_part; }

            vx += real_acc[0]; vy += real_acc[1];
            x = std::clamp(x + vx, 300.0, 11700.0);
            y = std::clamp(y + vy, 300.0, 7700.0);
            vx = int(vx * 9) / 10; vy = int(vy * 9) / 10;
        }
    }
    double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    std::printf("Calls=%d, avg_time=%.4f ms/call\n", total_calls, ms / total_calls);
    std::printf("Mean L2 error: full-throttle=%.2f, partial=%.2f, zero-accel=%.2f\n",
                sum_full_err / n_full, sum_part_err / n_part, sum_zero_err / n_zero);
    return 0;
}
