#pragma once
#include "soccer.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include "field.inc"

// Direction, distance at two scales, optic flow and inertial displacement.
// No channel carries a teacher action.
inline std::array<float, 16> motor_sensors(const Frame& f, const Plan& target) {
    const auto& me = f.p[0];
    double dx = target.tx - me.x, dy = target.ty - me.y;
    double d = std::max(1.0, std::hypot(dx, dy));
    double rx = dx - 4 * me.vx, ry = dy - 4 * me.vy;
    double rd = std::max(50.0, std::hypot(rx, ry));
    auto unit = [](double a) { return float(std::clamp(a, -1.0, 1.0)); };
    return {unit(dx/d), unit(dy/d), unit(dx/600), unit(dy/600),
            unit(dx/3500), unit(dy/3500), unit(me.vx/360), unit(me.vy/360),
            unit(rx/rd), unit(ry/rd), unit(rx/700), unit(ry/700),
            unit(d/1300), unit(d/5500), unit((dx/d*me.vx + dy/d*me.vy)/360),
            unit((dx/d*me.vy - dy/d*me.vx)/360)};
}

#ifdef COLLECT_MOTORS
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
inline void save_motor_sample(int index, int tick, const std::array<float,16>& x,
                              const std::array<int,2>& label) {
    static std::FILE* output = [] {
        const char* path = std::getenv("FLY_SAMPLES");
        auto* file = path ? std::fopen(path, "wb") : nullptr;
        if (!file) throw std::runtime_error("Set FLY_SAMPLES to a writable output file");
        return file;
    }();
    std::array<float,20> row{};
    row[0] = float(index);
    row[1] = float(tick);
    std::copy(x.begin(), x.end(), row.begin()+2);
    row[18] = label[0]/40.0f;
    row[19] = label[1]/40.0f;
    if (std::fwrite(row.data(), sizeof(row), 1, output) != 1)
        throw std::runtime_error("Failed to write motor sample");
}
#else
#include "fly.inc"
#include "motor_circuit.inc"
#ifdef SHUFFLED_READOUT
#include "shuffled_readout.inc"
#else
#include "readout.inc"
#endif
#endif

struct Controller {
#ifndef COLLECT_MOTORS
    MotorCircuit circuit{};
#endif
    soccer::Action act(const soccer::Obs& o, int index, int mode) {
        Frame f{};
        f.idx = index; f.t = int(o.t); f.left = int(o.left);
        f.my = int(o.my_score); f.opp = int(o.opp_score); f.msg = int(o.mate_msg);
        f.bx = double(o.bx); f.by = double(o.by); f.bvx = double(o.bvx); f.bvy = double(o.bvy);
        for (int i=0; i<4; ++i) {
            const auto& b = o.pl[i];
            f.p[i] = {double(b.x), double(b.y), double(b.vx), double(b.vy), int(b.cd)};
        }
        const Plan target = plan(f);
        const auto x = motor_sensors(f, target);
        std::array<int,2> acceleration{};
#ifdef COLLECT_MOTORS
        acceleration = teacher_move(f, target);
        save_motor_sample(index, f.t, x, acceleration);
#else
        if (mode == 1) {
            acceleration = teacher_move(f, target);
        } else {
            if (o.t == 0) circuit.reset();
            std::array<float,MotorCircuit::WIDTH> features{};
            circuit.step(x, features);
            acceleration = motor_readout(features, mode == 2);
        }
#endif
        return {acceleration[0], acceleration[1], target.kx, target.ky, target.msg};
    }
};
