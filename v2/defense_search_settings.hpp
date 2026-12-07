#include <cstdlib>
inline double defparam(const char* s,double d) { const char* v=std::getenv(s); return v?std::atof(v):d; }
#define DEFENSE_SETTINGS {defparam("D_DEPTH",900),defparam("D_SLOPE",.18),defparam("D_CHALLENGE",1.),defparam("D_PRESS",.55),defparam("D_ADV",.45),defparam("D_AXIS",1.),int(defparam("D_HOLD",4)),int(defparam("D_SHAPE",9)),int(defparam("D_COVER",0)),int(defparam("D_FINISH",0))}
