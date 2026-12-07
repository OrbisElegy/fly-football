// Match the standalone control Astra's observation ordering, with a separate
// namespace (and hence private history) for each of its processes in the lab.
static soccer::Action REFERENCE(const soccer::Obs& o) {
    using namespace PITCH;
    idx=o.idx; tick=o.t; remaining=o.left; score=o.my_score; against=o.opp_score; msg=o.mate_msg;
    ball={int(o.bx),int(o.by),int(o.bvx),int(o.bvy)};
    for(int j=0;j<4;++j) {
        const auto& b=o.pl[j];
        p[j<2?(j^idx):j]={{double(b.x),double(b.y)},{double(b.vx),double(b.vy)},int(b.cd)};
    }
    auto a=decide();
    return {a.ax,a.ay,a.kx,a.ky,a.msg};
}
