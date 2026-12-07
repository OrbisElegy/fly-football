#define main submitted_entry
#include ENTRY_PATH
#undef main
#define LEAGUE_ENTRY_LOADED
#include "../v4/league_verify.cpp"

int main(int argc, char** argv) {
    if (argc != 3) return 2;
    const auto replay = read_replay(argv[1]);
    const int first = 2 * std::stoi(argv[2]);
    MatchPlayer team[2]{};
    int altered = 0, first_diff = -1, movement = 0, kicks = 0, messages = 0;
    for (int tick = 0; tick < 1200; ++tick) {
        for (int i = 0; i < 2; ++i) {
            const auto a = team[i].act(to_frame(replay[tick].g.observe(first + i)));
            const auto b = replay[tick].action[first + i];
            bool move = a.ax != b.ax || a.ay != b.ay;
            bool kick = a.kx != b.kx || a.ky != b.ky;
            bool msg = a.msg != b.msg;
            if (move || kick || msg) {
                if (!altered) first_diff = tick;
                ++altered;
            }
            movement += move;
            kicks += kick;
            messages += msg;
        }
    }
    std::cout << altered << ' ' << first_diff << ' ' << movement << ' ' << kicks << ' ' << messages << '\n';
}
