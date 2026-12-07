#include "soccer.hpp"
#include <algorithm>
#include <array>
#include <cmath>
// Reachability-based tactics. All four players see coordinates in their attacking frame.
#include "soccer.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

struct Body { double x,y,vx,vy; int cd; };
struct Frame { int idx,t,left,my,opp,msg; double bx,by,bvx,bvy; std::array<Body,4> p; };
struct Plan { double tx,ty; int kx,ky,msg; };

namespace field {
constexpr int horizon=48;
struct Parameters {
    double keeper_fraction=0.21, keeper_offset=-100, shooting_bias=-0.98, possession_value=4000, reach=430;
};
#ifndef FLY_FIELD_PARAMETERS
#define FLY_FIELD_PARAMETERS {}
#endif
inline const Parameters params FLY_FIELD_PARAMETERS;
struct Geometry {
    soccer::Config cfg{};
    std::array<double,horizon+1> coast{},radius{};
    Geometry() {
        double residual=1, speed=0;
        for (int t=1;t<=horizon;++t) {
            coast[t]=coast[t-1]+residual;
            residual*=0.9;
            speed=0.9*speed+39.3;
            radius[t]=radius[t-1]+speed;
        }
    }
};
inline const Geometry geo{};
struct Reach { double x,y,r2; };
using ReachTable=std::array<std::array<Reach,horizon+1>,4>;
inline ReachTable reach_table(const Frame& f) {
    ReachTable tab{};
    for (int i=0;i<4;++i) for (int t=0;t<=horizon;++t) {
        const auto& p=f.p[i];
        double r=params.reach+geo.radius[t];
        tab[i][t]={p.x+p.vx*geo.coast[t],p.y+p.vy*geo.coast[t],r*r};
    }
    return tab;
}
using Path=std::vector<soccer::BallPt>;
inline int arrival(const Path& path, const std::array<Reach,horizon+1>& reach, int earliest) {
    for (int t=earliest;t<int(path.size());++t) {
        const double dx=reach[t].x-path[t].x, dy=reach[t].y-path[t].y;
        if (dx*dx+dy*dy<=reach[t].r2) return t;
    }
    return horizon+1;
}
inline int trajectory(const Frame& f,int vx,int vy,Path& path) {
    const int goal=soccer::predict_ball(geo.cfg, int(f.bx), int(f.by),vx,vy,horizon,path);
    if (!goal && path.size()<horizon) path.resize(horizon, path.back());
    path.insert(path.begin(),{int(f.bx),int(f.by),vx,vy});
    return goal;
}
struct Option { double value=-1e10; int kx=0,ky=0; };
inline Option kick(const Frame& f,const ReachTable& tab) {
    Option best;
    const auto& me=f.p[0];
    if (me.cd || std::hypot(f.bx-me.x,f.by-me.y)>500) return best;
    Path path;
    path.reserve(horizon+1);
    auto try_kick=[&](double dx,double dy,double speed) {
        const double norm=std::hypot(dx,dy);
        if(norm<1.e-8) return;
        const int kx=int(std::lround(speed*dx/norm)), ky=int(std::lround(speed*dy/norm));
        const int goal=trajectory(f,kx,ky,path);
        const int end=int(path.size())-1;
        const int a=arrival(path,tab[0],6), b=arrival(path,tab[1],std::max(1,f.p[1].cd));
        const int us=std::min(a,b);
        const int them=std::min(arrival(path,tab[2],1),arrival(path,tab[3],1));
        const int first=std::min({us,them,end});
        const auto& q=path[first];
        const double margin=std::clamp(double(them-us),-12.,12.);
        double value=q.x*0.85-0.16*std::abs(q.y-4000)+margin*280.-first*8.;
        if (us<them) value+=params.possession_value; else if (them<us) value-=6200;
        if (goal>0) {
            const double tmargin=std::clamp(double(them-end),-20.,10.);
            const double chance=1./(1.+std::exp(-(tmargin+params.shooting_bias)*0.83));
            value=chance*(56000-end*85)+(1.-chance)*value;
        } else if (goal<0 && us>=end-1) {
            value-=65000;
        }
        // Respect bodies before the first free flight. A nearby body can immediately
        // redirect a technically valid kick, especially if the striker faces away.
        for (const auto& p:f.p) {
            double d=std::hypot(f.bx+kx-p.x-p.vx,f.by+ky-p.y-p.vy);
            if(d<447) value-=(447-d)*34.;
        }
        if(value>best.value) best={value,kx,ky};
    };
    // Sample the full aperture, plus bank shots accounting for 0.8 wall restitution.
    for(int y=3020;y<=4980;y+=140) {
        const double dx=12075.-f.bx;
        try_kick(dx,y-f.by,800);
        try_kick(dx,150-f.by-(y-150)/0.8,800);
        try_kick(dx,7850-f.by+(7850-y)/0.8,800);
    }
    for(int j=0;j<60;++j) {
        constexpr double tau=6.283185307179586;
        const double dx=std::cos(tau*j/60),dy=std::sin(tau*j/60);
        try_kick(dx,dy,800);
        try_kick(dx,dy,480);
        try_kick(dx,dy,285);
    }
    return best;
}
}

inline std::array<int,2> teacher_move(const Frame& f,const Plan& p) {
    const auto& me=f.p[0];
    double dx=p.tx-me.x-4*me.vx,dy=p.ty-me.y-4*me.vy;
    double scale=40./std::max(150.,std::hypot(dx,dy));
    return {int(std::lround(dx*scale)),int(std::lround(dy*scale))};
}

inline Plan plan(const Frame& f) {
    using namespace field;
    const auto tab=reach_table(f);
    const auto shot=kick(f,tab);
    Path path;
    trajectory(f, (shot.kx||shot.ky)?shot.kx:int(f.bvx), (shot.kx||shot.ky)?shot.ky:int(f.bvy),path);
    const auto& me=f.p[0];
    // Earliest feasible interception in the friction-shifted reachable disk.
    const int t0=arrival(path,tab[0],(shot.kx||shot.ky)?6:me.cd);
    const int t1=arrival(path,tab[1],f.p[1].cd);
    int k=std::clamp(t0,1,int(path.size())-1);
    bool chase=t0<t1 || (t0==t1 && (std::hypot(me.x-f.bx,me.y-f.by)
             + (f.idx==1 ? .01:0) < std::hypot(f.p[1].x-f.bx,f.p[1].y-f.by) + (f.idx==0 ? .01:0)));
    double x,y;
    if (chase) {
        const auto& q=path[k];
        x=q.x-(geo.coast[k]-4)*me.vx;
        y=q.y-(geo.coast[k]-4)*me.vy;
    } else {
        const int their=std::min(arrival(path,tab[2],f.p[2].cd),arrival(path,tab[3],f.p[3].cd));
        const auto& threat=path[std::min(their,int(path.size())-1)];
        const double bx=std::max(350.,double(threat.x));
        // Stand between the shooting point and the opening. Move up when the ball
        // is deep to intercept clearances before the opponent gains a second touch.
        x=std::clamp(params.keeper_fraction*bx+params.keeper_offset,480.,6800.);
        y=std::clamp(4000.+(threat.y-4000.)*x/bx,1600.,6400.);
    }
    return {x,y,shot.kx,shot.ky,chase?1:0};
}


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

// FlyWire v783. Each signed edge stores the aggregated synapse count.
#ifndef FLY_INC_
#define FLY_INC_

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace fly {

inline constexpr int kCells = 512;
inline constexpr int kSynapses = 12824;
inline constexpr float kMvPerSynapse = 0.275f;

// Out-degree per cell, in dense index order; the prefix sum is the CSR offset table.
inline constexpr std::uint16_t kOutDegree[] = {
    10, 16, 70, 70, 86, 52, 88, 37, 32, 22, 115, 92, 119, 62, 14, 12,
    14, 102, 13, 17, 12, 75, 9, 89, 102, 12, 130, 31, 20, 77, 29, 12,
    132, 66, 32, 83, 10, 53, 41, 39, 51, 14, 28, 40, 48, 4, 35, 22,
    67, 39, 60, 37, 42, 14, 14, 82, 40, 26, 90, 43, 55, 14, 26, 22,
    48, 31, 10, 22, 19, 49, 24, 35, 56, 49, 57, 42, 38, 43, 25, 28,
    22, 14, 29, 66, 14, 42, 8, 56, 76, 25, 48, 26, 55, 43, 23, 59,
    19, 26, 67, 26, 43, 30, 19, 25, 59, 39, 28, 14, 33, 30, 28, 31,
    24, 19, 20, 33, 7, 36, 65, 32, 41, 9, 19, 33, 75, 38, 26, 18,
    31, 21, 26, 25, 25, 30, 60, 23, 43, 10, 17, 46, 19, 12, 10, 28,
    6, 40, 64, 32, 32, 32, 16, 30, 28, 72, 87, 6, 11, 63, 61, 34,
    17, 13, 4, 9, 8, 42, 8, 46, 22, 31, 17, 12, 11, 56, 28, 56,
    37, 29, 36, 3, 29, 48, 9, 10, 27, 91, 13, 24, 37, 28, 26, 4,
    7, 23, 19, 39, 17, 2, 16, 30, 34, 21, 8, 8, 22, 8, 28, 15,
    43, 26, 9, 11, 36, 36, 9, 8, 37, 83, 14, 7, 8, 9, 6, 11,
    14, 22, 15, 9, 42, 12, 6, 7, 21, 12, 50, 8, 7, 74, 12, 31,
    6, 16, 7, 7, 6, 9, 88, 12, 23, 57, 0, 6, 18, 7, 17, 32,
    43, 32, 16, 4, 17, 15, 10, 26, 9, 10, 14, 8, 47, 22, 8, 26,
    4, 148, 13, 27, 8, 15, 51, 4, 10, 15, 32, 38, 21, 46, 4, 21,
    28, 8, 18, 6, 44, 16, 11, 4, 38, 40, 4, 9, 12, 13, 8, 15,
    8, 7, 14, 26, 7, 9, 27, 45, 7, 27, 27, 18, 21, 45, 10, 18,
    38, 15, 34, 6, 9, 8, 21, 20, 8, 35, 41, 7, 4, 31, 15, 8,
    4, 17, 4, 12, 11, 6, 19, 14, 8, 14, 2, 5, 10, 4, 4, 5,
    13, 49, 5, 9, 17, 20, 12, 2, 6, 18, 32, 10, 4, 26, 4, 3,
    5, 33, 12, 25, 10, 3, 3, 16, 4, 87, 23, 22, 106, 26, 3, 7,
    29, 9, 7, 3, 9, 46, 21, 41, 18, 29, 8, 23, 77, 9, 5, 16,
    32, 4, 4, 7, 12, 6, 42, 19, 19, 11, 6, 4, 6, 50, 17, 5,
    6, 21, 4, 5, 30, 27, 3, 11, 38, 6, 7, 64, 23, 3, 8, 33,
    6, 3, 6, 19, 4, 8, 6, 7, 5, 7, 18, 72, 18, 2, 4, 4,
    15, 17, 4, 11, 32, 7, 31, 4, 16, 25, 5, 5, 6, 4, 17, 4,
    21, 4, 52, 5, 5, 14, 97, 17, 35, 5, 27, 15, 10, 36, 6, 4,
    0, 3, 19, 3, 11, 22, 7, 19, 6, 12, 7, 5, 15, 16, 6, 3,
    1, 5, 17, 20, 3, 46, 16, 6, 19, 6, 18, 4, 34, 36, 5, 20,
};

// Packed synapses, six lowercase hex digits each, 12 per line.
//   digits 0-2  postsynaptic cell index, 0..511
//   digits 3-5  signed synapse count, 12-bit two's complement
// Read left to right; this is the concatenation of every entry.
inline constexpr char kPackedSynapses[] =
    "01e0a304e0010087690170051b400502a0f10ee03e06b06702d0e00410020180030b7001"
    "1580061c202904e0831f500108105c0170021d60280095c710a00102711c0c9043022173"
    "01f0ce04100404300214d00315800c18c02d1a002b1f50270c50020e20400e903f0cc042"
    "00a5100a105008705a0a70010d200308c0581000020eb00110303a10603a13c0181ae02a"
    "19e01801500616901912600117902e14e0321d80010fc03c0ba00b0cf04200600115d001"
    "14103301827211400201d00115200218102d10a01a1ab02a0d000113b0330f4001145004"
    "0500800c602a17402e0b70011c702909605216b02f07a02214f0020e30400f603c112001"
    "13003516a00a0350ac0820011240021a700105301d0f803c12b036011302109001093001"
    "08a05805707405207b06106e02e0d20d304206706a08305c06a00316d00107f05d0310b5"
    "1970011f202713303507106310403a0201f30c704304500b06c06701500118902d135034"
    "02117a0330af17100419600217d0041fd0270b500408800606506b0f503c01a00318b02d"
    "0b80470ad00319002c05107c05500111803815e03007705f0e10400980511bb00102b0ec"
    "18500205b07107605f09f00200b42a11903808f0020580730370040e004014400107c002"
    "10d0010d104216502f1fc02705d00409e00d04608a0340af12903602810c02611e05a072"
    "09c05014a0321c40291490321110020df0400a804d1160380bb04604c0841fa02709a051"
    "1af00110500111503818c00313e0020e40401170380200060c10451360340f103d04008f"
    "0390a50ed0070300bc0b204809d00309705210203b18000403b0a40730621ab001140033"
    "0a900111f00217c00606d0660f600103800111b00605607406306c01a25605407806206c"
    "0a005003200802c0e40251201da0280b900105f0021130010f303d0680010d90010b104a"
    "0af00116103008505b0da0410860020d500107805f00c4231dd02806e06615100102314f"
    "09905103e09a05e0700bd04608405b04f08116303007506011d03713f00111a037070001"
    "03d09b15401518f00415300704208e17702e1ec0031ba00a1ac00607e05d1ea004024011"
    "01c1751070110d40401e400e1ce0031ed0011bc0031e90041b902a1b30071d50011e2004"
    "03601318600309b0401320030290bc0c402306602c1f30030a20441f60081220371d7004"
    "12500e0e803f1c00041ff02303f0051f80041e70031e50040aa0011d00021570251c1006"
    "0c803d1640040c204400d42204308c14d03216700115803118c00c14b0011be003007001"
    "1d600314c0010dc00110802909105500a00f0a304f00e39c08700410c0391e6027166009"
    "0ca0430a704e0a404e11c03710000110e00212a00113c03301529d19e02b15c00116902f"
    "17900a1d802801033e0fc0030ba0461aa0011410020180090c304417200a01d241150032"
    "1210021a402b06f0030600010170031cd02911000110a03a1ab0070de0400d004213b001"
    "0f00010f40011a802b0ac04c0192640500060c604312e0010b70010132ec1bd0290e7001"
    "0bf00107a05e19300118202d1370340f600a16a0020350050f200218d00108205c124036"
    "19c00416c02f19b02c05300601101204108f1090030930011b502a18402d1550311d3028"
    "1f00270162981590311e10281b202a16f02f17f02d13803311e0370db0410142be0a604e"
    "02f0be00600119502c15f0300d60411a502b1cc02906f06606006f0172971b402a00f350"
    "12703606b0010cb04301b24e0e503f0ab04c1310350122f70410011dffd8168fd11fefd9"
    "1a2fd51cafd7015fff1f7fd9192fd41b4fff1cbfd71b8fd61defd81adfd61f4fd917efd3"
    "01edd61f1fd91e3fd8000ff50eeffe1b1fd61a3fd502afcf176fd21fbfd91c5fd7041ffd"
    "1eefd918efd41d9fd81d1fd81a6fd51d6ff7001fef126ffd0c6ffd0fbffe0c0fff01fdfb"
    "1e8fd90c3fff004ffd09affc1f5fff19efff017fff0b7fff027ff7030ff71ebfd91b6fff"
    "1effd9193fff14ffff043ff0148fce14dfff167fd11e0fd8162fd0079fa214bfce1a0ff9"
    "0b6fb91f5ffc1befd71d6ffe14cfce0c5fbc0dcfbf194fd40e2ffe091ffe1dcfd81b6fd6"
    "10cfff0cdfbe191fd41b0fd60a7ffe134fcc08efa911cfff0d2fbe08cffd100fc50ebfc2"
    "10efc7103fef12afca143fcd015ff715cfcf126fca179ffb178fd21c3fd714efff1d8ffc"
    "0ddfc00fafc41b7fd60bafff0f7fc41aafd6006ffe15dfcf018fe1114fc70c3ffc15afcf"
    "0d7fbf01dffe121fc9002ffd19afd4152fce017fff181fff110fc710affe0ecfc21abffd"
    "0d0ffd13bffd19ffd50f0fc30f4fc312cfca1a8ffc15bfcf145fcd175fd2089fa71f9fd9"
    "050ffe0c6fff0fbfc412efcb0b7fb91c7ff01d4fd81a9fd50e7fc10bffba0c0fbb07affd"
    "193fd414ffce090fab0fdfc5137ffe0f6ffe112fc716afd1035ff60e6fc10f2fc318dfd4"
    "082ff3124ffb19cfd5183fd3053f86011fec041ffa10bfc7109fc6093fac057ffc052ffd"
    "147fce061ffe02effb111fe80d3ffb067ffd083ffc06af9916dfd107fff7031ffd197fd4"
    "133ffa071ffe104ffd020ff11dbfd807bfa20a5fb2173fd2170fd10c7ffe045f7606cfed"
    "16efd1189fff135fff021ffa033ff0171fd1196fd40fffc517dfd31fdffb0b5fb8088fa6"
    "065ff90f5fff049f7901affe18bfff142fcd0b0fb6003fea17bfd20b8ffd07dfa30adfb6"
    "190ffd051ff2055f8a15effc077ffe0eafc10fefc50e1ffe098ffa1d2fd81bbfd602bffb"
    "1c8fd7185fd305bff21c9fd709ffb01ddffa119ffd08ffaa037f570e0ffb144fcd0aefb6"
    "188fd307cfa310dfc70d1ffa095fae165ffd1fcffe05df9009efb0046ffb0b4fb808bfa8"
    "034fd1129ffd028f9c13afcd146fcd160fd0026fd819dfd505affe09cffd1a1fd514affc"
    "1c4ffd149ffd111fc7004fdf0dffff0a8ffd047f770bbffd116fff04cff61fafff1affd6"
    "105fc6115fff18cfff0effc313efcd0e4ff0117ffc0c1ffc092fac0f1ffd040ff60b3fb8"
    "039ffb04df7d0edfc2030f890b2ff109dfb0097ff5080fa4180fd3048f7810ffc703bffd"
    "073ffc1abfff140ffd0a9fb3139fcd11ffc917cfd206dffd179ffe17afd20f6fff038f59"
    "11bfc9056ffb063ffe01aff70f9fc4054ff916afff062fff0befba0a0fff120fc9032f4b"
    "02cfc0198fd4025ff61dafff0b9fb905ff91113fc70f3ffe068f96094fad0d9fbf187fd3"
    "0b1ffe0affb6085ffd161ffe0daffc13dfcd05cf8f086fa60d5fbe078ffc069f9706efff"
    "151fce156fcf023ffb099ffd04af7a03effc1c6fd70cefbe05effe0bdfff074fa0084ffc"
    "0d8fbf04fffe03af5c059f8e07cfff075ffc11dff713ffcd072f9e11afff0bcfba101fc5"
    "04bf7c070f9c03cf5e128fca064f9403dff2154fcf18ffd4123fca153fcf042ff6177fef"
    "1ecfd91bafd61acfd607eff21eafd9024ec301cdb7107fc60d4fbe1e4fd91cefd71edfd9"
    "1bcfd712dfca1e9fd91b9ffe1cffd71b3fd612ffcb1d5fd81e2fd8036f56199fd4186fd3"
    "09bfb018afd3044f7508dfa9132fcb029ef60c4fbc066f951f3fd90a2fb01f6fd9122feb"
    "1bffd71d7fd8125fca0e8fe71c0fd71fffd903ff6f1f8fd91e7fd91e5fd90aafb41d0fd8"
    "157fcf1c1fd70c8fbd164fd10c2fec005b041a7fd5108fc60e9fff1e6ff4166fd10caff6"
    "006ffb141ffe172fd21cdffa0deff70acffe174fff096fff19bff51b5ff9184ff0155fff"
    "1d3ffb007ffd159fe31e1ffa17fffd138ffb0dbff4014fff1ccff80a3ff800efff0a4fec"
    "0fcffe006ffb172fff150ffc1cdfff0defff0acffa019fff1bdffb182ffc16cffc14dffc"
    "167fe41e0fe5079fbd18cffd0b6fec1f5ff61befdf1d6ffc0c5ffe0dcfe8194fdf091ffe"
    "00afec1dcfce10cffb0cdfd8191fc71b0ff80a7ffd134fc408efc40d2ff5100fc60ebff0"
    "10eff712afff143fe01aefff015ffb15cff8169ffe126fbd179ffb178fbc1c3ff514efff"
    "1d8ffc0ddfc80fafbc1b7ff00f7fcf1aafdf006ffa15dfff018fff114fdf0c3ffc15afe7"
    "0d7fe501dff7121fdd002ffe19afdb1a4ffc152ff2181ffc110fcc10affe0ecfff1abffd"
    "0d0ffe13bfff19ffe70f0fe00f4fdb12cfe41a8ffb15bfe2145feb175fe2089ffd1f9ff3"
    "050fe2174fff12efd60b7fe31a9fd30e7ff20bffff0c0fe707afff193fdc14ffda0fdfc2"
    "137fff0f6ffd112fe416afca035f9f0e6fc20f2fff18dfd5082ffe124fff19cfe9183fff"
    "053ff3041ffd10bfe5109fea093fd21b5ffa184ff3155ffc1d3fff007ffc016ffe159ffb"
    "17fffc15fff51ccffa00ffff127ffc131ff3108ff30a3ffb00effe166fec0caffd0a4fff"
    "006ffc141ffe172fec150ffe1cdffb0deffb0acffa019fff182ffc0e3ffe130fff1b5ffa"
    "184ff21d3ffb007ffd159ffb1e1ffd138ff70dbffb15fffb00fffe131ffe012fff04301e"
    "01e00214d02916700115801e1e00011f500b0070011d60101f00140c500202a132091065"
    "00a0061dc00110c04c1b201802d00316f0360a707b11c0110d200110000100800413c014"
    "11e01619e0081690151d805e0fa0010a604102f0380ba00700600501800a1140010c3031"
    "19501101d0040d60461a50261f20011a402506f03106003f0170311b402110a0080d004e"
    "1a805e15b0030ee00f06b01b0cb04101b0020e504d0500020c600b12e0040ab0591a9002"
    "0e70010c000107a00b00900119300113705b0f600100300102701808202912406805304d"
    "01101504101f184fff155ffa007ffd159ffa17fff915fffa00ffff127ff1131ffd04303b"
    "14800114d0301580180790010b60011f500303000100700a1d604014c0021eb0011f000b"
    "02a01306200109105600a0051dc00110c07b1b200c16f0070a704413400108e00111c044"
    "1000020eb00200800213c01511e00d01502019e01600100315c00116901e126004179001"
    "1d80550a607002f0220ba02200600115d0010180061140020c304e19500e01d0040d605f"
    "1c20051a50141a404006f00a08101b06000d1b400918100311000110a01c0d006e0c905c"
    "1a803c1450011750010cb03801b0041f90010e504c0c602b1d40010ab03504e0180e7001"
    "0bf0030c000107a03e009007137034038001035003027171022002082035124063099001"
    "05300301100504103f10b00114dffc167fdb158ffd1e0fe9079fe118cffd0b6fc41f5ffe"
    "1befe41d6ff5194fc10dcfd5091ff90e9fff00afe61dcff31b6fff10cffe0cdfd2191fef"
    "1b0fe90a7ff2134ff708efe20d2fb708cffe100fcc0ebfaf10efcb12afff143fd8015ff8"
    "15cfcf169fff126ffc179ffb1c3fca14efff1d8ffd0ddfe00faff80fcfff1b7fe20f7fe1"
    "1aafec006ffe114fd00c3fff15afe70d7fd101dff4121ffe002ffb19afea152fc3017ffc"
    "110ffb1abffd0d0ffc13bfff19ffd30f0fe40f4fc612cfc00c9ffd1a8ffe15bfd3145fd0"
    "175fed1f9fd7050fea0c6ffe0fbfff12efe00b7fc11d4ffe096fff04eff61a9fff0e7faa"
    "0c0fb807affd193fe814ffea0e3fff090fff0fdff2137ffa0f6ffd112fdf16afdd035fdd"
    "0f2fc018dff4082fff124ff619cfc2053fec011fff10bfd8109ff4093fd30a3fed0a4ff1"
    "08cfff006ffd172fff150ffe0defff0acffa1bdff6182ffa16cffc0f8fff026ffc05affb"
    "19dfe409cfff147ffb1a1fff14aff9061ffa02effa111ffb004fbc0dfffb047feb16dffa"
    "116fee0bbff8031ffb04cff41faffe1afffe18cffd0efff513effe071ffe117ff90e4ffb"
    "0c1ffe092ffe1dbff907bfff0f1ffe040fef0b3ffc039ffe04dfc50edfff030f65170fff"
    "0c7fff045ffb09df9e097ff3080ffc06cffe102ffc16efff180fff048ffe10fffb03bfff"
    "073ffa1abffd140ff80a9fff0fffff11ffff17cff406dff70f6ffa038ffa056ff611bfff"
    "065ffe049ffe054ffc0f9fce16afff07dffe0a0ff60beffe0adffe120ffd051fff02cfff"
    "025fe915effe113fff0f3ffe068ffc094ffd0e1ffd0b1ff40affff098fff161fff02bff5"
    "0dafeb13dfff185fff086ff905bffd078ff200cfcd069ffe00bffe08fffe06efff151ffe"
    "156fff023ffa03effc1c6fff0ceffd05efff144ffe074ff90aeffe0d8fdd04fff803afe6"
    "188fff059ff907cffc075ff011dfff0d1ffc072fff05dffc09effc0bcffc101fff08bffc"
    "129fff028fff04bffd13afff070ffa03cffc128ff2064ff7147ffd06affe031ff5133ffe"
    "071ffb020eb107bff90a5ffe173ffe017ffd007ffe045ffe021fff196ffe088fff01afdd"
    "0eaff50e1ff81d2ffa1bbff51c8ffc02fffd076fff08fffe037fbf0aeffe16ffff165fff"
    "08bff7129ffe160ffd03dfac154ffe042fbb125dfd0e8ffb177ffa03fffd029fff07effc"
    "0c8ffb0c2ffc036fe20c4ffd066f930d4fff005fb11e4ffd1cefff00dfbe1edfff018ffd"
    "043ffd148ffb14dfff0c3fff100fff149fdc1d4ff0158fff162ff212affb04cfec105ffb"
    "14bff90effff19afff13efff143fff0e4fff020fe8092ff31f5ffe0edfff017fff1d6fff"
    "13cfff080fff015ffb19effe0bfff1048fff0c0fff07afff0c5fff073fc00ecffd1abfff"
    "140fdc17cff7090ff7179fff112ffe038ffd01ae38054fff19ffff0f0fff062fff0f4fff"
    "091fff120ffd00affe0b9ff705ffff068ff8094ffd0d9ffa0b1fff0affff085fb913dffc"
    "06efff1b6ffa151fff089ffd099fff050ff90bcffb101ffe0fbff80f7fff006ff8011ff6"
    "0a7fff03cffa093fff128fff1f1ff41eeff41dfffd1f5fff18eff5168ff61a3ffa1d9ff9"
    "1feffa02afeb1e3ff9176ffb1a2ff51caffc008f30015ffe1f7ffb1d1ff8192ff81a6ff4"
    "1cbffa1b8ffa1defef1adffb1fbffc1c5ff91b1ffa1f4ff617effb148fff1f5ffe1d6ffa"
    "1ebffe1b7fff1e8ffa152fff017fff1effff04efff009f26027ff808affb05afff052fff"
    "09cffe147ffd14afff061ffe02eff0111ff70d3ff4067ff9083ff9047ffb06affc0bbfff"
    "07fff9116ffd031fef04cff7197ff613effe133ffd071ffe104fff0e4fff092ffd1dbfff"
    "07bffc0a5fff040ff10b3ffb04dffe173ffe030ffd170ffc0c7ffc045ffe09dfff097ffa"
    "080ffe06cffb16effd180ffe048ff9021ffe033fff171ffc196fff073ff7140ffa0fffff"
    "17cffc17dfff06dff00b5ffe0f6fff038ffe11bfff065ffe0f5fff049ffe01affc0f9fff"
    "054fff142fb316affd0b0fff003fe417bfff0b8ff707dffe0adfb6120ffc190ff8032ff9"
    "051ffc055fff025ff0118fff077fff0fefff068ffe094ffe187fff0e1ffd0b1ff9098ffe"
    "1bbffe02bffa13dffe185ff5086ff90d5ffd05bffb078fff09ffff00cff51ddffb00bfe1"
    "119ffd08ffd40ceffd037ffc0e0ff1144ffc074fff0aeffc0d8ffc04fffc03aff6188ffe"
    "059fff07cff2075fff11dfff10dffc0d1ff9095fe0165ffd11afff09effb0bcffd101fff"
    "0b4ffe08bffd034ffb028f9613affe070fff093ffe03cffb128fff08afff052ff1061ff8"
    "02eff0111ffd0d3ffd067fff083ffa07fffd031ff1197ff81f2ffd071fff020fff07bffd"
    "0a5fc7173ffe0edffe170ffe0c7ff6045fff16efff189ff7033ffe171fd8196fe20ffff1"
    "17dfff1fdfdc0b5ffa065ff10f5fff18bffc142fd30b0ff017bfc90b8fff0adffe190ffc"
    "051ffd0eaff70fefff0e1fff1d2fdd1bbfff02bfe8185ff405bfe3076fff00bffd119ffe"
    "08fff6037ffa0e0ffa0aeff007cff40d1fe71fcfff05dfff09eff70b4ff208bffd034ff9"
    "129ffd028fc3146ffb1d6ffc08efff10efff143ffe015fff001ff91c2ff0152fff19ffff"
    "0f0fff0c9fe210bfff194ffe081fff04effa15cffe0ddfff017fff0b7fff112fff027ff4"
    "0f2ffe18dfff1ebffe1dcfff0cdffd191fff018fd7114fff12cfff0e7ffd14ffff026fff"
    "05affc19dffc09cffc1a1ff614affb1c4fff0bbffd116ffd04cfe9197fff1affff105fff"
    "115fe618cffe13effe117fff136ffe092ffa0f1fff040fed0b3ff6039ffe04dfef0edff7"
    "030f9c09dff9097fe6080fe3102ffd048ffe03bfdb073fff140ffc11ffb517cffb06dfdf"
    "0f6fff11bfda056fff063fff01affe054fff0f9ffb16aff90beffd120fff032fff02cffc"
    "025fe6198ff71daff805fffb113fb2068ff8094ff00d9fff0b1ffb0affd5161ff8085fff"
    "13dfcd0dafff05cfad078ffe00cffd06efff156fab03efed05effa0bdfff074fff0d8fdb"
    "04ffed03afff075fff13ffe511affd09effe0bcffc101ff304bfff128fde03d001153001"
    "1b900112500208d00403f0020aa00910700100500200d0a809200405400103e013062003"
    "0ed0041c600109c0010b20011000030bd00314a00107400f08400104f001111001004002"
    "07500119800413f0010b902805f04d03b01b0f300406800807300104c0010d9002101001"
    "1ab01a1400010b10010af00117c00306d0020da00213d00105c0011af00117901a115001"
    "08600718c0140f600a0d500103800a0ef00113e0231dd0010630050e400211700301a008"
    "136001054ffe0f1fff039ffc023fff03effa0edff605effe1a1fff0bdffe09dfff084ffe"
    "097ffe149ff9004fff0dffff102ffe180fff025ff70bbffc03bff8094ffe073ff404cff6"
    "101ffe1faff9140ffd0b1fee17cfff06dffe085ffe13dffe0dafff05cffe115fff0d5ffd"
    "078fff13effb11bfff056fff01afff06effe167fff1d6fec0d2ffe143fff015ff5001ffe"
    "152ffe0c9fef0fbff80c0fff009ff5082ffe194fff01fff6134fff0ebfff1aaffd081e24"
    "04ed360bffff0e6fff022fff148fff079ffe15cfff0ddfff017ffe112fff0f2fff18dfff"
    "183fff043ffe1ebffe0cdfff018fff1efffb0e7ffd193ffe14ffff08a01505202a061005"
    "02e0050d300106701a08300a06a01016d00403100907100710401d02000f0a50040c7083"
    "04500406c00516e0011890010213030330011960030ff00117d0031fd08d0b500c065038"
    "1420070030fc0b803a0ad0831900691180010e10010980081d200402b00b1c800205b001"
    "07600100b1111190260580500370020e000814400510d00116500308b001034001129001"
    "03dffd042fff125ff61c0fff177fff09bf741fffed03fff31eaffc0c2fff066fd5005fd6"
    "0a2f7900dfa5168fff1fefff1b2fff02dff6008fe7015ffe1f7fff192fff06be6e1cbfff"
    "1b8fff1deffe1adfff17effe01efeb1f1fff000fff06ffff0eeebf1b1fff1a3fff060ffe"
    "017fec1c5ffc1eeffe18effe02ffff1a6fff08a0010b000105201517b0010370090e0002"
    "04500314400819000102e00411100216e00107c00108300206a00815e00c189001021001"
    "07700117100105d0011960010ea00207f00203100109e0010460010e100108b0031bb00d"
    "0340011970010b504607600106501313300104900400b00201a001020008026ffe040ff1"
    "0b3fff039ff803effc0edff90b2fff0befff1a1ffb074fff084ffb097ffc149ffb004ffd"
    "0dfffd059ffd0a8fff163fff075ffe025fe4072fff116fff03bff611afff0bbff9094ffe"
    "04cff7073ff00bcffc101ffe1faff6140ffa0b1fe80a9fff0afffb17cffe06dfff161fff"
    "085ff705cff8070fff13effb11bfff063ffe117fff128fff0c1ffd06effa02aff6000ffd"
    "0eeffe06bfff0a500105700200300105200b07d0010c70010370080e0001045001144003"
    "1110010d300316e00b06700207c00106a00402100107700316d00119600209e0070e1001"
    "1bb00b17d00603400102b0011970020b500e05b00314600109f00106500e071001020003"
    "18b001043fff0e4fff007ff51d6ff5062ffd11cfff08cffe11effe015fff0fcfff006ff9"
    "111fff01dfff1a5fff002fff06fffd060ffe017ffb13bfff01bffe050ff4082fff026001"
    "05a01614a0491c40061490021110030040b50df0020470010bb05511605404c0071fa007"
    "09a03610500a18c00313e0050e40051170010200020c10270920010f107104000603900c"
    "04d00109d06c10200104800103b0360730031ab00114000206d00317900103800611b004"
    "01a00f0a000b02c0010250071da0020b900105f0140f30010b101416101708500113d001"
    "08600107806400c17d06e0011b600102332603e04c05e0010740010840020d800604f005"
    "18300107504511d01b11a0020700020640010030010520091730010b80020c70010ad001"
    "03700204500414403119000306c00102e00116e00508300106a02415e0010d1001021001"
    "0330010770041710010ea00e09e00104600108b01109800117d0011bb00803400102b004"
    "1fd0010b504e06500f04900300b00110400101a00202001018b001026ffe19dff909cfff"
    "1a1ffe149ffb111fff116ffb04cffd1fafff09affe13effa0e4ff50c1ff3092fff040ffc"
    "0b3fff039ffc0edff5030fff09dffa097ffc102ff910fffe03bfdd1abffe140ffd06dffa"
    "038fff11bfff056ffc0f9ff9025ffa0b9ffe05fff0113fff068ffe0b1ff40afffc161fff"
    "13dff505cfff086fff0d5fff078fff00cffe069fff06eff5156ffe03efef0cefff084ffd"
    "04fffa059fff11dfff13fffd072fff11afff101ffe03cffd128ff108afff0a5ffe003fff"
    "052ffc17bfff037fff144fff0aeffe061fff02effd051fff067fff083fff189fff10dfff"
    "0d1fff135fff196fff09effa031ff4046fff0e1ff51d2ffb1bbffd17dfff197ffe0b5fff"
    "185fff13afff05bfff076fff065ff7071ffd00bfff104fff119ffe020fff07bfff0a5ff6"
    "003ffe052ffa17bffd170ffe037ffd0e0fff0aefff061ffe02eff6051fff067fff07cfff"
    "083fff15efff189fff10dfff033ffe165ffa07ffff09effc031fe90e1ffa0b4ffc098ffd"
    "1d2ffa1bbffe02bfe6129ffe197fff1c8fff13affe05bffd1c9ffe09ffff065ffa133fff"
    "071ffc00bffe104fff119ffd018ffe0b7fff0c3fff1f5fff16bfff1d6ffc17affd0b9ff8"
    "094ffe187ff9099fff03afc0050ffd053fff03dffe042ffe0e8fff177fff07effe01cff2"
    "1d5fff0c2fff107ff8066fff005ff61e4fef00dfc11edffe08aff1067ff506afff071ff1"
    "104fde020ffe0a5ff90edfff06cffe16effb021ff90fffeb17dffd0f5fff0b0fe20b8ff4"
    "0adff1055ffe077fff0e1ff102bfdd0e0ffe03afff07cffa0d1fbf05dff80b4ff7129ffa"
    "128fff147fff061fa902efde031fdd133fcf07bffc173ffe189ffc1fdf320b5ff9088fff"
    "18bffd190ffb098fc91c8fdf09fffe08ffff10dffd165ff308bff21a1ffe083ff9197ff7"
    "1f2fed065fdb049fe917bff707dffc15efff1bbffb185ffc119fec146ffb052fd616dffb"
    "07fffd1dbff9170ffe0c7ff8045ff5135fcc033fff171feb196ff70eaff905bfd200bff2"
    "058ffd144ff70aeffe1fcffe09efb613aff909cfff14afff111ffc047fff04cff81faff9"
    "115fea18cfff13effc0e4fff092ff90f1fff04dfff0edffd1d6fe509dfff10fffc03bfff"
    "140fe3025ffd198fff0b9fde05ffff068ffd094ffb0afffc161fff085fff05cfff086ffe"
    "00cffa023fe205efff084ffd0d8ffe04ffff03aff0188fff11dffe128ffd02600105a002"
    "15600102300103e00e0ed00107400308400103200309700111100210200104800613f00f"
    "0b900103b00f0730010d900113d00510500911500103800103c00500c0020e400101a001"
    "19dfff0e4ff40c1ffe0f1ffe040ffd039fef0edff106cfff021ffc06dffa056ffe0adfd4"
    "120fff055fff0e1fff161ffd05cfff078ffd156fff023fad084ff507cffc13fff90d1ffd"
    "072ffd0b4ffe04bfff128feb061ffb0bbffe1fafff105fff133ff9092fff173fe1102ffe"
    "0b5fff0b9ff60b1ffd098ff913dff8086fff09fffa00cfff08ffe5037ffe04fffa095ff0"
    "09cff91a1ff3111fff004fff047ffb116ff9197fff1f2fff0efff409dfed097ffa073ffe"
    "1abfff065fff068fff1bbfff185fed1c9fff050fff09afff115fca1dbffd045ffe135ff7"
    "03bfff17cf020f6ffe038fff01affe054fd9025fff1dafff05ffd80d9ffe085fff05bffe"
    "06effe099fff05efc0144fff09efe40bcfff09c0011c40010040010df0010a8001047001"
    "04c00209a00111500113e00e1170010f10010ed00509d0011800010730030a900117c003"
    "06300501a0300540030320010b900105f0171130050680010d90070b10060af006161002"
    "08500113d00105c0010860020d500207800106e00102300105e002074001059001163001"
    "03c00105aff719dff614afff111fff004ffe0bbffd04cffe1faffe115fff0effff13eff8"
    "0e4ff60c1ffe092ffe0f1ffd040ffe039ff90edffe0b2fff09dfff097ff9102ffe048fff"
    "03bfef1abffe139fff17cfff06dffc179fff038ffe11bffe056ffc01affe054ffe0f9ff9"
    "0a0ffd120fff032ffe025fff0b9ffe05ffea0b1ffc0affff161ffc086ffe0d5ffe06effe"
    "156ffc03efed04fffa03afff163fff075ff4072fff128ffc042fd5125f8b029fd5157ff7"
    "024f8c01cffa0c8fff0c2fff107ffe036fdf0c4fff005fdb1cefff00dff8092002026001"
    "05a0010ed00905e0010a800207500104800205f0090bb00211300a07300704c0020d9008"
    "1010010b10100af00813d0061050011150010d500113e00703c00111700101a02d136001"
    "122f5212dffc153ffe1b9ff80e8fbc177fb8044fe808dfff1fff9a0aafff024ffb12ffda"
    "0c8fe21e2fff107fff036fff0d4fd6199fff005ffb1a7ff21e4fff00de1b092002151001"
    "0230010b300109900103e00a0620010ed0031a10020bd0010740100970010d800104f001"
    "0df00103a00102c00107500104800119800a13f0011da0010b900105f01003b00b116002"
    "0f300306800104c0011ab0030af00117c00209a0011af00117900818c0010f6004038003"
    "11b00113e01f00c0040560010e400211700112800101a0010c1001136001043ffd01efe6"
    "007ff11d6ff806cff802affc0e9fff000fff10cfff0a7fff11cfff008ffd015fff001fff"
    "1d8fff0a6ffe02fffb076ffd006ffc111fff1a5ffc06fffd060ffc017ff9050ff6174ffe"
    "0abffd07afff082ffd124fff099fff03dfc8125f96029fe2157ffc024fa801cff7107ffd"
    "036fe0005fe100dff2007ff91d6ff906cfff091fff00afff11cffd10efff1aefff015ff9"
    "02fffd076ffe0fcfff006ffa111fff1a5ffe06fffe060ffe017ffc145fff050ff5057fff"
    "082ffe1f60121530011c002118a00108d00103f0151e701e1e500b1ba0151ac0100aa001"
    "1d00151b301612f0011c100c1e201418600e1f300300d02a08afff052ff3061ffa02effa"
    "083fff16dffe031fff071ff9104ff9020fff1dbffe0a5fff0c7fff06cffd021fff171fff"
    "196ffb0fffff1fdffc0b5ff2065ff70f5ffc049fff142fff0b0fff003ffc0b8ffe07dfff"
    "0adffd190fff051ffe055ffe0e1fff098fff1d2ffe1bbff502bff6185ffe05bffa058ffe"
    "037ffd144ff9188ffe0d1ffe165ffa05dfff09effc08bfff028fff0a5ffe0b0ffe052ff9"
    "1a1fff045ffe118fff095fff021ffd033ffe165fff16dfff05dfff07ffff09effe031ffc"
    "0e1fff0b4fff197fff1f2fff05bfff065ffb133fff119fff18bfff09200419d001156006"
    "04a00104d0050ed0110ce0010be0010d80010a801716300d18000d07500111d00e0b9021"
    "1130060f30010680020730031010010b10010a90020af00111f00217c00313d0091af007"
    "10502404b0010860020d500903c01100c0230e400101a003026fff19dff609cffd1a1fff"
    "14afff149fff004fff116fff0bbfff04cffa1fafff105fff13effe0e4ff70c1ffb092fff"
    "0f1ffc040ffb0b3fff039ffc0edfff030fff097ffd080fff10ffff03bfdf1abfff140ffe"
    "11ffff0f6ffe038fff11bffb056ffb01affe0f9ff80a0fff025ffb0b9fff05ffee0b1ffa"
    "0affff161ffe085ffe13dffe05cfff086ffc06effc023ffe03efeb04fffc059fff075ff7"
    "11dffe13ffff03cffe128ffd052ff1061ffd02effc083fff06afff07ffff031ffd133fff"
    "071ff5104ff9020fff0a5ff50c7ffd045fff06cff0171fff196ff81fdff50b5ff7065ff3"
    "0f5ffe0b0fff003ffd17bffe07dfff0adffe051ffb055ffe0e1ff9098ffa1bbffc02bffc"
    "1c8fff185ffd05bffb00bfff08ffff058ff5037fff144ff60aefff03afff07cfff0d1ffb"
    "095fff165ffb09eff90b4ffe034fff026fff05affd19dffb09cffe111ffd04cffe1fafff"
    "1affff18cfff13effc117fff0c1fff040fff0b3ffe039ffb04dffd0edff909dfed097ff9"
    "080fff048fff03bffd140ffc17cffb06dffa11bffc0f9ff8054fff16afff0befff0adffb"
    "02cffc025ffc0b9ffc113fff0d9fff161ffd13dfff00cffe069fff151fff156fff023fff"
    "0ceff405effe0bdfff084ffd04fffc03affe07cffe075ff7072fff101ffd04bffe093fff"
    "03cfff064fff0920040f900102601415600d0b30010ed0010be00305e001074002032004"
    "0d80041020010a800d16300202c00f07500104800b13f0321da00207200305f00210f001"
    "11600111301e0680010940010d90010a90030af01b11f01717c00513d00d05c02310501c"
    "08601707000603c00200c0370690010630040e400112800109201416a00503e017100004"
    "14a00109d00307400c03200511100103a00407500104800319800502500111d0020b9019"
    "05f06503b0100680151ab01514000417c00113d0011af00117901510500108601418c014"
    "0f601603801807800113e01f09300100c0010e400101a01d1280020200030f9001026001"
    "15600404a0010ed00f0ce0020320010d80031110011020020a8003180003047004048001"
    "11d00b13f0020b900a11300c0f30020680010730021ab0010a90010af02a17c00511f00c"
    "16100108500513d01c05c00b1af00110501e1150010860060d500803800107800113e002"
    "03c01100c01306900201a00c0640011d6ffe1ebff8194fff0dcfff0d2fff0ebffd10efff"
    "001ffb15cffd126fff018ffc114fff081ffa017fff19ffff12cffd0c9fa615bffe0b7fff"
    "0e7ffe0fdfff112ffe027d00022fc719cfff0f100119d00102300403e0070ed0010be007"
    "05e00903200409700203a00213f01603b0060680010d90031ab0011fa0020b10010af001"
    "1790021050011150010860010f600207000900c00203c0010e400101a003018fff12efff"
    "14dfff1a0fff002fff0e4fff1d6ffa17aff9130fff035ffe062ffc120ffd0b9ffe094ffa"
    "187ffa099ffa04affe03affd053ffd0bcff9101ff9011fff17000209c0050ad00102e001"
    "11800113500107f00509e0021fd0011850020560030f50020e400102000102e001083001"
    "06a0010310011970020200270a500c0210011960031fd0010b500206500f0b0001118001"
    "0770010fe0010e100802b0021c800100b00111900103700814400507c0011650021fc001"
    "09e00404600113a001043ffd148fff14dfff1e0ffd079ffe18cfd31a0ffc1f5ff61beffd"
    "14cfff0c5fff0ccffe00afda1dcffd0a1ffe087fff10cfff191ffc1b0ffe0a7fff134ffe"
    "08cffd100fef103ffc12afff015fee19efff179fc514effe0fafff0fcffe0cffff1aafff"
    "006ffe15dffe141ffe018fdc0c3fff01dfec002fe6152ffe110fff1abfd613bffe19ffff"
    "1a8fff175ffc050fd40c6fff174fff1c7ffc16bfff193ffd14fffc0e3ffe137fff0f6fbd"
    "112fff16afe4035ff418dffe082ffd0f8ffc011fe1109fed093fdf03e00106200109c002"
    "05e0010bd00108000106c00100400107f00503b00111500113e0010e40010c1001142004"
    "0a503317b00f0b80011700010370010ad00204500c06c00118800111800110d002095001"
    "03300c0770061710021fc00405d00707f0011960190ea00209e00a04600508b0041d200e"
    "1bb0010340061970021fd0010b50031c802318500113a00105b0011c9002146001065001"
    "04901000b04a11900116000708f0010b300209c00209d0030040010a800118700100c001"
    "12800108afff052ffd061ff502efed111fff067ffa083fff06affa16dffe07fffd031ffb"
    "197ffe1f2fff133ff9071ff5104ff71dbffe0c7ffe045fff135fe0171fff196ffb0ffffd"
    "065ffe049fff18bfff17bffe0b8ffc051fff118ff715efff0eaffc0e1ffe098ffb1d2fff"
    "1bbffc02bff31c8ffd185ffc05bfef076ff800bffd119ffe0e0ffd144ff90aeffe07cfff"
    "0d1ffb095fff165ff91fcfff09eff8046ffe0b4fff08bffa034fff08a00206700206a045"
    "0710081040020200020a501216e0020210030ff00217d0040f50020b00010b80010ad01e"
    "0550011180010e100302b00107c0020d101505d00112902c06101102e00103100507b001"
    "17300601500118902d1fd0030b500608800218b02f14200105100209800107600509f001"
    "03700310d01809500116500208b00311100c19700106500504903f17b0051d20041bb001"
    "18500202803814601a05200316d00107f00f1db01c0c7001045004135003033002171001"
    "19602f0030650fe01005b00100b00a1440070ae0011880011fc00109e068046002034001"
    "13a0090f900119d0010b30010ed02309c0010ce0020be00103200106e00104700111d001"
    "13f00210f0010730020d90080b100113900111f00208500105c00a17a00107000100c001"
    "06900101a0040f900102600415600102301303900109900403e0040620010ed00305e003"
    "0a00020bd0010740011c40010840021490011110101020040a800516300f02c00206e001"
    "18000207500211d00d1da0010b900105f0030bb00103b0030f30010680010730050d9014"
    "1870010b10010af00117c0140da00105c00111500108600103800100c00403c00201a023"
    "1170010c10050570071730010c70010370070ad0020e000104500114400202e0020d3001"
    "16e0050210010770041710011fc00409e0051bb01e02b0011290021fd0021c8001076009"
    "06500404900107100200b001026ffe05afe914aff2004fff0a8ffe047fff116ff30bbfed"
    "04cffe1faffb09affd1affff115fd90c1ffe092fff0f1ffe040ffd039fd50edffc0b2ffe"
    "09dffb097ffd102ff903bffb06dfff179fff0f6fff038ffe0f9fff062fff0a0fff02cffb"
    "198ffe025ffc1dafff05ffc90d9fff0b1fff0affff161fe813dffe086ffe078ff600cffe"
    "023fc403effa05effe074ff6084fd604fff8163ffd075fe611dfea11afff04bfff052ff4"
    "061ffc02eff6067fff083fff06affe16dffb07ffff031ffd133ffc071ffc104ffe020ffe"
    "1dbffe06cfed021ffa033fff196ffc0b5ff3065ff60f5ffe049ffe01afff18bfff0b0fff"
    "003ffe0b8ffd0adffe051ffe15efff0e1ffd098ffc1bbff502bfff185fff05bffc00bffe"
    "144ffa07cfff0d1fff165ffe09effa028fff09c00111100109a0011af0011150010ef002"
    "13e0010920080b300109d0011800010a900111f00103800205400119800405f019068002"
    "0d90020b100104a00207400904f00119d0011a102614a0011110090df0010a80010bb001"
    "04c0011fa0011af00110500211507818c00a0ef00213e0050200010c100209204f040001"
    "09d03209700118000304800210f00103b0031ab00514000317c00706d0011790080f6007"
    "03801001a0010620010a000c03200119801b0250021130010f30010680450d90090af002"
    "16100105c0020860020d500402300105e00107401008400105900a16300b07c001075001"
    "11d03d13f00207000c03c001007ffa1d6ff81aeffe015ffb0a6fff02fffc0cfffe006ff4"
    "111fff01dffd1a5ffe06fffe017ffd050ff60b7fff0abfff130fff082fff041ffb0a5001"
    "0030010520080370050ad0010e000104500406c00116e00107c00108300206a00110d002"
    "0d100102100105d0031960010310021bb0070b50031c80061850011f2001065002049002"
    "00b002026fff05affd19dff81a1ffd14affe149fef111ffc0a8ff7116fff04cffc1faff2"
    "105ffa115ff818cfff13eff80c1fef092ffb0f1ffc040fef039ffc0edffe097fef080ffe"
    "102ffd180fee048fff03bffe073fe7140ffc11fffa17cff706dffc179fff038ffb054ffd"
    "0f9ffa032fff02cfff025ffc113ffc0f3ffe068ffe0b1ffb0afffc161fff085fec13dfff"
    "086fff078ffe00cff906effe156ffb099fff03effd1c6ffd05efc70bdfff084ffd04fff9"
    "03aff2163ff6075ff813ffdd11afff101ffc03cffd064fff1a1fff1c4ffd111fff105ffd"
    "115fd90effff0c1fff0edff9102fff06dfff11bfff062ffe025fff1dafff0b9ffe0b1ffe"
    "0daffe00cffe023ffe099ffd03efff0cefff05efff074fff163ffd13fffe0920010f9001"
    "02601219d00115100115601004a0010ed0010ce0030b200205e0010be00309d0010bd001"
    "07400103201f0d80030590010a800102c00904800b13f01a07200e05f00110f002116001"
    "1130081010010af02d11f00e17c00213d01c05c04317900110501208600a0f60010d5001"
    "07000400c04803c0070630010e40010670010830010310011970011330010200150a5003"
    "16e0011350010330011960030b500304900117b0010b80020510010770010ea0010e1009"
    "09800100b0011190020370071440010ae0011fc00105d00109e00804600108b002154fa1"
    "125fee177fff09bfdb1ffffe03fffe029fed1eafff157f9a024ffa01cfff107ff8036ffb"
    "0c4fff005fdd0a2fde1cefff00def51bcfff08a0020a50010030010520020b8003037020"
    "0e000202e00211100208300311800a02100a1650021960030e100108b0021d20011bb001"
    "1fd0011f200306500500b00207100110400102002919dffa100fff14afed149fee111fff"
    "116fe304cff3105ffd115ffa18cffe13effe0e4ffe0c1ffd092ff6040fff0edffa170fff"
    "09dfce097fff102ffe180fff03bff5140fe80a9fff11fff90f6ffd038fc401affe0f9ff5"
    "062ffb032ffc025fff0b9ff105ffff113ff20d9fff0afffe161ffe085ffc13dffd086ff5"
    "0d5fff078fe200cfa306efff156ffb023fcf099ffb03eff90ceffd05eff6074fff0d8fff"
    "04ffff03afe3059ffa163fff09effe070ff80f90010260171510031560040ed0031c6001"
    "0ce0010be00109d0010bd00203200e0d80030a800102c00a04800e11d00113f013072006"
    "05f00111a0011130200680010940010af02a13900111f01817c00413d01405c03b1af001"
    "10501408602307000103c00d00c03b06300201a003064001136001111ff9031ffa1f2fe5"
    "104fff020fff1d6ff6045ff506cffc16efff021fe510fffd0fffff1fdffd0b5fff01affd"
    "0adfff0eaffc098fff1d2fff1bbfff02bfff00bffe037ffe144ffc188fff07cfe909effd"
    "08bff918effb168ffd1a3ffb1d9ffb1feff902ad4d000ffd02dff71caffb015fff192ffa"
    "0eeffd1cbffb1f4ffb057fff09cff9061ffe111ff307fff4133ff7020ffe07bffc173fff"
    "0c7ff8135ffe0ffffb1fdff8088fff0f5ffa01affe054ffb003ff70adfff190ffe051ff9"
    "098fff1c9ffb00bfd1144fff0aeffe07cffa0d1fff09efff0b4ffe08bffe034fff160ffd"
    "0540010400010230050b300109900103e0050ed0040be0040a000205e003074004084002"
    "03200200400104800113f00705f00203b00411300307300104c0010d90011fa00313d004"
    "04b00107000707800113e0020630021170030f100102600103e00505e0031a1001084001"
    "0040011020010480020bb00203b00211a0011130010730020d90011fa0020b10010af001"
    "17c00116100110500111501a0860020d500303800203c0010630010c1002043ffe0e4ffc"
    "1f5fff007ffe1d6fef06cfe017affb087fff11cffe11efff015fff187ffc0a6fff02fffe"
    "076ffc006ff8141fff15afff01dfff1a5fff017ffc1c9ffc01bfff019fff0e5fff050ff1"
    "057ffe096fff082ffa099ffd041ffe19d0031510010230010b300104a0020ed0120be002"
    "09d0020590031da0051130010730010d900310100211f00217c00308500105c0031af001"
    "0ef00103c00112800101a0030c10010520021470010c700103700806100106a001095001"
    "13500416d00805d00209e00102b0011c80021f200905b00110400116000308f00118b001"
    "026fff19dffe149fff18cff70efff610fffe1abffc179ff70f6ff0038ff5032ffe0b9ffe"
    "085ffc078ffe00cff406effe023fff1c6ffc0ceffe074ffe05a00114900116d005105001"
    "18c00213e00809200103900104500210200118000104800d03b0021ab00114000117c002"
    "1790010f600101a0150680030e10010b10030850010da00105c0010d500506e00203e003"
    "1c600105e00113f00105d00603c01d1f200416e00d1350010b00010250010d9001037003"
    "05a00102301c0390010990010620021c60010ce0010bd0010740011490011110040df007"
    "1020020a800216300f02500111d0191da00205f00211600103b0010f30010d90111ab001"
    "0b10030af00111f00117c00613d0060da0011150010ef00300c00211700101a0110c1006"
    "057ffe052ffd061ffc02eff0111ffe067ffb083ffb06affc16dffd07fffe031ffb197ffe"
    "1f2ffe133fff071ff8104ff0020fff1dbffb0a5ffd173fff045ffe06cfff16effc135fd5"
    "021ffe171ffa196ffa0ffffe0b5fff065ffb049ffb18bfff0b0fff17bff70b8fff07dfff"
    "0adffe118ff80eaffe0e1ffb098fff1d2ffd1bbff802bff81c8ffe185ffa05bff809ffff"
    "00bffb058ffe037fff0e0fff144ff00aefff07cffd0d1ffa095fff165ffc1fcfff05dffd"
    "09eff5046ffc0b4fff034fff028fff08afff057ffe052fff061ffd02efff07fffe197fff"
    "1f2fd1020ffe0a5fff173ffb16effe135ffe171fff17dfff1fdffe088ffb0f5fff0b0ffe"
    "051ffe15effd0eafff1d2fff02bfff05bfff00bffe037fff0e0ffb0d1fff1fcffe09eff6"
    "034fff04000102301405e00614a0010320051110010040011020020a8006163004047004"
    "04800602500111d0080b90010bb00f1160010f30051ab0021fa0031400010b10010a9001"
    "0af01717c02708500113d01605c01117900310501208601818c00a0f600d13e00403c001"
    "00c00806300311700301a0020c100706e001018fff035fff1c7fff053fff10afff121ffe"
    "0a1fff08efff1a4ffe018ff7114fff0ebff801dfff18cffe002ffa0b6fff1d6fff015ffe"
    "194fff0d0fff035ffd091fff082fff10cfff053ff8006ffc011ffc041fff0a50020b0001"
    "0520021470030370020ad0011440020ae00106100102e00103a00107c00109500216d002"
    "09e0010e10060b40020ff0021d20041bb00702b00212900119700418500713a002088001"
    "05b0011c900107600114600209f00100b00102000b052ffe09cfff1a1fff061ffd02effe"
    "111fff067fff047fe606afff07fff01afff71f2fcd0effdc13efff133ffc0e4fff020fff"
    "1dbfff07bfff039fee04dfe3173ffd0edff20c7ffe045ffc09dfdf06cfec135fee021fc6"
    "196ffe0a9fff17cf9a0b5fdb179fff088fff065ffb01affd054fff0adffc190fff051ff7"
    "05fffd0eafff0e1ffc098ffa1bbfff1c8fff185ff205bffe1c9ffd09ffff1ddffd00bfff"
    "119fff08ffff023fff1c6ffa05eff0037ffc0e0ffe144fff084ff904fff803afff11dffe"
    "0d1ffc095fff072ffa165ffd09eff70b4ffd08bffd129ffe04bffc128ff31420030a502c"
    "17b0141700020ad0020450120ae00106100105100116e001055006118003095002033003"
    "07700405d00e19601b0ea00107f0010fe00209e0030310010460011d201817d001034003"
    "02b0021fd0040b50011c800713a0011c900114600309f00204901c00b03b16000708f002"
    "03dfff154ff31f6ffe18ffff1d7fff125ff61ecfff1f8fff1e7ffd1e5fff1baffd029ff9"
    "1b3ffe024fbb01cfff1c1fff0c8ffd164fff0c2fda107fc0036fe20d4fff186fff005fdd"
    "00dfed1bcfff05400614200100300109c0020ae00106100106c001051001135003196001"
    "09e0010e10011850011f20030760010f500100b0010200010540051510010b300d04a00b"
    "0ed00109c00a0be0011a100109d0010bd00107400111100303a0011630011da00411a001"
    "1130010d90140b100113900417c00219700117a00103800d0ef00311b01405600d0e4010"
    "01a0030640011360011befff1d6ffa1ebfff0dcfff0cdfff1b0fff134fff001ffe0ddffd"
    "1b7fff1e8ff415afff1c2fff19afff017ffe0f0fff0c9fc404effb193fff027d28022feb"
    "043ffe148fff158fff007ffd1d6ffb0e2fff00afff191fff100fff106fff12afff015ffb"
    "169fff1d8fff02fffe076fff006ffe111fff1a5ffe06fffe017ffc01bfff050ff416afff"
    "124fff041ff908a0030a50010520030c700103701f0e00041440020d300116e001118008"
    "0210191650011960010460010e10011d20011970010b50011f200407600107100100b001"
    "1040041190030200240920010f100103e00405e0030a000109d002032002102001048002"
    "13f01005f00303b00a0680010d900117c00908500105c00210500c0d500200c00313e001"
    "03c0010e40011280010c100319d0011000011490011110010bb002116001105006115005"
    "13e0060920090ed00410200218000804800e07300114000117c00403800101a0040f9001"
    "16a0040680030b10020d501f03e00105e00207200710100109300103c019026fff19dffc"
    "09cffd1a1ffe149ffc111fff004ffd047fff116ffd04cff3105fff18cffe13eff60e4fff"
    "0c1ff10f1ffe040ffb039ffe0edfef09dfff097ffc102fe5048fff03bfe3073fff1abfff"
    "140ff617cfff11fffd06dff9038ff4056fff01afff0f9ffd120fff032fff025ff405fff4"
    "113ff90f3fff094fff0b1ff90afffd13dff005cff500cffc06efe9156ffe023ffe03eff2"
    "0cefff05efff084ffd0d8fff04fffb13fffe072fff101ffe03cfff128ff8018fff150ff2"
    "013ff11bdffe002fff152ffe1d6ffd182ffa0e3fff13bffe19ffff14efff1d8ffb010fe2"
    "0acff90a3fff124ffd00efff19cfff019ff00fcfff011fff0a7fff052ffd147fff061ffd"
    "02effc111ffe083ffc031fff020ffe07bfff173ffa170ffc045fff021fff033ffe10ffff"
    "171ffb0ffff917dfff065fff0f5fff142fff0b0ffe0b8ffd07dfff0adff10fefff098fff"
    "02bffe1c8ffe185ffe05bff81c9ffe00bfff037ffd0e0ffe144ffe0aeffd07cfff0d1ff8"
    "05dffe09effa0b4ff9146ffe043fff0b7fff09affb1c2ffe1a9fff015fff10afff18dfff"
    "15dfff11cfff0570030df0060d300206700108300216d0011f20011350010a00050f3001"
    "0e10011850010760041190010370161a70011fc001057fff052ff8147fff111ffe083ffe"
    "06afd7031ffa1f2ff8071fff020fff0a5ffc0edffd0c7fe9045fff06cffe021fba135ff6"
    "196ffd0fffff17dffc1fdfcb0b5ffe065ffd049fff01afff17bff507dfff0adfbd190fec"
    "118fff0eaff41bbffd1c8ffd076ffd1ddffc00bfd3037ffb144ffe0aeffb07cfec10dffc"
    "0d1fff05dffe09eff1129fff13afff0ebffb150ffc1bdfc2152fff0e7ffe1d6ffd182ffc"
    "091ffe010fee0acffe0f2ffd0a3ff8082fff124ff919cfff10cff7019fae16cfe60a4fee"
    "123fee024ff31ceff81edffc1bcfff12dfef12fff81bfffd03fff80aaffe1a7ff200dfce"
    "1a9fff0d0fff018fff027fff0c3fff00afff10aff4011ffe0fdfff11cfff1420060a5019"
    "17b00d04500702e0010d300105500111800106a00115e00410d00109500516d00a1fc001"
    "05d00c19603203100109e0090e10020b40011d200b1fd0071c80261dd002049004071002"
    "00b00602000f004fff09affe015fff027fff0bafff041fff018fed043ffd0b7fe1114ff6"
    "100ff80ebff81d4fff01dfff162fee18cfe3002fff0b6ff41f5ffa0e7ff8015ffe0bfffd"
    "0c0ffd07affe15cffe10afff194fd9179ffe112fff1c3fee035ffd12cfe315bff500affe"
    "145ff319cffc10cffe1f9ff90cdffd050fd5053ffa0bafff0fbff11aafff006ff5011ff7"
    "19dff21a1fff14aff1149fef111ffe116fe404cff7115ff518cffe13effe0e4ffa020ffd"
    "0c1ffe0f1fff039fff0edff609dfc5080fff102fff10fffe03bffd073fff1abfff140fe4"
    "11fff3179ffe17afff0f6ffd038fd6063fff01affd0f9ff116afff062ffe0beffc032ffd"
    "025ffd198fff0b9fe905fffc113fef068ff80d9ffe161fff085ff413dffe05cfff086ff6"
    "078ff600cfce06efff156ff6023fb0099ff903effd0cefff05eff30d8fff03afe6059ff7"
    "11dffe13ffff072ffe070ffd100fff149fff111fff047fff0effff0e4ffc020fff1d6fff"
    "09dff6080ffe179fff17afff01aff80f9fff062fff120ff500affe0b9ffc094ff8187ffd"
    "085ffc086fff175fff04affb1b7fff03afe607cfff072fe6053ffe0bcff8101ffa070fff"
    "1000011a10071110031050010ef0020e400304000403900204800107300113900117c003"
    "17900117a0030f900316a0011870080b100108500100c00215100215600104a00a0d8001"
    "03a00407c0010750010bc0021010020b400103c0011280071420060a500805200117b00e"
    "17300107d00103700204500306a00111800416d0141fc00405d00519601509e01e046001"
    "0e100308b0031d20031970011fd0011c802407600109f0010650011dd00604900200b014"
    "10400111900108f004020008130fff1e6fff1d6fff0e9ffe0c3ffa0ccffe19efff00afff"
    "013ffe0c0fff19bffd1cdffd053fff011fff0a7fff00eff30f100105a00319d001040001"
    "02300109900303e0040620040ed0011a100207400d08000111100119800202500213f01b"
    "0b900105f00103b0011130020f300106800104c0011010021ab00105c00111500113e008"
    "11b0011170020a500105200817b0010b800103700919000206100106c00316e002067002"
    "0830010d10020950010210021fc00105d0061960011fd0010b50011c80141f2004076001"
    "06500213300204900400b001119001020001026fff05afff19dff81a1fff149ff6111ffd"
    "004fff0a8ffc116fff0bbffe04cffe1faff809affd105ffd18cfff13effa0e4ffe0c1fe4"
    "092ffb0f1ffc040ff2039ff80edffe09dffe097ffa080fff102ffb180ff203bffd073ff9"
    "140fff11ffec06dff517cff8038ffc11bfff01affe0f9fec054ffc062ffe0a0fff0befff"
    "032ffb02cfff025ffd0b9ffd05ffff113ff7068ffa0d9ffd0b1ffc0afffd085fed086ffd"
    "0d5ff900cfff06eff9151fff156ffe023fff03effc05ef8f084ffe04fffc03aff8163ff2"
    "075ffe13fff8072fff101ffe03cffe128ffe02600105a00114800109c00b1c402c149001"
    "1110260040480470010bb00112a00204c0031af00110500118c00114b0010ef00913e014"
    "0e400102000213601e0920020f10020400020b300403900304d0010ed06c03002c0b2004"
    "09d02f0970070bf00104800303b0011ab0010a900113900d11f00617c00106d017090003"
    "0f600103808205600106300101a0170f90010540060be0030320321da01a0b900505f009"
    "1130130680010d90021870030b10090af01d16100108500113d02405c00c08607c078001"
    "00c00306e0021b600115100802300809900104a00603e00105e00108400304f01103a002"
    "05902307500311a0290bc0010fb00104b00107001403c00112800103fffe029ffa066fff"
    "005fef0a2fc900dfee05400b05e00206c0010510021da00107f00113e0050560010f5001"
    "0e400301a00202601019d00109c0011000011c40040a800404700104c0031050010ef008"
    "13e0010e40010c105b13600303900c04d0180ed0020b200608000410f00103b002073001"
    "14000213900117c00103800211b00601a0040620010be00f03200102c02c0250021da007"
    "0b900c05f0030680020940010b10030af00400c00106900306e00115600102300703e001"
    "0ce00605e0010840040d801204f00803a01016300607c00e07500311d00413f007072002"
    "11a00304b00607000212800106400905200414700106100902e00d11100108300106a00a"
    "07f0041970011150051f201110400202000113600217302004500806c00116e002189005"
    "13500202100e03300119600217d0010880250380040650050f500204900b18b004003001"
    "0ad0020510050550041180010770010fe0010d90050e10050af0010980021bb00b02b004"
    "05b00a1c900200b00105800102300b05e00103700b14400603a00e07c03310d0030d1018"
    "1650011fc00111a00904600112900613a0041420030a501c17b01707d0020370040ad003"
    "0450070ae00103a0010550011180040d100109500103300b07700d1fc00219601205d005"
    "0ea0070fe00109e0080460060b40011d200103400102b0020b50051c80231850031f2001"
    "14600104900800b03216000308a0020df0120a80010b20011020010f600101a001062005"
    "02500105f0010d90030b100116100106e00102300109900108400112efff1d6fff0e9fff"
    "103fff013ffc19bffb1cdfff0c5fff0fafff011fff15dfff1a4fff00efee09bfce029ffc"
    "005ff300dfe71bdffe182fff010ffc0acffc019ff10fcfff0f8fff006ffe0a4ffd08cfff"
    "1bdffe010ff40ccfff0a3fff019ff90f8fff006ffb052ffb061ff602effd067fd1083fe0"
    "06afff031ffe1f2fef133fd5104ffc020ffd170fff0c7ff916eff9189fff135ffb021fba"
    "033fff1fdfff0b5fcb065ffd142fff003fff17bfff0b8ffa0adfff190ff00eaffe0e1fff"
    "098fcf1d2fff1bbfff1c8ffe05bfff076fff09ffff00bfff119fed037ffc165ffd08bfff"
    "034ffd0d6fff0abffe06ffff017ffb007ffe1f0fff015ffe01bfff018ffa043fff0b7fff"
    "100fe01d4fee01dffe162ffc18cff014bfff002ffd143ffe1f5fff017fff13cffc015ffb"
    "0bfffc0c0ffe15cff2194ff90dcffd14fffa179ff70f6ffd112ff01c3ff816afef035ff3"
    "0f0ff9091ffd0ddff915bff500affc0f2ffb1dcfff145fd719cffe1f9fff0cdfd6050fd0"
    "0bafff0fbffc1aafeb006ff9011ff808effd093ffa03eff4062fff0edffe05effe1a1fff"
    "1c4fff04ffff180ffd116fff03bff4073fff0d9fff101fff1abfff140ffe0b1fff0affff"
    "17cffe161fff115fff0d5ffd03cffb09200102600119d0011560100ed0091c60010bd003"
    "0740030d80020a800716300a04700511d00613f0050b900705f0110bb001113002068006"
    "0d90030b10010af00111f00c17c00213d0051af00317a00108600200c00a06300401a001"
    "123ff1153ff31acfff024ff01ceffc1edffe12dffa1cfffd12fff518afff044fff08dffc"
    "1bfffc03fffd005fff1a7ff300dfb70d6ffe1a5ffe06ffff060ffe017ff9007ff411efff"
    "015fff0a6fff02fffe1b2ffd16ffff172fff013ffa1bdfff182fff0deffb010ffd0a3ffe"
    "00effc019ffc0cafff006fff05200106100511100106700208300306a0010310031f2001"
    "13300110402302000217300918900302100303300b1710011960020ff00217d0051fd002"
    "0b500108800406500104900118b00314200f0b000817b0010b800107d00a190001051001"
    "05500615e00107700109800d1d200a1c800105b0011c900209f00400b00408f003058001"
    "03700114400303a00918800307c00510d0030d100205d00109e002046009034013129002"
    "05700114700306100102e00307b0040a500117300117000406c00208800306500307d001"
    "0e10021d20081bb00202b0021850071c900209f00108f00103700503a00107c00310d001"
    "0950011fc001129001160001026fff05afe71a1ffe14affa1c4ffe0a8fff116ff40bbfee"
    "04cffa1fafff09affe105fff115ff0117fff0c1ffc136fff040fff039fe70edfff0b2ff6"
    "09dfff102ffe03bff3140ffe0f6fff038ffe063fff01afff02cff3198ffb025ffe0b9ffe"
    "05ffc1113fff0d9ffd0b1fff161fef085fff13dfff05cffd078ff300cfff06effe156fff"
    "023faa099fff03eff7074ffe084fee04fff9163fff075ff811dff411afff070fff064fff"
    "07b00108a0010a500217300117001307d0010370400ad00306c00805100d11100216e001"
    "07c00206a0151180011890010d100102100203300117100319600107f0040fe00509e001"
    "0ff0031bb03717d0031290041970031c80010880061c90030760021460040f500300b001"
    "0200040920010d500704000102300103e0060ed0011a10020320030df00110200202c001"
    "07500104800502500216d00103b00505d0070730020d90011fa00111f00117c001161001"
    "1050010f600100c00103c01001a02906e001026fff040ff60b3fff039fff04afff03efff"
    "1a1fff084fff097ffe149fff102fff03afff025fef13ffff072fff0bbfff03bffc113fff"
    "094fff04cffb101fff1faffe140ffd0b1ffc0afff711fffd161fff085ffe0dafff13dfff"
    "05cff313effd00cfff128ffe01afff0c1fff17000305e00111500108a00214700202e001"
    "06700116d00203100119700313300107b0030a500104500106c001139002088001094001"
    "0e10021d20061bb0011c900307600100b0010990010370020e00010ae00107c005034003"
    "12900113a00108a00705200106100111100106700206a01216d00319701b1f2072104008"
    "0200021db0060a500117300404500116e00c18900113500102100403300119600117d003"
    "1fd0b306500104900117b0030b80030ad0191900011180010770010ea0371d200102b002"
    "1c800105b00407600200b0011190010370160e000114400410d0081fc00205d00109e003"
    "08b03a13a0020d0ffe018fff043fff0e7fff12cfff19efff00afff07aff9053fff091fff"
    "12cfff0c9fff114ffe0c3fff19effb07affe0bafff0fbfff04effe08a0020a500103702e"
    "0e00020ae00102e00116e00306700308300406a00111800102101d033001196006046002"
    "0e10031d20011bb0010340011290021970011f200407600106500110400402001e18b001"
    "02600110000514a0011a10011490051110030a800101d00204700111600204c00209a003"
    "1af00610500211500b18c0130ef00513e0040e40160200010c10010920080f1003040006"
    "0390010b300104d0040ed00303000109d00809700210200504800110f00203b003073002"
    "1ab0121400020a900113900111f00106d00317901e0f602103800811b00106300201a00b"
    "0540010f900316a00206200203200102c00102500219800205f0071130010680060d900a"
    "1870010b10040af00116100208500513d00305c0040860020d500207800200c00506e004"
    "15600304a00903e0011c600405e00607400108400204f00303a00705900116300311d004"
    "07200111a00110100104b00107000109300203c003018ffd043fff0ebfff162fff015ffc"
    "035fff091fff00afff10cfff053ff8006ffa011ffc041fff0920030f10010b30020ed003"
    "0be00105e0071a10020840010df0011020011800020480010b900105f0010730060d9005"
    "1fa0030b10050af0010d500213e00603c0010e400201a00302600119d001151002040001"
    "04d0010ce0021a100609d0011200010840010800010970011490011110011c400103a001"
    "0480010250040940060730081010021870070b100213900117c00116100105c00117a005"
    "04b0010860010d50020ef00100c00106900112800601a0021360011a1fff115fd40e4fff"
    "0f1fff0b3fff0edffc097fff080ffe03bfff139fff0f6fff056ffe063ffd054fff062fff"
    "05ffff068fff0b1fff0d5ffb00cfff04aff20cefff05efff074ffb04ffff163fff03cff9"
    "128ffe0f900419d0010230010b300604a00804d0020ed0030ce0011a10010bd002080001"
    "05900313f0010d90051010010af00113900211f00117c00406d0011af001105001070001"
    "0ef01611b00200c00109affc18cfff0f2fff11cfff0ccfff13cfff19effb0fbfff006fff"
    "011fff10bfff05400202300203e0010ed00105e00209d00409700103a00202500111d001"
    "1da00105f00211a0041130010d90030b100116100113d00405c0011af0011150010ef001"
    "020001154ff518ffff1d7fff125ffe1f8fff132ffe1acffe1d0fff029ff807efde1b3fff"
    "024fac0c8ffd1e2fff107fae036fdb005fe81f3fff00dff7018ffd0b7ffa114ff60d7fff"
    "121fea079fe718cffc002fff0b6ffa1f5ffc1a9ff0017fff1d6fff015ffe19efff0c0ffa"
    "0c5ffe10affd1abff8126ff90fdfe5179fe7178fff0d0fff035fe20f0ffe0e6ff912cffb"
    "00affd18dffa089fee1f9ffb050ff50fbfff006ffc011fef134fff10bffe08efe803d01f"
    "15400104201e12500a0e800117700115700402400501c0260c80040360210660150d4001"
    "00501e1e400f00d0281ed001030fff1a4fff018ffb100ffb002fff0b6fff015fff0bffff"
    "009fff090ffe16aff300afff124fff1b6fff053ffb006ff8011ffd093fff142001058001"
    "0a501717b00119000106c00202e00116e00108300111800515e001135001021017165001"
    "05d0021960090310010460020e10011d200802b0011fd0601c8007076001133001049007"
    "00b00910400111900c02000115400118f0031770431ec0011ba0011ac0030d400d1e4064"
    "1ce0011ed0041bc0031e90011b30011e20051860051320020c40021f30041f6001122002"
    "1d70021250100e80471c00031ff00203f0051f80031e70031d00041570011c1004164005"
    "00504800d114111fff121fff0b6fff04efff081ffe1beffe017fff1d6ffd110fff14ffff"
    "126ffe178fff0e6fff027ffc12cffe15bfff022fef0fafff1aafff134ff908efff172ff8"
    "0deffd108fff0acfff00effd1e6fff166fff006ffc195fff0abffe060fff017ffe007ffc"
    "1b4ffd01bfff0e5fff114fff0c3ffd013ffd1bdffc002fff0b6ff70e7fff1d6ffe0d0ffd"
    "091ffc12cffd010fe500affe082fff1b6fff19cfff10cffe019ff116cfe7053fff0f8fff"
    "0a4ff91d6fff100fff13cffe15bfff00afff011fff137ffd04efff0f900205400319d001"
    "1560050400010b20011a100109d0020bd00312000103200b03a00104800513f00a072024"
    "05f0020af01113900711f00317c00113d00505c00410500408600807000100c021069003"
    "01a00114dfff1c7fff013ff11a4fff1d6ffe1cdfff130fff0e9ffe00efee1e6ffd19bffd"
    "053fff011fff134fff109fff018ff40b7fe4114fd80c3fff0ebff801dffd121ffe079fff"
    "18cfef002fff0b6fcd152fff1a9ffb1f5fff0e7fe91befff015ff819effe0c0ff207afff"
    "10affe1abfff194ffc090fff126fff0fdfe4179fec0f6fff035ff312cff015bfff00affe"
    "1b6fff19cffc089ffe1f9ff5050fe0053ffd0fbff5006ffa011ff8041fff08eff70a5001"
    "05200117b00103700e19000106100316e00211800110d0041350040210011710011fc003"
    "19600609e0010310010980011bb01502b0021290011fd0010b50011c800113a005146001"
    "18b001018ffd10cffe0e7fff027fff00affe0f2fff0c6fff0bafff124ffe190fff051fff"
    "118fff15effd07ffff031fff09efff17dffe1f2fff065fff020ffe15400218f002177032"
    "1ec0051ba0011ac00307e0011e40471ce0011ed0011e90031b30051d50011e2002186004"
    "1320010c40011f30021f60041220011d700312500c0e803f1c00011ff00203f0051f8004"
    "1e70041e50011d00021c10020c800c1640010c200100503400d0d105affb19dffe09cfff"
    "004ffe0a8fff0bbffe1faffd0e4fed0f1ffb040fff04dfff09dffe180fff048ffe03bff9"
    "073fff140fff0a9fff06dffe11bfff056fff01affe0f9ffd054fff025fff198fff0b9ffe"
    "05fff10b1fff161ffc086fff06effe03eff704ffff059fff075ffb0abfff060fff017ff8"
    "007ffb11effe015fff01bffa1b2fff0e5ffd018fff035fff12efff13cffe1a8ffe19effe"
    "053fff1a4ffe19d00115600604000104d0050ed00109d00103200118000111d00213f003"
    "0b90030bb0011130080f30030730090d90010b10010af02517c00211f008161001085007"
    "13d02a05c0191af00117900310500e17a00118c00203800113e00100c00803c002069004"
    "11700101a00e06400405aff719dfea1a1ffa14aff6149fff111fff004fff0dfff90bbfe0"
    "116ffe04cfd01fafec09afff105fec115ff50efffe13eff10c1fda136ffd092ff80f1fcd"
    "040fe90b3ffe039fc30edfbd09dff7097fcf080fec102fe3180ffd048ffc03bfc9073ff6"
    "140ffe0a9fff139ffd11ffff06dfce11bfe1056fff01affe0f9ff20beffe0a0ff7032ff6"
    "025fd21dafff0b9ff405fffc113ffd068ff3094ffe0b1ffc161ff3085ffd13dffe086fe7"
    "0d5ffa078ff700cfce06effa156ffd023ffb099fff04afff03efcf05efb4074ffb084fc7"
    "04ffc8059ff8163fff075fe711dfe613ffe711affc09efff0bcfff101fff04bfff070ff8"
    "03cff9064ffe19dfff023fff03effc0edfff05efff180fff13ffff03bffa0f3fff073fff"
    "17cfff105fff115ffd01afff1b5fff1ccfff016fff00fff9014ffb159ffa1e1ffe19ffff"
    "0ddffe1dcffe169ffd0f7fff124ffe04efff0d2fff018fff081fff00afff158ffc1dcfff"
    "12afff169ffd0a7fff04efff172ffe013ffa0acfff00effc0cafff006fff05a001115001"
    "0c10010400020620010a00070d90031610010990010370040bd001003fff052ffd173fff"
    "037ffe144ffe189ffd135fff046fff0b4fff1d2fff1bbfff1f2ffd065ffd00bfff052001"
    "16d0071970021f20010710010200190450020480030330010730010650010490020fe001"
    "1bb00511900103700314400107c0010d100105d00e08b00103c0041e6ffd1d6fff0ccfff"
    "1c7fff1a8fff013ffe166fff0c0fff1cdfff011fff137fff14bffd08efff1a4ffe00eff2"
    "150ffe013feb0deffe14efff010ffa00eff00caffe053ffe011fff026fff05afff19dffe"
    "09cff7100fff14affd111ff2004ff7116ffc1a5fff002fff020ffe040fff039ff80edffe"
    "09dfff102fff140ffc038fff056ff901affc054ffb0f9fff16afff120ffe051ffd0b9ffb"
    "094ffd187ffd0b1fff085ffe161ffd078fff00cfae06effd03effe0ceffe05effe084ffa"
    "03affe0bcffa03cfff0d6ffc0abff906fffe017ffa007ffc11effe015fff02fffe0cbffe"
    "01bffe1b2ffc16ffff017fff0c9fff0c5fff10afff0a1fff18dffd0d0fff10cffe091fff"
    "0ebffc07aff70c6ffe0baffe15400212200418f0011e900212500f17700603f00b1f8001"
    "1ba00107e0041570061c10010c80131d50010c20011070070d40090050151f30011e400a"
    "00d0101d6fff0c3ffd010fff1c7fff0d7fff013ffb19bffc1cdffd096fff137fff143fff"
    "00eff3057ffe052ffa061fff02efff111ffc067ffc06afdc1f2ff9133fff071ffe020fff"
    "1dbfff0a5ffe0edffe0c7fea045ffe06cffd16efff135ff9021fd7196ffd17dffc1fdfe3"
    "0b5fff065ffe049fff18bfff142fff17bff90adfe4190fef1d2fff1bbffe02bfff1c8ffe"
    "00bfe0119fff08ffff058fff037ff9144ff9188ffe07cfee10dffb0d1fff095ffe05dfff"
    "09efed08bff613aff9015ffe00afff07afff0c6ffe0baffb011fff124fff0b6fff004fff"
    "030fff14cfff19ffff1d8ffe00afff1b6fff19d00109c0031a10011000011c4009149001"
    "1110010df00204700106a0041150071f20090ef02c13e00c0e40031170010200010c1003"
    "13600b0920010400070b300103900504d00109d00109700716e002048001189001135001"
    "02100203b00207300113900606d00803800311b00105600201a00718b0030f9001054004"
    "0320090250021da0080b90030ea0010f30010680010d90010b100d0af00205c00308601a"
    "00c00106e00102301c04a02303e00105e00207400104f00b03a03505900116300107c014"
    "07500111d00113f00111a00710100212900603c001128001168ffc1feffe02ae321e3ffd"
    "176ffa000ffe02dff8008ffe015ffe1d1ffa06bfff1b8fff054fff0f9ffc026fff0b3fff"
    "039ffb04dfff03efff173fff062fff0cefff09dffc120fff084ffe097fff0d8fff02cfff"
    "025ffe0b9ffd10ffff03bffd094ffe04cfff101fff17cffb161fff070fff11bfff00cffc"
    "069fff0e4ffe128fff081ffe0cdfff017ffe1a8ffe15bfff19efff09200603e00805e012"
    "09700104f0020040010a80011800051980010bb00103b00506800504c0010d900113e00a"
    "01a017018fff10cffe0c6ff915cffe0baffc124ffe04efff0a0fff163fff025fff101fff"
    "1abfff04bfff117ffe018fff14dffb13cfff015fff19effe1b0fff1db0011700010ad003"
    "14400206c00105100209e00107600105600319dfff043fff09cffe1a1ffe14afe71c4fff"
    "149ff6111fff0dfff90a8fff116fe30bbffe04cfff1faffa09afff115ffa0efffb13effe"
    "0e4ffa020ffc0c1ff7136ffc0f1ffd039ffe0edffc030fff09dfdd097ffe080ff7102ff9"
    "180fff048fff10fffe03bff4073fff140fff139ffd17cff706dffb179fff038fff11bffb"
    "01afd00f9ffe054ffd16afff0a0ffd0befff1a8fff025ffb1dafff0b9fe505fffb113ffe"
    "068fff094ffc0d9ffc187ffa0b1fff0afffd161ffb085ffa13dffe05cffc086ffb078fec"
    "00cffd069fff06effd151fff156ffe023ff803efed05effa0d8ffd04ffff03aff5163fff"
    "13ffff072fff0bcffc101fed011ffe04bffe093fff03cfff128fff064fff081ffd19ffff"
    "1d8ffb167fff00afff15afff1dcfff053fff0dcfff169ffa011ffe124fff0ebfff150ff7"
    "013ff9162fff1bdff20e7ffb1d6ffe182ffd091fff12cffc010fd800afff0f2fff0a3ffd"
    "124fff00effe19cffe087fff10cffd019fe816cff4053ffe0a4ffc19d0041a10211c4002"
    "1110030a80040470031160011fa0021970011af0010ef00313e0010c1005092001040004"
    "04d0010ed01f0970010730041400010a900311f00717c00801a003062001025005198001"
    "11300e0940070d90071870010b10010af00216100213d0010da00b05c00708600200c001"
    "06900115600202300404a00103e0021c60020ce00205e0010840010d8001059001163001"
    "0bc00310100104b00107000103c00212800509affd19efff009fff0d0fff027fff01fffd"
    "150fe8013ff51bdfeb002fff182ffe16afff010fe20acffa0a3ff2145fff124ffd00effe"
    "10cfff019fd916cffc006fff141fff0a4fff0d0fff027fff0c3ffa19effd10affb08efff"
    "11cfff08a0011730221470010370100950011fc00109e0020460010b40010ff0041bb033"
    "17d0010340011c800208800914600300b0071db0020570010b000517300217000e0ad003"
    "03702906c00f05100a11100103a00116e00107c00206a00d18900210d00207700117100e"
    "0fe0030b40011bb05817d0020340010b50011850020880111c90051460030f500300b002"
    "12800118b0011a1fff149ffd111fff116fff0efff90e4ffd020fff04dfff0edffe09dff5"
    "180ffe140fff0a9fff17cffd17affa038fff01affa0f9fff16afff062fff120ff70b9ffd"
    "094ff70d9fff187ffc085ffa086fff0d5fff069fff06effb156fff04affb1c6fff05efff"
    "03afe1072fea053fff0bcff3101ffa1aafff04bfff070fff064ffe19d0031470011a1006"
    "1000040df0010470031fa00110500204d0010ed00203b00117c0010f600111b00101a002"
    "0a000312000502500218700d0b100813d00207600100c00106e00104a0030ae00103a008"
    "05900107c00407000109300203c00103900105e00104f0010df00106e0010bb002068001"
    "04c0010d90021fa00305c0021150180d500113e0010e400301a0021f5fff018ffe16bfff"
    "011ffb18b0060c70010ad00203700f11800418900202100719600109e00108b004129001"
    "0b50011f200105b00106500200b00102000202300109d00103a00104700303b001068002"
    "0730010d90080af00105c00103800307000100c001063001136001018fff1f9ffe0c3fff"
    "015fff00afff013ffe0c0fff181fff0a7fff00effc03dffe1f6ffd122f6e18ffff1d7ffe"
    "1b9ffa042ffb0e8f491c0ffe177f461ecffd03ffb01f8ffd1e5ffd132ffe1baffe1acffe"
    "1d0ffd07efd81c1fff164ffd0c2fc8066ffd186fff005fea00dfe8013ff31cdfe600eff0"
    "1e6ff916cfff166fff19bfe40caff3006ffd01800214d0010df0011150051a0001002001"
    "0350010a0003006001011002018ffe0c3ffe002ffd1a4fff1a9fff179ffb0f6fff035ff4"
    "00affe089fff053ffa006ffe011ff608effe018ffe081fff0f0fff1a8ffe19efff10affd"
    "079fff1a4ffc018ff5043ffb148fff0b7ffc114ffe100fc60ebfd210eff81d4ffe158fff"
    "162ffd18cfeb002ffd19afff0b6ffa152ff11f5fff0e7fd8015ff90bffea07affd15cff4"
    "194fec090fee0f6fff112ffa1c3feb16affe091fff12cff300affe0f2fe0145ff8124fff"
    "1b6ffa19cfdf050fe80c6ffe053ff90bafff006ffc011ffd041ffe0a7ffd109fff093ffe"
    "0d2fe10a50020b00011730040370140ae00106c00118800105900305500216e002083001"
    "0fe00409e0100ff00217d0021bb01403400112900318500114600509f00100b003018fff"
    "10cfff158ffd0c6fff0dcfff169fff124ffb04efff10000111100106a00710500c092003"
    "0ed00109d00117c00517a00103802e01a0050320010b900118700213d0011c8001156001"
    "02300104a0091c600103a00107200e0bc00103c00116000206400112efff1aefff00afff"
    "178fff08a00119d00a0a800106a00518c00513e00207100c1040020e40780200030f1002"
    "0a500204000203900104d0050ed0040300021d600506c0421800010210050ff00117d002"
    "0560030f50050f90110b00020620120be0050ad0031180010e100216100502b00305c003"
    "0780011dd00315600102300a08400203a00505900116300107c002075002128002064001"
    "10000114a00306100102e0030310051fa00210500209200310200b1890011fd0020b5002"
    "17900108800211b0041420010510010b900809800113d00108600107600700c00d08f001"
    "03700110d00116500308b00302600205a00209c0011a100200400211600104c004197003"
    "1f200300200208100209d00a0970030480040730011ab00311f001065001049001198001"
    "1130010680021d20021bb0061850011c90010690011190021c600111d00111a002070004"
    "14600103c00205700b0520011c400114900c09a0011af0011150031db001135002171003"
    "03b0071960021400030f600103800a06300301a00905400100300103200302500205f002"
    "0ea0020af00508500905b00300b00f06e00d05800109901104a00403e00405e0020ae001"
    "1a700109e00403400304100113a001018fff10cfff017fff10efff1d4fff0f2fff158ffb"
    "1dcfff0c6fff0bafff1aafff0a7fff124ffe0f100102302d0390010df00103a001075001"
    "04700204800111d00313f00103b00111a0010730010d90101fa0040b10010af00111f002"
    "13d00105c0031af00110500111500303c00101a01b0c100306e0010d0fff10cfff0c3fff"
    "015fff19effe07affe10afff011fff09c0010c10010b300a09d00117c00a038001063001"
    "0540010b900105e00c07400403a00116300111d00103c00109200115600103900202300d"
    "03e0020ed0010a000205e01902500109d00114a00103200204f0010df0010590010a8010"
    "16300604700119800111d0040b90020bb00103b00211300e0f30080680010730031ab009"
    "0af01a11f00317c01908500213d01a05c00c09a00117900310501104b00108601318c007"
    "0f600d07800300c00e03c00413e0021dd0010e400311700101a0070c100c0640020f3fff"
    "0b4ffe17cfff0dafff052ffd037ffe045fff07cfff095fff16dfff05dffa1d2fff065ffb"
    "049fff05200103700806c00511800310d00113500a02100216500216d0010ea00109e001"
    "0e10030ff0021f200607100105afff19dfff040fff023fff0b3ffa03effe0edffd0beffd"
    "05efff0a0fff1a1fff080ff2102ffe02cfff025ffc13fffe03bff604cfff0d9fff1abffe"
    "0afffc139fff17cfff0dafff13dffa05cfff070fff0efffd13efff11bff9056fff128ffc"
    "05400602600315100b0400010230010b303904a00503e00109c0060ce0010b20011a1001"
    "09d00107400708000b04f00111100810200102c00f04800211a0030730080d90070bc001"
    "0b10030af00413900708500117c0011970011850010380080ef0020560150e4005117002"
    "12800101a00e0e4fe6007ffd1d6fff06cff7091fff00efff106fff015ffb187ffe02ffff"
    "06fffe060ffc017ffb10afff00fffb1c9ff901bfff050fe80e3fff082fff12bfff1a1fff"
    "14afff149fff111fff004ff8116ffd04cfff105fff18cfff13eff70c1ffa0f1fff040ffb"
    "039fff0edfff09dffd097ffe03bffe06dffe038ffa01afff054fff0a0fff032fff025ff9"
    "198fff05fff5113ffc068fff094fff0d9ffe0b1ff80afffe13dfff05cffe086ffd078fff"
    "156fff023fff03effe074ffe04fffb059ffd13ffff070ffd128fff0d6ffd017ffe007fff"
    "0cbfff05a0010230490620010ed00307500111d00f13f0011da0010bb001113001068001"
    "0d90091fa00b1870030af00413d00405c00910500100c00101a0050c100104a002062003"
    "1a100709d0010320010800010250010940040730040bc0041010041870040b1003139001"
    "17c00108500405c00217a00a10500104b0010860010020010ef00203c00600c002069001"
    "12800401a00b089fff0c3ffc19efff00afff10affc079fff011ffd1a4fff18f0011d7001"
    "0e800417700e1ec0011ff00a03f0041f80011e70011e50011d00010c800310701c0d4002"
    "0050191f30011e400100d00a15301a1e900508d00303f0021a708100d00e018feb043ffd"
    "100fc70ebff810efde1d4ff901dfff18cfe9002fff19afff0b6fff152fdd0e7ff81d6ffe"
    "015ff30bfffc15cff4193fff0ecff91abffa0dcfe1169fff090ff6179ffd112ff416afd5"
    "19fff30ddff800affe0f2fe81dcffc145fff1b6ff919cffe050ff30c6ffb053ffe0f7ffb"
    "006ff7011ffd041ffe093feb11cffe0d2fdd03dff6154ff3153ffd1b9fd1042ffb0e8ffd"
    "177ffb029fe8157ff701cffb0c8ff7066ff30d4ff6005ffb1e4ff300df99089fff12efff"
    "0c9fff0c3ffe10afff121fff079fff011fff18dfff0f6fff1a4ffc15ffff007fff016ff5"
    "012ff719d00109c00a1a100104700104c00109a00118c0010b304817000a09700108004a"
    "04800117100c03b0021ab0010ff0081390091790010f600111b02205600201a0020f9001"
    "0540180b000e0be0010320030770010f30011bb0221850051510020bd00503a0120bc002"
    "10100214600203c0010a5ffd0b0ffd052ffe173fff170ffb037ffe0aefff061ffe02efff"
    "051fff067fff06afff0d1ffe033ffd165fff171ffe196ffc05dfff09efff031ffe046ffb"
    "0e1fff0b4fff08bfff098fff1d2ffe0ffff71bbffd17dfff034ffe02bffe197fff1c8fff"
    "185ffc05bfff146fff065ff9071fff104fff18bfff030ffc193fff09afff011fff018fff"
    "14efff1d8fff172fff050fff013ffa19bffe053fff00efed0d0fff018fff1d6fff114fff"
    "0ebfff19effe00afff07aff40baffe011fff0b6fff04efff1f600918f00c1530021d7008"
    "1ec00908d02318a00103f0041e70131ba0050aa0221ce01800d0141befff14dfff0c9fff"
    "13cffe1a8fff0d7fff011fff143fff18f0091bc00818a00108d0021320071f30091d7009"
    "03f0181e700c1e50070aa0051d000d1c100b16401100d027174fff019fff010ffe013ff9"
    "1cdfff096fff1a4fff00effc1b5fff184ffe15fffe155fff1ccffe016fff014ffe0d4003"
    "0050281f600112200c00d0270e80050c800117700203f0021f800207e0070c20071bc001"
    "10701105200107d0010ad00103700504500514400206c00516e00206a001118001135002"
    "16d00305d00419600109e0010e100108b0020980021fd0010b50041c80111f2001065001"
    "04900100b0010200010e6ffe027ffe053fff0c5fff011ffe178fff1a4ffe06a0010ed001"
    "06c00216e0010490010ea00103700214400208b0020f9fff0f1ffe039ffe03effc0edfff"
    "0b2fff0beffd1a1fff120fff080ff9102fff075fff025fff13fffe05fffe03bff71abfff"
    "11ffff17cffe13dffc05cfff0f6fff0effff11bffd03cfff069fff128ffe018ff80b7fff"
    "100ffb1d4ffe0d7ffb01dffe162fff121fff079ffb18cfe714bff7002ffe143ff61f5ffe"
    "13cfff015ffc0c0fee1abffd194ffe14ffef126ffe179fe10f6ff8112fff16aff7035ff1"
    "0f0ff00f4ffc1a8ffd15bfe900afff145ffc1f9ffc0cdfe7050fbe053ffa0fbffe1aaff1"
    "006ffd011ff50a7ffe10bffa08effd093ffa11cfff1b5fff184ffc1ccfff131fff00ffff"
    "014ffb012fff0540010640011560010b30010f900204a0090ed00109c0010ce0011a1007"
    "07400103200108000505900213f0050730020d900917c00a05c00104b0010860020ef023"
    "13e00105600111b0011280051360010a500117000107d001037023074001190001188001"
    "16e00106700107c00108300109e0160310010e10020b40010ff0011bb00517d001129001"
    "1c80010880031f200114600304900100b002119001020003167fff013feb19afff1d6fff"
    "015fff0ecfff0deff819ffff14efff1d8ff9010ffc0acffa00afff00effc019ff4053fff"
    "12bfff011ffe018fff14dfff100ffe162fff18cffe14bfff002ffa015fff1abfff14ffff"
    "179ffe0f6ffc035ff61a8fff00affb0cdfff050fff053ff6011ffa0a7ffc093ffe026fff"
    "05aff419dfff14affc1c4ffe116ffe0bbfec04cff91faff809affd115ff7020fff0c1ffb"
    "136fff040ffe039fea0b2ffd097ffe102ffd03bff1140ff30a9fff11bfff01affe02cffa"
    "025ffe198ffe05ffaa113fff0d9ffe0afffd161ffc05cffe086ffe078ffd151fff023fc7"
    "03efe705effe074ffd084fe304fffe075ffd11dffb11affd05400114400c0250011da001"
    "0b90010680010d900108500103800200c00109900104a0020be00103200108000103a001"
    "11d0010d90080af00105c0021af0011050011150040860020ef00400c00303c001063001"
    "09201c0f900116a00402300103e00703000110000d14a0010740010320181490010d8001"
    "03a00104800419800202500111d0030b900505f07603b00706801b1ab001179011105001"
    "04b00108601318c0090f600f0d500103802213e01709300500c00103c0010690010e4001"
    "01a0060200061d4ffe150fea013fe0106fff1d6ffe182ffa14effe010fe10acfff00eff6"
    "087fff10cfff019ff90fcffe0a7ffb07b00108a0010a502b17b0080ad001037001045002"
    "0ae00119000103a00118800107c00208300115e00210d0010950021960330ea00208b002"
    "1d20061970011fd0360b50011c800b1850010880011f200114600206500104900100b009"
    "08f00b02001918b002018fff13cffb1a8ffd050ffe137fff1a4fff1420010570010ad001"
    "04500106c00106a0010b500313e002049001018fff158fff15cfff009fff053fff0baffe"
    "18cfff112ffe1db00107b0010b000717301517000103701e16e00205500110d001171003"
    "05d0010fe00209e0030ff0051bb0401970021c80010880021c900204900200b0081db001"
    "07b00117b0010370021440020ae00106c00103a00107c00116d0020b40021d200402b001"
    "1850020880011c900207600209f00201a00102000810cfff030fff14dfff12afff09afff"
    "041fff082fff19afff0920060b300603900407400108400103200109700104f003102001"
    "03a00302c00118000704800411d00107200303b00306800907300204c0011ab0011fa001"
    "14000117c00106d0010850021050021150070860050f60020d500307800113e00600c001"
    "03c00701a00209200102600102301803e00105e00103200704f001111001004001102001"
    "0a800216300204700104800511d0020b90021160020bb00b11a0021130010f3002073001"
    "1ab0041fa0030b10020af00917c03006d00113d00605c00b17900410500608600418c009"
    "0f600803800100c00706300401a0030c1003020001035fff0f0fff1d4fff07afff09aff9"
    "0a7fff18cfff017fff191fff09afff15dfff018ff812efff100ff7002ffe19affc143ffe"
    "1f5ffe1beffb1d6ffe13cfff015ff9110ffd1abfe90f6fe916aff5035ff10f4fe700affd"
    "0faffe175fed191fff1b7ff2183ffb050feb1b0ff0053ff3006ff8011ff715dfff109fff"
    "093fd9150ff5013ff81bdffd0e3fff0deffb13bffe1d8ffc010ff40acffc00afff0a3fff"
    "124fff00effc019fdc053ffe035fff0f0fff0cdffe13cffe1a8fff137ffe0a7ffd1a4fff"
    "08cfff013fff010ffe006fff15600404a0040ed0010ce0011a100113f00a0d90010bc001"
    "18700113900117c00604b0011150010ef01400c00112800113600119ffff10efff0c6ff9"
    "011fff1ec00304400203f0031f80011d00011ea00102400312f0010050031f30071a7003"
    "00d00c17700207e0011e40041ce0010660ad1250080e800115701e0c200100501700d05d"
    "17fffb007ffd016ffb00ffff127ffe012ffd0f900102600102303204a0020ed00305e009"
    "1a100114900111d00710f0010d90051fa0010af00217c00113d00205c00310500300c004"
    "01a00215402117700201c0011e40031ce0011ed0010c40020661150a20011250110e8001"
    "0c800100502100d071018ffa100ffa12afff18cfff053ffc006ffe011ffd093fff1b5fe6"
    "17ffee138fff155fff1ccfcc1d3fff007ff8131ffd016ffd00ffdc0dbfb7014ff91e1ff6"
    "012ff4018ffd011fff13cffe19effb0c0fff0bafff011fff018ffc10cfff091fff158ffb"
    "0c6ffe0baffe169fff0a7fff124fff04effd018fff09afff011ffe178fff0e0fff1fcfff"
    "0b4fff020fff184ffe007fff131fff016ffb012ffc111fff06affc071fff1dbffe173fec"
    "0fffff088fff118fff1bbfd11c9fff00bffb037ffd0aefff19d00115600102300904a001"
    "03e0060ed0021c60010b200105e0030a00011a100108400303200308000314900104f002"
    "11100e0040010df0011020030a800a16301806e00418000304800302500111d00b0b9007"
    "0bb00403b00a0680010730080d900e1fa0010b100617c01408500213d00105c002105004"
    "1150030860060d500103800111b00103c0040e400101a03c0c100819efff0bafff14ffff"
    "09affd011fff03effc062fff09dfff03bffa0f3fff068fff04cfff0d9ffe115ffd0d4001"
    "1860010050211220091f30020a200100d0220e80040c80051770041ff00303f00107e00a"
    "1f80010c20071070171e500105200103700202e00116e00105500106a00110d002135002"
    "02100105d0010e10031d200102b00119700113a0011f20091dd00207100111900108f001"
    "108fff00efdf1e6fdc0cafdd010fff006ffa172ffd1cdff50defef0acffe013fdf19bfb9"
    "19fffe1d8ffe00800702a00201e0021b80010ee00706b008018fff100ffc167fff12affe"
    "002ffe1d6fff015ffd193fff1abffe0f6ffe16affe0ddfff00affb1b7fff053ffe006ffd"
    "011ff8093ffa1a1fff04cfff0efffc0e4ff9020ff9092fff0edfff09dffb180fff140fff"
    "17cffe17affc0f6fff01aff50f9fff062ffe120ffe0b9ffb094ffb187ffc085fff086fff"
    "00cffe06efff099fff04aff803afe107cfff072fe2053fff0bcff9101ff8043fff1e6ffb"
    "0e9fff103ffd00afff013fff19bfee011fff1a4fff00efef1bdffd010ffb019ffc0a4fff"
    "08afff052ffb061ffe067fff083ffe06cff6033fff073fff0b5ff0088fff065ffb0f5fff"
    "142fff0b8ffe051fff0eafff0e1ffc098ffe1bbfff02bfff185fff05bfff037ffc144ffd"
    "165fff160fff1350011bb002037001074010017ffe007fff0cbfff0b3003074003068001"
    "1bb0021850021db0010570060b000517300217001203701b06c0010510031110011f2001"
    "16e00107c00108300211800118900110d0030330051fc00205d00107f0020fe002031001"
    "0e10040ff0091bb0230340051290031c80080880031460040f500604900118b006013fe0"
    "0defb5108ffe010ffe0acfe700efdf1e6fda019ffc166ffb19bfe60cafa8006ff71dbffe"
    "07bffd142fff0b0ffe052ffe170ffa147fff0adffc0aefff061ffd06cffd055fff095fff"
    "135fff033ffd171fff09effc0b4fff098fff1bbffd185fff088ffe146fff065ffe00bffc"
    "14dfff0d7fff013ff81d6ffd0deffe1a8ffd00afff00eff21e6fff0caffb14dffd1b7fff"
    "00afff0ee00f00800601e0021540021220071e90011250190e80021ff00203f0071b3001"
    "15700301c0010c801010700b0d40120050131e400300d01100afff110fff053fff134fff"
    "026ffe05afff19dfff043ffe1a1fff14aff3149ff9111fff004fff0dfffc0a8ffe01dfff"
    "047ffe116fef0bbffe04cffd1faffa079fff09affe115ffc13effd0e4ff4020ffa0c1ff8"
    "040ffd0b3fff039ffd04dffd030fff09dfeb097ffa102ffb0c0fff03bfee073ffd140fff"
    "0a9ffe17cff706dffe137fff11bffd01afdc054ffc0f9fff035fff0a0fff120ffe032fff"
    "00afff025fff0b9fe505fff90f3ffe068ffe094ffe0d9fff187ffe0affff085ffb0daffb"
    "05cffd086ffc078fe800cffb06eff8156ffe023ffb099fff03effd05eff80bdfff084fff"
    "0d8ffd04fffa03affd163fff07cfff050fff075ffe11dfff13ffff072ffd053ffe0bcffe"
    "101ffa0a7fff04bfff09cff70edfff0b2ffb1d6fff097fff080fff0a9fff139fff0f6fff"
    "056ffc054ffd062fff120ffe094ffd187fff161fff151fff156fff04affe05effc0bcffc"
    "04bfff064ffd0a50060b800103701106100102e00116e00107c0010210361fc00109e003"
    "0e100108b0011d20021bb00102b0011c800105b00107600110400311900202000e18b001"
    "026fdd05afb919dff809cff81a1fff14affa1c4fb5149ff7111ffe004ffd0dfff60a8ff4"
    "047ffa116ffe0bbffc04cf851faff81afff9105fff115fe918cfff0efffe13effe0e4ffc"
    "117ffb020ffd0c1ffa092fff136fc60f1ffd040fea039fed04dffb0edfe30b2fff097ffb"
    "080fff102ffe180fff10fffe03bfc8073fa51abffc140feb0a9ffb139fff11fffe06dffa"
    "17affe0f6fff038fff11bff3056ffe01af81054ff60f9fef062fff0a0ffd120fff032fff"
    "02cff0025f6d1dafbc0b9fff05fffe113ff50f3ffc094ffb187ffe0b1fc70afff6161f6a"
    "085fef13dff20daffd05cfe8086ff5078ffc00cffc069ffd06effd151fff156ffd023f97"
    "099ffe03efba1c6ffc0ceffd05eff80bdfff084ffa0d8ffd04fff103affc059fff163fff"
    "075fe911dff7072ffc11af960bcffc101ffc04bff803cfff128ff8064ffe07b0010b0001"
    "17300f07d00103700b0ad0010550020950020770011710010fe00109e00a1d20010ff001"
    "1bb00c1290010b500118500113a00308800b13300100b00208f00201a00102000118b001"
    "00800802a01a01e004155ffe1ccfff007ffb016ff700fffb159ffb012ffe05aff819dffb"
    "09cfff1a1ffd115ffc13efff0e4fe60f1ffc03bffe17cfff038ffd01affe0f9fff062fff"
    "032fff0b9ffe05fffd0b1fff161ffa086ffc0d5fff06effd156fff03effe04ffff075ffe"
    "072ffc101fff03cfff0d0ffd018fff091fff0b7ffe12cfff114fff0c3ffe002fff0b6ffe"
    "150ffe013ffd010ffb0acffe0a3fff019ffe006ffa148fff00afff09affe15fffa138fed"
    "1d3fec007ffa131ffe00fff2014ff41e1ffc012ff81470010610020d300106700207f010"
    "1970010200011db00107b0010b300c17300117001104500108001706c00216e00117100f"
    "0ff01e13900108800211b0060650020f50030b002a00300205100f0550020fe0010d9001"
    "0e10011bb07302b00105b00100b0010370030bd0020ae00203a00407c00b10d0010d1002"
    "05d00109e00208b0011460031280031ba0010d400400502b15700112200a1ac0011f3002"
    "1c10021d700100d0230e80070c80041770041ec0010440011ff00407e0080c20091bc002"
    "1e700110700b19dffd09cff5047fff1afffd0effff13efff0e4fff0c1fff04dfff0edff6"
    "0b2fff09dffc080ff9048fff10ffff03bffc0a9fff17cffc11bffe056ff80f9ffd054ffb"
    "0befff120ffb051fff094ff300cfff069ff5156fff023fff04aff91c6ffb0cefed0d8fff"
    "04fffe0bcffb101fff04bffc03cfff128ffa064ff106a0321f20011db00213500110f002"
    "1fd00d0880070380120ad0011c80121c900307600100b00104a00607c00105d00108b001"
    "160007058fff0a5ffe0b0ffe003fff052ff717bfff170fff037fff0adfff02effd051ffe"
    "083fff021fff033ffe171ffa05dfff196ffc09effe031ffe098fff1d2fff0ffffb1bbffd"
    "197ffd0b5fff185ffa146fff09ffff065ffc1d700a08d00603f0020aa00112f0011c1003"
    "19901900d0230a5fff0b0ffa052ffc17bfff07dfff037ffd0e0fff0aefff061fff033ffe"
    "171ffd196ffd09efff046ffd0ffffb1bbffc17dffd02bffe197ffd185ff7065ffb0f5fff"
    "00bfff018ffe05afff09cfff14afef149ffe111ffe004ffc0a8fff116fe804cffe1faffe"
    "1afffe105fff0efffe13effc0e4ff5020ffa0c1ff9092fff0f1fff040ffc039ffd0edfff"
    "030ffb0b2fff09dfef097ffb080ff5102ffe03bff4073ffe140ffe17cffc06dffe038fff"
    "11bffd056ffe01afd5054ffe0f9fff0a0ffd032ffc025ffd0b9fd605fffd113fff068fff"
    "094ffe187fff0afffe161ffe085ffd13dfff05cffe086ffa0d5fff078fd100cffc06eff0"
    "064fff151fff023ff6099fff03eff01c6ffe05effa084ffe0d8ff404fffd03affa163fff"
    "11dfff13fffe072ffc0bcffe101ffb0d2fff043fff1a8ffe00afff10afff079fff126fff"
    "011fff10bfff1a4ffb00800802a00101e0061a300106b00c1320011ba00100502412200d"
    "1f300100d0260e80060c80021c00011770011ff00203f00207e0070c20061e200110700c"
    "0a501917b0010c700104500106c0010d300111800d06a00315e00113500e021014077001"
    "19601205d00203100104600108b0010980031d200b02b0011290011970011fd0501c8014"
    "02800107600104900300b00a11900f10400501a00218b001027fff0c9fff1aefff011fff"
    "00800601e00306b01217e00114dffd0ddfff00affd158ffe1dcfff011fff179fff1f5fff"
    "1c3ffe018fff10cfff091ffe19efff01dfff07affe0c6fff0baffd011fff1c2fff0d6fff"
    "1a5fff017fff007fff02ffff0cbfff052ff4061ff902efff067fe3083ff206afff031ff2"
    "1f2ff1133fee104ff0020ffc0c7ff616effe189ffe135fff021fca033fff171fff1fdffd"
    "0b5fcf065ff5049fff17bfff0b8ffe0adffd190ffc0eaffb098ff11d2ffe1bbfff02bffe"
    "09ffff119ff3058ffd037ff907cffc165ffe1fcffd05dfff08bff3034fff146fff0b8001"
    "03701a0ad0011a100102100807700109e0010310010d90010e100108b0011bb0061c8001"
    "1850021f200406500104900110400102000d19d00211100804c00110500113e004092014"
    "17a0010380700250010680160d900f0860010230011c600105e00207402003a00111d001"
    "03c0011ec00318a01304400108d00103f0011f80051ba0031ac0020aa00112f00200d01d"
    "10cfff1d8fff027fff14dffe193fff169ffe172fff108ffe166ffb0cffff0ebfff10efff"
    "07affe0c6ffe162ffd0baffd05a0041a10131110020a80041af0020ef0030200020c1009"
    "04000a0b300104d0010ed02509d00109700310200110f00103b0010730010a9001139002"
    "11f00a17c00411b0011200010250011130120940020d90061870040b10020af001161001"
    "08500113d0040da00105c0050d500106900115600502300103e0011c60010ce001084001"
    "05900210100404b00103c001128014064003018fff0c3fff106fff18cfff002ff90b6fff"
    "015fff07afff0fdfff137fff179fff035fff091fff053ffd0fbfff006fff011fff1d8fff"
    "1d6fff0c6ffe0f7fff04eff9018ffa13cfff103fff053fff011ffe175fff0f900119d001"
    "0230040b300203e00303700512000107400208000111a0010d90041fa0021390021bb002"
    "0da00119700105c00111500100c00101a0060c100a02a0131f100101e008008006008005"
    "01e0031ca0031cb00606b015018ffa12efec0d7fe5121fff079ff914bffe143ffc1beff0"
    "015ffd0c0ffc110ff90c5ff41abff714fffb126ff1179fed0f6feb178ff8035fe90e6ffa"
    "0f4ffa18dfec089ffe050fd9053ff8006fff011ffc134fea10bff608effe043ffe0e4ff1"
    "007ffe1d6ff706cff5000fff11cffe106fff015ffc14efff187fff02ffff006fff141fff"
    "111fff01dfff06ffff017fff0cbfff01bffe050ff10abfff0e3fff082ffd053fff0f8fff"
    "041ffe00800802a00a01e00512d00212301e1bf00108d00703f0060aa0071cf00102400d"
    "0ae0011ce00100d021018ffd12effb1c7fff0d7fec01dfff079ffd18cff714bff7002ffd"
    "143fdf1f5fff1beffe017fff015ffb0c0fff0c5fff10afff1abfec14ffea126fff179ff0"
    "0f6ff316aff7035fdf0f0ff20f4fec00affd18dff6175ffe0cdffa1b7fff050fbb053ffb"
    "1aaffd011ffa134ffe10bff1093ffd027fff0c3fff053fff10affa126fff179fff081fff"
    "017fff100fff00afff137ffe0a7fff112ffe05affe14aff1149ffe111ffe004fff116fe2"
    "0bbfff1faffc115ffd0efffe13efff1a4fff0e4ff6020ffe0c1ff7040ffc04dffe0edfff"
    "030fff09dfe7102ffd048fff03bffe11ffff17cff017afff056ffe01afe50f9ffe16afff"
    "0a0ffb02cfff198fff0b9fe905fffe0f3ffe068ffe094ffe187ffd0afffe161ffe085ffb"
    "13dfff05cfff086ffe078fec00cfff06effd023ffc099fff04afff03eff805effe084fff"
    "04fffd03aff6075fff13fffd072ffd11affd101ff9011fff093fff128fff1ba0010d4001"
    "1b300100502f1f60021220061f30020aa0011c100200d0250e80040c80021c0001177002"
    "1640011ff00303f00207e0081f80030c200d1e70011e200210701500800502d00401e002"
    "018fff1e6ffe013ffa19bfff0a1fff1a0fff11cfff00eff90920010f900205a001156004"
    "04d0010ed0041c60020970010d80010a800716300818000104700411d0090b901a05f001"
    "0680040940010730020d90020a900111f00117c00413d00110500504b00113e00100c010"
    "03c00206900101a001064001136002018fff14dffb00afff158fff169fff011fff0ee00c"
    "00800601e0030d6fff06fffe017fff007fff015fff0e5fff0d40030050221f6003122010"
    "1f30011c100200d02e0e80020290010c80041770041ec0021ff00203f00307e0091f8003"
    "0c200610701503600106fffc017fff015fff0cbfff1ccfff007ffd00fffe0dbffe014ffc"
    "159fff1e1fff012fff1d8fff158fff0c6ffe0ecfff0bafff09affd0f4ffe14dfff158fff"
    "053fff169ffe011fff175fff00800702a01416800101e0061ee00111100102900101c003"
    "0c800310700b00501400d0081320020d400100502a1220091ac0011c10011d700300d026"
    "0e80030c80051770041640011ff00607e0080c200a1e70011070171e5004067ffe06afff"
    "071fff16effa021ffe0ffff517dffe0f5fff0b0ff10b8fff0adffe055ffb0e1feb02bffd"
    "0e0ffd07cffd0d1ff905dffa0b4fcc129ffc147ffe061fff02eff7031ffd07bff5173ff7"
    "189fff0b5ffe088ffe18bffe051ffe1c8ff209fff908fffd037ff210dffd095ffc165ffe"
    "1a1fff111ffe083fff197ffb1f2ff6065ffa049fe617bfe407dff61d2ffc185fca1c9fff"
    "146ff6057fff052feb1dbff6170ffe045fee135ffd033ffe171ff6196ff50eafff0fefd9"
    "05bffb00bffc0aefe7188ffe1fcfff09efca046ffd034fff13affd160ffb1320011ba002"
    "0d400118600200502312200f1f30011c100100d01c0e80050290010c80031c0002177005"
    "1ff00207e0090c2007107017010fff019ffb13cffe110fff1a4ffd093ffe03f0010aa005"
    "1a700100d0390d40020050201220101ac00102400100d0220e80080c8006177003164002"
    "1ec0011ff00107e0070c20071070150d40031b300100502c12200e1f30021d70011d0001"
    "00d01f0e80010c800217700a03f00107e0120c20091bc0011e70031070160b6ffe027fff"
    "0c9ffc022ffb19cfff10cffd1d6fff0f2fff158fff07afff15cfff0baffe145fff1c2fff"
    "0a7fff0f9fff026ffc19dfff0b3ffc03effc0edfff09cfff0cefff120fff080ffc149fff"
    "059ffe0a8fff025ff913ffff03bffa0f3fff094fff0bcfff101fff0afffa139fff17cffe"
    "13dffc05cffc115fff18cfff070ffd0effff11bff8056fff06efff00800502a01901e006"
    "1fe0011ee0041f70021de00109200319d00215600a0620010ce0010be00109d0010bd001"
    "0840010d80010a800116300704700511d0030b900a05f006113001068005073002094001"
    "0d90020b100211f00517c00513d00205c00110500304b00100c00806300101a002018ffd"
    "011ffe179fff0f6fff0a50020b800103703e04500202e0011180011fc00309e0010b4001"
    "08b0011d20111bb0011970011f20011dd00200b002147fff061fff07fffd07bffb06cfff"
    "0ffffc0b5fff0f5ff7049fff0b0fff07dffb0adffb051ff4055ffb1bbfff09fffd08ffff"
    "0aeff903afff07cfff095fff165fff09eff70b4ffc160fff06b00b0080041a30031d9001"
    "01e00200800701e0031a30031ca00206b01117ffff155fff00fff90dbffc159ffb012ffc"
    "013fff00eff9166fff006fff03d00a1540010660090d400100500f15700202400201c007"
    "0aa0011e400404200712500200d01b0e80010c800317700103600408d0011ce01e00d011"
    "1ed0170d400318600100503712200818f00100d02b0e80030c80031c0001177007164001"
    "1ec0021ff00203f00407e0050c200a1bc0011e20021070131e50010360010ee00c008008"
    "01e00117600208afff052ffe147fff061ffc02effb067ff7083ff9031fff197fff1f2fcc"
    "133ff71dbfff0a5fff173ffd0c7ff416effa021fef033ff7196fff1fdfff0b5fee088ffc"
    "049fff18bfff0b0fff17bfff0b8fb007dfff0adffc190ff4055fff118ff415effe0e1ffe"
    "098ff81bbffd02bffc185ffe05bff909fffb00bfff119ffa08ffff037ffa0aefff0d1ffe"
    "095fff165ffc1fcfff09effe046ffd034ffb184fff138ffd007ffd00fffa014ffd0cdfff"
    "004fff158ffe145fff09affb0d400400502f1220021e40031b900a00d01f0e80070c8004"
    "17700503f00107e00a0c200810700e03600b16700215800418c0020e400100a014087002"
    "08e00211c0060d200113c00501500b1260011c30010fc00119f0010c90041750011f9001"
    "0c60040c000200900f08200312400419c00310b0011940020dc0010e900301f0f510c004"
    "1340010eb0011ae0011690040cf0020c30041a500106f00508100a13b00209600309a002"
    "04e00b0bf00207a0020e30020fd00202200f0790011b00010a700208c00310000119e002"
    "15c0021790011d80030ba00219a00106000818100110a0080d000105000a1370040f6001"
    "11200103500302701e0f20021830020530fb04100904300714d0020e20040910021dc001"
    "10600214e00402f0060f700101803015a0010d700101d0041ab00215b002089001174001"
    "16b0010e700219300116a00512b0020110350930010d400100503112200b1ac0020aa001"
    "00d0160e80020c80021c00011770021ec0011ff00207e00a1f80010c20071bc001107011"
    "018ff9043ffd100fd3167fdd10effe15affc12affc18cffd002ffe19affc152ff7015ffe"
    "0ecfe91abfff0dcff2090fff179ff70f6ffd16afe319ffe30ddffa00affc1dcff0082fff"
    "124ffe1b6ffc050ff30c6fff053fff0f7fe3006ffe011ff7041fff093fe00d2ffe0ee002"
    "06b00c00800402d00101e003026fff03effb062fff0edfff030fff0ceffe05efff1a1ffe"
    "09dfff097fff080ff5102fff02cfff048fff025fff03bff70d9fff101fff139fff17cffe"
    "13dffe05cffe0effff11bffc117fff128ff906effe0580010b0002173002170001037010"
    "04500407c00116d00117100109e0060ff0021bb02b0880071c9001133002018fff027ffe"
    "12afff193fff0ecfff1abfff0dcfff169ff5011fff093fff026ffd040ff9023ffc003ffd"
    "03efff0edfed0b2fff0a0fff05effd190fff084ffa097ffc149ff706cfff004fb20a8fff"
    "048fff025ff2021fff165ffd0bbffa116fff073ffb09effe04cffe1faff70b1fff08bfff"
    "06dfff085ffd065fff133ffe071ffa08ffff01affe06effd06b00100800502a01301e006"
    "1c50031ee0010ee00200800202a00401e00300fffe014ffd159ffd0d40041b3002186001"
    "0050271f600212200f18f0011d000100d0260e80040c80011770071640011ff00203f004"
    "07e00b0c200510700b1e50010ee01000800901e00103dfff1b9f93042fff125ff30e8ff9"
    "177ff80c8ff9036fff0d4ff9005ffa00dfe11320010d40061b300118600100502d1f6001"
    "12200a1f30020aa0011d700200d02d0e80040290011770071640021ff00303f00607e009"
    "0c20041bc001107013036001172ffd013ffd108fff0e9fff00eff7166ffe0caffb0d4003"
    "00502a12200818f00112d0010aa0010a20021d000100d02d0e80070c8002177002164003"
    "03f0011f800107e0080c20091bc00110700d0810140d700200900614f00901f003143003"
    "0d400400502812200500d01c0e80050c80011770011ff00407e0020c2007107014036004"
    "0660020050210a200600d02702900f09b0061ff00201f00400900108e00207900404e00a"
    "0d40020050281220071f30011d000200d0210e80080290010c800317700103f00107e00e"
    "0c20091e700110700903d0031540020660060d400300500a15700602400101c00a0aa001"
    "1e400204200212500300d01e0e80020c800208d00100800802a01a01e0081c50031f7001"
    "1b800101f006009006027016017fff00800402a01401e0071de0061a200108a001111002"
    "07f00117000606c00116e00213500e0210010b50030f50010e10011d200200b001119001"
    "03700314400207c0011320010d400100502512200b1ac00100d0210e80090c80031c0002"
    "1770031640041ec0011ff00203f00207e0051f80010c20091bc00110700f1e500206b00a"
    "00800501e002018fff043ffe01effb14dff90c3fe0111fff06affd162fff1c2ffa1a5fff"
    "002fff1a4feb008ffd16bfff1d6ffe13cffc19eff607aff7001fef009fff10affd126ffe"
    "0fdffe137fe9038ff502affc0d0fda1d8ff8027fff091fd71a8fef00aff9000fef01fffd"
    "124fed175fff10cff50c6ffc053ff50bafff011ffa041ffe15dfff0a7fdf134fff08efff"
    "00502c1220091ac00200d0290e80060290010c80031770031ec00103f00207e0070c2008"
    "1bc0011e20011070101e500200800702a01901e00e1de0011c50021ee0021320021b3001"
    "00502f1f60021220091ac00118f0031d70011d000100d0150e80070c80021770031ec001"
    "1ff00307e0050c20071e7001107016043ffe017fff19effe07affe137fff0a7fff092014"
    "1560010ed00603700107400604f00104800105f00316d00203b00106800c0d9001101001"
    "13d0020d50021f200113e00401a00406b00100800502a01101e006052fff061fff02efff"
    "0d3ffd067ffe1f2ff8071ffe020ffe0a5ffe173fff16effd189fff033ffe196fff0fffff"
    "065fff003fff17bfff051fff118fff077ffe0fefff1bbffe02bffd1c8ffc05bfff00bfff"
    "0e0fff0aefff0d1fff09eff608bfff034fff129fff05201f06100206700108300203100c"
    "1330020710021040070c700106c00916e00402104e19600b0b50130650181420010b8001"
    "0ad0161900010ea0020e10010980021d200102b0041c800300b00111900308f00103700b"
    "14400110d0011650051fc00308b00112900102800100800a01e0021de0010ee00306b00c"
    "1f600112205618f0041d70010e800117700609b00203f0051f80011e70021d0001029001"
    "1ea0031570010c800216400218600100505b00d0421bc002";

inline constexpr int kPackedLength = int(sizeof(kPackedSynapses) - 1);
static_assert(kPackedLength == 6 * kSynapses, "packed synapse table has the wrong length");

// ---------------------------------------------------------------------------
// Runtime view of the packed graph. Parsed once, shared by every circuit and
// never written after construction, so it is safe to hold many circuits.
// ---------------------------------------------------------------------------

struct Synapse {
    std::uint16_t target;  // postsynaptic cell, 0..kCells-1
    std::int16_t count;    // signed synapse count; weight = count * kMvPerSynapse
};

inline int hexDigit(char c) { return c <= '9' ? c - '0' : c - 'a' + 10; }

// Deterministic 32-bit mixer (lowbias32). Used for the input projection so the
// wiring is reproducible from constants alone, with no random device.
inline std::uint32_t mix32(std::uint32_t value) {
    value ^= value >> 16;
    value *= 0x7FEB352Du;
    value ^= value >> 15;
    value *= 0x846CA68Bu;
    value ^= value >> 16;
    return value;
}

struct Graph {
    static_assert(kSynapses <= 0xFFFF, "offset table is 16-bit");

    Synapse synapse[kSynapses]{};
    std::uint16_t offset[kCells + 1]{};

    Graph() {
        std::uint32_t total = 0;
        offset[0] = 0;
        for (int cell = 0; cell < kCells; ++cell) {
            total += kOutDegree[cell];
            offset[cell + 1] = std::uint16_t(total);
        }
        for (int index = 0; index < kSynapses; ++index) {
            const char* digits = kPackedSynapses + 6 * index;
            std::uint32_t packed = 0;
            for (int d = 0; d < 6; ++d) packed = (packed << 4) | std::uint32_t(hexDigit(digits[d]));
            synapse[index].target = std::uint16_t((packed >> 12) & 0x1FFu);
            std::uint32_t count = packed & 0xFFFu;
            if (count & 0x800u) count -= 0x1000u;  // 12-bit two's complement
            synapse[index].count = std::int16_t(std::int32_t(count));
        }
#ifdef FLY_SHUFFLE
        shuffleTargets();
#endif
    }

#ifdef FLY_SHUFFLE
    // Topology control: permute the postsynaptic endpoints across the edge list.
    // The multiset of targets is unchanged, so every cell keeps its exact
    // in-degree and every source keeps its exact out-degree; counts stay with
    // the source slot, so the signed weight attached to each source is kept.
    // Only the pairing between source and target is destroyed.
    void shuffleTargets() {
        std::uint32_t state = 0x9E3779B9u;
        for (int index = kSynapses - 1; index > 0; --index) {
            state = mix32(state + 0x6D2B79F5u);
            const int other = int(state % std::uint32_t(index + 1));
            std::swap(synapse[index].target, synapse[other].target);
        }
    }
#endif
};

inline const Graph& graph() {
    static const Graph instance;
    return instance;
}

// ---------------------------------------------------------------------------
// Tuning. Everything here is derived from the graph at first use.
// ---------------------------------------------------------------------------

inline constexpr float kLeak = 0.5f;         // fraction of the distance covered per step
inline constexpr float kSynapticGain = 2.0f;  // total unsigned synaptic drive into a saturated cell
inline constexpr float kSenseGain = 2.0f;     // drive applied to the eight channel source cells
inline constexpr float kProjectGain = 1.5f;   // drive applied to the projected cells
inline constexpr float kBiasScale = 0.15f;    // resting offset, keeps cells off the dead point
inline constexpr int kProjected = 32;         // cells driven by the input projection

struct Params {
    float gain[kCells]{};    // per-cell normalisation of signed synaptic input
    float bias[kCells]{};    // small deterministic resting offset
    int projected[kProjected]{};  // cells that receive the projection
    float projection[kProjected][16]{};  // reproducible input mixing

    Params() {
        const Graph& g = graph();

        std::int32_t unsigned_drive[kCells]{};
        for (int index = 0; index < kSynapses; ++index) {
            const std::int32_t count = g.synapse[index].count;
            unsigned_drive[g.synapse[index].target] += count < 0 ? -count : count;
        }
        for (int cell = 0; cell < kCells; ++cell) {
            const std::int32_t total = unsigned_drive[cell];
            gain[cell] = total > 0 ? kSynapticGain / float(total) : 0.0f;
            bias[cell] = kBiasScale * (2.0f * float(mix32(std::uint32_t(cell) * 747796405u + 2891336453u) >> 8 &
                                                    0xFFFFu) /
                                           65535.0f -
                                       1.0f);
        }

        // Pick the projected cells by hashed rank, skipping the sixteen
        // anatomical cells so that 0-15 stay purely sensorimotor.
        std::uint32_t key[kCells - 16]{};
        int order[kCells - 16]{};
        for (int i = 0; i < kCells - 16; ++i) {
            const int cell = 16 + i;
            key[i] = mix32(std::uint32_t(cell) * 2654435761u + 0x5BF03635u);
            order[i] = i;
        }
        std::partial_sort(order, order + kProjected, order + (kCells - 16),
                          [&key](int a, int b) { return key[a] == key[b] ? a < b : key[a] < key[b]; });
        for (int slot = 0; slot < kProjected; ++slot) {
            const int cell = 16 + order[slot];
            projected[slot] = cell;
            const float norm = 1.0f / std::sqrt(16.0f);
            for (int channel = 0; channel < 16; ++channel) {
                const std::uint32_t raw = mix32(std::uint32_t(cell) * 0x9E3779B1u + std::uint32_t(channel) * 0x85EBCA6Bu);
                projection[slot][channel] = norm * (2.0f * float((raw >> 8) & 0xFFFFu) / 65535.0f - 1.0f);
            }
        }
    }
};

inline const Params& params() {
    static const Params instance;
    return instance;
}

// ---------------------------------------------------------------------------

}  // namespace fly
#endif

// The motion decoder observes signed postsynaptic currents. Sensor injection is
// confined to the presynaptic rate update, so every input-to-action path crosses
// at least one FlyWire edge even on the first frame of a game.
struct MotorCircuit {
    static constexpr int WIDTH = 80;
    std::array<float,fly::kCells> rate{}, current{};

    void reset() {
        rate.fill(0);
        current.fill(0);
    }

    void step(const std::array<float,16>& x, std::array<float,WIDTH>& out) {
        const auto& graph = fly::graph();
        const auto& p = fly::params();
        std::array<float,fly::kCells> drive{};
        for (int cell=0; cell<fly::kCells; ++cell)
            drive[cell] = p.bias[cell] + 0.56f * current[cell];
        for (int j=0; j<8; ++j) drive[j] += 1.25f*x[j];
        for (int j=0; j<fly::kProjected; ++j) {
            float stimulation=0;
            for (int c=0; c<16; ++c) stimulation += p.projection[j][c]*x[c];
            drive[p.projected[j]] += 1.5f*stimulation;
        }
        current.fill(0);
        for (int cell=0; cell<fly::kCells; ++cell) {
            rate[cell] += 0.9f*(std::tanh(drive[cell])-rate[cell]);
            for (int e=graph.offset[cell]; e<graph.offset[cell+1]; ++e) {
                const auto& edge=graph.synapse[e];
                current[edge.target] += rate[cell]*edge.count;
            }
        }
        out.fill(0);
        for (int cell=0; cell<fly::kCells; ++cell) {
            const float v=current[cell]*p.gain[cell];
            current[cell]=v;
            if (cell<16) out[cell]=v;
            else out[16+(cell-16)/8] += 0.125f*v;
            out[78] += v/float(fly::kCells);
            out[79] += std::abs(v)/float(fly::kCells);
        }
    }
};

// GPU-trained movement readout, packed IEEE 754 binary32.
#include <cmath>
#include <cstdint>
#include <cstring>
namespace motor_weights {
constexpr int width = 80, hidden = 96;
static_assert(width == MotorCircuit::WIDTH && sizeof(float) == 4);
constexpr char encoded[] =
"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";
inline const std::array<float,8130>& weights() {
    static const auto values = [] {
        std::array<float,8130> out{};
        unsigned buffer = 0, bits = 0, byte_index = 0;
        std::uint32_t word = 0;
        for (char c : encoded) {
            if (c == '=' || !c) break;
            unsigned val = c >= 'a' && c <= 'z' ? c-'a'+26 : c >= 'A' && c <= 'Z' ? c-'A' :
                           c >= '0' && c <= '9' ? c-'0'+52 : c == '+' ? 62 : 63;
            buffer = (buffer << 6) | val;
            bits += 6;
            if (bits < 8) continue;
            bits -= 8;
            word |= std::uint32_t((buffer >> bits) & 255) << (8*(byte_index % 4));
            if ((++byte_index % 4) == 0) {
                std::memcpy(&out[byte_index/4-1], &word, 4);
                word = 0;
            }
        }
        return out;
    }();
    return values;
}
}

inline std::array<int,2> motor_readout(const std::array<float,MotorCircuit::WIDTH>& features, bool mean_activity) {
    using namespace motor_weights;
    const float* w = weights().data();
    std::array<float,width> x{};
    if (!mean_activity)
        for (int i=0; i<width; ++i) x[i] = (features[i]-w[i]) * w[width+i];
    const float* matrix = w+2*width;
    const float* bias = matrix+hidden*width;
    const float* head = bias+hidden;
    std::array<float,2> prediction{head[2*hidden], head[2*hidden+1]};
    for (int j=0; j<hidden; ++j) {
        float h = bias[j];
        for (int i=0; i<width; ++i) h += x[i]*matrix[j*width+i];
        h = std::max(0.0f,h);
        prediction[0] += h*head[j];
        prediction[1] += h*head[hidden+j];
    }
    return {int(std::lround(40.0f * std::clamp(prediction[0], -1.0f, 1.0f))),
            int(std::lround(40.0f * std::clamp(prediction[1], -1.0f, 1.0f)))};
}


struct Controller {
    MotorCircuit circuit{};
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
        if (mode == 1) {
            acceleration = teacher_move(f, target);
        } else {
            if (o.t == 0) circuit.reset();
            std::array<float,MotorCircuit::WIDTH> features{};
            circuit.step(x, features);
            acceleration = motor_readout(features, mode == 2);
        }
        return {acceleration[0], acceleration[1], target.kx, target.ky, target.msg};
    }
};

#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string header;
    for (int line = 0; line < 7; ++line)
        if (!std::getline(std::cin, header)) return 0;
    int index;
    if (!(std::istringstream(header) >> index) || index < 0 || index > 1) return 1;
    Controller player{};
    soccer::Obs o{};
    o.idx = index;
    while (std::cin >> o.t >> o.left >> o.my_score >> o.opp_score >> o.mate_msg
                    >> o.bx >> o.by >> o.bvx >> o.bvy) {
        for (auto& p : o.pl)
            if (!(std::cin >> p.x >> p.y >> p.vx >> p.vy >> p.cd)) return 1;
        const auto a = player.act(o, index, 0);
        std::cout << a.ax << ' ' << a.ay << ' ' << a.kx << ' ' << a.ky << ' ' << a.msg << '\n' << std::flush;
    }
    return 0;
}
