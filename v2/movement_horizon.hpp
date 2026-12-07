#include <cstdlib>
#include <cstdio>
inline int movement_validation_horizon() {
    static int value = [] { auto s=std::getenv("FLY_MOVE_HORIZON");return s?std::atoi(s):1; }();
    return value;
}
#define MOVEMENT_WAYPOINT_HORIZON movement_validation_horizon()
#define FLY_CARRIAGE_CONFIG ([]() -> const carriage::Config& { \
    static const carriage::Config cfg=[] { \
        carriage::Config a;auto v=std::getenv("FLY_CARRIAGE_CONFIG"); \
        if(v)std::sscanf(v,"%lf,%lf,%lf,%lf,%lf,%lf,%d,%d,%d", \
            &a.trigger,&a.release,&a.press,&a.shoot,&a.risk,&a.tempo,&a.style,&a.tie_start,&a.behind_start); \
        return a; }(); return cfg; }())
#define FLY_MOVE_FORMATION ([]() -> const fly_move::Formation& { \
    static const fly_move::Formation cfg=[] { \
        fly_move::Formation a;auto v=std::getenv("FLY_MOVE_FORMATION"); \
        if(v)std::sscanf(v,"%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf", \
            &a.near_depth,&a.far_depth,&a.rush,&a.lead,&a.pressure, \
            &a.goalie_threshold,&a.width,&a.advance,&a.free_role); \
        return a; }(); return cfg; }())
