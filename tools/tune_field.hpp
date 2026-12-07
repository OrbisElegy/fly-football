#include <cstdlib>
inline double tuning_parameter(const char* key,double fallback) {
    const char* raw=std::getenv(key);
    return raw ? std::atof(raw) : fallback;
}
#define FLY_FIELD_PARAMETERS {tuning_parameter("FLY_DEPTH",.41),tuning_parameter("FLY_OFFSET",-500),tuning_parameter("FLY_BIAS",1),tuning_parameter("FLY_POSSESSION",7600),tuning_parameter("FLY_REACH",485)}
