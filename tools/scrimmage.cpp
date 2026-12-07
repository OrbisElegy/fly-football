// Compile from the project root: g++ -std=c++17 -O2 -Ikit tools/scrimmage.cpp -o scrimmage
// scrimmage fly midfield 100 8  =>  eight seeds x two full matches
#include "soccer.hpp"
#include "train/bots.hpp"
#include "../src/controller.hpp"

#include <array>
#include <charconv>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {
int controller_mode(std::string_view name) {
    if (name == "fly" || name == "0") return 0;
    if (name == "teacher" || name == "1") return 1;
    if (name == "ablation" || name == "2") return 2;
    return -1;
}

// Match the BOT_NAME macros in kit/sparring/{baseline,midfield,sparring}.cpp.
const char* practice_config(std::string_view opponent) {
    if (opponent == "baseline") return "plan16";
    if (opponent == "midfield") return "plan32_b1.5";
    if (opponent == "sparring") return "pro_b0_n128";
    return nullptr;
}

template<typename T>
T number(std::string_view text) {
    T value{};
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, value);
    if (result.ec != std::errc() || result.ptr != end) {
        throw std::invalid_argument("Invalid integer: " + std::string(text));
    }
    return value;
}

void play_pair_leg(const soccer::Config& cfg, soccer::u64 seed, int side, int mode,
                   std::string_view opponent) {
    // The official play.py keeps first_kick=0 in both legs and swaps the teams.
    soccer::Game game(cfg, seed, 0);
    std::array<Controller, 4> controllers{};
    std::array<std::unique_ptr<sbot::Bot>, 2> practice;
    const int other_mode = controller_mode(opponent);
    if (other_mode < 0) {
        const char* config = practice_config(opponent);
        if (!config) throw std::invalid_argument("Unknown opponent: " + std::string(opponent));
        for (auto& bot : practice) bot.reset(sbot::make_bot(config, cfg));
    }

    while (!game.over) {
        std::array<soccer::Action, 4> actions{};
        for (int seat = 0; seat < 4; ++seat) {
            const auto obs = game.observe(seat);
            const bool candidate = seat / 2 == side;
            if (candidate || other_mode >= 0) {
                actions[seat] = controllers[seat].act(obs, obs.idx, candidate ? mode : other_mode);
            } else {
                const auto a = practice[obs.idx]->act(obs);
                actions[seat] = {a.ax, a.ay, a.kx, a.ky, a.msg};
            }
        }
        game.step(actions.data());
    }
    for (int seat = 0; seat < 4; ++seat) {
        if (game.invalid[seat] != 0) throw std::runtime_error("Invalid actions from seat " + std::to_string(seat));
    }
    std::cout << seed << ',' << (side == 0 ? 'A' : 'B') << ',' << game.score[side] << ','
              << game.score[1 - side] << '\n';
}
}

int main(int argc, char** argv) {
    if (argc != 5 && argc != 6) {
        std::cerr << "Usage: scrimmage MODE OPPONENT SEED COUNT [STEPS=1200]\n"
                  << "MODE: fly|teacher|ablation (or 0|1|2)\n"
                  << "OPPONENT: baseline|midfield|sparring or a MODE\n";
        return 2;
    }
    try {
        const int mode = controller_mode(argv[1]);
        if (mode < 0) throw std::invalid_argument("Unknown candidate mode: " + std::string(argv[1]));
#ifdef COLLECT_MOTORS
        // Each stored trajectory identifies a player by team-local index 0 or 1.
        // A controller on the other team would alias those two streams.
        if (mode != 1 || !practice_config(argv[2])) {
            throw std::invalid_argument("Collect movement labels with teacher vs baseline, midfield, or sparring");
        }
#endif
        const auto first_seed = number<soccer::u64>(argv[3]);
        const int count = number<int>(argv[4]);
        if (count < 1 || first_seed > std::numeric_limits<soccer::u64>::max() - (count - 1)) {
            throw std::invalid_argument("Seed range must be nonempty and within uint64");
        }
        soccer::Config cfg;
        if (argc == 6) {
            const int steps = number<int>(argv[5]);
            if (steps < 1 || steps > cfg.steps) throw std::invalid_argument("Steps must be in [1,1200]");
            cfg.steps = steps;
        }
        std::cout << "seed,side,for,against\n";
        for (int i = 0; i < count; ++i) {
            for (int side = 0; side < 2; ++side) play_pair_leg(cfg, first_seed + i, side, mode, argv[2]);
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 2;
    }
}
