// FlyWire Consortium, Dorkenwald et al. & Schlegel et al., FAFB v783 connectome (https://flywire.ai/guidelines; https://doi.org/10.1038/s41586-024-07558-y; https://doi.org/10.1038/s41586-024-07686-5), CC BY-NC 4.0 (https://creativecommons.org/licenses/by-nc/4.0/); Eon Systems snapshot https://github.com/eonsystemspbc/fly-brain/tree/72b04ce1436cd2a6d864bfac7d278e3a168a6d4a; adapted into a weighted 512-neuron, 12,824-edge subgraph and football motor controller. | MIT License Copyright (c) 2026 meow-ai-arena contributors Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions: The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software. THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
#define Qaa double
#define Qab return
#define Qac const
#define Qad constexpr
#define Qae false
#define Qaf shooter
#define Qag attacking_expert_ns
#define Qah path
#define Qai auto
#define Qaj struct
#define Qak clampd
#define Qal vector_kick
#define Qam lround
#define Qan continue
#define Qao field
#define Qap steer_intercept
#define Qaq hypot
#define Qar array
#define Qas static
#define Qat float
#define Qau pass_receiver
#define Qav bool
#define Qaw value
#define Qax inline
#define Qay target
#define Qaz clamp_acc
#define QaA origin
#define QaB Frame
#define QaC soccer
#define QaD trajectory
#define QaE MotorCircuit
#define QaF last_accel
#define QaG clamp
#define QaH start
#define QaI HORIZON
#define QaJ read_player
#define QaK stuck_ticks
#define QaL smooth_chance
#define QaM best
#define QaN reach_table
#define QaO true
#define QaP steer_arrive
#define QaQ front
#define QaR FLY_SCOUT_TICKS
#define QaS else
#define QaT distance
#define QaU restart
#define QaV best_save_margin
#define QaW namespace
#define QaX reach_center
#define QaY threat_pt
#define QaZ side
#define Qba anticipated
#define Qbb rollout_frames
#define Qbc saved_assigned
#define Qbd state
#define Qbe PState
#define Qbf pass_until
#define Qbg opp_min_t
#define Qbh motor_inv
#define Qbi ball
#define Qbj kCells
#define Qbk can_kick_now
#define Qbl arrival
#define Qbm receiver
#define Qbn depth
#define Qbo ball_walls_and_friction
#define Qbp fallback_guard
#define Qbq use_possession
#define Qbr horizon
#define Qbs team_acc
#define Qbt score
#define Qbu point
#define Qbv release_core
#define Qbw intercept_route
#define Qbx t_until_shot
#define Qby tangent
#define Qbz coast
#define QbA motor_sensors
#define QbB uint32_t
#define QbC contain_pt
#define QbD stage
#define QbE runner
#define QbF remaining
#define QbG chaser
#define QbH confirmed
#define QbI unsigned
#define QbJ has_support_hint
#define QbK last_opp
#define QbL carrying
#define QbM acc_des
#define QbN opp_kicker
#define QbO speed
#define QbP hidden
#define QbQ MAX_SIM
#define QbR FlyMotorInverse
#define QbS kick_run
#define QbT strict_unstoppable
#define QbU first_kick_time
#define QbV real_incoming_goal
#define QbW lock_side
#define QbX in_field_target
#define QbY active
#define QbZ nearest
#define Qca kickoff
#define Qcb planned
#define Qcc previous
#define Qcd clamp_body_pos
#define Qce receiving_time
#define Qcf outgoing_route
#define Qcg reach
#define Qch margin
#define Qci gather_until
#define Qcj advance_ball
#define Qck us_kicker
#define Qcl cross_threat
#define Qcm secondary
#define Qcn KickoffStyle
#define Qco sign
#define Qcp out_acc
#define Qcq goal
#define Qcr last_tap
#define Qcs restart_score
#define Qct initial_owner
#define Qcu kProjected
#define Qcv opp_travel
#define Qcw along_wall
#define Qcx BallI
#define Qcy capped_kick
#define Qcz llround
#define QcA initial
#define QcB compute_diving_save
#define QcC find_support_pocket
#define QcD started
#define QcE last_my
#define QcF route
#define QcG first
#define QcH count
#define QcI full_run
#define QcJ shadow
#define QcK score_keeper_state
#define QcL recv_immediate_run
#define QcM has_recv_immediate
#define QcN ExpertValues
#define QcO competition_values
#define QcP demonstrated
#define QcQ returned
#define QcR restart_time
#define QcS first_choice
#define QcT Packed14Reader
#define QcU width
#define QcV dist
#define QcW contact
#define QcX solve_opp_kickoff_defense
#define QcY nominal
#define QcZ kSynapses
#define Qda open_play
#define Qdb save_tick
#define Qdc solve_minimax_goalkeeper
#define Qdd add_threat
#define Qde source
#define Qdf best_score
#define Qdg clear_friendly_shot_lane
#define Qdh second
#define Qdi signed
#define Qdj carry_mode
#define Qdk kicked
#define Qdl lock_until
#define Qdm attack
#define Qdn cell
#define Qdo static_assert
#define Qdp index
#define Qdq void
#define Qdr motor_weights
#define Qds motor_readout
#define Qdt progress
#define Qdu ball_corner
#define Qdv R_fly
#define Qdw predict
#define Qdx handover
#define Qdy defend_imminent_release
#define Qdz observed
#define QdA previous_bank
#define QdB release_until
#define QdC own_restart
#define QdD radius
#define QdE use_evolved_head
#define QdF DefensePerimeter
#define QdG rate_finish_path
#define QdH conservative_def
#define QdI diagonal_restart
#define QdJ long
#define QdK Plan
#define QdL until
#define QdM shot
#define QdN size
#define QdO kick
#define QdP kPackedSynapses
#define QdQ synapse
#define QdR WIDTH
#define QdS adjust
#define QdT advance
#define QdU StaticTables
#define QdV Intercept
#define QdW Choice
#define QdX receiving_point
#define QdY owner
#define QdZ min_clear
#define Qea finish_value
#define Qeb continuation
#define Qec out_rec
#define Qed carrier
#define Qee last_primary
#define Qef worst_danger
#define Qeg best_loss
#define Qeh cand_accs
#define Qei rel_blend
#define Qej restart_y
#define Qek wide_returns
#define Qel char16_t
#define Qem try_kick
#define Qen unit
#define Qeo prediction
#define Qep rebuilding
#define Qeq sideline
#define Qer target_x
#define Qes check_at
#define Qet Recovery
#define Qeu try_shot
#define Qev alt_rating
#define Qew opp_mate
#define Qex is_kickoff
#define Qey support_pt
#define Qez accepted
#define QeA specialist
#define QeB WallMotion
#define QeC lane_until
#define QeD enemy_owns
#define QeE tracking
#define QeF own_kick
#define QeG compute_player_drift
#define QeH worst
#define QeI DelayedReturnDefense
#define QeJ offset
#define QeK unsigned_drive
#define QeL corner
#define QeM last_t
#define QeN exposure_ratio
#define QeO wall_clearance
#define QeP opponent_start
#define QeQ keep_incumbent
#define QeR current
#define QeS drive
#define QeT close_steps
#define QeU striker
#define QeV Kick
#define QeW delta
#define QeX moved
#define QeY Offer
#define QeZ protect
#define Qfa field_value
#define Qfb rate_finish
#define Qfc min_raw
#define Qfd mate_id
#define Qfe ratings
#define Qff last_save_t
#define Qfg last_in
#define Qfh best_pt
#define Qfi shooter_run
#define Qfj previous_vx
#define Qfk previous_vy
#define Qfl params
#define Qfm available
#define Qfn instance
#define Qfo post_pass
#define Qfp power
#define Qfq breakups
#define Qfr gather_y
#define Qfs glide
#define Qft lane
#define Qfu deadline
#define Qfv rebuild_reach
#define Qfw enemy_gap
#define Qfx time_cost
#define Qfy forecast_step
#define Qfz add_offer
#define QfA best_acc
#define QfB try_pt
#define QfC best_dir_loss
#define QfD opp_lead
#define QfE save_prim
#define QfF observed_move
#define QfG gathering
#define QfH intercept
#define QfI returning
#define QfJ INV_SQRT2
#define QfK side_wall
#define QfL covering
#define QfM previous_ours
#define QfN pressure
#define QfO base
#define QfP ReachTable
#define QfQ scale
#define QfR projection
#define QfS order
#define QfT step
#define QfU along
#define QfV targets
#define QfW own_travel
#define QfX kick_value
#define QfY flowing
#define QfZ obs_acc
#define Qga best_worst
#define Qgb at_shot
#define Qgc centers
#define Qgd min_pass_m
#define Qge wall_ticks
#define Qgf separation
#define Qgg at_post
#define Qgh side_score
#define Qgi pinned
#define Qgj our_distance
#define Qgk near
#define Qgl support_hint
#define Qgm Action
#define Qgn Threat
#define Qgo best_v
#define Qgp theirs
#define Qgq own_restarts
#define Qgr left
#define Qgs using
#define Qgt wall
#define Qgu angle
#define Qgv uint16_t
#define Qgw full_acc
#define Qgx cooldown
#define Qgy opponent
#define Qgz expected
#define QgA save_sec
#define QgB lurk_fut
#define QgC lock_opp
#define QgD restarts
#define QgE evidence
#define QgF result
#define QgG graph
#define QgH projected
#define QgI close
#define QgJ enemy
#define QgK atan2
#define QgL rail_push
#define QgM wall_side
#define QgN toucher
#define QgO flight_sq
#define QgP Route
#define QgQ best_lane
#define QgR rem_after
#define QgS options
#define QgT offers
#define QgU g_ball
#define QgV shortlist
#define QgW pass_dest
#define QgX shot_lane
#define QgY base_risk
#define QgZ test_a
#define Qha t_arr
#define Qhb opp_gk
#define Qhc team_kick
#define Qhd my_acc
#define Qhe nominated
#define Qhf normal
#define Qhg attempted
#define Qhh launch
#define Qhi flip_cd
#define Qhj same_lock
#define Qhk chosen
#define Qhl opening
#define Qhm holding
#define Qhn mate
#define Qho break
#define Qhp moves
#define Qhq drift
#define Qhr layer
#define Qhs wanted
#define Qht before
#define Qhu finish
#define Qhv center
#define Qhw us_who
#define Qhx pick
#define Qhy paired
#define Qhz kicker
#define QhA Path
#define QhB reset
#define QhC apply
#define QhD bank
#define QhE quiet
#define QhF slot
#define QhG lead
#define QhH Game
#define QhI tick
#define QhJ feat
template<QbI N> Qaj FwTable{
Qel cells[N+1]{};
Qad operator Qac Qel*()Qac{Qab cells;}
};
template<QbI N,QbI K> Qad FwTable<N> fwDecode(Qac char32_t* p,Qac Qel* dict){
FwTable<N> out{};QbI QdJ QdJ buf=0;QbI bits=0;
Qai read=[&](QbI n){if(bits<n){QbI c=*p++-65536;buf=(buf<<19)|((c>>16)*65534+(c&65535));bits+=19;}
bits-=n;Qab QbI(buf>>bits)&((1u<<n)-1);};
for(QbI i=0;i<N;++i){if(K && read(1))out.cells[i]=dict[read(K)];QaS out.cells[i]=Qel(19968+read(14));}
Qab out;}
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize ("O3","no-math-errno")
#endif
#include "soccer.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include "soccer.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
Qaj Body { Qaa x,y,vx,vy; int cd; };Qaj QaB { int idx,t,Qgr,my,opp,msg; Qaa bx,by,bvx,bvy; std::Qar<Body,4> p; };Qaj QdK { Qaa tx,ty; int kx,ky,msg; };QaW Qao {Qad int Qbr=48;Qaj Parameters {Qaa keeper_fraction=0.21, keeper_offset=-100, shooting_bias=-0.98, possession_value=4000, Qcg=430;
};
#ifndef FLY_FIELD_PARAMETERS
#define FLY_FIELD_PARAMETERS {}
#endif
Qax Qac Parameters Qfl FLY_FIELD_PARAMETERS;Qaj Geometry {QaC::Config cfg{};std::Qar<Qaa,Qbr+1> Qbz{},QdD{};Geometry() {Qaa residual=1, QbO=0;for (int t=1;t<=Qbr;++t) {Qbz[t]=Qbz[t-1]+residual;residual*=0.9;
QbO=0.9*QbO+39.3;QdD[t]=QdD[t-1]+QbO;}}};Qax Qac Geometry geo{};Qaj Reach { Qaa x,y,r2; };Qgs QfP=std::Qar<std::Qar<Reach,Qbr+1>,4>;Qax QfP QaN(Qac QaB& f) {QfP tab{};for (int i=0;i<4;++i) for (int t=0;t<=Qbr;++t) {
Qac Qai& p=f.p[i];Qaa r=Qfl.Qcg+geo.QdD[t];tab[i][t]={p.x+p.vx*geo.Qbz[t],p.y+p.vy*geo.Qbz[t],r*r};}Qab tab;}Qgs QhA=std::vector<QaC::BallPt>;Qax int Qbl(Qac QhA& Qah, Qac std::Qar<Reach,Qbr+1>& Qcg, int earliest) {
for (int t=earliest;t<int(Qah.QdN());++t) {Qac Qaa dx=Qcg[t].x-Qah[t].x, dy=Qcg[t].y-Qah[t].y;if (dx*dx+dy*dy<=Qcg[t].r2) Qab t;}Qab Qbr+1;}Qax int QaD(Qac QaB& f,int vx,int vy,QhA& Qah) {Qac int Qcq=QaC::predict_ball(geo.cfg, int(f.bx), int(f.by),vx,vy,Qbr,Qah);
if (!Qcq && Qah.QdN()<Qbr) Qah.resize(Qbr, Qah.back());Qah.insert(Qah.begin(),{int(f.bx),int(f.by),vx,vy});Qab Qcq;}Qaj Option { Qaa Qaw=-1e10; int kx=0,ky=0; };Qax Option QdO(Qac QaB& f,Qac QfP& tab) {
Option QaM;Qac Qai& me=f.p[0];if (me.cd || std::Qaq(f.bx-me.x,f.by-me.y)>500) Qab QaM;QhA Qah;Qah.reserve(Qbr+1);Qai Qem=[&](Qaa dx,Qaa dy,Qaa QbO) {Qac Qaa norm=std::Qaq(dx,dy);if(norm<1.e-8) Qab;
Qac int kx=int(std::Qam(QbO*dx/norm)), ky=int(std::Qam(QbO*dy/norm));Qac int Qcq=QaD(f,kx,ky,Qah);Qac int end=int(Qah.QdN())-1;Qac int a=Qbl(Qah,tab[0],6), b=Qbl(Qah,tab[1],std::max(1,f.p[1].cd));Qac int us=std::min(a,b);
Qac int them=std::min(Qbl(Qah,tab[2],1),Qbl(Qah,tab[3],1));Qac int QcG=std::min({us,them,end});Qac Qai& q=Qah[QcG];Qac Qaa Qch=std::QaG(Qaa(them-us),-12.,12.);Qaa Qaw=q.x*0.85-0.16*std::abs(q.y-4000)+Qch*280.-QcG*8.;
if (us<them) Qaw+=Qfl.possession_value; QaS if (them<us) Qaw-=6200;if (Qcq>0) {Qac Qaa tmargin=std::QaG(Qaa(them-end),-20.,10.);Qac Qaa chance=1./(1.+std::exp(-(tmargin+Qfl.shooting_bias)*0.83));Qaw=chance*(56000-end*85)+(1.-chance)*Qaw;
} QaS if (Qcq<0 && us>=end-1) {Qaw-=65000;}for (Qac Qai& p:f.p) {Qaa d=std::Qaq(f.bx+kx-p.x-p.vx,f.by+ky-p.y-p.vy);if(d<447) Qaw-=(447-d)*34.;}if(Qaw>QaM.Qaw) QaM={Qaw,kx,ky};};for(int y=3020;y<=4980;y+=140) {Qac Qaa dx=12075.-f.bx;
Qem(dx,y-f.by,800);Qem(dx,150-f.by-(y-150)/0.8,800);Qem(dx,7850-f.by+(7850-y)/0.8,800);}for(int j=0;j<60;++j) {Qad Qaa tau=6.283185307179586;Qac Qaa dx=std::cos(tau*j/60),dy=std::sin(tau*j/60);Qem(dx,dy,800);
Qem(dx,dy,480);Qem(dx,dy,285);}Qab QaM;}}Qax std::Qar<int,2> teacher_move(Qac QaB& f,Qac QdK& p) {Qac Qai& me=f.p[0];Qaa dx=p.tx-me.x-4*me.vx,dy=p.ty-me.y-4*me.vy;Qaa QfQ=40./std::max(150.,std::Qaq(dx,dy));
Qab {int(std::Qam(dx*QfQ)),int(std::Qam(dy*QfQ))};}Qax QdK plan(Qac QaB& f) {Qgs QaW Qao;Qac Qai tab=QaN(f);Qac Qai QdM=QdO(f,tab);QhA Qah;QaD(f, (QdM.kx||QdM.ky)?QdM.kx:int(f.bvx), (QdM.kx||QdM.ky)?QdM.ky:int(f.bvy),Qah);
Qac Qai& me=f.p[0];Qac int t0=Qbl(Qah,tab[0],(QdM.kx||QdM.ky)?6:me.cd);Qac int t1=Qbl(Qah,tab[1],f.p[1].cd);int k=std::QaG(t0,1,int(Qah.QdN())-1);Qav chase=t0<t1 || (t0==t1 && (std::Qaq(me.x-f.bx,me.y-f.by)
+ (f.idx==1 ? .01:0) < std::Qaq(f.p[1].x-f.bx,f.p[1].y-f.by) + (f.idx==0 ? .01:0)));Qaa x,y;if (chase) {Qac Qai& q=Qah[k];x=q.x-(geo.Qbz[k]-4)*me.vx;y=q.y-(geo.Qbz[k]-4)*me.vy;} QaS {Qac int their=std::min(Qbl(Qah,tab[2],f.p[2].cd),Qbl(Qah,tab[3],f.p[3].cd));
Qac Qai& threat=Qah[std::min(their,int(Qah.QdN())-1)];Qac Qaa bx=std::max(350.,Qaa(threat.x));x=std::QaG(Qfl.keeper_fraction*bx+Qfl.keeper_offset,480.,6800.);y=std::QaG(4000.+(threat.y-4000.)*x/bx,1600.,6400.);}Qab {x,y,QdM.kx,QdM.ky,chase?1:0};
}Qax std::Qar<Qat, 16> QbA(Qac QaB& f, Qac QdK& Qay) {Qac Qai& me = f.p[0];Qaa dx = Qay.tx - me.x, dy = Qay.ty - me.y;Qaa d = std::max(1.0, std::Qaq(dx, dy));Qaa rx = dx - 4 * me.vx, ry = dy - 4 * me.vy;
Qaa rd = std::max(50.0, std::Qaq(rx, ry));Qai Qen = [](Qaa a) { Qab Qat(std::QaG(a, -1.0, 1.0)); };Qab {Qen(dx/d), Qen(dy/d), Qen(dx/600), Qen(dy/600),
Qen(dx/3500), Qen(dy/3500), Qen(me.vx/360), Qen(me.vy/360),
Qen(rx/rd), Qen(ry/rd), Qen(rx/700), Qen(ry/700),
Qen(d/1300), Qen(d/5500), Qen((dx/d*me.vx + dy/d*me.vy)/360),
Qen((dx/d*me.vy - dy/d*me.vx)/360)};}
#ifndef FLY_INC_
#define FLY_INC_
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
QaW fly {Qax Qad int Qbj = 512;Qax Qad int QcZ = 12824;Qax Qad Qat kMvPerSynapse = 0.275f;Qax Qad std::Qgv kOutDegree[] = {10, 16, 70, 70, 86, 52, 88, 37, 32, 22, 115, 92, 119, 62, 14, 12,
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
};Qax Qad Qai QdP=fwDecode<19236,7>(U"𰨴𘜓񐃵𠔆𕰖񇇠𚠨𗳎򆍦𔎀𔋄𘉠𒆋񈋪񣖦𠄆𜁉񯔋𒸁𠀰𒀨𳽔𢮉𞐠񞈨񓜾𰢈񱧌񐸨񑇈񂂬񐀋𕭙񖀈𚲟𱽔𲔅񔸨𘇺𙴙񐉙𒠂𤈈𕨁𱊠𙭘񄈶𘴁񐎴𖁴񊠎𨀂񀕙񽜍𐘁񩰟𐠌񐛚𶀔𧆗򂧎񒧯񁾆𰂸𢸵񰡼𘅗𰈊񇊦𖂑񠆔𗐑򂶶񰐔𓑕𔵘𠩨񸧤𠨊򊨶𐈀񤔖񀀇񈁴񛜋𑒩񈤲𓀯𡖣򄂜𰔷񖁈񌀝񤒊𐚡𹢹𐐫𨑃𑆠𩋕񐰏𷡔򌀦𝠊𸄗𰐊𘤰𠋅񡄔򀈕񫜞𜈄𝉂𛍌𖃔񬌮𜄶𑍋񄃇񊚭񱢒𜓹𿤅񐵠򃁿𐀝𬸊𰆴𱡟𘢠𐙰𙬅𰈉񣓎񝐌𿑢𠆚񄠋񈲶𤡑񏗚񐙢𲀈𝙸񂞮𣙜𜱘𐄜𖮽𐂱򉤓𘈄򀕟񐄉񑟳񗜉𒀨񬄺𔌶񇁜𜒸򀣄𒁟𑇒񎁮𺎄𴙅𞜴񁘇𮐃񣠋𕀪𡼃𑐨񃑆𰗨򋍷𴃖򍁏𚋲𠴄𰛅񙐜𔡇񞐬𽀄𤃋𭒢𐅉񛢱𠑌𒈛򀀒񹰶𲰊𔘄𾄴𤁐񡿎񸄘𑵼񒁸𓢬񀄤񐧯𠃂򀃟񈙇𚚌𙬀񐽋񿁌𔡒񑱿𤁠𢁣񂁐𤤻𧀢𭠦𓀀񀩌𠸞񰡯𮩒𐠐𢩉񰮢񅼡𰡴𛴎𐲗𴘙񐘕񕘸𖢀🃘𺌔𐅀𠨅𠀉𠠇񒔚𑐀򋆀𔝗񡌍𑺀񮖶𕊛𛄄𨰗񦄋𒶠񠦾𔞀񠦴𐁟𡧢𨠢𸙲򁮏𑓺񐣌𰨧𴰣𒠜𘱜񮠊𦰇𔓰񨆍𒰎񠄍񈃍𷸈𓜁񖇈𒄶𥇬񠅆𗱪񜂊𬗆𛮂񀅤񽴎򂯈񳼎񒉆񑈈𕵄𱴋𐀠𓦫񴁙񐞣񽁘𑍻񹀜𥁀򃙮񐠯𻱄𰄴𨵣񐘐𐍌񜠌𧡈𤘢𘂰𖙟𨄄𠈖𯘄𑮂𴎲𑀎𯲕񠂬𡼏𝼂𗯰𔸂񌯐𔎁𥎢𓀥𓕗𒀀񍁌𵤄񐢌𶀊񠰭𖑁𶠥񖍭𼀄𓀇𝒰𶰋񌁶𶰋񥓊𱒩񭂊𘊨񍈇𰌈򈸶𑱹򁲯𱠈𒜉򉖦𔂆񞙍𬀃𬛬𸸆𚁐𘜂𞙲񙸈񚝒񱖪𒅋򅵷𐠅𚋳񨀍𯀚𱾄𰑤𚹪񐢘񝀎𐘈񐩨񬠎񘉬𞪀𡉙𠴢𣠄񆌆𣡔𚹨𠩷𘡐𜀝𑪍򀀐𘁚𣬆𤁠🐀𑖦񅅞𑉤𓁡𰁄񓀞𤮃𖛅񠓔𰔤𭹵񑃓񵹉𑃅񬣋𐰍𑔴򋀱񰭴𪠥񰋽񖠘𧌫𢀪񕾥񆀞𛀛𨔲𘂐񌈎𠲢𖄒񀄈񡛷񀠈𓄨񥝖𐁎𨾂񨩊񲔡񟂉𐪋򋅽𑠖񜼂񈀦𫨎񉭦𒯤򀔷񐘟񰄢𑠄𕡡񚬀𘄄񦵤𸀅𵦽񖼈𓞋񜀶𸀮𸛔𮙢񆀟𡫂񰡵񶐙񘐗񹣰񥠒𝗞񀄨񰕬񑸇񗺒񶶆񧺴񯑃𿰆񴋊򏬋𳿨񆧽򍝤򂛱򅾾񦻷񇹅񂪅𻾁񇖜𱷵򍿺𭟂𐿄𥧝񁿅񺪊񐕧𿴩񝶆򏐈򇷰𠟭򋊷򆲅񷽭񁶣🵾񥷾򁄍񍽆𢛾񕾠񟰄𙻘𑿘򎳝񜐄񙼈񙬄𒐙򇸠񜗇򎳼𢆉񿽲񎶽񿽲񊲥򀣯𶈣񳽇񜩷񿽑񁙤𗵾񐢴𗧻򎝊񹍍򊿇񎋝񻽫񧟷򌐭񞏒񃆄𯟬񖻒񏄕񷁔򎐄𚷝񫟪񗴔񶿛򅅩𡬑񳄽𵍓񧵕򍆱񟬃򃻂𡧳򌕐񐎷򅾜񿡴🺿𤦴񚈄򏷡񱕨򍟳𮹌򉾝񹋉򃢍񑯭𫬡𯰆𳝂񯠄񷿦𾯳򈢺򊵥򁂬𒫯񳾑𞆑𷹙𮰗񧽳򌵏񿴊𵽨𐋺򎨵񃊫򌉡𨇺򎏍𲈙򈿐񎮼񧾜񎭊򇾍񥑆򃱌嬾𷪚񏌯򍒻򎠁𺕉񊿕񹵱𙾟񲺸񳟫򁄻򉋽񯷕񑛀򏤋񒫽񅏽򌅈񉌅򁾄򍘑񻼋𸧝𚟼񎫗𹄁򎌭񣔀򍟱񤘬񺿿񠑳񶾻񱪯񳇋𿼻񪁓𯇼񥏘񱀀򆰷񀪊񉁈򏐆񲲐𴿶񧴵񫠃񷺮𨟶񦠡񛧟񻐥򏥟񚀢񯐄𧞹𒤵𰱩򏨅򄰪񏤭𜇜񏶈𧘠򏐄𵉖񬿭򊌋񈙅񷷥񪑐񷶊񕿵񨨆𑺦񒈃򏠶񖋫򊿢𲹜𑿓񍸃񡿂𣋔𡿁񏦙񻽊򉟰𾢈𶸩𕼟񆚫񐄇񶟧񲹊񏑬񳹢򏉜𼠬򎟰񟡝𿟧𘉴򅟥򁘇򌸭񾥭𩴱񯺽񿜑񏤃񊧸񀯽򏉥𦜩򎦈𷝻򉌸񖉇򇺼򋆵𓸿𪛖𵞀񏓎򈢊򌿱񮨣񡾩񧏴𺳃񕢏򈯍𿬋񪜛񯈁𒡚𲿧򊌈𪥑񳹽𪊕񧶈񅐮񦄄򎰸񔭃򌑌񛅁򉿣񎚋𥾔񎼛𣽁񗘀񞪌񎭸񡾈򇟠𢼁𓝨񡍉𓕯񶰊񏣕򈊘򏁖񌙽򎰁𾅃񿊻񘩨򎯹🪐򈿕򍣮񐭇񶨀񈓥🸐𵶊🫿𙠬𣯾𑈥𠇳򍎆񰄯񷾚򍡯񿼶򏎛𿼨񃨋𷺃𪤵񙀄񏒥񇱳򎊢񧦄򎃤𿐼򉿲񮸺񦿐𭳉𰿦𮗲񤿋񯻚񲾻񭐄򉐭🲔񬠖񮈂𕐖񶐈򇼠򆯵򇈰񬌉񿼩򍄝𯱾񨭗𙓹򍾷񫌙򌔩𦅡򌧍𠫅򌬴񫊅򈾝𣅴𝼿񎟌񡹈񏋵򃑅񎟹񙽙𻟫𿨤񜿟񮧺񘏷񧻃򋢧񿱒񘯧񗴋򀺞񟤃򋽄𙿵򅰜𞅧򈊊𯇙򃿼񝣱򏻌񌿭𘵼񎺗𻴅򍿌𗂐򀾝𿉔򊔭🥇𡤑񏇿򅒸񳿻򉒭𠪡񻿥񮐡񏲄񵗉񫬂򎭇񅤃򊿧𱾤񙴣񇑦򄈌𯟍𦫴񎯻񻏙򆿕򅴹񍋥񟻓򋵅𯯿񊭹񆟽򌭦񛝟򅾾񦼋񫲉𸩽񜎇񢩳񜖄񍵐𴒑򍟳񭩪𹺓񮂵𘳟񏶙𗰨񯘅𦯼񘯷򊺿񮻉񷼵񟉖񗲆񭚂𱇿񍙍񯤅򎲺򌯙򊿂𼊫𱾃񟖂񧂈𯞬𦒴񎰁𐣃𚿵𸶩𔟠𞣩򃟥򄗨񴲻񹘄𕐟񧺝񺹅񯬉񋼽𥧺𣿟𢷾𓳦񆯷򏂍񱕣򉶋򄵁򎎈񦞑򉂉񯓭򇿶򏛎񣹉򀼪񵈊𖶀񵊊𦽱򄄔򌮘񓼈򏹴򋾂򏕮񷽀򌷺𛼲򌭸񇼅񘲾𿂀򎽭𷯥񏬣񛗽򍟽񯎈𢊜𜓜򌟽񯬳𡾱򆉾𣮡񤫎𩧁𯱹񖑴𣴞𲥑𯗺񗕎񄯩򈳯𐝟񻿩򏃠񧽏򏐨򇹷򀅣񷸴򋚠񇹮򉞥񗼉򏰢򇹳𡶏񿶉򁰭𫟽򎞽񮭟򍣍񐫃򌄽񓈱򌫁񨊿򏳉񪡅򉿫񏒆𕽟񫟖񶥊񯹙񚣈򎐁🴑𕟠񟫵񥿬񿻝𭿼񼆨򈟕򆶟򅋝񺖗𹗃񟽣𚢮񯲥񝅇派𥖰񟬅񃇑𦿵򍎀񺎫򈑵𿌇򈍪𮙑򇿂񒩯򇼖򍦵񫻉񘥙𛕼򎟞񓓮򎃣𿆑򎈹񙊄񏪀񼈉򏳭𵁅򏹨񠤓򏦬񙆽򌠇񯌔񥿌𯎨񞈦񱕥򎕿𚿾򅀊񰠊𺹶𹤀񏳤򀢱򎈩𐵦򎑭񼢰򎖭񐕉򍠄𯫤񠿗𮾛񮿧𯵚𩿍𯬃񳿍𮩥񅾕򉏬𛩿񘏠𚬿񙯇񒜧񞯣񂰅񖏸𪙁񑣸𰡤񗥐񊦦񓃽񚬈񒡧񓺨񓂈𛫀𐅀𧰳𰐪𶔘𴐞񐄌򇀎𙠱𖶐𢡮𦭺𜇬𲩕񰈨𒴐𐊈𸂗񰄌񨈭񩸋𐪯𽎴𔎠񯅖𓀸𓢲򄃫𕀐񀂋𨱕𖀠𡁎񠝊񐣌񶫞񑃬񯣜𐰌𷹰񀀞𜒄𥭂𠁄񊄠𐀅򀇸𻘈𐼛񋆲𖂂𒙀񼁍𪁐𲠅𐋁𜔮𑠬񐥛𹁇𐗉񐀨𕠉򀄮񓋦𲛤񓠓񸁬񀆈񘤨񐀕𔶒𤰆𒨾𘈈𠓷񒪷򂄂𒫏򆔃񎬅򀣰𖤿򂚅𨈚𠩣𴩬𐁠𓖇񘈤𖭟𸈘𤌂񈄈𐂺񤰎𨋿𯀄𐦀񕃌𑁖𒩀𤂇񍽺𨁂𜁽񕯈񰢌𥊜𑃨񔚖𑆠𸁹񑆪񠒨𐠃𴄠𚠐𕠏𬀒𱑾񭚚𸐊𵞔𐊫񓬜񰌎𡄍𧐊񈂇𻨏񘄎𲠊𔸎񀙚𚑟𗍘𝴔򀚢𐂀𚴣񌁆񆆮𓀀𐉀򋖏𒅇𡄌𐀷𧆣񙀈𮀐񢢪񐧍񹥬񟀐񃼦𠓄񫤻񐡛𿔮񰐏𐄦񉰙񐅦񀀎𗰎񌁎𜃐𓍃񐉙񲍎񈩂񺈔𠀅𜁤񙤌򀅘𑄁𑾀񘈞𔮭񹫛򌥂񻏍򉿯񎧵񒿌񏋝񻽫񴝩򌐭񑕤񣝉񏟺񓪆񯳘񀓴񏁵񽪒񎟺񝻕񘿏򊗙񀪅򋆘񄣵񧷅򉨟񟤄񱟌𭟷򌮍񓒳򇾾򈨧񑾦򏫹𷼰򋤹񷼋𤿾𚝾𴰡񖼇𺿳񗺅򏢦񋓽򍠄𯭗𐟨𯸫񓾷򃪛񁬅𯽉򀝖񏩜񠁰񯘂񇲮𕿵𧶊񺿿𧽪񞿷򊛗񞞏񳼥𐽒񷹙򌲨񗸆񝐳𤗻򏚹񾯿򈿸񏅉𝾄񀏪񭾉񑟭񧕉𓝤񡏉𐊭𳨂𯜑񦁇񏀀𝖑𷿥🻠񘟗򌧷򍎍񴖉򅄽񧻴򆴔񯬆𓨼񁯾𫬢𴧵򌉺񷷴𒰄𱟷򏑡񒉗򇿨򁔓𣼆򍒂𘍾񬕍򈎈񇊹򎞈񿘗򉦍񫏭򉚉𙅫򃿗񻉿򉶍񡚑򏪈񢆑򋆉𛲱򋲉𑍿򇿤򊈹񇻅񬼛𵸂񄺉𒙾𠿡񝠆𴺼񷠊𠿕񳤊񴽽񎼚򎘒񛽭񽇻򈩽񌄉򉖌𼃫򃾘򏊆񱻖򏆙񓼐򋘰𧺀񌹯򏝀򎐑񃼳񯗅򈊌񰄯򉶍񓃷򉾋𬚱򁿾򏨓𷼍񪒉򁿶򇯱񇽨򊞯񳻋񼿱𸸂𤿈𲔂񂧋񍴌򎭑򇹍񼿖𕽾𤾬񹂊𑕡񃺅񢿌𺾂𘿑𗧾񂾬񔪆𶺒𕣾𘿪񴲊𐺶𑗽񏫥񽥉򎀬񈒌򎐪񕢀򌟴񯠢񹿒㒹🿁񯣤񡿋񮪲𳿏𯱽񖿐񯶢񮿏񮚒򄿒𧕛񨿥𩢚񊿇𮜒񩿖񬄂򅿎𯈻񡿋񯃪񭿕𯄻񌿆𯈃𛿀𯹒𸿌𯲔񊿣𯃢񌾕򉏊񠲩񘏽𘵟𯽙򀱚򏦱𙰈𭬩򁸷񏣍񽰑򏣕򀄟񏠍򀡳񯠯񺋴𿽛񓩀񏬝𿑲򏦥񿈗򏡅򁴱򏶵򀴹񯡑򍭧񏽭򂉘񏤨񵠛񏢹񭔚񯏉񧮜񊏹򇷈🿰𗰔𯯷𧱦񀯱򌔈𪘩񻹙򎙛𷴁񕽈񮔆𜾹񐸄𑽽񽹍򆐢񗸉򏓚𯸋񉀚񟲇񓀝񗶇񙻴𢫺򏙋񙨓򍦁𞿼𝿳𣻾𡿪񍲅𱳈𙋼𺐵񠥗񔠯򌼮蓳򀕵񯠈𧽠𢏲𾤢񯠎𓄜򏤵򋭸򏈉񗞨񯐇񗽐񮟻𗶈𞏫񗅖𥏲񞭄叫򉡋備񺑔𢆃񈋦񒏉񈴥񙏚𹭃񐐂񱘋𯮙񲅛񏠽񡭷񯠑񽐮񏠍񚘜𯪙򂽎񏭭򋹋򏵥񀆶񒏚񘞧񒐂𲔣𯽉𷱿񯤙񃻅𿽛񆍠䩶񞡾񏬜񯼔񯬱񯡧񯘈񧳚򂯱񶄈𕦓񧤄򄠈񧓒񹯿򇫲񾏷򍼅񾵻򂬁򌸽򅃻񨾱򄯸񢏻𷫿񔣑򋜍񭔄񢿌𹧳򎃗񔰑򊶬񲒖򎃭񵭺𦾫񺐊𖿔񓄅񏰣񲼹򏴬𽁫򎲬񸁓򎖭񶣇򎲭𷴚򍀅񭱪񜿾񯬴񎿎𯩢򁿏𯸑񮑩񹇧򎕭񷢱򌠆񮲋񃿋徚򃿗𯁤򀿘񯦒񕿈𮥁񾋪񸁸򎑭񦶊򏖭񔠩򎄭𓅱򎃫򉒁򎺭򄈐񃺱򇺍񰿒񵬊𖿏𱲂𘿑񯤊򎞰𷼱𷻬𡦗𸗽𛿚𦇹򎓂𿠂񳼺🯳򋚊𻒇򁿾򉲏񛼷𻅛򃿮򏄶񳼔򏎵򋼤򎍒񣼒򍰵𗽾򎖒񳼤򊷏𿼘򅧺𧿶򍐴񧽄򏋑񳼔򅓮񃼺񱻬𿼪񤣎񏼨򌙯񯹉񲾚𚉾𔾇𵞂񂾓񒠅񏶥񓦐򎀪񕢄򎀭񷔩򎗬񀳗򌿾𯔬񵿍񮸻𮿋𯵼𑿅񯕳𛿔񕡰𸿈𯹲򀿔𮴢񌿇𯹓𚾯򈯏𰱃𿼋񸯗񘐃𰴃񟯲𔄟򈯎񳌋񘲰򁿏𯑂򋾭񳯾񚺇񕏻񪸩򆰉𘢿񑯅񫅉񖋈񲹋𿸫𞖀񐋭򎵢𬕱򂀭🖋򍟷񬊋񀿅񴰉򁜭񕏪񫈩񙯁𱵣񑻙񱾻񾰋𳞃񏺍𰩥񏠂񇼲𭯴𗸄񖠅񧩐𝿷𷁴𻯧򎣜񎚕򀔖𧟭򎻲񞖯򂄀񔆯򂚕𤅉򄬇𳢔񇽌񓯹񗾩񜯿𐁰񯡁򍑵򏠴𣰴񏡍򄉳備񢀝񯣁򍝅񏡐񁜅񑮬𰔃񔐃񳇋񖔃񬿓񯶥𡾑񻵆𤿃𯙛񷿎𯺚𶿏𯂵𭿎񭥅𱿖򉧒򎐭𻤚򌠂񯲥𧿄𯽜𕾟򃐂𿱈𯹼𧿆𮩫𢿂𫗢񐿾񯥪񉾥򇯇𮌑񞏐񱏋񏹬𪔢爨򈤭񏷂񈺅񜦵𒏿񤬇򈷍񑫛񺎋񑰁𸲃񔕀񤿗𮗴񺿔񯶄𰿅񯁪𼾣򃏆񛌧񺯫񀰅񏬭񔐢𯈀𗽊񆟹𵕜𻿫򏄍񀐵񷽁򏏛񧲇񅾑񗤄񙿉񖼂򍗄񺢉򍣷𛷼𙛎񝤃򏛍񙡽򌁀񞪇򌣍𳅁򌳇񧨍򌈽𙉑򌃴񥌎𔂷𢔇𠂓񓼊𐒀񥈘𔒔𐠚𝂀񢂲𒀓𑣱񔂬𐮷𜂅񷅰𔰁񰆆𔎇񹃴𔊀񠢨𔂁𲀌𔂂𞬰𔌔𷥶𓁍𝥰򆂬𔏋𼍯񔰌𷅔𘆀񸂁𤀆𔁖񏙩𒍨𡾍񱡦򋗮𠆢𝹅𰼅𲅧𐐁𰅾񅐆𑕆񋰎𔘃𮻪𧰆񀜦𣠓𛕐򇺨𥏲𗱸𞟰񗨘🯼򇺄𧯲𗻐𿟴𗹎𱏵񗥒񢟺𷼆񇿷𝽠𯐀򇰠𾿺񷸨𵏳򎣺񈉭򁔁𐿗򂓫𰖓򀔋񎍵򁔊񒧷򀜊񼋳򀄉𚚯򀔄񌧽򀤍𜊷򀜊𜍷򀣧񃢗𗽨񠿱򎬊𚀏򁃭𸙓򆴌򌘕񷿡򌂖𧸋񽥍򏸗򏍜񯹎񙪐🅩񩿓񜀄𝿜񒌄𙾩𗧼𙿫񝸄񂦗𧸏򎼦񿸝򍠒𯸴񎙵򀔄𜽿򂄊򂲭򀠹𶑔𘂨𚔆𘍴𒋍𨆂񸊘񘌊𐠂𝋚𑀉𓣁񲀌𭃺𬎦𑪓𞆤𒤑񨂑𐶶𢀨𓮰񶂧𐹓򎂢𖷷򊄮𜎅񡥋򀟘𐃂𐝀񅱜񒀢𰎕𜀠𱃤񜀰𱟔𥠥𰏌𽠥񲊀𕢈𙥂𨖂𳠤񄸆𼰊񕃘𵀊񴢼𱜍𤠦񿹈𱟽񿼱񰟭𞥴񝾧򋗝򌐍񵪈񱟣򅕦񴁫񧯓𥐃񯰝򎶈񰷧񀋥񗽃򈅴𱉅񙟧𫧾񹳋񰨇񉷵񰈇𽟳񧽥򌏌𯰗񠜉񧘅򍷄𯰥򋐚🯾񳸑񈯾񓾃񁷾𳾏񄷾񈂨𦀆𑔁𤗮𖀒𒆧𐄨𘈪𠄌𔲁񈄘𑢋񈄐𒏤𜂀𠆈񚼊𒀸񯴗񌗊𘆯񂰎򈅈🸈𘂌񸑄𔢜𠓢񅄽񀐴𙥰𘈰𕚎񰄍𨂛𶘎𰄖񮱂𰍥񲇐𴐓񱇭񀎥񵧰񏆦񿺼񯟰񟾨񊟰𿢋򇍝񪗟𠟘򁚍𒟵𵤃𚙃񠦉𓟳񔗇񽲀񅾸񏋨𹿰񈄷񷾥񏋺𓽟򆞽񵁊񏴕򅡢򏎽񵛊񏀕򃚾򎠋񿂐𾟤񟙹𯟣🴘񁿧🼕𤟦񿓌񇟝򍨂𸀓񲈉񼛋񰐕𴕴𱠰𐔠𰞬񳠤𒌈򀀮𰙉𲀤𰜔񹠜𒰊񼙼𱐔򌚮𰐐𰝴𰐎񽥬񌌾򀠦𒰛񉟖𱜌𥠥񑶜񪠱𐉙𳀥񑲤񂠦𰙷𗃏򌐯򏁜񧎰񯺹񮨻񏁕񸹒񏄕򈾧𒞗򊂎񏱆񋾆񏺖𕾐񏆷񑾥񣊁򌙈𓂡򌇤𒘂𐬤񛊜𕲁񈪘𔨚񲀔𜜀񫢘𓁕𺋨𼃵𓤾򊁄𕉮𴰆򁪊𕦀񬨸𔚓񔆊𔎸񢇬𕲆𘁲𔂶𙤺𔎀񰜟𑬁񗃮𔌁񅊆𔨀񝫺𕲂𗈶𒀏𕡢񐂍𓢰񚂗𐽢򂁮𤫵񶀬𤅷񕡉𑀔𮆉񂈗򀀐򍀞񁮇𗉭񠣖񐦡񯾏𑇒𘂹𒭡𮂈𲸅񺀬𫀪򄚏𝵱񘂎𔠁𴂊𑗂򀂔𐬟𴜆𖢊𐀱𑴖𰂉𐦰񬃧𐶲𖁀𴀗𵞅𑀖񟺎𒃁񾂍𗗃񤂑񷂘𓀑𐨢񀂇𔗶򆂓𒃐񦂋𷟶񺀬🀳𡉃𖀐𴄅🄀񼎒񏘦񝿇򅥇򌕋򄊡򌁋񲈹򌥍񙯽򌑋𣉿򉀃񉮙𓾃񎉇𑾄񎋆򃽍򅠅񀱅𸟈򏰈򇨭򋿫񏃬񧾜񍔇񫾌񳩃򌭊񚽽𱾈򈈍񓒙𯸯񸚗🹕򎫤🳿񥿱񕴄𝿐񝘄𙾏𐳼𑵍𖻼𱯮񓼄𝽙񘔄򍿗񕨄𑽣񤀆𝿎𡫾𹽤𓳸򏣍񵄡򌕍񤠑򌭣񧰆𡿈񤔆𱿙񖈄񕿍񕈄𡿎񘐄𑿱𠷾𑿚𣗾𝺲񙼁򏩍񖂕򊀃񍮍𵾔񏻫򋾚򌥹򌁍򀪃򌉍񛃵򊀅񎦗񳾐񷨕򌕍񳛰𡶑𚗼񁺆񆹇򍞥𗹁򎍜𗸍򌫔🵿񩿏񕈄𡿎񗴄𢮗򇸏򏢞񿸽򄌤𿸕򈟗򇴍𵺊𞇼񵽢񙤅񕿂𫯽򏍍𕉓򌊊񬤆𱽫𕯼𹿽𙿽𱿐񣐆񭾘𐯼𙽠񡨆𾧏񏸙񢾹򀤇񅢘𧢿񰣃񚕩򏠒𒘎񯤴񮽏岍񒿉𯷔򇿒𬣺𬿂񀃈򎶭򀑴򏧩񰗰򌿮񯠥񽾻򈮸𠴁񑮑񠹉🷧򄇪񯰄񞍍񮳤񾿫񪱎𒓽𷬀񏢣𛂸򍀆񯥢񥿌𬓫񱿋񾯼񡰩񑯘򀾭𯯹񓐟񏻍񢵔񏠭򌩟򏐃𥸲𛯧򋪬𨦡򂬊񌮥򂹳񔿷񧼈񪑑򂄅񔲏񳼱񎦢񗸹򎧖򏹛񷃢𿸃񙾙𪇿񙷘𩟼򏚻򎟯򏓉񙋿򌯍񟫅򌻌񇌑򉿺񍱫𝽟񦞼񕮇𠞕򇜍𛞋񓈆񏺯񒊢򏂛񁢾򎰋񿎠򅠇񞑠𕿤񞹡𲟦🲭򎟥񽧱𭎱񰨉𭒱񵸊𠒁񗿋񴧋𿨂񣿏򌓁򎠉򎨋𠼡񰈀񟆟򉜎񞿭𿼐𭿉򈸄񐉧񰦇𫠣🩜񄟰𿢘񧿪🽠񒿨񟱤񓟶񜐔𡿢񿩨񒟪񿻤𷿛򌌫񔟪񟬥𤟣񰐰𽀥񰍠𡠒𓬷񛌟񒄉𫀓񒗉𙀘񔂉񉃸𴿅𑃵񰻍𖵼񦰎񷼰𔁢񓠍񜂏򆘢𒹪񠃳񟻹𷹤񌟸𶼤𞟧򎌌򆍵򂼂𠍱򁂶𺕳򀔍𠊱򀄈򀬝򀔈𾏋򀙩𺄣񳿡򈡕񷻕򋏛🹅򌜙𷸕񦒜񗹱򌘙񯸘𨠱򆔍𨒙񿾑򍜞𧸃񼮄𢛴񨓑񷿭򏏖񇺃򎧎񷿱򌣑񏺃񰓕𿽝񶧦🸁򏅈񣫼𲢻򀨀򌯽򎣨򆓽򃼊񚎧򀤍񥾚𷼸񾿳򍬍񒹗򀕤𶯫򉔉𚻟򁓼𲦳򀠒𬯩񡄈򊇕򁃀𜊧򀄌𢻙񿽭򌗛񟸉򌡓񯸫򎛗񟶆𓒔𷶃𡿕񛴄𧎞𰈘𒁍򈈢𒪄񈈺𒓉񠈎𭅕򀈦𓅏𘍠𒻉񸈠𗠇𨈆𖪸򇱮񁕙𐄪𜠐𡝞𧰙񰆕񅈆򀙺𼐝𠉘񨐚𠅅񱡜𡜣񐢘𛔞𐡰𙬈񰤆򈺎񐠑񂱦񒯀򈭭򃽨񚿈𯨩𺐣񛡔򎈱𘫾𘼎񹾈񏶥񞓉򎈭𹃵򎋬𴀽򎊭񾲾򎀬𹿲𡯤𳼃񮿍񝘆𐿳񛺆𾿪񻴊𦿅񘸆𼿉񍄜򉋋񹊋𸒇򈢍𜂗򈩸𾆃򉞍𼋃򉞌񨈥򈪌񅇁򉙻񥄅򉾍𣃭򈒂񨇡򈎊𬒥򅾸𛈉𧺁𺻦񚰄񎌤񒐤򎂭񼣎򎌥򀑄򎂤񼐑򎃬𬰏򎏎𹀪𒇂𵮚𞁅񵐎𒁇񌓆𢁇񵶍񐊉򁂁𒍂𔼪𒈐𕢁񐈉񚾎𒀰𸪆𒃭𹼆𛦨񬂊񪀫񙬉񍒥𢄯򎌬𥆻򌟬𞇒򇾝򄐇𙆿񏦮𱕣񤫚񚘇🸧򋊆񯡑򌄛񯈄񷽶񶟿𷈆񹿼𱯶𓞑򀅖񤐚񻬸񰠜񢘙񐡸𩣧񔠖񑞨𐄋񱋬񒸰񟁋𐖸񊁈񐑠򅁐񒢛𨁅𐙻񪁊񔅸񯀺𕠐򂋎񞀓񵫎񐲣𻁇𐥟𞇀𹦳𐠄𐛳𜁐񐷰񈁉𗸲񎁗𐐘񦁐񐗒𧁄񐙝𺁄𼄺𒐙񔀦򎀆񮀘𠟾𯃚𺿄𯷒𐿁𯸛𷿅𯘺𘿀𹠅򎂭񭢰򎝭𲱺򎖭񰜺𾾾𳠂񂼬𐯼񏶥񕅼򎐭񺢆򎑹񙊆𐤉񑼄򎖦񢐳򎕘𥐦򏬭𱴋򍟾𨑪𕾟򉏖𮧿񀁲򎀭񹌒𴿵񸞊𖼺򉤮򎅱񫼎򊠂𘁾񔚟򈲌𫆅򉖴𸯵򏖹𚿸񐤨񎰎񁃚񈀎񈃨𡨈𑔞🞜𒀖𥼯񸀌𰀾񵔌𐕅񭆽𒆃𢷃𑀊𓯃𖁎𚯥񲃨񸭺񠽐𑝾𘿈𛛾𐼣𓣿𼿴񋤟񽊣򈒋񁆹򈂍𘗇򊘇񐓃񛾞񯨉񋸟𮯺𓾒𸗼𣸮𐟸񫾸🯹𫾭񂇾񣼞𚯸𓾸𣇺񓫼񇠄񻼖񀯿򋼤𛇹𓲍𸧼񫽬𪏼񓿡𛯹񃾭𡟺𣼌𤯺񫲶񽰏򋐖񯰝򎌠񯲥򈐔񏰉򎲻񯰐񚂪🢜𨿢🻠񪟫𯋻񏂕񂷿𔟹񔚇𔁌𲒅𑁬򅖏𗁒𱍄𰈤𧙩𑃠𥹮𐀅񱪵񁠆𓐇𐝐𘁱𖎗𠙊𖈞񀑮𜴎񀐎𖀖𠑊𕕾񳠚𣀊𒐞񍫶𘄠𖂉񀑾𵂞񠀋𙆏񼰴𝳕𰷜𵧣񴨉𭨡񰾥𴿤񟸍𛟡💸𶟤򁢐򏄜򉿽𪺔𵾛񍯇𑾄񎋆򃾎񏮶񱾜񏩘𑾄𿰴򇾒񏚫𑾄񏑹񽾎񍣪񇾫񏅤񒀀񏯨񑾢񏢤𓿮񍅸񳾐񏊻񓾒񏈚򋾐񎅸𝾖񏆶񗽧񻟍򁐍𐝲񱶋𚟸򅀍𛟑򄩌񯸹񢠺򏋝򁙏򏁽򃔓𣟳񔴆񏺵𣢄񏁔񡁜򏈝򆈰򎐊🹭񈿻𾮛񄠃񾛃򉅝򇩦񏈕񰃉򏀝񳹢򏍝񲠶򏟽𷁐񏊵񝰝򏁝񮓌򏎽򂰓򏂜񤘶񏂔񱪮񏁵򅘫񏁕񃹮򏀝񄪸򏽝񴹦񏁕򁨡񏈵񂳔򏅽񤾡𛟲񇻅𔟽񏢜񏳺𿾄򄢏򌙋񦁽򌧊񙸹򏛊񣿦𚮄񗹉򈎢𗺥򅟔񿹡򁇉񠔈𺭛򀜄񮕹򃌆𦄱򂼌񬢩򀄈񼬛򀄋𮁩򀄌񄪕򀜍𺄣񻿝򌳓򇸏򊯖𷹙򌓑񧸷񾟓𿸑򊜞🸱򎒗𯸋򎏔𷺈𒤏񘄈񠍎񥘎𨁘񉙲𒯿򁨖񊆖𤖌񐠈𑨄񤬢𐀼𒋇𸀄𼲍𣼆񌄁𗈄񊯖򈈪񍅗𨈖𒚉𰈈𖶊񘆈񼗡񡼏񜍷򈐏𜜋򉄎񬆚񗀌񄷍򆘒𘚆𨈖𒹒񐄈񠅜𦨄𐮂𗨀𔎁񹅆𐀌𒧐񴂍𒑀򄂏𑧞𥦂򃁘𔒌񳥾𓁥𘅰򆀎𥅕𶫅𲀞𞎁𐳶񮀪𥀝񾑌𤅆𦌂񐋋𗨜𑂣򃲭𑃀𤦵𕇗𪪏𑲬𬂂񯁖𕂀񺢠𑀏𑎳𬂉𑣃񀂇𑑄𔂘𑪦𐂞𐤞𡀍𑑴򎀮𚃅񴓍𞀗񛖖񻭢𔂕𥟯񜌷񡼎𔅬𘔁𐸅񷾠𨞷򉈒𝅈񀂆𰁞񓠌𤂑𣸂𐢉񗻔𴌑𺨙򌙿𦵀񵏼𷽲񄯸𗽴񓯻𷴄񧏺񇲙񇠭񤔪񏡐񃐅񙄼񩥉񖐅񁜅񖐃񙿇񔀌𰓾𿱻򈡵𠔜𛱧𰧤񈠕񐠘񋬵񐐉𠐰𜠑񰉖𞠌𒰍𮇚𠨈񅥖񰋡񿠜𚳽񔠕򇉎񐘱𖁇񒗰򀁔񐐠񌁈񐷕𺂭񹞊𐿴񽂊𗚞򋆇򅗹򈊌񜃟򉚋𨒅򈪈𾉗򉾈񱉳򈢋𢃭򉂇𤋵򋿭񨑲𦸕񐐐𕖅񰐴𖌦񠗺𘿨𰐏򍡞𶰌񤽚𱐉񷃭񰈸񑠩񰉴𨠥񔾟𖐃𐊧򍍮𬭟𙃵񡥋𕀕񔘉𖯃򌀮𘀧𐫁𕀞𻶅𔑠񾂿𐴑򈂗𐶛𵃫𔘄𭽩𔏼𛦔񿹕򍸕񟲆񝼹񪄉𭾀񫼆𙿩񜘄𽚝򀙗򍷘🸑򎡞񷹩򍤩𗸑򌩡𷹍񮣚𗹗񎥝񷿆񜳿񷼡򍞢򇸛򌾝񷸝򎳨񧸫򌁣񿸵񉐳򀣦񰃻񻾥򌀣𧸋𽄞񯸻򏎧򏸗򉪥𿲂񢫖񇸏򉝪񏸗򋚧𯹗򍓜𯸒򋍝񇸓񙄞񧴉񡾐񨸆񕼘🣹򏃄񒈛򏪎񢂆𔎁𜄸𔏗񛴌𦬈񰈠𚁇򈈨񖢰𠸅𮜢𠈊񰨜𔃌𮩙񨈞𒮗𐈘𔍽𔀰𒑆񰈠𓢑񐈬𓃉𸆄񀆌𗜄𴄲𽂄𮯉򈄎񴂾񞨊𐔂񣢖𔼇𡎦𔌃񇁮𔜀򂶂񠣠񬠎𔁰񣨎𨂍𬤆𬁪񖔉𐠥𙗬𔇣𦀆𨂓񛌌񄃙񙴌𤁂񚠌𨁲򆘣򏊖񧹏񺔒🵿񅿋򂺋򎙖𯻇򌚤񿹍򆟑🸳򂾥򆓹𨎑򍤋𒻟򁤌񲈻񷾍򏍥🺕򋥮𡔀񂉕򀤋񔯧򃌌񬊙򍤍𜫷򂴊򄜝򅌌񜺟򂫵񬅩򂔇񴰻񿿉򀖕񇹇򌂟񟹑򂸢𷸥򎫕񷹵򎴗𿼁򏙭񷽡򌧒񇸏򄭖񯸒𔍈񠉃𚙆񠂊𰂒𠐆񄒊𚔄񌃳򏩈񰯴𡈄򊖎𠨾񭺚𠄬񖀚񐅸𚰑񡕈񄐖𢰰񚐌𒈂񀅶𫀄𨏚𩈅񈂮𔂴𗢫񔀠𔭈񐆉񌁷𤈆𴁎𙠆򆼗򈉾񀍖񸈐𔥖𸉴𨢓𘈘𛥆𸂅򌅗𧬇𔁺𫬆𴸴񒠊𐴁񸢰𔂇񽤊𓀜𐽣𞂤𑤔񺂚𐣅񲁌𿙠񠃊񐈈𧸯񐰊񐸑𲀥񰊹񔀩𽈃𱇤𢈜𐠂𰌼򌠮𰎠񩠒𘰅񼧌𳰉񜯨𱰈񀛦𱠈񕇘𳠊񍃶𳠤򃊮𰊵𬠥񐌤񒠈𒪽񍀧񊾹𑁃𺪅𒏠񜂏𙵐񖂉𒃢񂂧񶣐𔨁񮀆񄁚𛴄𦼞𰈸𒡔񘂈񐄪𠈇񜏝𦌆񄁋񖸌񆽍𸂄񄁩񭨎𔃗𕼄𨃙𓬄𨁠𽛼𸜶񠰍񒖐𠰪񧱺򌘀񐠔𹃄񒠨򆳔񘲅𺆅񁓇𑠃񐒲򃁑𑶈񇁊񐕡񰁌񐢒񔁏񐑡񣁸񐛧򊞽𛢂񔃇򊃎񌁁񑖊𢁔񥴔𙹃񨅒𑌢𴄗񧯢񓒑𛗵򏋴򅑩򍔖򏬍𫛇𧟺񫶝񏗿𛾦񅿹򍦌񕌏򈎌𴏋򉉣𠃩򉞌񋋑򉪋𷿃񣷊𗟸𓾛𿏼𫼿𗇸𓾾𜗸𣶪𕧸񫹰𔯸𪓸𛿸𓾶𦏺𳐯𼏼񣽙𠷳򏚌𮀵򇾖򊄏򋼞򆋱񣹉𼼌𲠂𰳚𓫼򏪭򁴨򎄫𔭮𾻊𑝾𘿦𴈂𠽨񛜆𘾧񱤊𺾗𓣾𦿒񋤞񽻏񃽖򏄏񟼴򃲳񧿘򎌵񧼞򏉫𘑿񲋏򈲋𐋣򈪌𻅋򈎋񧎑򉦃𶛳򈒍𚘗򉖌𦀱򋪍񡇽򈂌񄖝򋆍𷂧򈗜𲈌񈂬񅸎𘅅𭸊񈑕𢐊񀂲𣨊𸃤𥈊񀅍𗀈𸈙񃀌𑤂𧭚񞊞𠑺𴤒񐐸𔦳񠄌񀃮𹐆𐤁񔎄𘔁𺋰𘔁𣻺񀅱򂄕񐕍񁠎򀋉𷰌𸄌𨈆𔼁𴄄𒁥񞉤𙢽򁐾𞆇񀗶🔨𐞍𐛐𘁀𮼠񰀍𕇕𱰴񰨌𱱰񁦆𲐈𵄴𱤙򂵖𒐉񫽪𰕧񵇬񔉲񑃟񏼆𠯄𘀠𚂲񵣍𕺡񺀬񍀮򄿎𐆚򀼏𯞂𬒊񍻂񴇊𤡡򌙈𩴆𑽢𑷼𹾸񗀄񑶊񕄄𡿘񚰄𙿦𘋼񸁔𚔄𫃇𠋽𕺐񠑺𡐒񠅀񫠚񠉈𰰔򀉂񓐘𠅫򎥘򋋎񔡀񳝬񚀺񻤌񐠖𛹀񔠙񘤨񗚀𶿌񮂽𭿋񯭌񚾧򇯳𦗸𯵔𦿎񬢥򊿢𮈌𥿃𮌜񎾥򇯩𑉟񛮃񰠫񛯸򆍍򇰀𹀣񘭼𓀟񑏹𠞁򅯯񲠫񟯄񊾥񛰁񪽉񤯲򀪭񤐅򀙭񑏨񨓉񚯼𱺃񕯡񡙉񚰂񪱉𯻉򊅝񏠽򂄬𯵩򀌩񯩡򍔴񏤝񸽽񯘂򍈽񏤭񚄛򏘌𷘠񨿱򏃈񊨅򀜇𜠏򂔌𮌩򀄉񠸱򀄉𘠯񷽱򏅜򏸏򂰿񠟈𫟲񗺔𨯲𗼒򆯿𷹠𼟵𗹬𓏱񗴘𶟴񇼤񃯶񍈣湮򅡝򏡾𚐾𰐆𰄖񷐜𡂪񥠚򏏳񝠛𩙂񓠡񉟆񐹹񍁈񗳰񂁒񁑟𒅂𺠰𐀅񖢚񏀦𗚸񯁑𐘚𦀲𔀌𲀤񀋖򂭕񰣝񵿭𐐺򊼮𠄢񤄫񐡸𛴵𰨨񑳡򈹶񳁎񐗐񷁏𻀵𒆀񉔹𐀊񐱉𵁇񐛢񅁉𐱣𦁌𐕨񙁋𐫱񈁆񐒨򇁑񒗙񱁎񐔽򆉏򁡅𒅀񄒴𒅴񲺍𐈳񒌊𬐪񚪄򏮭򂖅򍿻񯤾𢌝𳰭򎃔񮥡򎺭񲐨򎶬򀑄򎂥𼐉򍟽𯵅񞾦򊰆𫞡񗠒𡒢񓀘𐩀񜄊򀛮񖠛񐗈񔠤𱁤𐂠񤜈񔠥񛋈񐠛񑅨񓠗𳝤񐠧򋹎񼀝񝻈򅴒𐀔񮡍𭿃𫘄񚾧򇝄𽟵񬸲񜿑񮨔𥿇񯬤񎿋񯗓񑾷򋐈𰠣񤐅񪸩𯳩򊠉񔜃𐿠𪁴񐿈𮕔𯿊񡇲񈿊𭐹񊥥𖀲򎀪𲞆𘹅񸨊𐿍񕠆𤾘𔋾𶺷񴎊𐱍𳲀񎣥񰱺򎥡򅐱򎚬𹡂򎑫񜱦򎂭񷓤򎄦񴱆򎨭񵥯򎈬𙱰򎁓񿠲𒔁𥅘𒔀𾷊𒇀𼳂𒁀񙳅𑀇𐱡񨁌񒥘𼀄𗞚𭀲𙠴򈹎񓖂𪀲𠀎𵫆񚤷򆁔𣤡𒢶򌈎򇗻񌁆𸑴𴌆𚆧𑸀𐻀񐱫𒛀𱡨𒇞񃜴񠲭🥾𔿰񋣅񼻉𲌂񂿬񻞈򏥭𲄓򎄭𿽮𐾫񍄆򌕵𻼈򏓜񛼐򏷏𿼜򎁏񯼼򏨺𳹃񢾱񴾊񴽴񜞆𴽺񝈆񄽃񮪿𪾤񐂄򏷬񲷖򎀬񑖚򎑬񾷗򎩲𒯿𼿍񳄈򏳫𡈍񼿟𫤬򏏙񟽴򎘷񧽄򈠉𸉾𲏛򈢉𖅓򏛂𥯺񫳮𚏸𣶨񉏽򍇝𸧼񓴳🧸𓾴𣷺񫼷𡟺𣺏𼇼𸂙𘀋򅶤񀐎𥌉񰔬𡶙񰑴𝑿񸠔򄡎𳰈񀁆𱐠񙏸𳠔񬎺𷀊𠜲𱐈񟊮񰨇񓃈򂑆𑂠𳲣𑇀񃂑񑀨𧠕𑮠񂀅𑀝𒄁𕀐𤂃𝀢𲻅𞨴񄂌𑑁񶂍𑍮򌂎񦟶𦠘𘈄񅁗𸉀𖡍𸈺񖇨𠰆񀘎𡣺𱻴𗻻񣘇򆃸𫏶񧿆𱿵񇾔񗯸𗰊񱿼񇹘𛿲񷡇𰠋򍁤񯠑򈝷񏥝񰕾񏡐񈍅񐎓񘨧񖐁𹋣񨯴𑌿񕀡𓎠񐠕𰑤񓀚񰥌𠄢𣬱񐢘𪜘𰷔🙄񰡬𩳌񔠜𒏠񜔉𕁌𻶳𒆀𾱀𒅀򂪸𒁌𒤂𜀴𶎅񐈸񓂊𞀦񔪊񘄛𻚆𣗼𘘂𚜠𔀒𑾂񼄖𓠫𐄌𑑬𼄊򎄺򇼎򇩭𞵾񋑅򉖅񺗳򅿮򅞯񳼜򎆪𙝾𱇧򁿶򎁱񋼎򌄜𫼒򎙱񣼘𑋊𴆴𑭼񘴐񳔄𘜁𴃨𘤁𡐊𘔍񰸴򅇃񀐮𚡱񰐒򈽮𠂪𜍚񰐙񰬜𰐉𔶠𱐘񬵚𳰐񼏬𱰋񗿩񐵄𾠄𗐐񍼦𠁪𖶦񠐲𕘄񠐒𝬆򀑆򀬒񀐓𜦐𳰈񱱬𱰉񜯘𱛵𴠭𐼐񿠯񰔌񤀢𓰆񰉜𘃈𚎻𰑹񍅦𱪐򉠖𔜕񥠯𐊳򋃎񸿒𰃄𩹯𑀠񈩽񑆨𠚍񐠌𰰜񰠯🩗񇋴𓀗񏅕񈠹򏎽񔀽񏉵񻜑𪟣񖘇𘥔񷽋򈜑񔅇𒞱𗛿𣟷𥴁𚟲𡭁𦕝񄶅𚞡𕱿񁟲񨂊񍫥񴵋񙌟򌅉񦌁򌅍񧄅򌕊𥨳򌑋񭇍򌅌񣎯򍭊񇁝򌗋񉌑򍭍񛅇򌻍𑂱򌉍񖧉򈿾񏴘񭾜񍇹𳾄񎉛񛾊񎿷񋽥򅟒򁇍𒟵񠵉𒟱𲋃𜟲񭮝񏦆񭾖񏧼𿽣񡟹񝲈񍪛񷾔񏖺񻾌񏷋򋾘񍿸𡾂񏏘񱾖񎥋񍾉񏮭𵾈񏢧񇾒񷡻򍓍񬆭򌗉񏥃򌅯𔀃𐨃𔟼𬅫𓈄𔁢𐐄񎪐񐊀𙘄񈋭񶄴𔀠𓇋񘆈񌁝𡘇򈂬𪬆񼂋𤀆𔁖𚤃𐮓񥼦𔖐򈐎񔃓񧤋𐤌𰤐𐀊𖸳񼂭𐳰򈀎𘀰񁣇𬀪񪨪𗀖𑮁𒩰񻾐񏼣򄇍𱉇򌁍񤄧򌗉򄷊𙸢񞰄𑾃򎋔񸗃򀜋񻦜𿤸𢆟򈴲񏡀򂆭񫏫𵁏񻑍򎉎𺒴𒏀񵅓𒎰񮤤𑨥񈄈𑌁񈄕𳇴𘤂𵖸𘜆𷎈𘴂𽐀𚄇򄛺𘸁𚒤𙸇񵘠𘼁񞈨𘘁𦜦𘜂𭔚𘛎񮠊񫼒񽰟򍏂𯲝򈰓񿰏򎈚򏰌񃾗𝗷򏂅𯛁򅾨񬾑񏼌򌧷񟼌򏝉񘓵🟳򎹱𞄷򉂀񬱲񳸽𘯳򍽺𷆷򃿪񖦩𗼑򉊵򁽂񫯯񧼊򏯒𳼸򍍋𘉼𥊹򈊅񴅓򉃠𭗻񋴾𣇺𳿲񉇹򏊌񱅻򉎍򂊍򉐄𑟸𓿆𡿺𳴌񈷻򏂊𧃡򈮍񈔙򍚆𱅃򈎌𞑷򉞍񄉝򋆋𬖙򅿼򍓳񣼪򎑗𷼮򃉗𳼺𼨉𤃂𸁛񛠊𢉌񲊎𞀪񳂎𒀥𛜀񐆈񵔤𒉀񹐿𒞃񗑥𑀍񐜱񺁏𐣹򎁛򃠿𒇆𔗒𒁲𑨂𬂄񥴌𗖮𰄒𑧎𴄺𒨤򌁎񈝪񧯬𒬄񌄆򃇸񣼛𠙁򈒄򅒥򈊫񏇿𕤼񯲕񷜑𯱣񿘐񟰛򌏆𯲕򍤺񟬅񢀺𰿹򎊍𝍓򈍫񱀣򃿨򏁻򃾀𑊪𘄌𒀄򀄜𑕣𔄊𑍢񔄰𑦬񨄙񞎌𘄃񱟔𘞼𮨊񀂈񱶤𔪪𠌂񸖸𙐈𘔻𣠊񈂵񄈎𞜗񠐲𜺢𠐿𝘰𸐋񩆪𱡖𣊢𰢵𬠥񄃑񑃩񫰦𑎂񗚕񐠋𲁘򂀴񰈤񂀧񿽁񯟶񈃻򏁝򆹴򏁝򍢨񏅕񠁸򏂜񝫼񏁵򊳯񏁵񼰗򏁖񗡬򏒽򂛗򎽘𝘤𡟥🹁𴟤񟭣𷒼𓢿𓳶𳾆񿨙򌇋񵙰𑿭𭣾񁿋񗜄𱿄򂸷򍩔򏹤񜃧񳿞񦭡򀔁𢈑򃘐񔔰𣘄𸘼𜁼𘍎𐈴𓑍𨈞𡛓񐂈񶻢𸈠𓥄񀈊𒸝𠈚𓥋𸊈𓼇񀈍𿞸𰎆񖐈𔥶𴠔𠑺🠓񊼮𐢐𢜎񐡸𤃤񀄆𬼙񰘍𺎹񐡓񇇆񐤗񘠎𐨉񥁖𐐚񎁈򃓲𒅀򂣏𒁀񉴆𒁀񄤗𒎀𻤚𐠃𑘊𥁬𒙹𢁔𐧚𒀀𔁶𗅃񅵆𒢨𑰂񒀩񗲊񒁾񦬜𯖈񤄘𒇿򏃥𰈌񀲪𗠈𫸋񃯿𣼩񄏿񏍫񴨈𔑿񴗚𤓑񰈆𗸗򍨌񏷕򌘇񐼧񺘄񐎧񟾃򍶡񯲵𥊢𿰗𜤇񏰩򌹃񏤅񃿖𿧽𓳇𝯱򏓕𚷸𫺈򇐡򎐔𿨃𳨍𛿻𣿆𮟺𣲧𦏻𓠫𷯵򏖊𧀵򅿠򎍸񫼢򂄏򋼔򏙰򋼲򏐴񳽆򎉷򏼔򎎖𗼄򈇷𳼈򂃘񓼇񲿍𝻾𖿀𚥾𲽡𼆂𘿎𙷾𙵪񋽘񲻌񓾴򏕳🼤򏥇𘉰񷁳򈋨񨐭򅓻񱈂񔘧񵨄𿋩񅰞򏅽򁁋򏏽񛣀񏀕򂈞򏆝򁢕򏍝𫤃𐽟񴁋񮪏򌗌񦅻򌁆񟥣򌇻𙣼񁾋𬣾𹸴񕰄𹿽𐯼񑾎񞄄𽽬񚼄𙸏񝈄𹺏񙼆񩾠񤜆𡿊𛟽𥾕𬋾𑿵񃈓򏂦񿸍򏗟񷹼𜕍򈉆𒴆񈉀񨭲𠸅򈦶𦘄񠞢𠈄򀰶𤍺񖐔𒶄񹰜񨐟򏵨񪤉񕏼𱂃𿵻񡨖񏵟𸹃񑏨񑓇񙭓񩤉񐏹𘶟𯮩񀡓񏤥񜁓񢼈񺊫𻟶𐿤񭆊򏯑򇺌򊶘񼢊𔺑񗖆𰾿񞒆𲾋𾼁򏓬񰡃򎋬򄒼򌠄𯃼𝿀菌񭾹򈰈񊕅񑯤򁶍񜨝𳟃񑯽𱴃񘯯𻁣񕍺𰈣񕯲񩹩񫐄񑁧񻐈񛎧򆆂𨍁🹦򅬷𯟿񷎜𙏺񧳰򋟾𶿢񛟾񷶢򀀄񷸪𺯳򎒫񢁹򀄍񤚑򀕜𙿰񞧉𿽋򄊾񐛚𬿬𖚁𵀴𖠽򀢮񓠐񩩪񐠑𺌄񓠩񢯊񐠴𩊢𠂢𝮴𠃅𡝧񐠘񘳘񔠓񑚈𰂴񏒴𐉠𧉹𰩄𡈞𰲔򈋑񑏸𙍟񐔸𷿅񯵺񑾗򆯶񀢅񏸝񂵋𯈁𗢀񊿶𼀋񏘃񶎽򈡅𰀱񯪑񗵁򏢵񸔻򏤵򃀬񯣁򍝐񯈅𧻌񮟺񆺎򁀀񆌠񛐀𗺭񑐆񇲨񷏽񇦌򎠀񅕬𤏵򊬼񯠈𧽾񺯷򎫼𓘇򎗤񸟷򎋭𴩓򁓗𘢷򍣸𶢳򁜋񖧿򇔈򃮟𾥀񏠍񀻌𯱙򊜮咢򊈍񘙀򃿐𩍔񐿇򉰂񊽅񑯵򁻭🵬񈲅񘮐񇝇񯫚񲿗𯕺񂿏񯱕𨾡򄯰򀰍񏻽񔐢慌򋙦񏐄񗹊񟟸𷘲𱯧򎲪񌁭򀛺񆪽򍌀𠓑򂌌𮙹񻿛𴛋񻾥񾎑񟸱򏇡򏸯򊜕𗸋񎩕򀄍𘈿򀤆򇻾𷼕񔹿򂜮備򍹬񯵤񏝇񭓌𰿈𯀙𐟼𯔭𗿋񯴓𖿀𮻪񚿊𩭪񊿇𩣺򂿔𮂣񌿚񇱶򎅏򀆯𒔀񁎘𬁰񷈎񔁌𑲂𛹣񜄊𓧜񈄉񮗲𙐁񎖮𖀐𑰥񔄊𒐻𨤃񤕢𔀕򃍮𚆣🠈𘄝𧠊񘃈𦠊𸎓𵀑𰑔𤨊񈜚𿘌񀃢🨈򀆛𘨈񈈠𳀆𑐄񫭗񐪟񂰊𑻎𘰉𰆼𡘋񨃾񂸎𙉿񉀎񍸙򀐖𨲽񠑒񠥨񱐒𕆐𷠥🃠񟼹򃟮񿷠򄿵񿳌񶟬򍞑𜫓𑾐񎹭𫾆񥶎𡳖򂈒𖼅񠈎𓧄𐈘𖈉񘊌𘏆𠈆𔻚𘀀񆼎𐈄𕄙񐈬񆉙򈈒𒮅򈈦𔎑𨈚𒼭񀨊𶠌𠰅񥹚𠢌񟠘񰊘񕰘𠡔𤠒񰇈𾀐𑈄𪲂𠈈񀍦𡸇񆌾𠰆񐚐𠈆񛿘񠜈𧐒򀇙𾠕𲵶𐨐🰝񐢘𡥎񰩛𭻂񐘾𞃟񲑦򍀊񊶧򏧭񄬴𔾀𵒂𖿑𵸂𦼆񿶊𲾭񘌆𔽘񹾊𦲐𶄂񚾑𗣼񏲤𔀹򎊭񞲥򎟭񹒌򎥪񠆊򎐬𳡷򎂩𤄡򍀈񮃤򌿚򁴩򎈩𑮺񂿋𳆂𔿪𕽾񚿫𑙾𶾦񌄎򇋶񟽼򍍔񷼺򍖓񏺅񪾲𴎂򎿻𰚃򄿴񺤊𠿷𱈂𼇧񲾊𦾊𲠃𺹇񛈆𤼉𺀂𖿇𘃾𦿅񹒊𞀢𲴆𚅴񔸈𐬀񌕏𐠓𢈢𔁃𐒉񋁍񐹘񜁋𐝟𢅂񈵑𑠄񕇢񎁈񐧖𝀏𐩩𢁆񐧨񐁗𐵠񉁆񫂩𤀘𑁡񂀖𧠼񉋦񓀢򏅑𸶯𒁃𺤽𓉀񁾒񐗈񶲜𒇀񟑀𖇀𵑧𑀋񐐹򉁪񐲱񎀦𩃒񳭌񼁖򀯮񀄶𜒵񔠣񃃦𠂓񺴉񐠕񑂨𠉂񴿾𰟄𚄞𐦀𠌝񐡸񖵜𰘅𛬦𰵓𨟂񓠡񉂆񀄖𡌐񐈌񀌲𭐊𕈃𜗠𠰄򌉦𐁓𾇤𠫿𤈁򅄌𤌹񷿉𢁌𧴁񈋇񕐌񎯌񰈰𒔝񠈢𚟓򀈪𒕏𸉤𔹪񘁈𒉙񸈣𬠂𤐋񲕌𠰈𲉤𠈓𒝸𠸅𮜢𔅬𖰓񀂆񀘍𔴄𴆡񛈍𚬐򈉈񖎠𡨅𰧌𠮄𞀙𠒏𺡴򉠽񐡺񰰗𐢐񈥼񐈉񐍤𧰓񠄾𵀖񐑡򍡞𨌜𰡴𙭕񐘈򋬝񐵈𛏿񡂜𙬀񀂇𑌎񐲘򅠭𐥀𱵋𰘄򀊬𬠕񀚒𢰓񭝔𐀁𠐴𤠒񰦮𨐊𑨂𦢊𠰖񐍘𣷖񵰧𑆊򌠟񠆍񓣺𔵜񰈍𐄢𫀓򀗄񲐝𠺝򎡮𠱧񐠚𽼦𐨠𸸝𰢔񫴜𰧤𞈀񰢜𺬘𰩄𙕆𐡫񱿌񼀷񁰦񓀚񩌊񀂶𶸎񰘍𰈰򂐞񰄐𦀎𑝷򏘏񀘠񡀒𑱦𬏢𢠳𖚈𠈅񃚎𑈃𜈰𔀘𙊓񠉶񉐐𸆄񬂹𗴄򈃔򍂎𬁊񚸌𮣇𸊌𓆍𘈄𦥅𨆂񄂔񽄌񘅺񕴏񐁥🸂𐐃𣢎𔊀񦮮𔊁𖡖𖰑񦮚𔨀򀯲𔎄𸢖𓀲𑠥񐂗𙈣񎂋𐪢񴂓𐰃񼂓𒡡񔂉𐢑񎂚񲥮𔂀񼃨𔍝񙤌𥿒񢼆🀎񟸙򉀏𯹷򏦪񿸍򎱝񧸌񪫹򀓫񣤙򉴆񜅗񷿙񞁈񿸵򏯦𧹧򈄘񷴋񖧗񷸕򌾶𢔀񢑱򁓷񮂑򀔌񶔫򇽜񎏺񧬍񫺁񹠗񯠄𦀴𰿴񇸺𜟫򍺹򈦭򃌉𓮐𷦼񂀅𷾺񲟿𳪞𘟰񗼡񪐃񇵡򌡅򍀎򏡕񥸸備𒭤𢆃򋩆񏇿򇽚򄯾񗻤򂏾񗼴𭯲񗽖𒿧򍬇𜆿򂜍񂑥򂔌𪚹򁤌񤎉򃬊𛩰𷻽񜡏񠛁񒐁𑛿🸆򄂃慌񰝤񯈈𗿆񢿼𧸂񠿺𙀅򏦥񬿖񚯺򉠭🼧񝝭王񣝝򏐌򇷊񍯱򎃿𘸟񻿉񷚏𿽝򊼗🻽񺷡񯹣򆂝𧸋𿷘𿸳񦿙񷽥𰳉𗸍򈮝񯶉𽹹𸄃񱽎𘻼򍴠𓻼𝾌񁨩𴴓򀔍񲊋򂖰񕯷򎦜𬿲𗽬񐟸񗻜񠏺𗽘𻿵񏕞񏠍񼕁񏪢񹉌񓠐񛎨𰄄񝗭񓠧𙞠񜀙񹬌򈡠񢱪񯀻𚎠񯁆򉜮񀄠򉝮񗀼𵫎񁒷𒆃𚴟𒍁񇾌񈁀񻴎𮅊񋍂𑌕𷿦򃤘񟼌򀵯𣼮򎹽񇽖򍥼񏾆򏥺𻼈򌈲񇼰򍷯򏼎򃀻𯺀񾿌񶮊𤿼𳠂𦼨𐯽򏴭񰔪򎀷񕎆𨾤񽦊𘿶񻦊񏖳򇼔򋰔򋼲򎂓🼬򌁮񷼒򏙢𘜅𤆆𘄂񔆤𙲬𝐉𰂐񎐎񁇒𰠌񸒔𾘍𰇦򏌎񨂖𾈌򈅳𯸏񖃟𰐕񄢆𰐈񴒜𷁃𙐠𐁀𕘯񀐮𹜓񠐲𗈊𠄂񀂛𻰌񀚣𣀆𐨁򄜮𘘂𦜦𙸄𷯝񰂯𛀈񀆓𸠈𐤃𞘠𛌃𯐶𘤁񄅺𘼉𷄜𐀦𒆩𴄐𓊪𬄄𓌁񈅂𑏅𤄎𔮋񐄢𓍤𰄬𑌣򄄠𘜎񘄤𒷁𼁄𞁘𾒆𝧄񌆃񒃰𙣪𱨌𘂥񪐒𖔬𐐛𬒍𿱗񻐵𿱟򏢣🫿𳝉𧟽񣾝񏗾񓾮𰯷򏂍񕑧򉟷𶷼𣎒𗏸𓬻𦗺𓼧𰗻򏎌𞔃򈎌񍃩򈒍𨺃򏎉𛙣򈪌𙸇򌇠𲟽𫾸𦏵򎾍񨈡򈂋񟅻򁿴򏏎񃼖򏍸񫼈񤿬𔳽񏷥񓱼򌠅𮔊񟿊𮋂򅾭򊐊񊍥񑐁񰲫񓀑򁅎񔠒񚹨𐄰𝰟𰘌𐌛򄀏𐴶𤐓𠆊񫠛񡕈𪠒񠆖񲐜𠉫򎡮𨱞𰡴𶔣񰷜𛿐񞇃򋝮񚀭򊔮񞀖𻤄񬠤𣤢񗠩񺣌񚀓񽻝𾲖𐠃񐖰񐁋𑡀񎁆񐧣𱁑񐑩񯁑񐘈𼁄񑓷𚉀𲕱𒾁񳡩𒎵򉔜𑿈򌄙𰖈𘄁񑏠𘔐𓃰𔁒𑃃񈄌򆄰𓼈򏖏񷼒򏉏򋼎򏴒𣼚򏒸𷼋񯃵򃿬򏄷򏼔򏎓񿼷񗑗򈊉𵄷򈃽񏗿𣹒𦐁񃺱𳿼𓽘𠯺𫾸𷯵򏎋𧓽򈊌𓒣򈎵𨏻񐃤򏰖𚊑𰑴𖢅񰐼𘲭񠐒𜘲򀐾𞘏񀐎𕒈񠐲𘶧𠐪𕄒񐑐𩰼𰐴🜹𠐿򂽮𰒜𫠣𰋤񧀶񰚈𪀢𰌭𭀾𐊈𹀤𰉥𘠣񒑬񅀫𓝭񛠘𬠥򁁎𳐜𱶴𰐕𵜴𰐴񕛨𰐋𙍐𹋰𩠣񰞡񎠎𼽐񂠦𰙍񍠬𓊻񹂬𬢎𑃆򃪃𑃠𾠙񑂨񞐵񑇿񛶉𛑠񾂑𒎅𘀠𘀨񋒇𑥽𓀺𑈤򄂙񏭑񌉅񘇗򌅍񵭉򌇊񑃽򌉣񙈄𙿥񜨄𽿦񜐅𥾵񗬄𝿗🯼𰂍񘨌𔮔񓜌񄁢𚸄𬃇񦸎򀄚񘌌𬁏𡠃𐻝񓌎񠂼񔘌񠁦𭈆𨁹𓐄𴁩𩜇𔁾𗘄𔄌񠐊𐽝񨬎𬅆񠀎𬁫𪄈񰃵𡄆𤂗𑴄𨂊񡘎񄃏񙨎𴂹򉂎𼓦񨰏򈄫񣸊𐬀񬸦𔈘𙈄񠆨𔀄𖣋𨊒𖓹񀨖𨓪𡰌񚠘𠨆𴡼𣠆𬎚𜁈𕪔𐈄𒪓񘈠𗇆񸂌򈡽😀𐑑񡬎񈋒𺨘𖕏񘉄𕚆𠈞𒌂񰈰𔉙񐆈𮯓𨋦𤚴񠰓񒖐𠰆񦬒𫀈񓰼𰈲𱠕𠉬𮀘񀐌𫠕񀦰𢠒򀐬򁠨񚼥𐣐𪄕񰼖𨬢񞀭񒎨񓻂𪁂񐘈񛁊񐣩𣁎𯑿񮄩񴃷򎃭𦌴𐿣𴤂𗧨񃽲򊊢𙞭𘏹񨂮𮈊򀆺򂱆𭠁񲐓𰡄𱠉񭀪𳐋𓢠𰊼𿠶𰩷𥍢񯱢񑃈𵙮񑪈𩸠𑆠񇍛𗀑𦝃𙀚񑀉𑀢񃎆𰃄𭁐񑂨𩁄𑂵񒗉𑀚𴑅𕀞𠺃𕁂𰥅񉂊񡳋𙁸𖇁𙀕񔹉𕨅񒂍𒥵򄂔򉤚𔒀񪧨𔊀񑣚𕲁𵕘𭿨񪈃򎩍񲿈𑿞𛏼񭿧򎸼񬇩򀄍𬞹򁄈𺌣򀔌𺌛򀦲𪏲𗭘񅟶𷈊𢯲񇽬𧯷𧼼𣿲񗦸🏱񀒚񎐖𠇐𘰙𠡚𢠓𠌩񵡼𛍨𰢔𚼠𐥀𙙏񰶘𺀤񓀚񪜪񓀬񏇆񐓣𿁄񐘐򀀾𛀓񪍪񒯨𩍡񑐆𩹡񑐄񉦥񑏤򋏭񒐃򅁎𻔏򎍎񕐫𒇳񌬤𔋤򄄚𒒡񸄎𑄨򄄜𒻂򌅐𑣈񜄱񕋌𘄄񨸢𽞹򀐖𖊝򀐹񤐴񟰫򏇈򏱡򎓍🱃򊙃񟰛񳨑𯫿򃾭񆟷򊲋𙌣򈌼򈐭򅿄񸆬𧼊򇾎񇼪򊃓񯹉񼿽𶰀򏪧򂂇򎙭򈰐򎱭𛗵򍀆𯽒𧿃񯮸񂃤񩳊򎊭𼔎򎶬񊤬򍀀񩸄򉿏𯻳񠾩򁏾񹸫򍏩񚖧񘯘𣇁𯻩񪊈񏈄񪭈򏥴򈆾񑏼񺆋𿺅򊌝𰡕򅔞񐈉𰆖񊀖񰓆񥰠񂘘𗀔𲅨𝠈𒨂񂚦𔁸𮁠𰂅𰁅񮴎𙿆𪓿𵻇𠃾𞴋񇸈񜘇򀄊𔒇񻿙򏚾񀔅𢶹򃫾𹐖񊴪򏡾𝀖𐈂򀅠񮰚񠋒𫀒򀄤񫠚񰕌񖀘򀆼񝐌𒽶񩐛𠤰񵠜𠈚𡠒𠡲򄠞񶀡𾼔🈝񐡨񌰘𰘅𠄆񑀌𑠃𝡰񠎴񳰘𘘃񊽦𠸉񬵪𐀵񘵦𰈠𙳞񸉬𓯞񘈠𛬞𠍶𕡓𠈶𘱟𨈞𕽒𠈺𱵖𸀆𬃟𬀆񈆅񓼌񰄋𮜇𘁺𥜇𠅺𦐃𒐊𐠚𤁁񲉏򌇍񦢧򌕍𠍿򌉌񒸬𙿢𤿾𱿨񧤆𝼜񒠄𽿩񥰄򏟍񔇽򌇊򅉷򌇊𡫧򌣍񫨛򌅌񥹎𞲖񇹟򎁧𿸵򎪔𗸱򈆂򂔍񪃩򀄌򂢵򂄈񰂫򂼍񮀡񻿩򎭜񏸧򋵛𗹝򊤠񷲋𥾄񀘔񬷁򀔋񞡯񷿑񞆞񷸞񦟑򊴌񣢚𾽓喳򍛏񐏰𲜃񑠙𩼢񜀑𻎤񾠙𸠄񓠒񳐬񔠢񉞦񒡤񐙈񓠰򇄾𕄤򈹎񗂑񏺖𓠜򂏮񒠵򏃟𑂿𡀆𐔈򀀎𠠚𨴢񓵂񝿊𬞊𣿃𯭐𢀡򌴾򎊩񞬪𲿂𼸂𙕶𘉿񝐯򁿶񴃑񯹉񀿷𶈂񼾺񐼆𤿴𓳼񏯥򈰐򍟴񯵴񢿗𯽕򅿍򄰉񛟧𯾉򀕵񯈈𾤢񯢑򌉸򏦭񙈧񑬬񙿇𯻉򍹋񯐈񇀠񛏸񗺵񑠿񶵳慌𺊂񏈂𗴩񮰑񣺪𯾌񸡋𿽴𚌩𰡴𙑞񰘍񼉰𐥀𡡝񐡘𴙇𰩄𜷾񐠥񵩶𐜮񒁈𳂜𑠊񐭸𻁄񐙝񊁆𻗌𓝀񃥌𒆟񈫤𦿲񷐊𘿂񈌌򏞔𫼈򎗗𣼆򏲐񗼌򍣘򋼖򏏯񗼎򎓹򇼕𥿊񨄒𺠌򁥱𾸏𨃽񇐏񐃳🰀𔜁򉝆𘄃򋞲𛸁񼝠𘼄򈘦𘜁񜌘𘸄򌟦𘜃񘝤𒀘񏤭𰄎𒸚𫸆🟠𙸁򉞢𘴂򄜒𐀘𑙋𠄐񄘛񒆪򋁰񻼡񻉿򈮍𑊣򈲋𾟯򁿨򋜵񗼌򏈐񇼚򏓺𓼖򉉏񿼔򏎘𓼀򎕑񇼎򏣐񫼚򍃫񸊋𥂙򈊌񶸓򏇠𦏻񋿞𠷺񓮣𗷸𳾗𛏹񣾧𥟺𣰚𒿹񻼍𳷼𓴅𓟸𫻮𬯺𥎈񯰥򊖵񟱣򋕁񿰯򈩂񟰐𫎬񰐴𤠋񠐒𕶓񠑂𔘰𐑈𞎧򀒮𕜗񀌆񐇌𮘈𐧗񵐕𥚀񳐮򍇾𰐢񰡜𘅐񶠅𱠓𽞔𘁰𖂯𰑬𗆇𐐸𲟰񳐜񌚖𱠾𦪪񞹬𽟓򊧹𭨡񧿁𩒡񰈊𣪮񜃤񭿬𚄔𶟛򋈾񝟗򋇤𕅟񳇑񽏻񟻛򅠴񿺶񅈤派񛼘𦟵򌍋𞱣򏝝𷾵򎱱𰐏򉊊񰄯򇾠򆇑񟼞򏨓𷼪򏧖򏺍𬰨񸸊𖿅񍂅񴿛񕾇񨻔𑥼򏒭񲗦򍀈𯅲񯿒𬸢񸿑񯄳񁾥򉯻񑃇񕍄򉃭񤏅𸼣🳧񠌥񯤡񭔒򏠕򊘠񯘃򃐬𧯷𤜼𱏳򉃾𶋓򀣝񀎵񷾥񟇛򏹧򏆗򇸗򎯞🸑򀒕𗽙򌏔𷸇񦄩򂴌冒񍉦喳񤼘򏡕򋰪򏠽𺃃񙰄𿑄𯽭񜿉񮐲🿔񮠴񩿏𽦣򎊭񝷤򎓭򆤅򎋭򂑜򎃭񽋪𑗘𩦁񦝽򈎋񚖯򈒍𹄿򈢈񬁙򈊊𻲌𫾴񠑂𔬢񠐒𙠈𐐸𬰖𐒦𥘒𰐕𨍲𰘁񌁅񴚹񉿩🰵𲟨񿾕𪿢񿹐񪟪񿿝񭿮𿯷򉂎𠐫𐐁񰕹񛠩񰏼񈠆𖐈𰑔𶏐𩠣񪸼񑅆񃾇񎀣񴙍𬰧𘂅򅆰𑀎񧤠𕄾񗯕򌇮𜳼𡿺񪤆񂭜񇸑񢹹򀅨񝿺𞘣񯣁𦧊񕭥𰊃񔐃񊧥񭎊𶑈若򊀹𱎂𖿅񜼇񨿳񸂊𲹘񩟢򌀶񫼊򏴮𛼖򏄐𓹿򀿑񨴊򏓶𛼲򏨏񴀀򌋋𚥿𥻪𫽜𴇽𫶖򀒡򅊾򏰑򉘞񯲥򎰝🣺򃺑𝷸񓼗𩷺񓴟𠧺񓴖𧧺𣸑𪷽𣼬𝿹򋸓񹱏򎏴𳇼𼳃񳇼𩬱񱈊񼆋񰈉񘱧񰸊𘨟񴸋𜴏񲸊𜤟񵗩񸞻񲈅񔮷񳐞񥈪𱠏𝺐𘁸𪒰򀌎񮛉𐐸𣜑񰙔𖪸𠀃𨂴񊨎񈎶𰸄𐤕񅫎񀖂񌠈𑁿𓱉𗒂🰣򏢨򏳹򀉁񏲡򏦠񿰯򎚶񏬅𫼅𚿻𝖌𯰝򀗳񵕼񴚻򎩣𩿤񟹻񉂕񾱞򏅛𷙧򏅝񢉀񏁵𫚜򎠃񿨭񛟭񼞋񅀕񵰅𐟲𶌃𓞚𕻾񏲓򅛖񏁵񾣩򏂝񱓰񏨿򄚍𔟴񁙅񂞗񥅉𛛬𱽃𪟺񃒅𚟴񡞈񯶸񴹑򏽝񹶥𓳱򅾖񍬘򅾎񦩓򌇍񦽞𙿆𤳾𡾵񭤆🏛񇸊𗧉񰈐𓨐𐀀𴁼񤤎𔂢𝼄𨄊񖨉𐎄񲯰𓀬𖎴򌂦𐮔𾂉𑢃𒁀𛀙񢒋򁀠𒳁񨨻𪂃𓩲𾂓𐶾𤂂򁉸𔒁𔁶𔌃𞉲𑀈𑦰򀂔𑑡𼃴𑡦𦂃𒏡𸁄𙀡񐥈񐄈񎱢񑃨𧑻񑂨𣖖𰆤𵧿𨆤򂆏𕀐񁮆񰎐񁀫𑃠𲀃𕂳񡏊񐚼񁙇𖅋𑼁𑯄񊂌𓳴񄂏񥉜𔋦񢠎񵾹񍕷񙽍𮏿񕾶񐄁򏱍𕠑򌕋𒮣򌉍񝍹򌅌𚽴𝿄񛐄񻇐񿸙򎏥𯸏򎘚򇹫򎧠𗸭򎢌򀔌񼅳򁔈𣰒񗶎𞿱񇽐𣏲𗮀񯏺𗾰𬏲񗲔𓏰𗸵򇠵򄨮񏠍򃌓򏣅򎩤򏠾񆜪񐐉𑈟򏡮𢔕񰡜𘄪𐬰𞁦𐡠𺸒񰬼𙨓𐠐񣙙񐐊򊟅񕯔𩣡񕯭񉝥񕰄񘧧񑐂񒲇񐐀񚁇񒐆񠦉񖐄𽯑𯺜񌿆卑𮿃𐝣񫁌񐻯񢍊񄑲𒉀𵍆𞁧𲬆𑵢🼖򎓻𗺿񟳖𣿑񶳇𣾹𥇷򎎌񕋷򈊈𣟭򈎈𶑛򉶌񋔁򋪊񉷉򏞊񀓡򉎌񌃭򉞍񋃉򃿈򎔍񎱿𰐏򈋟𙇸񳩏𗟸𳾠𸇽𫯐𿧽񣾥𿏼𣶐𳟹򍂌𖻩𣾗𽗽𣾪𧷺𣷬𔯸𫋸򀓹򈮰񏰙򀴠񟳃񹬼򏰑򅘣򏳡񺰜񯱝򂞙񟴳񁂕🲓򌆛𯲍򌶸𯱅񲪐񏬄񻴛𛷹𣾸𙿵򏗕𼟼𳿓𞗹񛚷𰏼񣼎𙟸𳾨𗧸𣿌𜧹𭜵򏵝񅚅񰽉𽟤񮷇𒞦򅪍𚫔񙾌񋮫𱾶񦫏򊀀񍻹񟾐񎽜𕾀񎉊񩼩񨫦𜆾񮅑򌅍𴹈𿫌񏹏񡃋񟲇񡾷򇩲𘩙񸂍𔂴𬐆񠄬𚠄򀁖񡘎񌂅𩜆𨃷񞼌𬅩񜄌𬄔𔀄𔟉򉘦𘥇𨈖𗐊񘆈𬈥򈹺𒆆𠍢𒉙񐆈񈇨𙐁𐏢񨜎𔂖񏘪𓘸𸀰𞶼񡸌񓬸𠈶񥠝񻬞񐣸𠽳񐣸𛏿񒠒𙬀񐠑񂱦񜀒򊀮񓞠򀁔񑒂𸁌񯴽𮿂񃳖򎄭𲐣򌠂𭚢𣾡򅰌򈁭񔚒񺾛򁏞𱖣񏼭򊡟񏤭򄧖񑋔𨍁񜰅񭁊𯺃𴿅𯶢𷿓񯖍𮿔񯸛𞿁𐘹𚀰𡀏񲣬񀄒𡊢񒠟򎡑񐒑񄁕𜷻񋁆񸁀𒍂񌢎𒛁򄜄𬀿񒮊񶁗𛦀𐎀򇏟񐩋񳑸𐠅𐒢𡁅񸵺𒍃𷱮𒉀񨤗𒆃񗕹𒛀𿲸𑠬𐭲򍁐򀣃𒉄񈒎𓘀򌥔𒔀񟛾𚀲񜖊𐾺𚓾𐿱𘭾񴾺򎼒򏄐񇼚򅝲򇼥񡔍򈂋𺗷򋆍񮃭򋆵򇐩򎴚𿽧򆑾񋈃𤶡񵗷𔡟񰸉𔵟񰇸񸛻񰷺񤒹񰸋񔗷񧼕𸜒𿰧񜨟񟵎򍪽񱈈񘜗񲰘񵧜𱠞񕨘𸠊𐷰𷀈񗯪𰌈𶠦𰋰𭠣񄂁𑃀𸵙𨁗𔠁𙃑𦇂𰄄𵧇𗯍񜎉񝢜𔎄𥡶𔂂𛃸𔊁𞄦𔋦񓤌𮯆򈈦𒷆򀉆𒮭񀨊𷥗񀌃򂈑𐆊񅐖򀎬񉀗򊞋񏣀񊶅񝀸𳅤񓀛🨰𗠠񺌌񔡆𧽅񐜶񒞈𸤭𒁀𻗶𒆀񕡭𒆀񐬖𝝤򄄜𓇂𬄎𒇖񨘒𬲪񀂱򉓓𜜀𱐈𜘰𱸂񆷨񡡫򏀢񼆘񦦋򌁶񚠄񩾋񓸄񕯆񢋾𡾳񭠇𱻻𔋸򊓍𭎃򋽔񎷝񩿳񎣽򁾡񏞚񵾔񏛬񩾜𼝅򍾎񎼋񙽧񘟞𑦿𓚬𠆀񏴔񀘏򎠇񞇗𡽘𵭃𓙋𦜀񯹹񦕋𝀐񵍍𖁖򄕏𕀝𐂁𑀱񢠋𗀠𠑃𛟠񳄋𡭈񙾈񍺫򃾑񊏖񻾔񷤟򌿍𚔇𭾄𘻼𾧌🸉򌼨񗸕򋧞񧸋򈞨𷲃񥻍𔏼𙼩𛟼𽆦񠄉𩸟𠻾𿀙񗹍񧙈𢍪񶰂𧅜񤯺𕣺񉿽򆨘𿿶𧐾񧏭򍣫񚒏򀜂򊢥񿾹򍰤񧸋񶤞񷸮𬞙񷿭򏑠𷻉񏭟񷲋𱾎𜛽񚫓񧹣򊁺𡓼𰕃򀄋𔒟񻾐𔴊𸈘𘬗𨆂񣂔򀈢𒛘񐉘𔖅𸉀𓛈𨊆𰿸𡰆򎯶𜁐𓮃𰉔𓊘𸍸𓑉򈊁𯛲𷶊񦏺񇽨񇏶𗮴񙏸񀄬񐀘𠞊𪠆𑠇𒒐𠈄򆓶𦝂񮠊𕰊𭕒򀄦𾐕񰇏񱡜🉕񐡨񘠚񐡸🄎񐐉񽜻𐡐𠽚𐡗򉥙񯡁򎯏񑀕򁅎𠂢𞜪𐷐𹩧𐣰񴼨𰣛񔅁𐦀𠠾𰢔𢤒𐠐𸸗𰩄𣬎𐷔𧔝𐡐𾄂񓀛򊾮񝠱𹺤𠄒𣸮𐐂𰔴𿠖񐅞񖀙𠕲񨐝񐌝򂡞𩹹𰡴񥔒񰣜𺄒񐠘𙙘񰣜𡼟𰣔𜨙𐡐𬁔񐠘𩠍񐶈𠳱񔠤𙉀𰂴𜁢𰢔𧼯𰠔𥸤𐧠𜙐񐠘񑐶𰡔𚛡񓡂𘻀𐃐𘌣񰡸𢆢񚀥񙅨񗠘񘭈񒠚񋐦񖠐𚋀񡀣𫋢񝠟񰁌񔡚𑎠񞀪𿅇𐳣𻁇𐘸񵁌򌶦𒆀񡋠𮃟𝶂𒀸𾒆𒁆񘲊𞀼𸺆𮂓񓠊𞁔𱸅񐋈𵑖𒅃𬕋𒇀𹦳𒔀񁗡𒉀򃕿𑠃񐡻𦁎𐚁򆀎𕀘򀱮𰂔𘘕𐡭񘙈񔠘񘯨񗠳񧺚𔠚𘭠񀃶񸈧񐡙𙘦𰨔𱈓񐤂򉗎񓀮񞡔񀡇𒇟򃫬𔿰񰰊𖿰񾪊𖽯𚱾𕻆𫼈򏗛𻼌򎔷𣼄𽞅𜄃𳎀𘞣𞨈򀂟򁒮𖎧򀑃𝆠𱡄򃊶𰏼񨠫񐒵🠠𰝃񵃌𭟋𤀚񠼊񐍨񀱦񑃷򃙶񏁕򈙯򏀝񰫛񏄕򃲓񏀆𠡐𑀡𶁝񑀩𴿋𕨱񖂍𐥒򂁎𜁂򁴏𗨵񖂉𐱰򈂕𐩅𼂍𖣠񖂗񶼸񄙚񏸊𒉉񸈨𕒃𠈚𒓍򈈒𰖎񐌬𓘄񈈚𙦑񸈰𒮋񨉂𬎓𨆂𰁢𽙴𢜜񨆊񸃡񡼊𐳠񘔉𐴆𷾘𬃕𧤃𐢀񰢢𒀓𓨖𨁂𝀷񡸊𐇀񐘦𑇠𩻰񑌈𧊍񑸉񐱨񑆷򃊇򏅽򅫌񏁵񦷁𜟱񡆉𒟳򂖍𐞫񁞅𓞾񟲈򉢲𓀈𒣑񨂢𐱤𪀢𚀩񯺓𐶕񪂑𐮭𔨁𬈀𖨀򎃰𔆿񛍃򌅍񘁏򌿍𦁿򌧌񭦇򌇷𚃼𑲴𘃼𳟆񷹩򌉡򏿅𞉧򀄊񼵫򂬌񦧙򀗸񆯻𗾞𧏲𷴼񋿶񇦤񖿸񇰰񚏿𠌬𙠄𑘃𸈄𠱴𠖚𫯨🠗𬸵񐡸𚱨𰠔񊜣𐀁񊰙񰈍𐆈񐠈𑸄𧱕񀢒𬰆𐾊𿀖񐑡򍈎򀆪𱐔񪁯񰠜񖄖𐣡𻬙񐬸𣥇񰡜򄪸🹧񻧟񑯇𸶣񐐂𶑅񮸘񂌥򈐽򎌭𖱠򎝷񘖆񊼦񾔊𘴁񒢆𘿮𔅾𘿲񝄆𗳊𷼄򈢫𹆃񕄻򈂍񑾍򏞈񟌏򈂉񌄉򈃕񳒧򉐋񳈄񈛥񾬫񡁙򂩞񏁵𡠔򏁜񬰹򏊽򈡂񏁕񴩸򎠌🲰񧿪🴼𾟨𿺈񌟦񿽠𡿤🰼񊟭𿩐𼿥🬼񈟦񟬰񻟯𤶩𔀖𱚄񰥃񁢇𤀙񁵆𰇤𨺡񑃨𮱟񑃈𨥬𰄥񆷥𬁎𯶦𔳿𤂂񰻚򄁑𜄄񌃏𖈁𐎀򄅈𔎀񖄈𔂂𔤨𔼂𞅸𕈂𰌒𔨀񦉼𔊂𿤎𔚅𛫴𔂀񰢢𔎀񠠎𔜃𭡺𔚀񑣚𕄅񵕠𑼑𜏼🫰񂴅𔏏򂝨񹏼񰇒򅰢𰹸񭰚񠬁񡧶񻼌񓀗񛲨񒠧𱤄񀇆𤄷𐈃𠄄򌰞񠫽񈘉𰖬򊐠񐉎🰌𠈟񣜍򍜈𜈟񳼩򁀜񯶈򉹯񭔆𑩃򎈜񸳣򀛈񪪡򆴊򃢕򎜆𚗿񳿝򏗧𯽛򄻨񯲉𕿛񦨂򏭌񢋽򋀂𺱉񥾉򃞚򃞍𘚀𳳃𩽧𛿺񏛜񉼥򃟀񓇇𜞲񓸆񯻹񠍫𚚲𒓿𛗘򃓍񷜽򅕍𠔜񖺇𵟖𓨿𭚍񠪉򆟈񠝉񼝂𱧂𯻑񆨈򎐊񳏰𖿠🺉𧟢🳈񱿬񿼕𠿢🹺񱀛򌚉񏌵򍊽򏂜񠈕񎰃񰈝񞠈𒬹񠠫񐉌𶀥񰊥񖀠𢀫񁜆𱤭𤠂𱐴񙜘𳪑񥠢𒀥򍎞𰐊򈽮𨄒𚌊񰒄𔌟𠀃񐜝𦀊񈆵𖐈񅸤񀌈𠋰񀨎񘋜𧨆𑈂𞋰𘤂񐔠𘕽🊗򉊌𼶼𳷠𾇼񳾙𥷺񣾢𕷸𕖌򏰩򈴨𯲅򌘺񯱝򂹀񿰒񘧷񲧸񀑵񰈉񰭛񱈉𘦏񲇫񢀮🾹񎿨񿱀𥿣𯋦񏋵򌈻򏁽𪏻𐟳񔅇𔟌𰱃𔟼񒛇𐫛񌇅񹮽򌇍񾂭򌿍𒌷򌉄񚙌𙿚𽸓𐢧򀤊򄴅򀛶𔏗򁄌񭘚񇽠𣯪𑈙򊲆𡰓𸺼𐀤񗻐񸈨𙢃򈆎񜆄񫨌𑄌𥎞𑀔񏠼򍾎񏴹𣾍񏳼񡾎񏭡𔈄񸌪𐀈𐻶𤂋𓨴񴁬𙂟񗗈񰌍񑻻񐐉񰯰񥀊𓐯񡰚𐂉𮳞𰨂򄆭񲷰𠅁񰈋񜥷񰧿𷈤🶵񒟫🽝𺿦񿿘𛟢񰘠񺀔𚀄𕽠𠁣𮑞𼰉񸲌𳠎򄏾𳐣򈟮񌀋񑯈𨂊𖂊𰐓𻴳񐨼𲠧𰭈񆀩񰍸񅀧𰔝𪠧𐥬𾠥񰎣𱀤𷁉񑆨𤵟𴄙񧈋𗀟񑥉𑼻񼋋𔇍򌙍񔻼𑾘񼈕򍞨𷸠𒚹񁨈񆭶𠏨񊠗񰈦񡀛񷽑񾢳򃰜񏥭򈿔񑯲񱟫񐐆񒐧񻕾𒿀𯳪𵿊𯩺񰀇񁶱򎄭񡶆򎗭򃱪򎃭񿓻򎐭򁡊򎀭񖤰򌠊𹲻򎪉񾪊񊿓𰼂𖿶𙃾񄳭񯇶򎩎𛿚򎨝񧼎򌨇񑿤򍘛𿼚񿲶񏼖񱤷񷾶򏞶񛻇񾹂񑬄񏰥🃴򎒨񊥡򎃭𐥅򎗧򏣛򌟭𮢨򊌪𿦮򎑫𰛆𨽌𸘂𲽌񴨊𔿱񽬊񂿾𾚂𐿳𐟾񣓊񛼒𑊣𠄐𑪥񜄚𙟂𸄆𑝤򀄜𗙭𔄋񌃎𛌂𰅨𛸂񟇔𒀒𚛜񈖵𙘈򉆯𭸊񈃕𚰈񀋌𵀌񈃓𤨊𸃠🨆𒏂𞠈𸃨񁀎񈃡𜸈𿔔񀈇񆜌𠑊𕰖񐐾񁮶𰚅𤠣𰟌񔀩񰟽𳀤𰑎򋀮񈶍𔚻𠔁𓟼񼒌񣇣򎫍񫭉򌇊񹮽򌳋𒅙򌇌𑙁򏩡򇨟򍊺𠕐񣟻񍽞񯣁򎍠򏬩𶙆𯽔񟿍𯋳򇀁񯱵𸿖򃳛򎂫񕎂񠾋𕏾𨿫𑍽񏴥񵦩򎖭񤧎򎈩𡒽򏖬𔷺򎑫񹤡򎂬񲃍򎃭񣑊򍀃𯑳񂿌𯔬𒾿򈮦򂠭񐐂񢎉񔏘񀖥񕏸񛌧񏪳𢊁񕏳񁘅񛯽񐮧񔏲𘼟񐉅𰒃𿹻򀼥񯤰𩴣敬񹌩񏦭񼝒񯡚񱕝𐠐𘥶񐠘𚺵񐸱𕁆񸽲𒁉񒔊𞀫񱤎𛖁񸄎𘣹𸘆𻼬񀃱򂔮𚊐񰓼𝷬񱝀񁠖𗀅𠾒𸐊񸈼񌌺𨀂𓐆𑒠𱑤򄌮𰐊񘶈𱰔񋢩𰎜𢠧𐬜񬠢𭠞񬎺𐃘𔴵񀄇𘃞򂐾񜤘񰀌񘟫𮰊𙄵𗀄𑜅񟉔𘔁𓃰𘄁𪎒𝐆𖰸񫕿𺈁𝚠񿱏񻪼𿱇𖦂🰓񩗮𱈁𕃏񿸄𨿑񷐑𴞴𱲱𘩐𨁂𖽺𱠌񄑖𱰉𽤄𱺑񔀫񍑇񑇨𪺈񑄮񄫑𑇠𷑉񑪈𮣍񐐕񪙤񐀊񰏕񒠩𰊍򉀱񰍐񂠦𱉎򊰐񳊛𗇏򌕽𹟝򆩍𛪴񿾎𐺕𔂆𐥟𴂄񘣠𔎁񝅲𔞀񷢞𔅓񥤆𙿫񐨄𡾌𛫼𙾱񡌆𨁽𗬇񔕞𧌆𤞰𓜄񌁳񕔌𔃡񧄎𔂋񟸌񼅟񟼋𒀁񇌴𔊁񉄖𔒁񉂘𓀈𐠧񆂌𐧥򆂜𑃕𘂇𐪱񨂑񡤂𔒁𽥬𕂀򊁤𔒀򀤞𔒁񉃲𔝧𺠄𱿈𠳾𙿆𤷾𝿥𙫼𑿈𘋼𜆳𙈆𴄚𓤄𦼊𰈠𒌉񈉶𒓐𠉰񖅨𮈋񑱘𠎐𬠕񐤥񅣳񈦆񓀖񧟌񐚏𞁀񖲍𒉁򀔣𓝀񘓾𒔀𽑼𓔀񃽭񲁏򅔜𑒁𨃂񁝧򈄜𗋡񘄔𑉨񔄒𑀨𘄚𒕋𜄌𕈼𸤆񗋬𘼋񕋴𘼁񖑔𘸁񌇒𙸃񺼄񘒴򎠑𕀍񠄊񀗕򉔮𪽴𸐩𕣀𠁂𕺇𐞈𠆎񀓞𜌘𠐭򌐔񯰝򍹈񟰣񴼟𿰧򍔊𱊝񘿨񿺥𾿋򎊫𧟽𭸃񏋕񼲭򏅝񏫥񏄞𔼿񏟖񤑈򏴻𭑽񎰃𾍬𪿉򉸃򇁰𝫹񊿦𞖑񫿱𽞄𸟋򌇝񃞻𾸊񱀛򊺒򏀄𾪕𸟱񟨙񮿫🛠񿟯🤹񼟓򍇾𠫑񰽈񡿪񟤯𠟹🰛񍀕򁪆񏅕񶚪񏁕񽒧򏈝򅋠񏁕򄘗򏆃񪂫𒕑𤂃𐮳𬂃𕚄򎂏񲦄𔌀򀪀𕳐𔬄𔔢񞼌𤁃񢠎𭿨񪀆𝹡񜜄𐃂𮰆񄃎񓼌𤂁𭀆𬃿𒐄𨃧񻆌𬄀𪜃𐘁𑫮𔎂🯈𔎖򉣚𙀈𐲓񠁪𮀜񣂊𰋯񠍻𭟝򍎳񣀩򌙌񴠱򌂎񯁖𓀲𑂁𤂖𔮿򌂎򄊠𑀇𐱴𮃚񲾈񈁛򈸲𗏼񢠓𓬱򂄚񥀛񰇆𗀓𐇲򃠞𠋸񁀎𲨆񂔖𔁄𓉎񐈜񒲳𔇅򄃻򇗌񚯸𷳋񮢑񸆼񒌺𳛃񏻵𺜣񐉭𻦣񒏏𶧍񯙪𦿁񾇄𩮁񻎼𻱃𿽋񸓃񐏸𲞣񢽣񐿉񯵿񒙱񸚊𐽩𚱾𠿎𵶂𐿶񕐆𔾲𲞂𕓤񻼡𽗧򈊍񈟹򈊍𽷌񫿫񹰏񾘎񿳁񇋫񟹰񈿩𝧙񉿧𫑆񏁐𨳟򏀝񎐋򏈝򁩥񏀦𬺭𐰂񇘫𑪀𱿏𗀞𢲃𫫴񐂉𑺂𘂛𑣂𐂁𑔡𮀢𞀘񐄉𖀶򄂎𐅃𕒱񑐨񃛆𑌞񀥆𰅤򈹪񑏉𵰡񑂩𓐹񐐋񨯨𰃆񕧏𙀔𮆏𒅾𴨇𲤐𔂀񪡺𔌂𳁼𔊞𬵓𐑴񩼆𝿗𤿾񕿛𼉝򎏔𧸃򄧑񯸛򎼔񗸑򌓛񟹔𓅍𰈠񓡳𘀤𕈟𨈞񔨶𤐌򄙎𣰉񋨶񰨪𠔜񠠆񀠒𒸃𒼨𠸆𸆼𠸄𦭲𠈄𺍔𡈇𖦨𠍸𧐔񐅸򄠞񰄠񵰜򀦪򌠟𠇰𬐒𠆎𳰔𵾉񘘃񕷺񂯶𷨍𰤛𽱷񏘃򇹼𻐂񣤒񶿽񗻖򆐌𠈆𚠑򀄜񾀪𐡶𪰒𷰐񐏸񗺺񚯹𛓄񙴻𣿈𯭓򆿒𯻓񭿜򃷅򎌭𵊄򏸬񑂛򎀭򊁚򎕬𾿣𼿦𔥾𐽮񴼊𕨪𓼖򌯹񻼒򅟋𘁾񎆑򈮉񘸒񛸭񀿾𓾡𠷺񫾍𝷸𓰦𙗵򎇕🧵򎊍𬷯񃰵𰏼𳶔񌷾𓺺𰟼𮞄񏰄򃿴񨐝񏓪𴷳񌄕񵺨񢟪񿚗񇅕򃁁򏆜񴁂񏂕򁡇򎠊🺴񔟮񟹬򊿮񿵌񬟪𥙷񏋵񷁘񏂕򍰣򏀝򌈻򏊽񡪬񏀕򋊾񏀦𹫡񑃊𑨺𑆔񽎐𑬢񶂤񮖶񈂽𨔆𨆽𕜅񜂞𧌂𐤍񾁺𔊁񝢪𔂀񲏰𔎀񽤄𔝖𡠆𔃱𠴇򈂔𽈈𔗇򈉊𒿃𘊐𢸑򈆏𜅷𓐄񠈯𬠆񰄝𤘃𐌀񮢜𖒰񁀭򊿃񏍺𡾍񃡈񩽩񯖪񇧅𧞲񵧊򏳓𜱥񎰃񿰑񽿰🹹𱟦񿲿񇝕򋢱򏋽򅙥񏉵񣁀񏀕򂩘򏀝񩨣򏀝񛡗񏁕򅩚񏈕򍳐򏅽򄒱񏅕񓈍򏀝򊙹򏛝񠦓𘟖򆩍𓜠𼢇񍾙𥾕񏴼񿾏𗠣񬃃𑀠񌂓𓵔񔂉𜾤񚂕𑎭𛀇񶭲𔸀񺡄𐀐𕬤𞀀𢄸񪲢𘾛񔇯񡄆𢫕𷸥򎉓񧸋򍧒𯸃񷨠񧼉񝥸𷰆񇿷񇽚𗟱񖼪񕯹񗵤𣏸𨰠񏢍񲙑񏤝𴿻񭏊񑡇񙐁𑙿񙯰򀧍񑍠񱏋񟯢𺁣񑍻𐝿񘐁񲠫񕏂񢾩񕐁񪜉񘋬񇑒񯲹񊀥񳒬򎋭򂁀򎄁񱌈򏥬𻡣򎌭񟁰򎋭񹓥򎌭򈒽򎚬񸓦򎒭𕲆򌠂𮳲𜿪񯣤񦿘񯱋𩿊񮂂񮿊𯵻𔿉𮦲񟿐򁵱򎂭񷱜򎊭񷔩򎄭񃱸򎌭񕃄򎩅񵐊𘻤񔺆𐽮񵦊𗠟񈊴𥏺𓿎𮷻񃺛𚧸𫼚𴇽𣾧񀿾𓿘𺏼𫽗𙗹񃸝𧧺𳺖𜧲𐘁𹋤𖀣񒆌𘜁𛖸𘔶𯿪𸈃񸐔𕰑񀑾𗨷񀐶𔔹𐐰𔬎񰓌𚂣𠀂򅶿񀌃񹲕𛗳򏢆񷉿򈂈񸔷򁽸򇸸𷼘򍢫𾵸񇊩򉾌𡑝򉔓𾄷򍖇򎛍򈁷񑑟򈊌񳏋򈢊񟾁񻻑񾕓𴤳񧸽򆚬派񣚚𗏹񣆝񳐧񽚉񰨅𑀯񰨇𑃿񯹋𤜐񏲱𿔬🳓򍔵𯱥񺎙񯱍򎼬񿰟񜜫񏱆𔫴𗾳񌫽𰷸񰨛񰨊𰌳񗾋񄖊񯌅񷛼𳇘񭅉񵗹򀥝񳄫𔬟򋖷𽘣🽻񙂯񯲕𱬏񟬇𻸥🇹񛺋𝏹𛾛𺏽𘯕𔟸񡴰𗷹񃻷𩷿𾤛񯷝򅂩🯿𛸓𗗸𓾖𼟷򎦅𭑹򉘤𬑭򉦊𿐋򋚍𢃵򁿾򎥑𣼎𑏅񐃈𮀹𓺁񐋸񮤜𒊤񤄗񌗊𘜊񏴎񈃺𯸈𐰁񾒰𘄁𽘘𙬋񞈨𘘂񜯠򀂱񥐷񽢼𐁀񸄑𰔏򈎸񯰝񿧵񧿅񼊍򏳡򊬐𿺯񼬿񯰝򅏂𯲽򎊵񿤊񃸿𮏺񶎻񟲛򈞂𰈁򈘽񰸄񃠪𪑚򏔝񛁋񏀕񦩁񏁵񺨫񏂕񲙆򏋝򃢎򏁝񡹲񏁚򂒍𜟵񤭉𒟨񣄉𓟠𒶿𛟚񐔇𹟤񒭇𔟥𐙿񁟶𥉁𓟠𲛃𯛜򄹌򏶝𾦫𚜩񐐆𯺑񐫸򏪮𠢥񑄨𣁫񑇊𓈿񑃈𬮉𖀞񱻌񰆌𥢻񐀌𰍴𲠄𕰉𐛀𱱂񽜜𨃲𕾧𠑪𩄥񀑎𜲞񠀌񠄶𐘂𐼂𤅖𘜁񏲮𛦸񇘎񀂐𛘈񀆈𖸈񘄷𥰌𘖎🠈𘅃𪈊𘄗񸐼𝄨񰓌𖔷𰔕𽫚𱠮񥈪𱐏𽼴𲐋񑵸𘄘𬆟𐔐𡤰򀐶𗶈񐓸𳾓񰈌񘄸񇠎񀗿𰸍𫫩𣧺𳺕񅿾𳾿𷷼𣾻𨏺𓬓񳐧򁘡񯺿񈒕񱇾𜎿񰇽𹟓񳇮𨕱񴷹򈕝񰷹񍈕񰇘񠥙񰧠𜚟񰸊񤉉򎧺񙱷񧽵򍦩🱣񼦣񟰋򂀗񏰙񸞱🣿𙤙𝐈񈆂񋘎𘅍𱸆𐴇򏈮𐀥𳽄𑈃򂜲𘞼񮺱񜟈𰛀񕡄𿽤𼟦񟲬񨟫𞸃񇂕򋳆񏂕򁩤򏈽񱘴򏂣񰢋𜞡񕲇𐟂򆗍𘟤򀲍𒟴񷓋𭟙򆼍𠾔񻾴񏸛𝾄񎊅񳀖𓝒𪂐񶥠𔌁񵮎𑀙𡹭񔁅𤥣򌭣񧰆𑽏񓠄𙿜𚻼𑾌𓏼񝽶𩛾𝽓񔜄򅼭񫰆񝾷񒰄񑷺񨘆񹿘񟘄𡾃𽸑򎖗񷶋񍾯𤧾𹼦񊨏񠪛񇸳򌓭񧸻򏫞𿸵򈻡򇲍񥺦򇌍񢒡򀄆򈈕򂞝񖪟򈰺񯐇򇭝򋈌񧹊񐯷򎤊𬎡򁜇𰯫򁔌񆇍򂄋𜊷񻽡򌆓𷸅򊾘𗹙򊌐𿴂񩽡𕿼𡿤𖣼𽿖񨠆񁾛񦈆񝿘񣸆𽺏񘜄𑑚񗤄񵰍񖼄𙿌񥈉񅿊𙧺򏡍𗮍򍣍𛤉򉀂񎭧𯾳񳫓򌁍𳪃򌭍𞅹򌵽񝌄𡾊𪣾🏐񧸋򎞠񇸈񪡩򅈟񢁊𠸎𤃲𠰛񠍢𠸅𨷒𔂐𪁔𠈚񝼶𧈆򄙎𠨅񰯄𡰇򎈆𮅰񀠖򀳾񑰌𓈂񢯢𠰄񲈴𠨄񆚞𐀴𗆆񠈦𭗕𸂄񢻑񈄆񘂺񕴌𔁆𔘄𨃓𙠂𐖀򊁤𔂀񵌺𑁐񿎜𔊀񕃴𔨅𙗩𐞂񳈔𔞀񓌞𔈿񔦛򌇍򅶓񴃍𑸃𐤀񝌄𔦿񹧇򌣍𑊱򌆉𼈅򏞭𿸵򏰻򀔋𖒏򀟤𗟱𗼼񁯸𧽟񀠽򏁃񯠑򎤓򏡕򈄙򏡕𳋟񯰃񐗧񏸽𡤢򏡅𡨎񏘄𦻺񜿫򎄇𓮝񧹬񫯻𷿈񝟯򉔌𠆡򀄉񉭍򉻸񫾚𗼤񮿻񇵢𻟷𧯊񊯩򎌊񜺟򀤋񬅩򀣴񞣗򂔀𼇃򃌊񎬵򂔖𧟱򎜌񔆯򀘑𲗄𜁫𕺐𠣓򎡹񶡌񐑮𺁄𾂏𓉀񋧎𒉁𨗴𒁀𶑍𒅃񀜔𢄛񸢎𚀤򌥐𤧦񘄖򀯏񰄎𦄸񢀩񕈠𘚻񈰎򉀥𞠈񍆩񠐲𜞽񐈉𨃤𘠈𘂣𗸋𨈀񇐎񸃷𥐊򀻙񬐝򎇉🰣򈒷񯰭򋈻𯰝򊸯🴫򎲧򏰱򍴯񿱏򈼦񿲗򆰥𿴌񜬼𠑊𢈗𐑰🖝򀑶𴐜𠀂񠂚𦘊𙊓򂰖𝎒򀑆𖀡򀑃𜜰𰐍𹎔𨁒𢏳񱠒𩈂𰑌𵄴𳐝𧊩񐖌񨠫񐊵񀠦𰢋񓃨񦷯𑀖񡩋񭀤񠣋𗳗𜂇𐬲𘂉𒅤𒂆򉢆𐀔𑲡񘂊񣦑򌇍񰿓񺴗񇸈񜏟򀇂񝿸𗾼𝟰𗵉񮡑򋺮񐕳񨿋񯮳񖿊𮗪񞿥𹵀򎅅򋴣𽗛򈄏񎙺𙸂𘋌𙬅🃜𘔂񘇘𘖬𳐎𰄺򇱖𚜷񀑄𥥲𱛁𚠡𰰒񤐌񒛈𥀢𱇴🀮𰨌𔀦񰘩񵀾𲯌񅠴񝠡𧠀𿻙𠿱񿲅𵿩𾅅񯟮񿠠񰠁񞤘񳀉񟞱𷿛򌗄𵞣񧽥񱺻🧾񛴕𬷽񣙇񁯾񢲬𚇻񅗖𵶬𡍑򋘈𘣯񳇐񓷫𞸇𘏽𿹰𐟢񿼩𓟥򄲵񏂕򌈥򏁽򀊮򏀝򈠜򏂝򃘙򏂝񶐙򎐊񅙛򏂝񧁋񏂛񃹅𚂂𐈀񐅈񡐙𑄣񹚝񑃈򍹔񑤨򁹣𑃁񮘜𑃠𥛩𐐈𿨒񿒻򉛱򏀉🻔𞿤񾺇򁻝񪐋񏺵򊄈򏄝򍸙򏍢񳁋𐟶𤋀򏶛𽒫򏁼𙊼򎰊񾼁񅟕򇷖񄼕񗽫򅻮򉸉𝝟񺈉񝮇񗷣񼩻𴗯𺰦񾍁𕿤🺐𣿣𭎿񁟾𴧃𐟻񲂋𔩤𑾃񏀪񿾐񏊚𵾌񈥫𥾌񏔲񬄻𐨭򌉌𧏷򌧍𲧣򌇍񷭕򉀄񏎣񲀃񎌇𑾊񏥂񄄹񖅃򌣽񔤄񃇗򏲍񓵟񧸫񚖂𡔀򌭥򅌌񠅱򀓡񝰙񗸶񌿷񇸺𵏶𗻂𻿵𷮴𱟴𗾞𧏳𖱂𮏲𷴊𫯴񧼚𶟴񇠪🯱𝈡湮񁌔񯠑񹵛򏤥񹱒񯰇򍡐𯴤𸿇񐝹񤁍𛽥񂏇񯔬𒎀񏂰𒉉񌋨񔁖񖐊𚁜𛮂𚁶񊌢𘇣򈄾𝿆𘄌𒼯𘃀𺂴𰐆񘁊񰼎𔿁񟎆񏖲񿼌򏔛𓼄򉤇𘜂𴏨𘜄𦕚𘄄𣹚򈃿𢸊𸎺𥀈𐠁񨘊𙸉𡑶𒀴𑗂򌅒𑍄񠄦𒎙𸄅𺒀𚊠򀻎𖂉񀐾񒟴񳝀񄠧񰈤񂀩񿽂񿍛򊞑𒟺񵪋𐃀񓮉񉀶𰞅𓟦񡰉𔩭𬁕𞗼񰢦񻉸𱽖𠈚𕼜𘂁񈂇񞠌𔄅𜠄򈂼񮰎񈄅񓼊𐒁񟯸𖨊񨈘𔎾𖣟򌉡񃈗򎲪񷹍򌁎򏸿򈶏𷸅򏖬🸎񪻑򀔋𼘻򀔌򆗥򂌊񜞯򀄍𶫋򀤊𸭓򀅨񭠈𡐆𚠐񠚾𗠐򀈄񔐘𠌖𗀓𐭤񑰌𒠐𓜑򀆦񅀊𕐒𒤐𠨅񦸒𣡏񻜟𐕴񂀙񰇆񩀣𠤀僧𑐂񰽄𜁜𙁞𸈵򎙔񧸋򄜤򇸷񺈬𡗬񍟩򎌌񨗑򁔄񦊹񷾹򊸐񯹓򊸕񷼉򄴓񿲊񁼜񢨆񁿮񖈂򏯌񕡫򎁉񟋯򌁍񁅱򌗍𡌙򌕇𚎑򍥌񣤩򌀀񎣚𫾙񏉛񛾈񏚒񬉇񠌹򋀄񍟕񱿲񂄫򇿵񎇽𵽃񚠄𧊀񯻙򊈹򎰈񾱝񽿮񽵼𲿨񿵀𩿻񾭽񛟨񻋴򏟵𿡜𕿗򉸇𽢓񰤷򌧽񴘈񔍗񴗺񉘕񱰖񁮦𱐍񥡪𘄘񌂪𰐴𗸸𠄃񰊏𭀊𘆊𩀊񸋼𾸌򀔍🰏𐮰𰸌𣶆𓏸񫿙𲇽𣽫𢟺񀊕𥐊񁳯񬑳𑫖𠂂𖐵񐐱𘓜𐁀𩴛𐓠𚺬񐐰𗷨򌀪򌰮𨂪𞂚񐐹񃙜𠁲𚐾񀐶𗪺𐄁򈂑𭀊񸔾𾸌񀤕🰄𐤁񀛶𙰖򉐪𘡿𽂣򉞉񂂑򈊋񷐿򈏎𮗺𣿘🗸𣽙𧗺𓿑񈗾𳾭򇓁򌓁񯲵򁘕񿰏򍶡񟰣򍦲🳍񉒥񲨈񨪙񿸈𵐃񷼨򉿮񟺜񮟪🔀񧿪🴹񎟫񿥈𾟤🼗򁉝򃢅򏛝򈰹񏁦񣘎𐠆𰰬🀡񰨉򇀱񐏽񿀲񰒝񞠘𒠆񤘪𱰉񜯨𰜼񮠫𰊈񼀭𰺭񁠵񐙍𞠈𒠙񈗶𱠚𢵥񪹔𑄠𶱜񑟈񨿑𙀙򏊢𐰑𦀂𘀐񁣇🟐񻞖񦫽򌆏𮥌𔊟𧁰𔒀񘡤𔊁񳖰𯎍𰈜𲢡𠈚𓮙񈈢𕼝񸉇𮩁򀄈񁁙񧽆𫏴񭨷񏐄򇾈𢟲𷭜𯟵𷑚𤟵𷼮񾿾𗽎𴀃𷽚𞯰𷽂𵟴𗞲𷯷𧽜񨏶𑘈񄁆𣠅񠻒𡸐𞁀𣘈𞴘𡸥񴍤𠧬񥠀𷰊񆿹𷲰𔯰񗤑񘠿򍦮𠂮񺪌𰂔𙤵𐈁򀈐񥰛񠜜𗀐򀑢򉀬𐈠񙐌𓘂𖝀𣀄񴯄𤎆𳐌𓰣񷜐𒸇򆚮𠹱񓖐𑀃𠱺𔂬𖃎񐉨𒲜𐆀𬁰񦐎񄃃򄚆𚏇򀄎𸁜𫰆񌔂𠜆𔁼񓘊𐘄𭠒𔎁𓫬𔆿𡛞𡼪񖈅𥷇񖠅񚮋🸑𩥡𧿛򏌫񯸋򊩥𯸁񡺢񦼃򏟉񔁯򌈊򆤍񉼜񘤄𑿉𨯾𙿖𧯺򍡍񧄅򌯈𥬣򌁈𚨱򌑍𻧇򉀆񎩬򇾣񏂬𛾲񍥨񏾊񍀪񃾊񍈶񿾏񏊹𳾄񎉛񛾊񏟸񍾗񍤖񹾎񎸚򁾞񍀖𯾔񣆥򌅍𐪱򌁋񸥁򍄥񪵮񌃪𮐃𐔏򇗕񔄥𜠅򈁼񓼊𐕮𜈃𐜅񰡸𔜂𼪴𔚀򁧖𒀔𑀢𞂏𓈴񈂍𒭄򈀮𛀐񤦋𖀞𓼁𖁌򃉏𑀛񧹋𱀪𣀂𰇤񀑇𑑀񉋔𑃀𸓎𑂠񆹺񐱅𰠡𖀡𰌸򅠯񰦹񄠩񐣔񱠬𰮨񇠎𒠉𑎰𶰍𤦢𠁚𘦗򀒆𘼜񀑎񍾊𰐌𔼶𐑰𝒑񐐰𚀳񰑴𖮯𠓂𛬗𰐼𳌐𐐈𳀥𰐬𹨎𐓰𖚞񰑄𞈆񠌋򀄗𮐊򃷮𚘒𐤇𠄎𘤄񣎒𘤁𴝴𘼄񑕀𜤁𛏜𐁠𑃊񸄘𔚠򄄪𒵊񼄎𑑋񠄖𒭇𬄎𕲋𸄠񅥆񔄔𑒆񠁊񲅬𹄆𪀼񵔌񐖈񐳰𒍀𼧄𒎀񇗲𒎂񯲈𒅁򏣐𒅄񋴍𓖟𱡇򌟷񧘌񷿐𯈜񪿕𯙙񲈫𐆚򍠉񯪰񀟺񯷥𻾓򉐉񉈥𯽹񽹉񯘆񆎺񸀁𗱯񑈆😠񯣁񴥹񯈈񊬷񯡐𩐿򏢕񈆶񐌉𑉿񔀛𱷄񀃆𱨆𐠐𨬉񐠿񨤙񯡁򉣔񑏸񱧫񑯹񋑅񐐂񏶕򊶀𒿁𯱚񘿈𭱊񋿆𯶴𑿀𯩴򌿓𯩺񬿌𯇜𫿄𮘬𸿈𐓘񨁐񐥪򃁐񔋨񇁘𐒈򌁎񐛢򁁸𐤹򏀾𥡀򁄎񐠟𢙢񑏸񀔅񑰄񣊉񑐃񫖉񑎳񊵅񐕱𣿊񮑒񐿒񯑊𓿁񫒈𪃡񻂬򎒂񜢆򄾖񏚅񿳏񃹄񴿬𵒂𔹄񑌆𐾢𛋾񎿱񘮆񊿍𔽾𦻦񿶊𐿫𔗾𐾦񴌊𐿆𹨂񠿱𔟾𠾣񓞆𜂦񐐉𐓁񒠦𒔀񌗴𒏀񞰐𒡀񲠪𒌟𰰘򎓏𥣖𒎀񋆌𐠓񐠓򆀮𗠌񓇨񒤿𵱕𐗑񘀸𓠍񺲌񗀯򈟮𰂴𹼴񐘉񀆈򉐖𒀒򆁎𠼀𞇯񷹙򏮒𧴁񝹬񞤅񩹸񜤄𝹆񝔅𱡄񐸄𬆨𝐄𨁸𨘃𑚀񐯴𒀊𑒇񶂓𑊧𾀤𽁄񃨇𑁱𵷅𝀻𭇋𔣱򌂯𐬆򈁮𣀚𠶃𡟝񐔇𒟸𳪂񯻹񰚿񏒦񆑰𐐊񑀍𡀣񐎕𦠣񰒴񡀫𵯖򁸮𷑨𑇀񋪸𑃙񧸊񐄉𣹣𑂡񭺍񐐍𐒀񻠔𑠤𙓰𷀐𭐲𸢥񦭁𳤦򁙮𧑦𑃀񛮫🁳򃂎񰊌񘈣𑇤𣍛񤉿𛠠🁡𲛅𞁏򀟏𑀠𲎅𴂧񱎍𝊆񪳺𐲇񶂙𠽍񐀐𐮠񢂢𐬥񾂒𗃱򌁎𙀖𗧀񰄬񈈤񑆨񺨿𑌁𶭝񙀢񠤊𐅀𠹗𑆠𿈥𑊃񹍽𝀧𳈅𑂄񀈆񐍉𑐏𑊀𮋽񑂨񽰛񐐉񒰐𣠣𐠔𔀐𕀜𸇤񅀍񭨪𱰍𙄐𱫡񈀧𰑱񇀎𓠆񇾫𐊴򊠮𰓥񹀭񐈑𜠧𐐵𲀥񍒟𑂤񦭢񐅨𩃘𐐈𱈐򄀴𐓉񰀳𐥵񂀧𰗳𳇄񡹉𑂡𯱣𑂡򍺑񑄩𿈹񑙨𰐓𑁏񰰭򏒽𠺨򏩋𬮓񏦫񕾹񏼌񛾋񅠌񙾚񷫣򌑌񊩿򋀄񋹷򅽍񿭌𣾓񏐪񝾒񄯺񿼫򅟏񰫊𯭑𖣬񏂐򁉖򎐉񿎷𒏻񿨌🿇򋘌𵝣񗾳򂆦񿸑𼮳񺈄𠐡񰆊񬪉񰨊񄣵񘅨𴂨𰑭𷗠𾐉񸊜𶀑񙝸𱐏񼏼񌍶񱀭𰏁򁀦𔀊𕹐񌑪𘊠𠁲𔎻񰑔𛢽񰒄𖘶񀄈򈄏񎰊𐤁񘚸𙰁񳝨𘔕򄮝𘄺𩀋񰃩񍠏񰌋🰏𐂰񌸌𑙾񑄗򈒌𕙻򈢍𮓡򈐢𹉌𘜆񥹢񀌓𞠈񀂙򁓮𘮭񠐺񀝠񰜡𐠢𰕀񺠭񰧽𯀪𰈜񅠲񲈔𥀷🸟񇀕򃀥񏈕񶠿򏪽񿡄򏅽񱁞򏂝񫣁񏀕񼐥򏂍𨂂񏦖𗾄񏷧𳾆񏑧񿾏񏏼򇾞񎂭𡾆񏥦𧾄񏮈񭾊񋍈񍾊񏨦񹾌🲡𴂍𐦁񞂖𖈀񲂚𑓁񲃽𐰓𞀀𙁃񅮆𰧅񁃑𐐄񳃀񂠧񰍌񬀒𕠅𽤄𳰉񸸜𳐉𩴢𷠐𹲄𱠐𙆐𱠱𜍰𱐊񕃘񆀔񶴭񐊑𤠣𱐬𔀣񰈩񿀲񱣸񅠧񺸁𡀩񐎕񻠭𰳭񋠩񐪠剷𰗽򃠯𰏔𤠨񰏵𻠧𰓍񂀧񻞒񨐚񐐕񮀊",u"淿币巿緿跿丁縁渁緾市淾巾跾丂縂渂跽緽巽淽布跼緼淼七巼添渃縃跻縄跺仟渄丄于帄緻超趆淺巻兀趔亠趄趠亗倿緺跹丅趀嬀跸償侠丆巺予亝你縅淹践佟亍刀裟亶殿趎俟縆椠瀿傿亏产趂懀跠趗仿渆緸巹亜帅侀趿塟刟清塿跀政疠圀綀溠殠跒淶兟趰亟跧巷跶洿赀渇万妀互掠跟跷檟羟跥緹惿媿揠删姀");Qdo(sizeof(QdP)/sizeof(Qel)-1 == (21*QcZ+13)/14);Qaj Synapse {std::Qgv Qay;std::int16_t QcH;};Qaj QcT {Qac Qel* next;std::uint64_t buffer = 0;QbI Qfm = 0;
std::QbB read(QbI QcU) {while (Qfm < QcU) {buffer |= std::uint64_t(*next++ - 0x4e00u) << Qfm;Qfm += 14;}Qai QgF = std::QbB(buffer & ((std::uint64_t(1) << QcU)-1));buffer >>= QcU;Qfm -= QcU;
Qab QgF;}};Qax std::QbB mix32(std::QbB Qaw) {Qaw ^= Qaw >> 16;Qaw *= 0x7FEB352Du;Qaw ^= Qaw >> 15;Qaw *= 0x846CA68Bu;Qaw ^= Qaw >> 16;Qab Qaw;}Qaj Graph {Qdo(QcZ <= 0xFFFF, "offset table is 16-bit");
Synapse QdQ[QcZ]{};std::Qgv QeJ[Qbj + 1]{};Graph() {std::QbB total = 0;QeJ[0] = 0;for (int Qdn = 0; Qdn < Qbj; ++Qdn) {total += kOutDegree[Qdn];QeJ[Qdn + 1] = std::Qgv(total);}QcT reader{QdP};
for (int Qdp = 0; Qdp < QcZ; ++Qdp) {Qac Qai packed = reader.read(21);QdQ[Qdp].Qay = std::Qgv((packed >> 12) & 0x1FFu);std::QbB QcH = packed & 0xFFFu;if (QcH & 0x800u) QcH -= 0x1000u;QdQ[Qdp].QcH = std::int16_t(std::int32_t(QcH));
}
#ifdef FLY_SHUFFLE
shuffleTargets();
#endif
}
#ifdef FLY_SHUFFLE
Qdq shuffleTargets() {std::QbB Qbd = 0x9E3779B9u;for (int Qdp = QcZ - 1; Qdp > 0; --Qdp) {Qbd = mix32(Qbd + 0x6D2B79F5u);Qac int other = int(Qbd % std::QbB(Qdp + 1));std::swap(QdQ[Qdp].Qay, QdQ[other].Qay);
}}
#endif
};Qax Qac Graph& QgG() {Qas Qac Graph Qfn;Qab Qfn;}Qax Qad Qat kLeak = 0.5f;Qax Qad Qat kSynapticGain = 2.0f;Qax Qad Qat kSenseGain = 2.0f;Qax Qad Qat kProjectGain = 1.5f;
Qax Qad Qat kBiasScale = 0.15f;Qax Qad int Qcu = 32;Qaj Params {Qat gain[Qbj]{};Qat bias[Qbj]{};int QgH[Qcu]{};Qat QfR[Qcu][16]{};Params() {Qac Graph& g = QgG();std::int32_t QeK[Qbj]{};
for (int Qdp = 0; Qdp < QcZ; ++Qdp) {Qac std::int32_t QcH = g.QdQ[Qdp].QcH;QeK[g.QdQ[Qdp].Qay] += QcH < 0 ? -QcH : QcH;}for (int Qdn = 0; Qdn < Qbj; ++Qdn) {Qac std::int32_t total = QeK[Qdn];
gain[Qdn] = total > 0 ? kSynapticGain / Qat(total) : 0.0f;bias[Qdn] = kBiasScale * (2.0f * Qat(mix32(std::QbB(Qdn) * 747796405u + 2891336453u) >> 8 &
0xFFFFu) /
65535.0f -
1.0f);}std::QbB key[Qbj - 16]{};int QfS[Qbj - 16]{};for (int i = 0; i < Qbj - 16; ++i) {Qac int Qdn = 16 + i;key[i] = mix32(std::QbB(Qdn) * 2654435761u + 0x5BF03635u);QfS[i] = i;}std::partial_sort(QfS, QfS + Qcu, QfS + (Qbj - 16),
[&key](int a, int b) { Qab key[a] == key[b] ? a < b : key[a] < key[b]; });for (int QhF = 0; QhF < Qcu; ++QhF) {Qac int Qdn = 16 + QfS[QhF];QgH[QhF] = Qdn;Qac Qat norm = 1.0f / std::sqrt(16.0f);for (int channel = 0; channel < 16; ++channel) {
Qac std::QbB raw = mix32(std::QbB(Qdn) * 0x9E3779B1u + std::QbB(channel) * 0x85EBCA6Bu);QfR[QhF][channel] = norm * (2.0f * Qat((raw >> 8) & 0xFFFFu) / 65535.0f - 1.0f);}}}};Qax Qac Params& Qfl() {Qas Qac Params Qfn;
Qab Qfn;}}
#endif
Qaj QaE {Qas Qad int QdR = 80;std::Qar<Qat,fly::Qbj> rate{}, QeR{};Qdq QhB() {rate.fill(0);QeR.fill(0);}Qdq QfT(Qac std::Qar<Qat,16>& x, std::Qar<Qat,QdR>& out) {Qac Qai& QgG = fly::QgG();
Qac Qai& p = fly::Qfl();std::Qar<Qat,fly::Qbj> QeS{};for (int Qdn=0; Qdn<fly::Qbj; ++Qdn)
QeS[Qdn] = p.bias[Qdn] + 0.56f * QeR[Qdn];for (int j=0; j<8; ++j) QeS[j] += 1.25f*x[j];for (int j=0; j<fly::Qcu; ++j) {Qat stimulation=0;for (int c=0; c<16; ++c) stimulation += p.QfR[j][c]*x[c];QeS[p.QgH[j]] += 1.5f*stimulation;
}QeR.fill(0);for (int Qdn=0; Qdn<fly::Qbj; ++Qdn) {rate[Qdn] += 0.9f*(std::tanh(QeS[Qdn])-rate[Qdn]);for (int e=QgG.QeJ[Qdn]; e<QgG.QeJ[Qdn+1]; ++e) {Qac Qai& edge=QgG.QdQ[e];QeR[edge.Qay] += rate[Qdn]*edge.QcH;
}}out.fill(0);for (int Qdn=0; Qdn<fly::Qbj; ++Qdn) {Qac Qat v=QeR[Qdn]*p.gain[Qdn];QeR[Qdn]=v;if (Qdn<16) out[Qdn]=v;QaS out[16+(Qdn-16)/8] += 0.125f*v;out[78] += v/Qat(fly::Qbj);out[79] += std::abs(v)/Qat(fly::Qbj);
}}};
#include <cmath>
#include <cstdint>
#include <cstring>
QaW Qdr {Qad int QcU = 80, QbP = 96;Qdo(QcU == QaE::QdR && sizeof(Qat) == 4);Qad Qai encoded=fwDecode<18583,0>(U"򄛣񪒷𨐯𬽿򁾈𙣳񽢇𺗓𸖀𫛽񹾖𿙓񝾕񏙙񘹤񟫍񀟃񘖄񒨙񗡢𕟯񀯂񥲳򂭇񋲪񩁈򂛛򇳵񷤜񙿛񒧐񔔙񧼦񝏘𦟠񟈿񉨺񡯗𓊞񀊈򈄊񛱫񗳏򋿠򉉔񻴵񎷯𭌍𿚧񋋗𵇮񕅷𚢒򋅒𻗙𦀰𕂜񌩋򉺮𤟴񯵜񅾡񝹤񆋺񼵋񠇫򅢲𸣰񩦡񢲼񭎿񑭆񃙜񪰹񮹯𦽚𝃹񃎬񘝠񎼏񇭿񤗅񸫻񛓀񥝰񯔵񽾽𿒤񄾚𶙯𪛈񞔘𺞆񮿇񸗫񻲥𫙕񍓃񴗡򅝥񧫷񍔑𲅱򃄀𷠍񢯔񋃼𴎜𧦆񤯔񅝣𼼎򉑬𿂳񧏨𗐆򊢛񫲺𛟩𧏔񶴑򃶚񓗰򊮍𕻟񀢴𺷪񎛕𭀕񌞛򁺖𭪯񦝏񌬘񉽫񨈉񾃾𑸳򊆋𠤃𵹬𑕧񀺎򁴏񈦎𭲮𰑏򀀵񼵛𚬾𮠄񐿰񝲆񨫲򌣒񌰷񟒈񀎊𕀦񀂏񂲆񫖎𖵔񠆣𴠛񝯨񓶃񡁁𚠃񫁊񔠲𕣄𤧰񘝋򊈈𔅭𸄟𚜎񅸠𩽻񸄐񡐝𥔢𠻓񚍑񧐱𕤠𦔷𒄨񐄞𷂩𸘅𐊼񤁾𲠏񷧙𫏵񴆉񼈕񶦜𨾊񰡎񩩀򏜞𐬸񐿋𪁊𦰖񒎦񓍠𚀽񦴍𯌆𚊽񺑊𯔅񅬎𘤬񰔙񹔳𹙬𽒞𰑀񱀾𺁅򊄂𵐙񉀉񋂆򇂒𔷓񹃁񲺍𺓨𗫖𠐘򄀩񌼺񘰗񠁺򎠲𜬀񰁤𠮯𺢁𤥂𶇾𓄵񔇓𪭅𥁬𓀼𸃿򆐞𔇪𶹺񘙍𦐋񏲦𱜭𑔏𸑔񷢬񃑇𑏑𸁦𸜭񺿡𑤝𤄆񜗲𱼗񃖊񓬾񵗶𒘯𵦖񍥽񜰫񴚻񗾖񍱷񝻠𽓺񗶀񎰾𙺿񩜀񤈩񩄋񝀹𝳺񊨝񫽂񮤰𲝷𵈪𿩮𮱫񸽐񡶆𚼛𭴛񌹫񷦇񙜛񿗸𻢦񹵯񏁹򁰀񟡂񩞏񎄏񏚬𾾍𡞷𻕁񑅰񀳻񰝉𕬽񚣑򈉙񧤱񝺗񐸝򂔺𗭸𪯘񡿉🟠񖛶𿎵𢄠𴃐򋇽񮦽񨧨򌓄򊢽𫴥𠝱𱃚񰮵𳹂𫷴񬘹񊉆񁀦񼗳򂳽𱿞񍯙񆹨𚋏񹷘񌌌񉺳񘻼𒠖𩺫񭹥񳤂񩦁񛉣񾙢𭋢𒺷񡚐𮌌񘽲򌜂𝶷𮸅𬾇񷎅𚠽񼟾񊵜𷉾񢾅񸥰񿗨񞐼򃏹񼭮񟝊񕞪𚠜򇺏񽔟𱞶򊃋񫕵򃼑񯍓񈳃񝵝򄀗񗬭򅇓𣜳񱔺񗱐𥯒񬪨񔕳𰷜񾯩𘠞񩻎򋤰𼸍𿢠𻥎򊜸𳰢񹯵񒐌񳆀񳩁𒗮򄪝񂪢𝵙𬗮򀅽𴆯񍛫򉼤񊤋𜋥񌂭򅸫񒓾𚎻񚷊𙺿𱳴񒵏𤎼񎦃𵸌񾭓򂲗񮻑񄼭񾞣𡝨񬚧𦽸񻚇񊴕񻒺񚔕񶂄񛣻񾈤񞴊񝞟񛲳񭬁🕕񨞽񌻁񩑵𴿵񳞧񉇃𮁳񾗋򇭠񷇈𠇿򁪱𧬉𴯤𕹜񰝍𗷮򇯤𦊠񼃇񩕴𴬽񀌤񻉐򋡷񃷕񵆘񒝔򊥶򋵑𚷤𢆡𰺇񓑄򍇹𘪏𩜓򍕗񱰗𽇳𫇱񍋄񉸉𴯽𿔄񌦪񽺇񮴀񃄅񩢸𙀗𲜂🵇񥺺𯒃񜍡𳹛𖍬𮏀򂽺񱒆򎏿𛹁𬽃񻎇񀻹񿃌𞳛򀽮񣨽򄠶񿖢🞱𢜄𑳾𿂟𰞩𒤽𤍐򁂬𮘜񜩆𚊁񾚆򇧝򀨡𞱡򃯒򇯎򆯶񚤎񍚷񧽓񨏩𡬟𳧤򊠔񌨦𷕢𜎜򊋂𫴛𼙩񒚔򏳭񋶪񼷹𭟑𢸟𹍑򈷱򄚽񙤔񍰬𡛓𦑮򇐠񌝛񑼳򁤁񡤺🾹𱼙𯛹𮻩񡸦񆾹񄓋񈆝񸚀𯄍𗽷𜃲𬽍񮦙񈽵񱾇񭴦򀾥񲴹𱵾𕎛򀋩񿒲𦱀񤤝򄦷񟙈𿞯򊄪񫭤񜲟񦟝𫚽񆡧򃱆񇎜񳻈񣫫򃙯򇯪𭪼𥇿񙆄𷩄𣏕𴏂񜡬򃊈񝯔𭥠񿐼򇨈𕺏񹰩񋑎򊇥𛶹񕿹򍂬🠂𓺻𹷨񠱙𴙊𮁪񶧤𓗏𻟽񍞩񕻜𜅇𕎔񏚝񝻽𰃹񻱧񜚦𵴡𣻹񸤣񆢾񮬼򋒀񚶏񬮊𮯈𲽬𲤞𯩅𩣇񄽆񼶃𣍥񺫑򊚸𗁼񽺇񷷧𿞦𭎨𲯯𡖸񟗅񹞴🭾𝚱񶘺񹞞򌡌𝷱򄢻񣭱򂜾񧐳򋿢𷨎𗾽񮅞򃉴𗧗񸯪𗫞𗃵񫐬򈎰񋞤𨝐򈌩򇺄𯂍񏋠򊍪򋵔񣗲񹒟񄯿񫾳񼧳񍠵𷉗񍖢𞤃񑮗򃙑񍾘񥻾𡦶𹭷񋕕򁻸𔋴𯘑񩍑񀸂𨃿񙏏񨈎𭓯񤞀񢽡𫃜𮸤𖽫򍊇񳂸𠷾𼽨򎶊𓊃񾼳񳟓𹩿񺜷񾰞񿕊񀾢񟅩񗶖񟝚𖞲𪾽񆕅񆵶𲘛񒇄𘾍񾡻𯭶򌨛񉞛򇊗𷯜񢏥𸸋𒛷񇛋񅏞񝂦񳁀򆳎񪄗񐺧񩇔򉂡𫷎񛯵𙩆񹮏򋵝񽗶񗡇񎨵𑶍񾘈񵰛𽇘񍷠𑸸𔶍񆍍񍵱𑻥򄨅𣪎𢛍񅼕򁌃񭕁񬡯񿆯񥻳񖻟񢦊񮩦򁾅򏝏񜩫𮡪𴾂򎮉𱢩񺕋񜴣񇶁𩒕򂕩򏞶񉐶򏷉񸯲񟈲񍞱𘸍񛯙𝀺򆟗񦧇򎜋򄋦𢕘𾍀򃁳򆁡𷰞𕋎𫞇񤉋𧴂򉏬񩾩𡗂򄘌񥏪𣭠򅹦򊆹𩸝𗰘𨙸򌁚񻴨񖏮񟇀񂺄𫺹𑇳𠼑񞞺񝟨𴖚򁔝񮑪񍤜𣺌񎎬𖝬񏬑𙺤񞃺񬁁񪈊񅢶񵬁򆼅񙞌񎭯񬒍񶌣򃉑񮴆򊾒񖜂񯛱񫬮񴼒񈪂𔠫񿊰𬼿񝉹񁜉򁣿񿦑񱿇񊏱𫌡񟖏񂞾🤾񙛰񵌀񵞧򅗋񊀃򉎡򍪝񹯄𫝣򈀠񇤸𶿍𙍀𑔃򇼄𜯚񎄤񈐳񩚳𭮲񙚦񺐀򊯬𯷧򋟚񕉈򍦆񓶱𛗬񝱻񅊯𓚨𶗰𦹑𛎹򌱬򁠏򇅝񆕲񍛻񱺩񮟾񾞨񈯊𙺴񣓼񾩻񱋫񨲵𑛲񸵃񢩼񯒟񀽖𧮉񀷧𮬤񪽎񍌁񵀮🨫񺼸𱑻򏈁񾯏🋩𹕽򇋙񚸦񿅾񍞪𝭘񯺜🡁񄞳񘥃񾫺񀂐񐘟𭓀񨿿򇫪𷮟򃸟񯓟򏀆𷤪񟏡򍼜񬺯񖇸𕯈񆯤񂲿򊴭𑧻𸚢𢳂򈊫񛸵򇝽򆬂򂝎𣷔񩗴𢜡𪠸񁅨򎗼񧴙񐅇񌾵𥸽񎏒񂆭񍸵񍻍𑷴񉷷🚺򉽝񗛷𥑙񎞅񾜅𙓩𼳻񠾰񭰒񦽱𺄖񧣻𯴾񂽷𴙼𩟻񭯊𔷇򁂉񤨍񿆪񏍍񼽂񊼩򍣉𿖜񪞸񹬉🳛񝰔񳟋𔾽𫌕򃗖𔏖𻭃򍇟򆯼񗯡𶟘򆠳򈸽𷬎𛏛𨄠񳄇𒴅𖯡񫲩𞟬򊫍񐸡𳏠񏃼򊽂񣱃񲿸𴌬𵘄񃱱񷇹񓔗𝚘𾆚񶗵𶀳𛞁񌰯񯻲񈞪񵊑񌡫򉻎񙣾𛀣񞐏񂀁񟣿񑁟񖋺񎸚񼉭񇹝򊇒𮯫񘽰򊈩񏭒񨇗𖽯񪺄񬪅񪢢񆺰𝽱񧁍򁬌񿄄𺾤񣎅𷢾𿋑򏞼𚲽𸸌񑠄𥟼񕗄񎰟򆙑𡢍򂭂𼈭򅒁𗩹𺿟𱉈񽽊񷥌񖯘񺞩򏍳򋃴𶮻𚘞𠙰򋲭񓶎񒛎򊱄򌼍𻴭򊗶񂏅񄂭𫔱򂧸򏩽񃗏񍛽򎱾򏍽𘲼񍚠򍻳񎢸𚓿񅝁򁹤񏃽𣈉񧎊𹶮𖫠񕑯񲇚񮥿񆭨񇸽񞌼񮺅񾽯񊆁𤆿𕡲򈾍򁺈񮢽񺿫񇡫񚽽𤦽񻜜񿀷񅟀𗃀񪅌񟑉𯞼򎫋񇲼򅦊񲜭🨽񰯽򃸛񿩴񚠒񺻽򏭷񷠱򆏄򅈤򌔦򇎧𜏜𴌢񥢂򊃺񎇪񂉤񗘀򉑁񃷜񭅸񜻚񲁎𛺥񾷼񎓕𾋗񩵌񓨅񺦛𖔙񎍙񐛸񽠘񋩟񎖙򉺮򊯼񔌏𯩮򍻴𢓷򍌵񪃩𦬩񽋦𑱧񚼞񮦳𘾀񌯉𕳦񮫘񪽰𨁼񻇾򀲏𾾢𱝿񮹭񿄪񟚣𸴩񞤫񺠉𿎆񽞶𭳯񝄊𞬪񎞬񳡉񤡝򇑱򈝭𰘿𸤡򄭤𷧍򀏩𻟡񬔾񗭌𥯛𧨠򉦱񲂥񬏖𚱞񝀂򊄷񎲰񩑨𘗐򋯢񻡺򏇺𸒄𸮲𻶙򂗵񗗷𨶭𝵓񲖛񋂕񮰜񍏎񱻕񈇮񌸛񏇠𽺌񀻾񒺁񭞘򅵲𩋴𧡉񭇳򎳔𳹴򎫕򆕂𮽦𨾀񎰡𴯣𭮓𰽚𞱹񼅣񹒱񮃆򃂊𙿳񳂓😚񏾓򆬙𢫝񿭌𐞣𿗿񇉗𶖆򌟟򊁋񧞏򅆤𡱡򃩊𚸽򄏎񧵏񖯩𿘤𹳸𸀁𙯚򉶬񅠅񪛠񣭟򀥬񔛠򌀫񏴽񒛑񚗆򏶲񛴝𜇌񹀷𲘝𻱣鄑񸉻𵝫񍁫񑃫𴸳񽬉񌥏񑻛񲪅񿛲񆥏𝹦񫋲񝖿񰉛񌑞񪄀񨵡񨢰񭀟𖭮񥚡񁓨𮣋񼽶򎨈𔌙🣊򆽅𪉿𢺽񿟧񓚍񡒄𠅅񾩎񾸽񱾎񟥡𤊸񿋒񣞸𴭀񬗏򂞽𠝜񰱉񘫝򆻯񇤤񧐪𒧁򎏲񇦤𼯤񬢐񻏡𧜁񹯪𡇡𖋠򋓐񃈍񖴦񙫴򈆼񓴻񎷳񙏠򃔳𛴒񨇭񍎥񏟙񊅌򀧲𸐳񇘶񌁆񖻄𓲬𨠯񍍏𱸹𾷲򀧭𵦩񭼇𯛷񕿟񣒅𾻡񦣷򉖵񥻕𮻮𷾒񾳌񃏕𯫫𚾟񑎃񹍛񹅭𬸨񘦂򊒩򀊐𿓫𦅙񯢥񱍸񾳻񔟂񁂃𼖪𞆄񭟉𡤾񒤷򈀏𷎃񽟊𒵝򆚵񇯈񨣠񝵍򉳥񧫠񀯝𵳢񾪺𱲦񵏵𣥡𗐌򊬛𡴂񑘠𼵔򊧥𣷒񜗶񔰤𚫴񃻹񿇴񝖗񖈃񽨩񈶎𛥯񇘝񍪯񛺟񚫮񾸊񎁫񑺱𠻷񪅙񦼓𭢻𬋹񥾑񤂝𯃑𣙥񗺟񹖀𮴐񈾐񈷡𡺆𬇇𴽎𱁼񯢁񹶚𚙍񄲀񄷩񺰔𞱴񵖎񰣧𴀓񟖙񻞳񎃃𶆪𚍺𬟙𾵀񆗻򆗗񻨚񳷇𒯁򆣺񗣘𑿗𓐐𬽠񇮅򋯡𷠡񶾨򉙺򋍙𝜞𔹖򉎥𧴭񷗘񴗮򈙃򃲒𘷥񗞗𿸝򃧿񱇶𣍱𲱅񍠃𞳹𢽱񰝶񍉗𥹵񎹽𧞜񉾔񝺺񡋽񓸇񪟰񌱼񵫿򅘕񨳱񮣘𼋒񫴐񩺯񮵣񂼿𩋼񭰃𙜇񈾱𠝽𥼽򁰹񆾺𷉵𧊅񽢰񿜳񨿎񍷿񧒘񿡋񱞰𢔾񤅭򆴌񁘥񠹇񑡕򆫿𿱼򈒛𦆷򎏋𧮑𚯙񋕜𚼕񇂲񧎫񻨪񠑼򌍽񣄮򆥬𶁚򉑈𛷿񯁹𠅴򇘄񃴆񞇰򌒍𠴇񩱯𥧢񨥹񋽂񎎻𥻢𓞬𦩇񎔘𵸺𘧳𓶍𫫆򍻑񰜀񃄝񣷽򎻿𣣴𧐹񤡾𮨆𾽉𝤀򄍚񮖽񔾍𗙸񆪮񸯂񼱃񷚆𰘧񽪧🕠𻀦񗷳񻵳😻𓞪𘧾𐹐񿅀񯞵𮺿񚟫򆄓𜅦𳿁񸠕򇡝񗩿𗿛🎉񾚚𗩲񒯜񃓄񭼂񔄰񩯌񀪤𓩌򅺢񙶚򋠪𾾬򊨱𫴍𳇬𨲐񏏷𫰤𝷭𨏑𨈌񽰳񩗨򁀜򃃧񍨜񭻠񃫬񄶆񌞚񁻩򅤄𙭇񌜊񑦟񏛻񄕭񤠻򎾫񅢋𦚹񲒺𮞪񜽶񸳦񥯅񭸐𘼻𗙸򁰹񻭑񰃪𵚁񿡏񽄜🔛񮞏񢋍𙌫𿔘𩟈񶲉𺖂񲁷񑟤񥍇򊤫򆓃𹭵𓚴񹉅򄵢񧧻񓯢񢛦🷩񇪚񉏏񎢤𡙞򌟍𿮎𹽢򂎲򇲐񇵪𲢢񾮨򆊮񓭺񸧱𒕿񑕓񛁝𖷲񒥗񂎨񋍢򄲬񉌵񼹈񍖲𝹄𤛶񬹿񉶤𭺎򆴄񢾉񝓨𨹻𗓹𨓩񥇖񮶺񌽅񸘒𤦞𯃡𐽠𺇾񟒑񜵲񲼔𖑻񛶣񾵸񇎭𗅻𬁝񬭠𿠅𡟃𨩪񹝢𿔤𲞷𧣀𵱦񅇓񡜶𡚾𔵹򅩒𗬭𗆊𺄍򅄊𗪟񑎵񘬆񀽃򇭈𮮻򈭬𫶟򈣉񣇿񯍨𹓈򉝲򃶩𼕱𒴒򉼯񓴴񗗵񪄩񇠎񈷽񶈁񬺹𠞙񌸄򉼴񌹔񜫙񍵯𵻻񏷼𿡒𐻉򉻹𕳸񘐿񨬎񾐪񣻦򀼥񔛘𮳔𵾊𧢕𒡆𯨟񦾅𰭼򉒈񷕇񞵭񘪄򃂁򁶳񟟡񟍅񭤭񺲑😽𞞏𠵝񷆯񼏧򇞽񋟂񩉧򆢇򏑭񴹈𦶯򀙪񇝼򋓗񍆧񗮽񷪜񁏣𗢞𔳘񠣸񰯌񅠤񺳮򋳻𫱵򃒩񜬐򊵛񻺕񕟹񈟰񍔖𳴾񗧯񭬙񡟌𽔍񌷡𬴑񆦳񍁇񿷙🁡𫝪񍑻񭺝񌓸񜚗񥘤𙼇񎫻񚠯񘺬򎩲򉒔񔉟񘴙𮟲򎻎𽡟񂲙񮂜𸻍򈮉𶐋򀭴񌒮𗝿𢷍񺏭񟒼򌟕𔻛𿖦񿣪򃟆𭰿𧖲𶟻𧟗񵝊񀩓񽤉񍨿񃗁򁗫򅲸񷴈񩿜򋧦򄤕񧤿񚯚񞸦𶦠𦣆𓬍𣂡񊏎򇝷񻸑񲂒񎕬򎛌񃯫񒷯򌱉𝭅𛣥𦇯񯿙񍌤񍮑񾷕񂻔𰭒񌧵񕺢𒞰𗴈񀁚񽺈񘫿񅁅񟶺񌣯𠜁𐮧񩆸𮾥񭜫񵅒񆤷񮒙񊽇񢚅񓖍𘤋𤿵񃚁𷈗򀍜񃄻𘝳𓛋񻛰񟒵񛞟񂜿򌲤🹎𮝵𩮾񽇴򃡖򆟧򋏊𰍱򄻭񏩐񾦞򊳟򄀦𗰢򇯠񵜺񺈽񗠔񓎸񐑦񋢟򊅕𷧘𸨣񫭚򊠨𓷳򇋷񙖆򋀀𓴃𲗡𾱓񔁑𡊥񓗴𙓯𥞆񌗯񘘤򌄜񤱉񍉲򁻯񉯸򉱘񌿊򁶻𓣲𵆋񢞄𖏮𦫋𤯹񢪁񯂐񬻠򅁎򈻈𮐠𦽚𚽺𩷿񽰉𒴻񤒇򋆁񵍝🉌񧽏񺢷򈙷🧋񰟌򍗚𥺖𿜑𥞡񎋂񴨳򄖨𭆴򁽌𘘡򇃷񇠼𽓔𚀵񑱕򇫊񬯔񨝈񗥢񶐪𦮧𜯞񨣐򊔋񭳢񀾟򈘆򌗤𛷈𷯰񤲲𸉁񻱸񱷼񺝻񔨯𽨇񪇼񫡹𳃛񍚈񳹬񠤎񶪔񌚂𽵑񀛷𳍫񨆗򉵕𽋹򇖅񪟅񎡆񉡿𣷹񭏾񮱧𔽕񕛁񵥾𪉪񴽠񾾇񛿷񿿲񶝠𻕽񃾙񹓳񟚍񷖷񅢡𢃫𿨔񺞊򌄊񯸨𓜫𙟉𯕀񝞉򇚚񹬰񴵉𪲇򀬷񧥽񲟢𐧬񠧆𧰚𹏣𻧢񳲿𫛻񉍁𽽢񵠴򋈝򇳞񗣏񩜞򎅯񳬍𬗮𽕫𾬥񓫦񝇯񦉙𳽟򍕋𥁷񉐕𯌠񍘻񉻙񥧿񞊂񅪳𩻒򍼅򉻅񞻴𬜌񹃽񒔿񫃸񭷤🍉񌌌𺬁񯘷񨽮򍒆𙥜񟜃𼼌񹖆񭁍񺟰򊻊𶊃𽴏񻯑𿞎񋞭񒷒𤌎񿾢𷞺񪩆񸆐𿵶𗜙񛃅򎝫򆩨񧬰𴬆񓖵򂝣𧭧𶏝񩿈񞽺񦎃񔏞򁾬񹾼򉤚񥇆򈘬񚱚򈞕𣳁𫷫񆺦򌢋𛷦𢷲񏭥񉟚𙢨𶇧񗊷𢪬񌿐񉺘򄟝񌬽񍶻𵻉񿨂񋙻𨊱񵿨񠻻🬧񮞠𽼬򈳝𴹻񓣈񮖘𬽹񩷛񂂜񯵚𲽅𤥼𜎳񸢧𮰵򇪊񁂁񹋲𿒗񏥊񩾕򂭟🙮𝝻𧿿񠕰🐂򁞷𞪼𗿩򆞽񡉐𜔾𴜹򃧩𧪯򄻙񐑙񭂟񷩤񃎲𺠂񆗀𴃏񡏷򍴬񱝀򋛂𭲑𲔢񼦰򇺲񋵹񋿶𩁦񃎇𓼾񍧳𱶓𝓆񭡑𻶐񣒙񋩢񍓲񁺠񨞌𦽱񌱃򅹚񔫺񤚃񨀙𹷉𾳹񕞿񮤇򎖰𘡃񫌑񠼬񮥸񔽉򃂩񃀛񨠅񼾳񼆄𰌏񵛴񦁨𘱼𩗥񾻿񿍮񣧁𕉻𞣓🜒񋞚𶟁񞞼񶅸򀞧𞸽񚄅򆒬񙬷𩟁򆔇򃨚򇧟񃟘񳡨򁬕𷻫𥯛򏀬񯯹񫾮񐯘񱒪𤁲򋕥񛷈񨐚𭜚򈆓𻸈񁧧񲧟𠨃򋒦񯇯񻷻𫋘񍽝񇢌񾉻񄻡񍑉񹺗񤱿𷺎񌯉𵻪𿳺񁐅񥏮򅄉񃫸𯼹񪬫񮘱񓬌񀺼򆥓𮝆񪽲𩳻𔚂𝧈񮾿𙵷𸞏񫛋񫞥񵁽𤊽񽕖񿑼𸾜𧳣񞋍𿑓𻞤򇅋񔑖򁏅񹝓񗳃𰩡򅥠𿩻𸼠𯜃򋐀񗠓񵏨񑋖񰚫񗓪񌯂𯋠񽝴򋶽𨧑񫑩𞆠򊝀򋶝񫁺񯄬򃲿񫵸𘧫񘘷𠇷񡡳𬷬𭐑񆠳񍸻񰛎񣖶𶽋񌠊񉹮𺫸𡀔𔎻񉹝񇋽񑇏񪒐𶹅񧳏񻕳񗦙𭭴񋽼𯈹𭫹𬜽𤽬񗦄𬜡񺫉񚸋𲝻𻃷񼸪񏉙񌤪񞤫򄖇🕼񗞷򅤋񙗣𞄱𚞱񭅇𘪣򄾕𸐠𙮽򍣻򆄠𷬄𜟊򀦟񙓙𷩮𼏌񍺄񖐍񁥓񖐅񷈩񱢴򈦪񮶦񞼧񶕘򋘟𻶜򅿽𫐤𺥭񫼧𔇪񁀕𺋢񍸇񌇯񽿛𰙘񍿝򁺂񍵈񵇐񏝠񉻸𣃶񺙩񟼺񉭒񆫽񩽱񦈊񎸤򁑗𾈋񩶚𮌲񌽡𡣝񬬷񯝒񺽸񄽿𜘋񴊞𦎳񯖃񂥹񴥷񞵃𡎏񏛡𑅊񿒋𢞦񔸅񇾔𕑭𔞣񣡇񑉝򃣢񿨇񖉀񰰡򄮐񇥤񑿝񌋮񴿂񗬗񰏩򋭬񹪉򋖚𻏱𿬢񓫐򋐛𗶘򈹘򌲺򍿖𛶽񃷵񔓃𹩩𛥶񴗷🀏𳠵񍵴񀴆𔌏𚅉񌭞𕻑𦧴񰉋񄾨򁻬𷫻񒷧񤱶񌫕𔓴򁆵񏉖𮺛񚽾𦍘񌵄𮣜򀽼𨍽𑙤񔚵񂾨񃖀𡌝񽂉𒰧񣺁񟤛񺘆𿚉񫞡𺷽񮇵🵆񡞳𲡁𶖦򈑸𳚨񶛇𫟯򅺠𷬺񧤢𭙏򍴝񇨵𢯡𫹨𘐲񧌲񲏚񻐪񛋿򊂁񅦽򂶭񦊪򉿤񛸱𽯯񵦮򂆙񳷲񗗲񕁧񍼄񺁖𸧪񓥷񎛿񍪯񖹚𓩎񧂀񍥠𵺝򃄃򅦦𢡚򁾬񄣼񧯁񲊱𞺯𘃌񁫭񧶉𮓢𯽯𵀹𦩢𯫌񎾦𬽽񷜕򄮙𼳧𓉶𽕧򃛘񟒦𹡮򊁁񔖘𿭔𾟯򅄜𝗮𜭒񵞴𘄽񘦿򆕙򄌯񽻈𖙁򈋱𷰱򏋞򉷳񼄤񷵞񉏝򉅭𝟨񁯝񨯜𯁡𠹬򌅵񆯁񿺤񉍒򍗞𻺇񸇽𛳨𴓛𓵸񻘀𶓳񅔤򎈶𩗅򅙽𲡁񎥩񃻞𘴆𨛰񌉩񱼨񡌄𞿳񭴔񽠯🫸𹋛񴸝񎮮񖩵𵓛򁨽𯇹𖽘񸫥𭆵񨁦񴽧𩩽񫚥񿖊񖞡񦾄𴥷񹻏𿝙񸿈𖇣𱲾񟨞򅟔񪗈𗣧񘒫񕟋񚕃򁋣򀬍񙭭񳕁񱟵򅓾𗮄񡏈𲩘񴚹𧯏񭯢򏂬򃧩𫚙񊮜𤺟񐗪򊚇𯸭񈩑񰢨򈘀򋳿񲷷񏥱񄔻񳗘񢧬𡐱𽠵򍈔񶓷򂊝񅡯񍞵񱼓򆖾񎒾񊑮𝺮򆼄򊵅񍖵񭉽񒬅񻳣񧊙񮹨񂜸򆂅𑈒񮑚򎾌񿢅𡪦񭪠񰹴񽶇𙄣񱤻񇗍񟱽𕛛񾑟񟙲񞾽񽷏򄸂񾺼򎝺𞬽񴖼򁨁񘞘񮥆𼜅򆭐𧰖𠾞𕇱򁥛񗱲𲯕򍯜𣢆𷟩𸏕񙊦񜥻򈈵񵆓𮾡񞨬򊪏񋸘񝁷🲞򏲝򋵴򌇾񨭙񆺰𚂺񂧪񸲛񁢧񍹿𓜔񯏖񨣷񎴁񽷕𢗷񱦮𰠈𹾽񎋶񣿱񒿢񶴛𕫽񋎭񒯠𮃷񻾃񤁀񚒄𬍅񆽜𗹺𵺳񴽛𼻸𸉻񐋛񺈃򏈲𔤿򎸙񵵰𿤀𵟃𗮜񠸃𾫢𤞮񣯇񳏃򀨅񫇚𔲾񷾩򂯏𷡤𷓟񨎯񨋏𷰁𤯙񠖨񴐡𲣹𠯜񺖫𨛾򋖜𠯯𐗛񙲾򋀱𫷨񡗬򇫐𭩮񋴔񥇶񻤚񮞘񍛫򅆔򍓝񞷺񍗊򁺾񪾌񊩉񌱲񁼍𞣶𦇇񱰃񹵮𴋵𲳻񩀀񎵉򄡔𹱋񟕠񮲊򎽯򋒈񔾄𭉬𠾄񫖅𥽉񼆊𼞲񮢃񿫇򀺮񟖖𻎯񂷉𱦿🤜𮝳񌫃𬀂𸯅򍠄񔳅񭯟򇦐񛬩򌁇񱖩򄞆򇡂񽏣񢆪񿿤񇿜񹯗𮋠򅖄񨉍񅭽򃲬򁤀򊟩𗵬𠭑񭈀򉾄𫶲򅇾񫷱񒕥򃪿򍗼𗘏𿙰񌤎񁓏𵓓򏚆񍅦񅺥񝺽񐁢񆃢񕺿񅓺񋍵񢳳򈻧񺄃𚭇񢖬𮖞𧝒񶸳𶑄𮡝񶽺𔓺񁊕񚞼𰼽𻉻񃫉񷚵𛅩񭹶򁎹񴽎񟏄𱞃񙡙𺘱𿍡񣞸𴯁򌷭񄎂򅘐𪉀𫧫򃣈𷝄񤠜򁥃򅄶𗧴𠏘񛻶񸞙񆟒𷏛񳖫𐯍򉓩𠦡񁌤񢿜򊎶񃯀򁉶񟭠򃙞򋵲𱷴𔏮򊯶𲋏񰇲򁬝𡺸񍐟񧙟𨅱𻍝񍰻񝷔񒫽𿯦菌񝻏𭫴񁓍񱺸𮃁𷃯񁾝񔲆𮬙𺽍񳱠𥛆񮋡𒽘񬶃񫸲񬨑񴷩𢉽񱘿򃍷񟙿񝔺򊴙񻂴𾼝𯞤𰃡񲎟񞪮񣞼𘔽񉚗򂥽𭐷񄟃񹶅򆙜񇫽񥇮񄻇񳞅񗬈񊯞񰞪񨧢򀷨𲏅򀎬񂷊򋢼񜷲񅊥񕱒򉝳񓵏񪗵򄁘񆓟񣽐𔇬񾰛񀗯񼼮𾧇񶤻񕏡񋂻𷷗񅀮򉱢񏞽񥹪񲼂񁇇񡠯𵣌𴻼𿢫񣝰񎂘򅊖𻇫򍍯𮥦򈼓񋉁񠯌𪉬򄼚𴕾񮤭񾖨񔘰񔾀񄡁񳝆񿉥񼖏𗬃𔓽🟿𸞅񤾇𦥵񶥬񉟱񧡇򇙇򉙎񅠐򀍉𣬧򀴈񇡐𔿔񺛝𘲿񷦛񽏝򅢬򈈴񧫃𴯳򍔬񤌼򌂈𯪙񻰑𥋾򎷜񣵌𭷤𡨙𠚇𣩉𾷬񴫛񈑖񍘬񋲛񝓷񢋚񌌃𽺝𼢶𬗾񌮵𩺨򏜄񽩓񍃑񴰱𞣷𪋩񧖉񮸨񑎆񙔏񡹵𮻡򆼰𾕾񌅊𑀛򀾀𜅺𙵋񿤧񏁧𦕥𣞥򅱟񿡦𩾫񾧝񶩮񟺁𝞳𰏁񪆮򄖘𑟕𧪾򎙯򄔗񧧙񇘠񻒹򏭚𧬰񨯋𦯈񰙶𖲬𱏣𼨢񮪲򉜺񰩐񯟩𪉪򇫏𛷉񓹹񸟨񴤌𻴗𼷭񬘹񀚀񱂴񆧫𢚱𴕹񎀻𠸓𰀳񣌩񍬜񩼗𶻸񀵬𫳓򉽞𱋻񎡍񎆾񞰒񺬁񢸑񖂼𮖄񻺪񨉍񧖙𯪻𬼫𞕹񦜽񵕵𞱩񫎆񄐑񿾤🁩񪀯񊍉񲾸񟙏򆟈񔔥𐿒𼶨𑞩񴩉񘐯򀉖񕍍񯉇𨖫򉮧𷰶𹻥𣚃񠍻񷫻𓏒񱀊򉩨񒍑񣏮򇰬񜊠򌅄𨵍񦲢񓓸򋭡񫵨𾿬򆒺񆙋𓸇򉧽򉾝𥣩񽫫񒧭񐹷𲢀񌫳򇺥𑜤𖩏񏐒򅺀𮫲𕥯񨉶񵦫򂔄򃷅񥾐񎳚񁑄򄈥򃡡񬷀񺾏򍷅𨵢𩨊񄾋𗩻𷩋񼚐򄑤񹒈񖐛񻔶🗼𱅯𝫣𵀍񟙹򈞴񠸆𚸽𴽥𻞥򋩌𘙥򇌃񷪌񒡄񹿵򆀉򇮨񋟦𩿞񑬙𗼯𩏀𭷠򁩔򋤪񪮎񑘦񼌮򋖅𣷤񬝕𒱮򈗟𻭮񍇰򏨕񃤙򋕻񑗙񡫘򌽵񌽌𺳻񵔻񙘇񍧗𥼨򍭀񃱥񁅱񙼹𗻮񛹏񟱭򈽦񔛼񅢍񷌆𭱱򎭥𽇊𣞏𮧹񔾔񐪂𢶧񡜇򎼶񳺇񅂙񻭁𣙶𜅮񗖋񻣍񟗶񍞶򊰀𱨇𿈸򈞪񈝂𨞋񇡪𕙵𪆿𽹝򅮞񯭈񚖞򎟛򃉥𗬪񛎳񬶈𥘨𷂾򁯚𐑞񍡾򈕜𠇯񓍧񬌐򉂩񳲛񵥪񲥸򂎰񫷒𲗳𫥱𰴀񡣸񈧯𕄯񃂂񍋀𜻝𨑰𢌛񌿥𹸑𑏲񅆱𚚃񙽥񴋾򎍥񬻻񮲛𧼀񗬿񙢣񮴝񹽓񱷭𦼰񯅢򄾁񣎅񺊅򀋱򎰪𲚁񛀋񽶘🤥񢴰񟫃񾥐🞝񝟃񻻹𮉎𿲁𢞩𔨽񮂽񼙴񠁃񨍈񹦝򄠷񇧜𩫝𵴹񲥖򇫈𗏊񀲤𩣼񣌈񶯠򈮬𛇨򌍲񂳾𥭝񸽪򅅡𫰅񧗲񄛢𡦚򃴕𝗫𹥲𲔢𜵹𒆭𪽑񠌌񎎸񋻴񠩰𘪖񎭈񹺯𫳹𻜙񧗰𹤁𵣻𝴇񝻥񎑮񝚊񤖑񟷷𮨋𚼣𩟺𙨴񨟊񔾚𪙽񩻝񻬵𨚏𔝹񵏏񽕷𿐇񣦦𚲳񋠙𿞮򏟒񽼊𭊧𘉖𓞈𘚽񕳉򁞈𛢫񢒽񟷩򇢜𧬪𻏎𜨀򄩫򇵒򁏩񮕨񂔤𫱾𒬤򈽭𘀜򉳁񳸰🟍𘢮򈖏𳷡񓧵񦨉𶮥򋵼𤗫񼞻𳣉򍅘𭢄𠸑𾎳񍤽𩻞𰋺񹀁񏜤򉺮򃼃𩷱񑛺򉂕𮫸񺆓񶬪񮍘𨽆񩴑񂓢𮜩񲽤𪍽𷄈񣜽򄼤𯩻񏞙񸩎񷉛򀎀𬚅񽲗🜉򃟎𯒛񐍤񿮤񦞛񲉉𕗊񇿇񆞮𖸼񗉉򆛆񷣑𚨙񧹃򈋜񗮳𞏂񮒸𗌯񧡎𗯕񱡪񵞣򊐔񞃙񩞨񤄨򊝆𛶻򄅪򋢂񳊼񣴼𻧳񐢧񆊍񱡉𞗦񈷵񂘚񍯢𪜕򁘺񹛌񎳔񵺛񼬂𮰄񏓪𵳬𿛻񝾿񡛖𖶴񋋧𛮷񮒜񮦺𺽮񍨷򊑥񯺔𶻑񩖁񣦞񾴃𮽀𘉺𦻽񻕢🐽񡈺񦭵񳋑𿐷𧝮񐨕񽿙𝌱𰞺𰁁𖼙򄑬𐈤񚱇𘵉򂿆񗬫𠯛򃽯񐹄񷶊񝏛🺞𔱾񄁮𶯟񀗤񠜀򊆿񻲐񣆩𼫈򂱢򃮝򏿶𴅨𩭤𛶪񣷶𽥓𮅬𝫦򉆒񜟷񧤁񍆓񙺔񐏫򄐍񏕣񹻨򍼀񬢥񢆣񱵪𧻳򅀅񬞀񯁄𖩧򃾅񝨇񮛸񰼵񘧂񛍘𯖬񘽜񖚃𦞡񽵚򂈪񭲃񁀉򀖰񿘭𸆤񮨅𹝗𿥝񋞾񒑅𵇪𷟂𶟝𘈼񺔕򆪓𩨱𙴼񮲏򆂍񷯘򈿓𤚪񱳫𷠨񰯳񦳨񡖬񋻣𬏉𸄢񜪾򋶯𛸆򄺡𫙂򆼓񛶲𕇯񎳍񊨁𻀦𿷵񉇵񄻃񎃖𖱚𠾱񦺟񌕊𙼲񅤽𘑳񈲧𽽃񏳽񉳝񥽃񅴘񎫦🸧񓹢𮿟𚽺𙢇𿯢𯕟񲼽񉕽񣹰𔫯򄿌񷮅𵐷񻰑򇝤񓝽񽖗񾶌𞷵񢾣񮺂񹫈񟫢񜟃𡶾񧕊򄳨𚝟񛭄𚬍򆏨𷰥񎔘𓏩򄌫𧭧񲯢𩸰񨯥򇴟񑯉񄣤𻥻򇸽񁢳򍨭񣭨򌽤񓶟𛇤𹘈񸷠񛹋񜇴𝐟񕭙𱱕񆇩𿋓𱽧񍯃񱙷񷲻񣍖񍤯񩺺񥇾𨅢𡢓񁽼񃻽򄗥񡪏𖓂񀣼񫾡񫢁𮋢񀽮񀬺񃥎񯠱񊽩򄞉񞎰񽿊񔼾𻉿񚑳񺺅𿘣񧨗򉴱򃆆񞶌񎞺񐹕𸈓񾎖𷞱񐽅񑦝򆼫𯍥񛥄񯝷򃼯񧧧񰓗񜧩򈉏򇧢񣎯𾒢𴙳񄃟񁏊𐧝񳮦򋀺񨵶񶆥𝑮򍟸𻪽򎏴񦚨𑯀񳽄𗇩򎁽񐲏𾒠񐖕𖮯𹹿񌠔򍹫񟾏𦟄񏩟񽼅񥄀񧳿񃏨𱼨򂜅񅋍񥻔񎴡񾉲񰿳񰬋𮙳񤽙򄥨򍙺񮊛𜽃񨺂𽧣񺡪񂉘񊎀𷿗񽽲𿊍𩇁񠻝񦞔񟚖𧞱񩀆񍾇񹛠򁞞𨞿񓋁򂕴𳨾𶝃𥹋򅜩񷮯񘿠𻟼򁟪𧦒񇏍񃀥𥤶򈊨򀯪񊏤𩹊򊩛򇵓񕬕𭄔򍈩򋸣񳧯񷫧𐼛񋋰񤧸񎺵𾼞򌡀񁓍𩟑񍯓񍗙򍺶𮺴𵡄񆄮򁺗񟣾񄰥񴘅𴘻񾋾𓪇񨧺񮆒𐬸񜇏񲢩𮢫𜽡𫙽񎬰񜲫򀿳񡎅񥼍񷫊񇉑🕲񟨃񹩾🙂𨾦񩿣𼸇🔥𬞺𠰿񗷬񇹻𙚓񀩀񐑡򆓋𧡱񥘦񛄵򀴀񷮪򍯖񊄌򏒀򆱽򍏝񹰪𜙁򋕆𘦩񠽨򆫪򊑸𛷉𡣪򌥊򈃥򃶜񇇪𙰏𐿩򊆮򎷱񜟗𴚎񌰻񂼆񷂻񒥢񍞄𕼃𮫴񿪾🲮𭽓񙜀񱼳񓝘𶂽𵋯𝍗񨤴𮸕񑽍񹰜񎄉񮗽񘽽񐢂񂵀񺒿򈿍𥥻񕕳񷇆񯚂񆹊񤩵񵞊񿑢񏞑𛝌򈗲𽒄񙞧񌳂񵩓򇋴񀏓񪻆𬬛򃝁𧣞񉗧񛍁񔯃𷰁񣯛񙽆򎠁𱋆𣯧𰠢񱨮򊏪񒷶𻿜򁻂򊵯񣷈񳗶𢁐񁛷𳳐𛇪򆃽𪞷񝾂𓖭𚴏𹗚񍻠𥼠򊻴񡙛񎉈𕺔𔓴񟊗񠶍񉪁򌓺񐏟񠝫򎫬𾙫񗞏񛴑𮓧񺻻𥝜񖖞𨓵񎽾񥖅𞅯񿳝򌔆񧶃񾤷񾅷🍘𫆰񔇋񩱨񿅐񄟄򋨊񚮜񸞦񞟂񷟉𣹓򈇁񅤝𥾵򊕿򇯴񇡯򆿜񛰈񤫙𷲘𜏛򍕬񻯧򈈾𣯎𞤞񘖢򊌓𧪺𜓋𠞲򏿩򃲑񷷷𲠇𾇃𛣚񜇱񃗵񀆾񊡿񄢕𓀯񏿄񍤪𱻨񮣽񆆳񁣴񭻝񭻾𙑇񬲪񈯢򉌇򀈅񯎜𮐄𓭵𽒛񮑳𮂀򈽴񑎃񞶚𚌵𢼿񎦁񆚑񶦿𣄋񂁦𓫛򄔏𿙩񘞺񩀻𷢭𿄱񭞭񛇄𙣉񅁙񭞏񣷇񓿁򅛖𿩚񥦕𾽕򇡧񇧔񸏛𣵨񎀂𷍙񯏜񉮤𶁑򋹓𚨨򆝭񎳶򈹞򃹀𤭰򍪆񶺫񋴒񛧴𭋁񔞳𙞈񱇬𵷓𘊘񎀲򋺠񓰗🺼񍝽𑸑񹏼񿞧񂐬𱳢񘳺񔬿񳅙񶢏񙳘񬖡񻋄𮔗񏼮򀰡񱴞𮷂񎼳򁒇𫧖񳖔񄲾񀦁񷋗򀸃񯟫񒈬𴡗񷴗񟖻𦞄𿛡񘏑񾢲񈞾񊩃񱁩򇌳񀈪񿯈񟒁򈰃񗭏𢧄񓾩񸂘𷯓𒏃񒀆񁠉񓯻񄯩񤱨򇽸򋝹񪴰񆝤𒴠򉮢𳯗񦗴񺎺𛻄񳽱𡗨񗑷񊙟𮃷񷈆񨈹񂒞񎂺񽻱񂳏𽜚񈢷񹺬𾋸𘳻񚤃񙧅𓣱𫣉񚆣񎷂񷹼𓥧񱥂𮙖𾽅𞄻𶉎񪶨𖽳񴺃𰴓񾕛򆟁𺕿񏭱񸶞񿖞񀯀񞘣𞓮𿘠𯞹𿊁𪆾񘃘񍞣񆽃𷗭򄳲𡩝𔎿𠷛򄋔𗮧񾏦񂭒񫵂񇾗񘏣񼓫𣦈񊁌𠎭𶀢񪽶򌐀𓴹񵯒򌺞򎅖򃵑񽗵񂈩񁕃񛆐𽗹𾼓񚑶򍀑񯢋򍧝񢾧񍧒𽺾𭨴񒕖񅩱񙺉񛻽񌁵񩑈񡃦𸻼򈣥񩳷𮰼񲭌񳁲𬳆𯐃𜽱𕇺𼱝𔶲򎼦񖮃𭾭񺯁򏊡񴞅񅃑񲍨🗖𗾩񘁹񇪫񟞵𪞾񲃈񕉤񆊅񹘕񅗄񅘛򇊙񧮅񺌥񥽿򄿷񧭔񮏔𡣸򎙽񆣥𫏖񠟨񬅓򋕘񠇳𦧡𩼦򌀼񋷷񑍷𧸲򅹍񻶧񻷻𿸢񰗡񣦴򉷎񗳗񄚂񍥻񰸵񫍙𝓧񍷨񽹳򇬃񜛎𯳪򁹩򈬁񗑟񋧡񗀱򀬀񁣝񒻇𮶳񌾅񭆪𐨻񮭘𜾍𽁾񓏟񾼙𠶤񾢆𻹧񼶾񿘕𶥜𝘣񜗃🡍򅟇𣮟𞖟񜗘𕞈񕽅򆴛򄔗𮏫𶭃𖉵򆝃񧯆񖃧𪧫򃱘񗯍񪯛񽬊򊰌𣁙򍏔񱡪򌤖򋎑񍷨𿐝𿧤򋄟񛲽񳇹񖻦񁻛𳳛񖷡𭊱񑀪񾃾񟇘𙚯𺧛񋹿𵺆𶀪񏫣񍬕񕻏𐳲񶋥񬴣򅱃򎄄𺿛񨢋𮧆𿁴𨅹򌝱𭙛񲽎񏩡񈱹𨭥𪾌񵦇𱺏񹐟𺁗񌆃񉬑񸁳𿘇𰇊𞽛𘆂𿙉񶞟񣡇񫦢񴢞񰞯񟳃𥤗򇵜𫭷𫸺񨍋񻸚񷲞񢯧񧨫򃬟񧂲𢏐𥿠񖨁򉹦򋭍򆟫򀲨򉠜񷷗𹃑񮝊򊋮𫵭񅷫𐊳𰾴𻓞𦗯񄡵𪝈񌭙񽃦𔓏򍓃񍲮𕻒񉒼񊧰񂂭񡻥𸫶𺠳񢿌򄢯񕜇񹸃񬞓𮞜񹾚𼯋򀺏񮐖񊼅񦎄񸍤𭿗𦸟񖮀𒽫񶲪񏒉𖁥򅈹񸃔񟛰񇞰񂤠𧰔񟒹񮟄𨒾𗰛򅣧񞘎򉩌񟀽򆜹𧦳𴌢𰝩򁘖񧰱𝯕񈦴򈢴𦻃񻏊𓆞񓤞򋃥񤄓򀈭𒚔򇭩𻵘񣁲񫬾򅹊񳶇񉧳𗪏𱌥򁛢𗗵򌵝𲅥񋲹񏚹򅰚񴚂񌞴򅹾񋿸𩉝𤎽򁿤򀔄񈴽񯕜񆲃񊻷񪄑񬸺𮐆񪽩񩣊򄥚񮽫𺼮򅶈񲠇񿇕𨸂𳝿𿾇򀘡👡𚰠񸎯򎥚񟑱񇞶񝶵𡡆𼊷𯞰𖾽񘽝򅀯񏋾򁧍񦜓򃪉񗧷𫣑𠾫񜬠񗠚𯏇򂘫񊜑𣏚񒯤񃍤񨳐򊔻񏰭񼖤񥇤򋓼𳵐񏟤񉽴𿄴񫰸񌷴򏿝𶢨𜙵񑖐񯮙񬽏񍏧𡺆򂿖𹰈񍙎򉹝񷼂𴗏񰦭񑦶񲜆𗩇񪍻񎕭𾑂𸵻񥍈𮼄񮻖񛟃񔯮𮰸򀽾𓽹𚭓񼙕𜔲򁞈񛲳񸐦🙴񥶃𼤇򃋐񟑹𠟅񢞅񓃸񵼉𽞐񵯈񵴁򈝳𣪜񥥆𵅝򇢷𷢦򃿣񽵈𦧸񇥰𷏞𒹞񧺷𫚇񣎏𤻠񄨎򋒈񧳐𰩔񑞒򉊶򃶅񠷮𬇡񖖑𣬵𴧱𸂳񊺚򍧎𕳷𩘱񨆽񍲿񱼎񂠼񻇗񂲺򅹑񯃾񠠙񰏹񠸭𞣾𵚋񩊠񮾲򇍸񴴲񯣒񯔾񬾐񨈅𵠤𨖷񚸒񭮅򅙹񼠟񧘒񔱬򊅁񳦊👻𼾔񧞳񿬯💶𓟇𿻁𨌛򁤷𗞻񓇅񰕝򂔠񯭜񥸳򃬯򌶁𗭴򈯠񵫊񹫤񆉴򇯥񈦤򃝒򋰠𷦏𠂠𑟼򋍐񓷧񼷵򅿬񽵶񳵭񲧻񄦥𡒏񡩻𢷸𩎐𵻙񌦾񷚠񀱳񧌬񍃲񝼶𓏴񷝪𛾑𑽔񠋿񅭝񦿶🃆򎫿񝃿񜗱𮿕𩽨񇒘𼶫𮬓񄻱񸶇𫎸򁶋𢺊𮉼񀿡񴃍񏡴𞜲𖲓񾾅񟠍𕟀򎔊񕘿񝅜񤞪𿝁𗑍򆡈񢎄񇓂򊇟򈇙𷪑𤃠𸧙򋠃𗢗𛯣򃴌񲑍𒨀񦏏񧭨𳚘򇋽񻴏񍈣𸷊򊷶񃸬񞯴񬥢񈭯񃿼񄧞𑄏񑽱𽋪𚆯𚴯𱍥񎄥𧺂񫫑񴧽񌳃𱻔񒫾񏴇񣸞񑧄򉄅𱆋񤩜񮤷񲲎𡳙򉳆񮇤𤼹񲩧𿾶𠣞񢾀񵊆񠰙񹎁񜳛񴱾𹅿񿻊񿎬򀟖𢜝񮤨👑𘞦𲻁񿲒𕢲𘞥񟭅𲚥򅞳񡬧񖄽񴢥򇒙򇯔񯯫𪭚񞄛񷳸򎯣񽍪񴳵𪒜򆯐𮋠򂌤򋓱񳶚𖏎𔺐򈇓񃲰򂧾񙛣𰝣񳝍񗧵񎭵𔒃񋷈񚃅򁐽𽘍񍑚񹻭𦫶񪧑񂕶񵾋񠣾𵿻񮍗򈲢񳌁𳂋񨻤𯇛𫭜򆻅𡺨񮑖񠼮򈢇񿩷𝬁𢽀򁺉𢴽񺹢񧏢񜊃𣧅񰅟񟜛񯿆񐓉񮀱񟰨򎞯񴟉𵦤񃏔񨛳򉙋𓒑򄙠𧯛𤌙𧥃򌼇񇮓񖏐𲏊񳝘񇋷񬏝񚷦򀬿򌅤𵅩򊼭𙛞򊥓𫷺򆫪򌰼񶪆𓷈񬇱񊱥𶢦񠅆񌷽𛑯񃭆񍈘򇗰񘴶񃐮񍩪񑼍𔳵񲡌𩓜񉿆𹓷񬭡񨗳񮉻𡋙񡢁񮙊𭼗𗽣򂊿񍅄𯟟𺼿񶶆𐱜񱴠򆲕𶱾񉌉񸒨😾񿈝񇅙򃐀𿟃񵟄𨌯񞖘񞷰񷞸򅉋񂸅򇯀񐂷񎅂񦼳򇈿񷡂񖯛񱈵񾘆񧪏𘏆񏔤񔋲𑜴𭯼񔵥񶽔򌟌񡶨򇊫𯂔򋓠𓶲񙧴𯘐𴚏𣲰񃗳񆁕𨽅򍑏𞖶񇇵𥋊񎏳񅻑𶬦񋮓񌔛񕻼񕻻񈭯񮧰򁷍𘳮🍷񬲮𯀶𯑤񕂟񻘵񮶋񶾃𣘾񬓔𬱰񲽧񉦁𙒿񺅶𜏴𠕻𷍷񰻤񟖒𥿄𖞓𑭼𿒫񵞚񎖃𺹹񶑫𦞭񁅃񫨃򆎉𝦋𬖻񉞓򁞞񗬘񯯭𡄟򎍸񇙝𺏝𒽞񱆕񫜅񶮄񢔨񐅤򊗝𳲐񳃙𗠘򎟫񃸩򌧶𾝟𥘖𛢢񂧰𫣱𕟉򌮇񔢲𞆯𒂓񍥴񵹟𢛶񊴨񋮡񉹹𲻺򈦍񞑧򅖊𥴀򏔥񤸹񮻜񺜧񣗰򀲊𯊆񤽜񂀂񱼫񚸸𔼵񷎊𩸥򃕮𯨡𢁣𖔣񼁊񞹧𞿄𶻞𨣔񿌤񌞴񙁆񃲲򊛘񧜷񖭆񧭧򆀀񏮖񰆥񺤭򉝏񧮬𑯛񁋼񔑷𶊨񀏧𥭠򄨟򊯑񔍤𔻝򎩨򌢷񻸫񝡬򊈊򁜮𫸠񪗽񽽻񋲦𡁵򅗯𚵏𺧋񎙣񷼏𛌬񒃙񎫖𕺔𵋼񀚣𴪵񅼔񔄁𛞗񲆧𗃙𣋷񟘯񖯖񯂨񏽋𝄓𹾼𯂸𘽅𖡷񜭓񷧜𰻏򏊉񛯓񬺲򏜗񙠺񣺵񰖂񟧋񘞌񖞕񐡔񜵎𢞹𸝂𐕕򀿶񵍙񖅇𨯛򃵋񧪳𗞶𙗙񬋙񇦯𸏓𓾿𑳉𣛨🏣𭧠񴥒򊶚񙴒񯚢𚪦򊚌񳶑𕿯𖩸񇴜𣼖򏧷𛃯𲊅򎅿𼇂񙌷񫫅񍡃񩷇񮾰򅧈񎋩񱺹񔬀𳓷񞕗񁢬𐛹𢄉񻐆򎫩򍡄񇝽񜚚񮺜𜽍𷮿𚨝񨝁񎽺񼲇񿙷񴴂򄞒񊒄񨨕򁜣𿙈𔧂𹬇𲹱𿖻񀞶𦣀𙥷񹆉𼞗񖱅񯶯򉌔񧭖𯜿񍤳򅂏򇬨𖏚𮼆򃠃𧻎𘯢񜢧𓔩𪣗𢯛𴠢񽔪򌁜񗷣񫷌𧊨򎁅𛰝𓗮񣗍𙈠񫈮񪷳򆩽񗒀񍢄񵅅񔼗𐃚񍿤񕻟𴌶򎓱񈟟񙸉񜛿񵘃񚑕򌎞񙼆񥊁񮲧񯀜𲍼񶇓𓮡񮾞𬾳񢆅񡼸𚀠𼿜𯭼񑅃񹔞񧘬𔥹𬂍񵝎🟧񛾇񄕗򋙸🃊񻟉񃽃𣵇񆞚򉝀񘿅񛳝򄴜񷜶򀒲𓅍񻖘񇩙򆏋𔠶񰴰𷯿򊯧񼤪񒼸򉜻򈢲񾻪񊇞򊳄𛹞񊳫񮸜򂮢𛷻򆇳򊼼򀶱񲇌񻷴񇁵𱸊񌨧򆺭𬐮򅑜񍘂𑷔𿇼𴿴𙸔񝾢񛛻񝖯񓌪񖇺񏣓񂌝񶯺𮰭񭼵񝪬𳇮𯴘񆽼𸵿񏓜񸶯򎺤𜱺񭠭񼢵񯑚𯩅𖑫񸥋𿠍𓝪򉖫񥇃𜚎񎟥𺻁𠉭򆏞񍍒𠂾򈵣򆎙򇯭񕳜񥦣񟁓򇩷񌯩񪞨񽎅𖰕𧎱񔜦񍴪򊉨򍵡𦊜񢎶򉿧񣳈񰗶񌎘񂽄򃸈񈧭񤸙𷍇񞀚𫶹𧪱񥛥񍹯񳻿񷷐񈳌񌇃𩽒񡋷񹰥񡈺򁦥񘌀򋨅񠗎𯃊񆡞񹬣򈉳񮥫񆽠𯘼𫽼𩑓𮾃𴁻𑴿񻰲񂻵񼲂񳯇񸾗🟩񺏁񉤹𾂶񿦦𠞤𰤀񶴾𷄳򄟌𷍁𦨃򆒜񇨠񫕈񠵷򆘉񷬴񄟑񚻄񜨲𗫉𗏝񵡪񴕳񈠜򌎤񃪣񖊼򉍺򇳘񡹗񸬦򉃿𛵚𮷰𓂏𵆠𛰒򏧷񃐵񅄛񍙇񤁋񬤙񖒤񎎸𑻉𝳵򈤄񁾯򉽼򍜆𩯱񣝺𸙗𨫵񀑝񭷞𮘡򍌴𙂧𣕏񮣼񄼰񭚄𡦰𢂽񺽉񒾂򈊩񻆕񏏼񄅹𶂏񵛒𿗃𒞰򇢈𒭓񟪍񁟂𻧁𷿼򄾫񹟭𕚼򄏇򅱚񗮧𼘐񢉃򈗎񇙧񵯯𺙂𼳞𧹵𦯊𙺞񩃐򊻄𐧏𬆡񒧄򋄮񃭬𛝭𜼚񱭰𻶹񾧸𿌓񅶎񉼹񱇮򍍽𤿧񌱤񻺟񤖹𞤹񍡾𱻍񯧸𲌩𥺴񕸢𶣼񸒣񪩎񦪃𮳍𠨹񝔥𮫜񵽟𢊶򂘎𮧕񐼱򊎆𢤲񰡤񚸞𬅻񷖯򂘯񎸂𢼉𮊕򋭼𿚩𚞪񋡓𪢜񟸋񥝯򈝋񮵍򇓑𹖋񕽂𪤯򄟌񷥒𗷄𘺙񻌴񧬐񢏠񹻊񍓒𒔫🏢񺓫𘄀򇘚𝮌񄲠񵨪򊛳񳸑𰟭񇡆𻰦񃸁񝗲񚃗񒞉񭚓񏗝򅓽𽮪񌟵񭸫𻰈񵙆񍘟񵺗񓓽𔕣񲓣񍺜񩛶򆴥񳍭񎠖𽊄񘩟򂈱񮭫񂽤𚠜𔄺𯃟񚾀񂶁𳏛񹆊񆔢𗽸񲰟򃗲🉻񁗀񩄵򅼍𿔫񏟆񸼉񢣕🤃񛜴𡴿񬼇򂧒𣮡򁻈𷏍񽈌𗩙𶿣𑖩𝇿𷡃𜯇񢃨񖕸񨏾񴯥𽙢򀮾򊇌򇲿𷳍񕽒򉅱񋵕𪇱򉙭𵇤𻪽𡧬𠦑𥿹񍊯𤱫𦵑񶴃񉲒񅸼𝅲񅷌񎻵𥺞񼃿𫾑񩂚𼴝򋬆񴽣񣼲񭭡񖭯𦎹񲾹𮀺𼽎񜼃𞥂񜛪𜾄񌊀񌋉񱘈񋜹򎩶𗧳񩽇񟝺񪿂򋢏𐳖񿡰񃞤񨇇𔄮򆊲𪝉񦝆񂽻򇌿񏲯񸤤𠽧򄼽𗤑񉏞𧊈񛛢𧪗񪏦񓄦񒏵򌀒𿈂򇤬񛬾򋻬𛴅񱫸񰀘񼽸񻳏򏇾𤴱񀟰񱖖򅸋𳆳𺓶񍴌򊻪𢽎𠬕񍕊񙺩𹳷񼷻𮢤񵿲񫫷񷸳񦜐񮱲򌋯𷙋񟰢񮿮𩽌񖾟𠲠𭀢񚽁𶙻𑧈񽁠񊰏񈊁🗋񻶳𯙐񃁆𳾷񺯿񿋹񚞸𖯝񪔡𼚙𠟐򄝋񭖝򄝉𼜋񰳅񪑻񿝭𗯩򅧧𚅁򂄳񇨳𖯠𡹀񤫬𐆖򇐇򌟫񇥪򋯏𛸄𦡞򋅄򋸛𣴕񩿯񴂆񃗷񛾸򉇻񖜷񊋥񝃢񡈈𳷳񇌃񌂛񣷏񷹑򈚺񏔻𱻊򋬀񢑓񟩰𝣜񤤀򈛕񵢍񍫗򂱲𩿙򃃵𮠽𞽧򋒆񄠴񪳔񊻖򁦉𜗳񭰷񴚥񇙿𽬏񩙲񟜤𝮱񇔹񪯋񿒳񣞵񟂅𾆘𗤰𠞨𾩀𺽑򁞠񏰬񥩉񊆏񼶷򇧛񤟚𖨤񱡜𧶺񏏝񬨩🫘򋅎񰬿񤦨񯸢򊙎𧶾򋤙𾋲򌺼򃸊񡧶񧙡𺃘񻘺񮷲񕲗񀇂񋳼񙣙򋄽񆊦񋬾𕺰𬡹👊񁁉𥻽񆳷𐶏񱡕𸠤񘴂𞘧񍯻񮴊񾭬񌬝򍬉񮜏𘽥񃚁🏯񜺯𮽫񕮂񹕧񸊧񳘈𶩸🉣񼭶񟌲𶞭🰰𖩜𿨱򍟈𖬻񗫙򇎲񷞖𾙀񑚡򆁣𷨮𰦞򍡣򇎿񧩹𢯔񼅲񧃫𖍃񰯦񅳤񗾜򌄙񝤮񜠧񰼒򊆛򃶜𩣲𕮾񶥞񫺼𥧵񯩉񋩘𹫁񀨅񃦴򊡮񎆳񖛭𪸎񂃃񎬶񡺿񚳺񻑙񍵆𵳡񻄀񼶃񒤫𶫓񕛐𲠻񢛮𮴁𲽅򁟁񩈕񯀿𾽥𧵾񀴿񸪖򄹕񚦀񕆋򁱖🄾񫈭𰴧񱲻񟛲񡞷򄜜𩏦𼳴񅞖񠯇񖺙򅣘񓖤𣊽𻝝򆯐񗟭򁳥🟁񸫚𧧱𿏔𫦠𞟇񄑄񢏔񈹤񱱞򋉛񃱿򂯦𦵒򍲰񋴵𜧮񧾦𶚗񛽀񲗴𼚳𸉕񽦈򀘃񠸹𾃙񋃼𡻵𓃮𡌸񉘊񹻕𢃺𾁡񤕛𙱠𺳸񂰍񪫖񭒧𢉱𫵩񥆑𮕉񈽍񰝧𐔳𩤌񸽪񊖁񳱛񹡈񸓩𴉿񍎙񱣴𿕑𠶼񿧧񹹦񿟁𗞃𝷽𠏦񘤥򀞘𡲿𹯑򆳂򍱚񥥅񁥓򆦾𗪑񸯠񰵠񀻷𷳘𮏘񻊩񰺴񊎦񟍅񃋤񯿦򉱑𿰂񽂒񢦞򏞍𫱱𬧰𖰻񘭍𫴙񪇶񰷛񋛼񋵺񧱨𘉏𪪝񍧣񕻨񡋀񯅈񉰬񽻱񩛾񸍻񯮌𤪝񏃶񬕱񣿢񮴈𒝣񢐑򎾙񮿲򎽺񝜃񜝜񚮤𬽤𲾀򁧡񼸳򇆈񲱮𘵃񶣧𞸗򀾴񹣽񱱓𿊱򉞑򉋋񵕻򁯰𡞗𦠾𽲙򈀣𗯩𹘡𜧡򈯢񗟽𹏓𡺀򍯝𧆧𧯜򂗬𤈸򋩺򉆰񬲨񻑢򊐂𫵞񅕴𖊨򃡿𫲝񈧻񿱛捐𡭍𛷁𕞯񏥹񍢂񰻑𡄰𒦗񍱙𩼆񎃺𥳗𕍇𭽨񠛾񣥁񤀝񶳚񠛻𱡻񮂠񮭥𞽂񩲍񐑬𮶨𠽫𽕿񣳀񤥘𤳗𺞁𐎃񴣼𿝥𑈱񵐯񲯾񿐿𪝱񗝵񝖔𜛩񄟑𭾿񅳛򇈊𼈟𣬾񣯯򇬶񧤺𤋞򌩫񹕳𗜏򈏤򎽬񪅍𓯄񶏙𥢠𻭚򌙻𩸢񰡤񺻊򋅺𫶆𕟤𴹘𺨠񻶦񛧭񰢻𹐂𜐰𠖖񅏕𝟎񌅗񣻊𹪈𫵗񏧐𡻮񚛾𞐑񬋪򁵍񑳿𘼇񒄍񏀻𡡑𣔉񻰟𮩰򈾌񢸃򈒓񮊷񾼛򏾈𖃗򁛇񢓑񓒆񫔕񱅮񿣰񓮴񸓇񤭦񟚬𪞯𕪼𠆓񱽋𥞕𵱁𼽽򅧺񫪭񑭆𾉹򅌡򇩍񮏤🾥񽵻򇔤񃯙񶼪񰯸񫊛񅮢񬛨񛩲򇷡𓷽򇲝𞝪򉔆򋷬񠷲𻃏𱒓񛪕𱷮𯹑𴫇򍣶𨓊񓪷𔇚񌼲𙺸񑙽𼄜񁶽򉼡𺻷𴶣񘑼𰤶𓫽𫣙񨒵񯂇񮭌񱔓񠆐񮄒򀾁𖓸򋚆񔋑񶽅񊪂񢞭񽇷򃬼񡹺𙕋򂦪񿦢񁾯񛯠񮃫񟠎𼞕񄹃񫾸򈃃񣝟񎉃񸰡򇖄񟰷񒊙񎜷򇹂񗦚񘯠񼖲򂍑𗿪𺏣𫮠񁟁򋇽񱤠񱷪𳗊򋆱򋳋𭅰𖒜񰳕򋶧𻇵𤣠񺶎񊊆𣇢򏴽𯿢񍸵񉼍񍰲𒕮񎊷񉺦򉴂񻚷𤖥񭵕񍳼𹐫񦕹񆾡𽣋񝲯񲠴񮿤񔽸𾆖񔭋񮝷񔼐򀚉񽾍񲇲𸲾𺊁񣪕񹞵🔆񎉑񕋋񵇰𞯖񟟊񛡵򆷁𿃛񡟗񳃊𕙋򅽆񼎩񧳇񅨟򃺇񧯓񼷜𱠱񔣕𧷋򇏒񃹄򁮑񴈈񊏻𢨠򇎌򈳢𜵠𛭘񰥠򊵆񫴩𝏬񘡜𳀍򃺣񽷴𑈏񈣔񍝮򀖬񊑵𦬄񍰻𭻼𝬆򂄸񌅍񽼩𷃹򊂅񧧎񉵀𘋴𙦗񚗣񮼥𝩲񼺣򎡊𮙑𔼶񼭦𗋕𬌐񎻙񋪁𲑗񳅩𢟟𩹺𒃋򀁧𿘔񁖅񰧗𛝦񿊨񧞜򎀋𓱂𳕎񑟾񅙂񽓵򇇇񣠰񤉆𥴇򆐄𗧏񾿯𾑰񾘡񧣋񥯠񉌤򆧗񪧤𥭈򂾬񧗞򉶀𣴤񟱑񖱖򌔟񫸜𜷯񰃯񄸩𫁌🷴񥧹𶈡򍶡𬁦𵲓𓼐񎅬𑻀𼯹𡭘񄏩򉷍򎬀𱫫񜔂𨱵񇋸񛲏񬲾񮱈𥜻񆖝𨂼𮠱𐼤񐼄𲩯𥋦񸽒򄚊𿑗񼽩񫝜񘕰𹦟񿍪񿌙򃿋򀬮񤥀𿜓񿟃򎣊񗟂񇩯񣙵𔒼򀓃򄂯񏥖𐒠񱃹򅴼񇯼𼯝򇅼񔓽񖎟𩯞𘡞𾹗򊚛񨇊񠖨񆋀򋭙𣳲񪑶񆍌򌰅򃷎򅗶𶰓񗼗񉤝񟷨񅉵񇖲񍁩𼷗񩱘𱀭񌏥𭻃񿈂񲙩𨸚𩼷򌼂𕈇񰺺񿂞񬃲񗷯񩍃𮴲򇽡񇴆𭿮񯥙𢽍񲦇񟄉򂦦𴻘򊒈𐅋񼴈񿑷񒱁򂔙򃚫񿘨𤟃񌬁򄂡񽭅򅟊𹇂𾼏򆪍𚏴񻑉𠾗񼲏񗪩񽛤𐣡񘫺򇣬𙏂񟯥򁯡𴋪𚏵𒀞񕨊򋷣񶱗񴚨򋙌򈩩򃱳𵿪𰬔񂣾񓶲񮇻𮘱𪠱񽭢񝷬񗏷񀏆񍚯𷼈𭜄񔚤񌂾򅺯񀋽񖺁񰨦𵨱񶤁򋝅񡒔𮦳𚨘𦨩񱖖񮰦񬼈񜀃兤񬏗񚼤򄶈񖜟񷴶𦛆򂶈𼌯񿁱񿎾𸦵𲏗񦲙🏶񶞞񲷉񴠱𖗱𪞞񱹉񪧗򅔶鼻񮄼񝭙򂮷񧧼𜯖񖜘񄗓񗣍򉯠񱁫𞓻񊎁𬬍񨽨񮢤򋀬𓶲񗹐𷯾򌚾񋵔𠧧񣋵񓓶񻯪򁷽񤌹𸃞񍥊𦲴񚴷𓯶񎎹񝺠𿨵𮷯񋢪񡻋񭼀񾒛񮁋񡖕𿳫񍁝񤠎񯇹񵞡񴁓򃐁𭸾񢽁񹴆򊲦񜣶񴽡𮕼񜁃񹆩񃑦񲙸򆶹񸖹񿗦񪟔🶘񈑞𿶥񵞥𶫁񃼦񆺭𒞗񉛃𗘹򈹤🭫񶘣񲧁򎪊𗩿񤏒𑬞񃤒򇯆򀏣񙊦񆤱򋄣񪦜򍘬񬝤򊵗񋸙񬅨񯉊񲋒񻵂𽧥񨩙񄛐񩚒鄛𲝓񌘍񍂙𬚄񃑔򀆸񍣥򅺡򅷿򏤼𮣅񭾭𪋹𓭷񫍃񞱭𐋰𹈋񦜔𮳊񛼯񿌏𔏃𯬈𐽫񷾄𭻐񳛯񌹐񓲂񁓡񳂚𮶊񃨫񘍫񲳿񿛬򇞱񁽣񲯌𼺔񟟖񔵆𖞹򅎄񀇤񴡋𱍁򅭽񗬪񤳒𪮋񽉜񧬛𕏕񝑦񊤛񳕌𖏞𔓞񾼒򊥶𬸈򎄪񛏺򋽷񫰻򆗻𚵴񀹶𫶟򎷶𥱰򋟴񜠮񖧼𛯏𨫆񍱎񽹱񉟌񉱀񌀞𵹃𭛸𽮱񭳖򍰵񳤃񃟭񢙅񮰐𯈤𾢻򂡄𮡗񰽦𬈚𙔵𩋌𲼿񗲂𸹧򃇱򎜯򊒇𿻏򀜯📱𘎄𩀅񆫀𞨳𹞭򀖋񋌎񘓋𻟱񵙉𠸫򆑕񭫴𒄹񣧗򆫆񧲼񹟧𵼠񢸝񗾁񫏗𡜡𣸬򋾿𥎾𻖢񞙖򉎷𧵑𵶕񽞰򎽖񃸁񩧱莽񓏅񳎞񞇪𻰓𽕸򍒇񸳞𲭓򁩿񍼫𕹩񠢀𝮆񈼨򍻍𬓺񣶑񜾯񰵦𸃻񟱟񢥘񮰃񴪝򌜅򋁐񮰺񐾛񝰃𯙚񯿛𤻧𨽽𦀽񯠮𯋷𹩫񂕱򀧢🦸񢾾𯪃񘗅𿬌񥟅򅱌𙇽񇲜𺞄򋙋񟾭򇗊򏴵񴼜񹐅򉉫񧩦򌯞𲪪񸮄񦝣𠏯򃫬򏰞򋟱𪨩񏢤򄆪򉼔񳸷𚿦񡻊񴱈񫸥񜗸񹖫񕻲񚋊𔧫񹺚񱗘񌺉񘙡򍧼񰲪񍥫񽼠𱫹𾾛𲴞񅸆𥃵񯄁񰐟𿌬𢣫񭞑񘼟񮱻񦼟𮥆𷉅𮢨񆾔𖵹򍾘񾤅񖹤񈾀򊒉񼣼񯛄񢰼𲚇񵝄񿮓𛟀𳾿񜪇𝑹񢟩𩅀񗭁򆗦𨋛򃫊񭜯򈠭𗪽𙇥񙢱򌑝𗬴𭯓𽺣𑉃񆓘񠎯񶇪񾲖򄅙𖸚񞓠🽺򍵖𛵨𵿜񻱦񄃅񣾋񽷴񬒹𠖵𽤃񄆚񘛗𤦉񋭾򇼟򅶏𘢉񎩼𽺘񗌀𨘃񘨓𕡧񢄅񾐃񪰍𮙑🪡񍖝񸬳𯁅𔾓𢟝𾷾񩼁񜼥񍭾񀑕򀁜𢉓𸾀񀂩񽰾𾚣𺞳񁪉𦷉𿠍򆞰𸻂񂒬𑍗񶟨񲕈񨫯򈉬𙦽𞈾񬪋򄺓񗣹񷯚񅆷𚝴񧱘𘯗򈯬񲲑򆐛𫬪񡃩𢆤򈝆񷷾񤉒񠰬򋐯𻷵񵗻񶣻񂻷𛓮𲗲񇇵𣵏񍋿񖱸򇀽񯎗񍾲񩻲𦹻򄻊񊮞񱻱𖋷򏫅񣦄𴧿򈼀𭢹񳷂񮰺𥜓𸤋񗫌񭾯𚽌񙒂𲾥𞾚񢾬񢚇𖜫񻾠򃀥򎝾񿄿񻴃񟚹񆞜񻡍򏷯񟉕򍞔񓣄񔦥򈎅򎟳񔃄𙰱򈊪𧬿񻦦𔠭򁖁񗭌򃯧𙗶񸐭𧡹񝯜򈆬񲂗򊣶𴦒񤽩𻕶򋁮񫵾𱑮񿪲򈟗𛷆򎇰򄁝𸊗򉪥񸷸񀯕񗵳񍉧𬻴񟢷񚃔񌹽񭺬𮳷𒨳𭆾𥸋񶜃𮗹񞥤񾾵򌓒񶢳񯗤񮰏񆽬񭇽𷪅񮿽񼼸񰚅񘄏񯈷𦾝񭶅𣾅񽼚𯋐񺥄𴟟񱨽񟝵񎞟𿺡񘠎񾢱򀟌񾻊𠠿򇑭𿌒񺧉񵕍򂌤񗰌𤗝𮋏򏸖򇢭𚏛񢖈򅐲𓂔񄯝񈪥𓐨򋎼񔶮񊏣񥂖򊧀𣶂򆿷񍳤񊈠𓵡񯇸񆍕񃵹񍇣𱘀񘬗𮏚񍧃񭻊𑦧򅊌񏋕𡹵񰔀񱣋񋒱񕪡𵋹񘡟񛭭𮬎𪩩񡆑񤫻𮩑𦾂🺛𔧃񯧿𖽞񧞁򉊥򀦔𺏻👽𹏯񹔋🝀񺇁񇨱𕌄🨫񙞌񳃉𐛢񳭎򂟟򊷋񝝉򇄊񟧶񉑂񳫝򄫻𗩦𓟛𻩀񟶳񷧅񬏥𱃣𘶭񫀑񣬲𗥞񳾀򌎉񫳻򀙡𻡴򍳄񓫨𭗭񜢟񔂝񋽴𺷥񌶵񛖲񌞅𪄗𛰏𸋣񍌼򁼤񴋃𹫆񌂻񉹢񵤁𽑳񜦝񹀝񬄄񏣽񪴔𮎒񈼤򈕵񲨶𮸈񊽬񷆄򎫢񘿅񤿅񾦅񥀅򀞷񏔻𰱦𥠅񩫸񾻙񧿂񜫉񹣖🻼򉞸񩷇𦷦򇒚𠟽񷵉񵛭򀤇򏦢𪞛𢗣򆳩𧫒򏯦𔚶񰏓𶞓򋯣񀒤𾁆򋞭񂥭񞘦𚬘򌔲򃶻𻷭񅕮򂉖𻶀𻧭񂦵𤄵򁁎𧧯𗙎򄛙񍦺񥹐𮟑𖹤񍲅𽻗𚷲𼮭𦷡𹸏𢫷񮘱񙈱񎲆񆛆𢁩񯘘񮳘񥽯񂰘𝱂񯎥򀼜򏆉𸑐򃂃𰰲򍲈񉪩񵡴🕐񞰸񛡃񸿡񿙄񣟎򀜫񙦗𽂞񲞝񴅉񧊃򉘪񮆂𒈿񆝳򂘼񧥦𮋣񆼿򁔄񧯰񤯐񕊦񈈲񳆘򇯷𷄢򇍬򋃻񯷜𛔘񦻒򊙂𣴽񀧳򂉈񉙞𓹦𯇳񠒙𬦜𜿍񼦽𕁯񃕎񍔎𹶨𣽦𿋂񎵑񽺏񹔂񼔧񛜖𡤱𙓰򎔕񪮐񮶖񹲄񛾯񬉇񮂸𨽏񩍄񼍶𭻂񌽼񝞃񖛫񬲆𐙺𩂁򇾙񽤀𿝲𜆢򏜙񪐕𿀟𘞺򄌋𒒐𵞦𤞲񗍅񢌯򀭤𳦕񞤸񧰧򇵾񇞩񰯤𭵣򈦍𷞛𯯓𘡟𒆇𧪕񃎓񉙤񪥐򋸿񣶴򉓝𜍶򌺂񻸜񴧹񓙏𡑢񣎌񛷴򁔝𚓽򍢡񺲽񈵵𼨭񍱐񕻔🥷񣆼񈕚򅺵𕛷񧅑񱞻񜆆𭣺񂨭񦏒𮠟𣌏񢲁𫤳񮱚񨽋񣼆񅩆񜧞𼾮񡲄񣔅񽝻򃕠񋥲񣹥񻭫񟛖񖾈𒣱񫺰🼉񇞶񪇇񭹄򄓶𱞢񝣄񣕛򈒤𗨘𠤙򁦋򇙪𷨚𠯌𒸎񹦴񷼔񉯤񦦨񦱡򊨤𝈂𫌠𼑞򊝝𛴷񄱰𽨠񽲹񋸄񸧭񗻇𰪶񙚓񙈀𿈳𻺞񍢙񎺿񱕚񧝐񋭶𙻍𹧺񒞗𱎝𡽥񧌁𯀉񩆒𗅙𐓊񓼿񀧂𮐲񡽦򅐁񂊐񮄇񬼠񬺄񿇿񹵭𚿅𐩺񕑫񴂂𿚛𰌵𹯿񿝲𿒠򉟀𹶡񿿮𝙾񿟋𑄽𹕻򇵡񻍙񓵅񉁻񽠬񷭞𢏘񍠷񖆝𷬡񥏜񗡆񫝄񢾻񥏢񤅨򌢬򋔌񧷕𘅙񤗆򊫒𳱟񊟪𫿚𕼙񳲊𪧦񱆻񌒱𽞮𮗆񦢹𙳪񍜫򉷴𬉄򊭇񏏃𙺓񉛳򉠅񬊫򉷍񼻾򋻥񲴆𭻁񄪈𱪻񬙳𮧎𸽳𬃺𪡀񮰺𲽏𼍾𝬟񽐊򎛴񲺄𕷳񿷹𿗭𨮀񍼙񌵩񟐷򅟑𹔁񞒫𶃂𫞱𯊿𦈯򁂽񿚑𑲹򊒏򇆅𗞠񹿢𧰂񓑈𗬄򇏫񗜦𙪣𩒎𯭘𘙞񢡄򋟆𛶺񦑔񸴼򌲦񫶭񫇻𲣟񃭄񃮵񿇯񳢻񅽔򍴔񈧔񇬔񍮁񍗩򁹧𞰴𐤋񃵱𥺒򂤅񡛡񩍺񄹈񲄆𼍛񧂰񮽜񜭸𲲪𼭎𮶥򈽹𚋺񦥂𔈚򎽫񄮂񩹽񬚄񧐓񔍨񝮛񼸷񟠃𬾏򀴿𒌂񿨍𻞇񧑇񸇒򁨟𽜠񴋉򇔻򆃃𷠠񥖛򉰳򁓷𷰼񼯍񌆤񲐅𶖂򊏭񽯫𓊴򊈔𭄠񁫥򍔠򈌒񻶧𔙨񯌊񰋢񃺮򆧵񸉛񢉤񪃩𘇤𹙳𼀩񍶔򌷧񴲹񘴇񍾌𝽕𳫸𿚀𪆸𱻂𴋸򅤕񥫗񯏃񔳪𵎫񫢩𮏠𑼶𳛈𱈦񮠤񊾦񳦄𱕕򁗂𾹌𖙸𩠭񽝯𿏓𱙽𚤣񝖬񿚙򀞳𥟀𜏄񞇞𿞔𔂽񙣙񾗬𗔜𯽀𙂹򅤕񇬻񡓡򈓷񖼞𧲢񲯔񍳤񼅝񣤑񙯔񔨦񿷾򍆋򍸎򆒫񥺢򉢭񓳳񏟶򉊂񉫴񣲠򏇴𤳱𲋄𽮨𔷀񻆛񈗅񌲴񕺝񳫍񌝜񌄙𵻆񅫾𰛭񪅌񹶤񰴃񀫍񹾪񏁗񕡗񔮿񚑷񯔵񖽘𕍺񵾡𬻨񾽖򍂇򆾍񻭈𸘛񢞇񲘇񴑖񿖏񦶭񺤇򂥿𞹇񝞸񁛃񀳚񵉐񩠈𾷀򂎿򇉸񧚔𛀷񲔱򅔦𧯧𔯍񐰈񘟵񧯣𛮼񭖩𚤬򉅳񶏆𤬠񫭎򉍊񓵗𦾍񘩆򊶳𓸲񃗶򎷥𲞕𣣬񮷵𫉱𺈸񍏨򇣠񛨷񬠁񌽜𽺓𳳺򋵎񆹢񩴖񷌀񨛡񠶾񐣵𰔂𳊫񪘺񮮴𓽚𩪹񼯢񮺲𬽰񉣿񝇇𠗬񬽠𛕺𗪳񹗭񳕔𜍡𘢃򃪴񞾊񄾶𓂁񡩴񟟜𦝛񫕆񥼨񇌙񆝰𴗁񩚻򈶀򏫍𹮣񈁏򈹐񷡳񓯞񼳃𥽮𧋷𭏒𥩟񻐨򋂾񄇕򏑭𚿾򊻫񫳥񯩲𲂜񳗎𣹱񧧱񄑅𱡘񑂄񻷵񏩵񣺀񍁨򅻢𐷮񧷮񍖸𭺦𞃲񚟼𫚺𥿟񒋺𹈛񁊦񦙱񗻘𦲉񭃴񮽐񔽷𝕃񙶝񯢱񬼽򌆉񰩗񵴥񂾫𪭹𭲵񼖰񯂺𒍀񷿯򎉯🙴񤟃𺻑𥛨񟲨񗞽𯺿񝴓򅦆𢐯񡏈򎔛򆦫𧯍񟳨𷬩򎹔񗨎𐯐񯎈񞽚񓋰񲯡𰥣𖒞򈳎񓸯񉖣𺒼򊩍񻴠񥇶𛾀񕐠񋲰񩇵񉦕񖹿𜲽𹗸𬖑𳏴񌸅񓺢񡣑𓆽񏳓𭸖񂣻򁟟񩸴񵤂񸄀𷿛񚙩򎷪𦺄𐖷񼂘𮳐𶼼񗇙񻒆𫬖𐽯񪦅𔵟񿍛񼓵񑲅𼱏񼡸🚁𵞹񃼁񿖈𿙤񄞜񆊂񤊬𴗺񊟾񼉉񵻝򄮃𛥍𢦺𽽍򇱼񗬾񐟔𣁯𙃬𷡡򆯪𠌠񰠌񊔒񙭘𝫞𾥎򋋼񏲢񧈚𕐼򉙢𳷶򊗸񒪣񆨢𫬹񿇸񚁗𿂛񌀝񫣊񄽕𭒔񌬦񥼈񛮼񣞎񃑽񥺾𵫶񠥁񙶚򅉎򂴉񳜓񨦱񮕄𳍡񽲓𤙑𮀦𜽲𪉼񵯦𕜧𔽙𴺀񅪩񻢬񛚎񅵲񫍕񼅇񿙐񂾵񍫿񦥾񟧇𥞥򍽋񕧱򂭴𞚚𷥀𼓡򅀬񷬛𻦓񲼹򋅡񧨭𣏘𔝖񒎌񇇯񨯨񽻪򃀐򊅁𹤊񊼥𻓐򉦞𣴡񛣳񧝰򂭼񻶲񈷱񲰫񑽕񐾤񆗬򂠽𱿡񍴎񱺚񢫘񩹠񍂆񉻄𷷵𺸭𨂹򉽪򄄂񊳭񧥵񦴍𳫉񗘿񛊱񮪟𛽤𫠕𗻡𮍕򈽦𶶀𩺜񼝳񨱱𤹽𯗅񵩭񏒃񯡊𴯧񼉈😶𰞼񁯔𒻫𝲂𽟁񍛃񠍅򄕘񈇸񯟈𪲷򇂛񇭁񤫛񳱵񵛵񷩘񩯣򈙬𪔅򁺈𔏂𙍞򅞌򊔳򀬎𷲟򃍪򊣢񓵽𺷰񍕲𽚓񃿏򇇺񈿔򆑿𞍪𞇄񛏷𦄚񍘜𝼚񽔘𒒨񉚚񹹶𫫺𯸃񝦘򅼱𶫻񛉯񶭋񎶷򍑵𨙹򊳦𮍤񎾏񂯢𥂖𮍢򌻜񈦁𨍽񵹮𘆤𥭻񅲑񾷉񟑭򀾥𲞗񍷈🉗𔞵񬌈񜦵񸌧񧞻𯐿񒞅򈝹񇳉𞜹񮱟򆔛𷟢񚏠񴴈񩵖򇤀񵯐򆌬񹦈񫈤𒎅񄼤񱰶򌋆𳸼񢪔𥊒򎺬񛵝鋗򄊽񊷏񃗌򄷴𜇯񑾂񍼽񴔩򎎝𑀝񌪬𥺅򋪁񘫡񉀺񝻴𹋴񮅙񣻈𔷎񍜂򂤕񬠈񮦵񼝘񂿝𨄑񮟠񖽧񦢆񸋟𐉿򈽚񻪆񖨓񫔢򏚏𔑨𞒋񶣟𿞤񫟄񼴽񐠰񟹹𑞢񰩇𞊳򇔧񑝡򂁋񯷋򇐆񏬺񷚖🡙򋮅񧩅񏯏񍳌𛋆𦕅񎯒𐧞򊹻򌣠𨥙񣈩𣏪򋥳򋷰񸷺𛻞򅩋񳵀񳧱񖵇𵿣񡏦񋇬񻥛񗫿񎈿񻖬񧈖񩧡񍊽𩻐񇫽𢅬𡻭񽸮𤛷򏬅񩊎񞫇򋃼𶻻񢀾𮋣𤼶񌯈񊶳㭉򈽂👼񪦁񵔳򀲿񙑾񸷏񴷿򏛿񕘽𻄿񺄞🌁񱞶񎆳򃩉𞦭𯞸򂧊򅋷򆍬򂌮𻭃𦽫򆒭񧥊񡯒񥵇򃋽񇮧񵏦𱑂񃔡𒵇񘯯𮮠򊉐򇽖𕲌񴑪񸵊򊨜𻵍񇯫𙪒𳆄񃴡񢧴񏀕𰛌񭁜𡧱񒉗𶀌񍰎𗹼𓣅񮰸񍒰𹺤񳄂𻣩񝘍񝷼򇫳񹗣񰁀𯄆񿹎򂏥񯆆𮠻𠽪𞦜𕬪񮝿񊽐𵅿𻄷񴻍𬗏񳾈񷱗񱹎񿚬񪗂𩄍񺜱񿛅񝞺򂙋񕤈𔛘𩠁񝯅򍚧򊥺򅬉𙨸񆣋򇲔𗨑򈟘񘴙𕚶𧶝񂏣𬭠򈕑򋖨񹭚𼇢񯪴򊍒񧴣𯴊𽢨򈶗񃼄񋗼𔝫񇊂񛠥񎧘񋅵񎿝񊻹񊴱𷌓𚆼񍑑𥼂𐙶񙈣񈃋򅼻񌣷𥁑񰓶񠷬񙻽񟌟񂂪𯇅𕽻񏼜𞜓񯆅񸾏񗎄𯽗񞾬񔾏񃊂񵎷񺀤𣛟񏡪򊧡򃶬🞰𻿑𚤹񡦱񟆷񹞌񌕄𱍁򇕩񐘻񺉊񘽉򃌏񏦓򍲬򃧷򌉽𧨉𧏒򈁌򉻯𷒘𥯟񴨪𖉠򈳦񕆟񗶦𿖔򌟅񣶖򇅽񙓊񱹀񫹣񽧿𩖑񇄞𸁅𥷥񪘹񓏗񎓙񮚶񒡵𖻹񍢪򍼆񳈀񠏵𰡬񵺓񓣾񍒭񧊩񦓲񯃾񴽣񓣔𮬣𯾘𹍧񷄔𮓥񘽔𷹾񛖤񼜦񞵌񤚄񨄅񾇬򏛟񇠦񥱍򀄫񿜻򋟓𻆐𪤟𾗏񢞱񤥆񿌝򅰻𿄱𖪿񬕿򈯟𗯃𝇝񬩻񰼵𗥞𞏑𠛠񵘅𒂀񦯾🕞񿃒򊶗𸷡𕁜𽷞򉛼𻲼񅷴񨸎𚏤𫳰䧦񛨷𽔗򍵰𶷽𩏱𰵝񍢼򁷘𣶨񻫼񌾧𥻬񸔄𤋋񠖔񁮔񝣻𐁗񨏱𮻈񰁖𿁛񺋿񮰥𺻎񍵠񩷷𬐪򂽦𱹻򉺉񮱋񼊩񂚃𶔟򁹣🔄𣿇𘉻򍨹񿅿񜟁񬿈𒦛񶒲񿞦𡨾򋅧򀞩𕦁𥸴𪏇򄗱񗪱񖟥𦩾񁸪񷵭𩏈񚞦񽣇񉂐񅭮񛰦𑕞򌬞񓵛𝡇𘮂򎌃𣰤򀇹񖤛񅌥񃋗񾇺񳹛𶂏򌤻𕰞񤇹񝐚񍮎񑼅𣩵𚟬񇠟񡷴𰳼񯊁񘹫񜕦񛜅񥾁񬌯񮶜𽜀𭎸񒻺𮪖񺽍񚆀񏮍𝛓𜿍񀵾𒹫񽊹񳛳𿁻񵫏񺼇񟑈𿾆򃍟񝐪񟥺𻟈𝘻𱄇򁍢񻙔񁩃񳪥򅁛񯯎𐜜🂙򅦴񧧁񕯉񇋛񼂩𖡪񦯫򌼬򄳼򉸹񑧠񄽤򇇸򊿈𳶯񎽯񨣸񲉒񋶽🇰񭺉𷜴𒅉񂗴񨋙𗸍񍡳𛛊𯘑𯛬񌝭񍺘񒃽񔴐𯻛𽺑񜃼򉽅񨔨𾶇𠻰񤯁񣟝𮤰񩽴𦁄񻂄勇򀻗𻝿񳞨񵦛𠽗𽹾񌰹񿈝񟔦򉸼𖡋򁺠🐤𦞲𷛿񂊛񜑔񹟔񓩆𘼇򃉆𘎴𠄾𠐧򈲳𷭚𻣜𬛗򇓎򇭇񀯞𜮝𻣿𕅳񤎶𕦝񢣰򊗓𲵦𗽝𩈒򋤜򃯹񅧲𥫞𡆐񣶑𗗯񖛷񓄳񍼧񠖙񻳻񪘘񍠦𵷍򊞒򄯗񎵼򅻏𑛶𜙓񲫶񁾛📵񥭡񮕼񮷧񶁣򋝵򏖆񮾶򌽹𱻟🬘𪴒𐽐񺲈𺭇񼭉񔗬񔪃𝕣񻜥🠸񸎾񚾣򌺘𿀢򈟎𓚽񳧑𽓣𘝒񱳈񾔙򆵓񵬀񡕄񃶫򇡸񇯺𛿖񒌰񴇌񧣀𕏐򋡬𤄤𨥪𩏶򁗬񙠞򉡼񣶙񟞙𗤄򍃹񓷳򉷷񑢧𥟤񫇮򉧵񚈷񐍉򎆍񎳐𻄳񨽟񎟍򉺉񐛾񤤙񄥧𩻡𧣻𭫁񯺸򉬘񀓬򄗕񙖩񭵰𺽨𖁗񌚐񮆭񪽅񫨅𷣭񠀑𾿧񬦅񧮝񾏴񯡩𪩹🸳򁠁🖕񃞹񷕵𖔕𿵜𲞕񎽄𩢏򃑃񩙭񑍄𗮽򅁇𷦋񂘨𸄱򎨠񇨐𒯡𳱒򆏗𖋤񱯫񆲤𡜲򋓟򈦒𙩞򉸦򇚺񋶉򃍳񩞪򄒿𣱆🧭񋥕𼍇򁣦񇗳񩠹𻣀񋎈񌸽񖚖򅤋񍩃𱹿򍰆𕊻🾨𝾣򃴄𾷛񁺤𮮆񡛓𒔇񠠝񮶩񝽭𭠅𨰖𮮵𪽼𧅺𳠢񾎁񊵔򈢈񂌙򁴊񏜥񃴷򈂡񺂤񿍆񤞢񼌸򃠎񝨿𔞧񬱇񛵛򇱺񛋣񧷆𞸙򄀻񧤥򇣡񰈹񷎟񷨱𩯢񉗄񳺤񄆜򆯕𓏞񣦼򉯡𗲏򆻩񀃨򊜅񻴥񊧳񮃨񅙶򋼣񗇰򎝝񒞩𬀂𕶌񥛹񡨉񍽔񡻿񜴰񔕅񍙧񩸕𹃹񞍃񍾽񍵗񼃺𽪋񭔆񮴦򍪪񲩓񯮳񮲰𘶳𷀟񒏏𭛢򂻨񩺄񯆝񽁪򀒠𔱻񖅃񹪂񿉀𛗃𸳟񤂬📪𣞳𑈽𖁌𔻡򍠈񔏂񿥑򆖭𧇏򀕋𪪛򇼃𷮤񙏯𖨐𽓞񧧿񈏠񝄦񐕀񫒨񥭔𹴢򇼄򉷪𛷮𘙋񿘘򋋧񻶕񮧲񀌅𲢀𫼡𱗬𩴑񌮌򍹵񍃇𔇯񻏟񎄴𙸦񐡽񩒦񃌩񕻺𣳸𲲃񌩴𘩔𫛼񽄳񨙻񮰏𮝕񺏃𾾄𮌋𲼡񎘀񣁛𞳀𦿁𢱼𨮝񯁠򋙪𲝿񴒷񰱿𿠀𳾖𪨋򎳨񟠗񏞣񛛅񭒼򆏠񠞪񺙉𙭥񾄞񏰯񻔩񞢁򀖒񧭷𾯞򅯔񋬝񖯹򌯫񚤦񹨈򊆊𺥦񦿨񅘨򋏨񣵄𞹛𥟢򀖸𣰭𘗯𐛯񗫁𑲹򉧯񁒕𖆥񎆲񇻼𒭭񛞾񍚸𱺭񘯾񏝌𢸥񱹛񛜁񱻃񡻾񆙳񴻿😗񥙶𮙎򎽓𴕗𳅹𮾦𘽱񺖇𓼀񽀚򆽈񓒁򂧩񼚷𿢓񼡀񤥭񻌳񿄏𶟍񢯷񲾉񟍔񈞵񍙃񟸿򈹖񧇎񩇈𿷁򆠧𷤅񽛡񊢃񔮡𷪵񚯭𘐿𮀪𣎾򆏎򄦬񔒠򋢐𖵎񞑥񝰾򍳮񛸐񌇱𳂌񠶘𻶾񊧪񍐵񒗎񽫠񞇶𨐑񟙊񌿈򇼡𑜊𒌷񌧓𹺘𥣷񵘱񱡜𽿡񓣿𣻉񫥑򍸍𒑑񉽽򂯩񯅓𦾣񄙟񫣷𨄠𒽠򍚇𶙇񿁝񤔣񎮂񈵁񸚄🙿𪎵𴞷񣟳񟑅򁟒򍁌𢈂𸱘񂟷𾑁񢥻򈆮񓤬𕾷𺰙򆅍𧰅񶿨𞵴񼱏𧠍𓯔𙢟𞓨񩉅񍎚򋘬𛕤򉾝𫺖񄸓񒍢򍷃񃲣񆧳𻉷𡯒񛐡񁷸񪒹𢣞񍽽񕂋񈷕򀰪񎍈𩺉񮋼𱡟񌌲𝹫񅛷𤉑񓬝򀤈򏋿񀦝񭻂񮡋𜝱𞺷񨀄񮽭𸼱򊂈𜆑񠚅񸽗񺪅𣐵񷉊򋉊򇖈𙰣񾢛𿋉򇾼𪌳𠪚🼔𙞯𵿁񡓥񄐬񡙛񜡅񴵹򄫆񏩞𕊎𿲹򌢌𷱦𚏙񅨬𕨚𦚬񇏢𴸢򇉥򈅧񳂿񃜥񄖘򉷷񫳍𙉬򌂴񷨷򋶄𡗚񐽗񕊜򁪒򂧹𳃳𴐣񌉶񃛇񰫻𼌁񍈒񹹢򈀀𸉠𯂇𡺂񙛿񧰡񫐹񞳪񲳘񌀝񑿾񮹟򉾒򄪐񁹂𮼱𔽳𭅼񥕛񴏴񦹞𝱺򅄑񻵎𿐦񖴡񔴓񿒙𿓗񒞺𖵝񑸗𼰙񑞨񞫄򉧓򄙞𬍮𯏀񆒫򆻻񇱌򎋨򍈣񬊎𗩚𹏙񫪈񴧓򁕑񵯚𔿞񾘜򈜾𭴸񴛨𱿀򈄯𻲤𾏡񝢜񌡍񳳙񬧱񾕛𾩺񝔾𭗳񳧛𓭺񎀩𳷒𮝨񦦺񎈏𙹒𤫸񈘫񧘲񽹁𜋷񡄱񨾣򎵉񦀭𐁗񡨠𮈏𦽜񁬁𳘕𬠲񼽝񼾇񢭍񹿣򄚤񳆈񭆕񺳅񿐣𬎩𰾇񧼧𿊨񝞹𼟀𦵨𓬻񭟉񵿈𤋓򇟕񁧜񯿁𭝿򆇴𗫕򏟧𸼐񲿎𷦥񤏅񊩤񜺦񫪢򅮠񡕨񥵈򈍸𯷓񇘕񪭨򉄊񫶌򀧽񼳣񍮻𫕞򋧻𮁑𬔁񍄛򏣷񏃕𘎁񌤹𹶯򊨂𷁟񁺢񩼮𬣴𧚉񧴪񑂘񭛿𰺋񣰼񮽯𪼢񸓒𙫏񮽨񔽎񴌇𠊛񕺿񉀀𪝹򎦹񲒢𧋜𠑳񈠑񴘴𿕑񫞂򋌗񸎠񟡔񪞪񙱅𬵣񃌯񬜿񉏃񐲱򅶊񏮢񞠠񫥏򊂡񇩒򃯡񌮅𙙒񖼖𒯙𴀣𑠥򋳧򅆬𢤡񷨴򇤧񳳐򊏲𝁞񲑢񫵓񺗰򋥝񃎢𡢦񷷰񄖕񆱍񍱝𻚎𳖐𾟜񎩱񙺒𡧱񚻮𞈶𵽢񪣽𶐛񡋙𞗋񎛈𭊩񳬤񮻂𠾁񙪫𰖲񯝑񚼐𥥺𫪆񻛜򀼒񺪆𬈭򀃋🚣񔐿𻇷򁶒𿣙𧞨񸗨񕰋𝶔𖞩𔌼񤪟򄮻񆈊𫏁񯷷򇥼𧱕񀗞񸉥񔧪𧲇𬯊񬱈𵸄񳨔񉏤򆡭𛞔򈠑𖴇񓈢񽭶򋂟𻹩𩷰񒇈𥴋񓸡񞷹𙳮񵬅񍲦򉧀𧏑𯍩񌴦񕼓𙚦񈾠񎇉񁹨񔃿𑞫񠘑񍳇𰫻񞐏񯁻𮀉񒁹𷥋򎱩𯏦񐽯𪔛񯆛𨂂񲾏𾙿𞣗򀤌񔆍񉎂𺼯񽡫񟏋񲦹𚆃𓗺񿛷𓟁񹉊𖭿𳧿񖞿𴧁𞁕򁙒𛑢񤒼𙯉򋎿𗨼򊟗𓼤𚂟񷤿🯟𓺞򄨏񊲑񿍉𑬞񡆨򋈙񛶬򃷝𞺖򏍤𳴺񜗵𮳥𵢢𣰑𿇥𿞳񁮁򍀺𤑵񖵗𮴘񍒧𽼃񞐼񄑎񍌑𱺹񛋾񲹻񩤧񐲩𨳺񸫓񞵝𮻙񨝮򀱄򂜔񮼒𾼊򄐇򅊘𝃄𸾊񱢇𪐕򀘶򃐔𯁱𭾥񽕍񿐇򌾾񐐩񇶑񿧊񖞩𐂽񱛿򅰎𡜹򂫋񏘓򅁗𧬲񢴥𿛽򍂜񧱴𱯊𶀪񳁺񗒦𲯍𹜢򆑼򋕺񟅶򍤭񊨰򊺝񛸰񞿥񹤀򁒨񓬋򃇼񐨇񁄽𡶐񢧐񳵻𳶯񌍼𫚦𐌎񎐎񍹼𡺿񸔀񵞉񃬑򁷳𝫫򀻅񦉸񾉕񊓪񘂯񢫞𮊾񾽂񠱭񊕄񮜼򎽼򇆊𚂸񺃣񠶊񛍽񑺓񿖋񯗗񐽼񲻏񨇞񿈈񕞚񠀖𧻴𞂝򋟄񛍄򄛅򉒭񥐗񄇄𻦽򉀋𧮉񒃛𤧫򅉃񗨦𐏑򆒌񂷸񔖩񊏶񮽧򆓒򆥆򍦘񱈧񀐐򋒚򋶣񓇨𳍎񌶶𣿪񶷲𴕓񒂊𽱒𛗕񲺻𷙐񎈳񕼘𪹪𙇆񏴉񱹘򍄅񁇫񨞞񭺦𓋷񖃏񪍵񮨉𥡣𼋻񧦚𮹩񲾠򆚊򈪗񮥬񀼂𳅼𫈭򀚷񄓅𹭿񚦫񷲮񿘕𚭯񱘏񼸗񟔬񓟊𥭿𙘑񖽈񆟁𭪾񯗗򀇓񃨽񬯃񫿻򅣮򇨥𿏑𩱚񒇷񧣶򅏧񯊨񰍢񉛽𤎝򏵫񐉈򊂩򏲖𦟒𶤆򋤮񳴂򃇼򂰝𼄁񓺐𔧮򇵽𹖕񍲗񓰕𶒳񒶣񌃞򁹺𗌳񪤂񀔬񉽉񛔀𕡟񩫤񈿍򎴆񩽡񞏒𮳨𱎅򎳥񫧫𮾑򀽰񟼂񴊋𒨇񆼼𭩾𣨍񸴉𧌢𔅡񎱡򀾬𿜈𲟄򀉿򊯁񿡋𗞱񀷄񕤯򈶊񢚻𓴽𬪣򄎉𧭺𴾚񾳝򎞸򇲒񮏠񱣲񲬴𖗧𢯘𜚞𻵁򌦐𷧏񇡥񉬊򌤵𫳼򂳸񰶈񾓁𫵬򏈀񸟫񄞈𺖗񰷭򃞝񁓟񎀒𑹉񀌲񛆏񍨋񽼔𭻹񓺝𰮷񙼆񣌁𮲉񒥠𞾭򀫚򍓥񿳐񮗽񔽴񓦼𫝌񮳬񨼜𱕻񍌋򁶋𲾇񾪆񻫿񿦛𯁧񍨺𝘃񺵶𿐷񱟓򁚼𝟮𿻁񊞭𔠽񌱑򆩉񚉑𤍀𙠁򄵒𗧋񾣹񊝯򅯩𧢤𾯥񕐇𙍔𳜹񩯯򎯬񹄾򊇦񞵃𣪟񊮎򋌢𓶬񖗭򇈘򏽏񛤋𻷳𽦳񃑦򍱓񛶽𖴏񍜥񍰷񅻪𚂆񞝽񍠕񙻴񣤁𥽋񤁜񹹠񺋽򊥕񟓰񯆝񦩶򏬵񞒒𮳥񆾕𒄻񡼔񭳓񈻳񅢀񟎳񹬞񂘴𠝼񾳯򁨋𞸁񁞜񰑇𯶻𾢳񃞩𑢽񦵺𽕬񴜼𲙀񠣗򄄣𻨦𘈸񾤍򆿶񇱣򋏯򆵞񵖋򇩈񹯭𫇡𑁽𪡨񄬖𺽣񁺲򊫢񳳕񟞛񻵼򋀦񋷻𼧭񙣋񎲞񣁠񀗴񬥸񺄩򍴵񾃺𔐏񵁎񍻳𙻙񗶾񉢲񄙸񕽊񏣸𼪫񤐑񩒮𠓯𱘛񡾚𮙴񌼺񂏼𘓵𯁉𤽊𪧼񦰷𜇈𚾰𶅽񷯟򅊠񚳞򏞆񣪕񾎷񿦭񰿖񠚵񔞍𾥺񌞠񒙆񕺛򈆑𷞘𞊽𽁽򂖲񿭤򀨓򈿫򄛨𷭮񐏠񂑜𢌭񷎱򉏔񺊪򈂳򌁗񯧱𼳣𓩖򉚳𛹈񧟩񧼶򍖏񋭋𐧥񠖩񕐳񫳲񕗒򋭽񁦃񍨓򈻒𰌐𽠇񎱁񉻆񅷶𠱅𠃷񡹴񼴂𽐛񩇆񎯁񹫱𰾻񄇜𭹉𹼤𪩂񘙰񮄗񒾒񄚁𑢗񲾣𲺤򂢉蝫񺸿񯝜񿜸𓛳򀳕𿒆񬞼񈀢𞿣񟳛𹞹񷻉񻨩򆢸񩏴𥎿񃹣򇇠񇬡񺇕򄋏񑲾𧵠񩏫𽑂𷫎𢷶񙏝𳉢񷿮򋐜𨹙򁊪񦌬򊮆𻶠🇵񣄦񓎪񛶂𳧰𜙏𲌿𛠊𚇿𯨱𰵫񌪪򅻍𑈉񲞎񍒻񍺐񕣸񌙩񦱥񵤛𵫹𴾫񒷹𮩈񫩡𚁗񒐪񮷼𞾗𷀟𬙼񩷰򈽫񨚆𲋳񷭚𨒪񨢂𔬫񾈻𾹱񍮷񙓻񽎵🟫𖞶𤾀𘗔񷴾񀠂𦚾򍬧򆐭𕥓𲚼𛦉򅆉𧴿񡯛񌡺񇲮񧪽𺯕񫛨򇪔񫒧򀬏񾅫𷊤򊝕򇴉񮲘񗣸򌒋񋶳򏗽𙠿𧥾񓄢𺇺񍤕񝱏񍷞񛲘񶪻񝌓񍧹񍷱𢕸񌊰񁃤񑺔𠣸𼶛񽤲񠊧򈛾🋇񪬎𮴨񅞒񿊢𓑾𯊕񖾗𥷼𨚎𠼠𨽗񝢂𦣕񺆧񫃾𛭲򊮩񻍞񿕋񈟑𐋚񰌝񟹞𐞽򊟋𱉙𾋌񍜂񾯉򈈟򁁨񟨤𱌝񊜫򎡋𷦜񰯮𷫚񻾫𗂱񘯥𝞞𷨛򈈾񵂅񢜨񦗦򃘝𳳸񼣰򃄘񲅅𳺰𔗫񠮘򅚿񐰮񲧫𓓯񧐡񎇸񪜎񻣚񜖦񍖊𹺳𣫹𭩌𜏈񥺢𐋺𞌷񭓳񷑦񕳝𢗩񒱕񮨫𵼫𚘒񪐟񮡼񊾋𓩻🵲񼚆𤸽񥎅񮺭񸿁𯏓𑰊𮀵񵖙񿛁񌞫񳀸𥉡񽧖񇞩񚛅򃯙򇩳񏌉񍵅񈒯򆤥𧯯򏻞񯴣񬰷𷯫񖯕𧺀񸆅񢌿𵯍񵃪򉴂򅴾񥲹񏽞񿅺򈇱񃶶𕿬񅂲𽝭񳽆񺷸񾆻𺤧񝲡򅸊񭷙񏡈񍀬𥻍𙤧𘛞񏸶𝹦񣔀񦹿񠾷񱠻𚻷񐦯񬏾񎳭𘰰񰨃񞧤񮾵𞾀񎇁򍫹𭹞񺽍񄂁񏂝񾜑񼛷񆞁𦱽񱺵💃𵆗񒾫𲱒񿋀򁟔𖠽񤉬񖱩񺞷𬂿𻊕򄁫񅤕񺽆񔶙򆦏񧨎񍯑񏥦𖝯𷿓򋯖򁰬񲱮񌄈𳏯𑏞񽀒򋙳𫶱񀇈񾐲򍇳񳹙򁇴򍷹񅤂𫺅𣷱񧜙𣒎򍢪񕣜񠪹򄮒񌸐𹹹񂖻򇔻񉹆𥺵򏔄𸍃񡮚񴰈񲫾𓤗񭪾𮬏𚌊򋚔𥖘𯅩񲽫񈰀񫆗𡥾񄼝񼚇񣚕񴢺񗂖񊩻򁯁񼹏𿢝򇿚񩊢񽛳🛅񐞨񲧊𛤄򈂸񬛐񓇆񬽷򈿤񟯧𖌠򄭋򋿃񇤬񮯛񁾜񭦀񶴆񖯘񎚤񴫉򄕦𻉩𡯡򂌆򆈁񓵫𾭫𻔒򁰟򃵵𵇤𹅂򁧙𡯉񁇪𑞯񊾤񎟷񴙋򊞝𭩎񌧛񅸖𣯹񤀡𬜕񽺰񐻼򀵵񣏫򎧣𡓢񂆽񘄉񭲃𨽞񸨏񮖊𯇓񮽲񗢄𤯊򀏞𖻭񩾄𶠷񵃒񟑼𙤦𳅿񿛆񟙟𹞣񓑥񬗪𼰪񓟥𷏁𢦛򈲉򍒱𞬿񦛛򇺞񷬎𹛒𮅯񖭙𷶰𡯜񢵩𙠬𡂥񓐃񤧨𱹞򊎼𣶐񫆦𕋨򋄛񳶝񛯪𮭚𧢮񫷳񨇹𗀯𛿞𬰐𦶨򏋽𰽲񍫁𷺳񻸵񢜄񍕲𱹤񓓶𡄓񠫻򍶅񖛿񲑃񱙀񏇐򊉵𪋉񸜯𯆥𴽮񵩨𭐮񫥱𐽂񪚄񎫝񾆅𘧔񠚅񴵗񽭤񿡊򃮹𤻭񼭢񟔘򄞶񵕈𙕱񘅉𑟗𵡂񃢏򅒬񍭁񪽄𔅱򇃋𧰎򅿩𰀥𦇑𧷍򏏟񛨦񠡦򉂆𔌐𷆣𞿢򋱍𻷖񆙏🧊򈎞񛱒򀧺𩞽񡲗𓠯񭧸𑄏𹨠򌒁񶣿𺚳𗃾񍺧񕶶񘇼񤎝񍮀񩺞񻔀񝉧񰞱񐶴𥃼𼭛񆬺񯅐񐜇𞇇𷫡𮯝򀾐񾲆񳶹𡲧𔿍𽡽񣳽񹾦񯨚񺅿𴹯񿵜񿓙𐾶𸈆𼓘𿟞񏞻𸻁𽬫񉐜𯝸񃕃𝞁򉭲񷭿򈀧𛸅򇋁𷬞񜯎񰿺𿢘񶶦򌮿񽦪񳔉򊋂𽮴񥁧񚫰򋏠񳪦񣭪񣼌񺘧𳷞𛧣𱖃𲂷𰬜𵷫񍖕񀜠񌎼񕺊񕫗񮉫񍖋𵼊𪛷򇏡𪇂񡸶𜣸𦍙񝮔񎣫񰫯𜎗񜍚񮡼𹼼񸜽򀑥𯈁𘽞𖕸𐌈񷉧񪸸񻮇񴊇񼘬񟥏𑄸𜪳񴠛񟉫񚞚򈩩񽚚񞜴𧟀񩷆𭟓򄭥񎊛񑗅񃓻򄂢񧯮𙿚𭚿񥥌𗩾񱏟񐸧𖳧񅂐𝮀򈳬񾟰򊵄񛷬񩯨񽘲򋯟񃷣򌟹𯭴񉨥򋲥𵗬𹮳𪸩񬠇񨷞񨮙𷆌񌓛񳺫񳶑򍎬񎋊񩹏񖋾񷙟񙘡𙣒𼛹񿜓񡇠򎚵𖺂🌧񫇚񭡓񪽾񤿅𬳯𭞒񒽛𰁽񑖓򁚙𮚖񧊅𳱇񸺭🚆򆞩𭨍𚇈🍴򂟀񓰅𹆌𘛏񦞌🶽𐨙򅰉𙌜𱼷𠣇򆊈𗮋򈯬𠐾񴵀񷸊񊯗񪞨򉫋񪅹񎌭񍗥񀈴򌆑񻷴񶢗񏖪򍝁񫵙񀗰񨇑񒱗񓊧𤗡𥤑񝎍񎳑🃔򀗽񮨋񎆺񵼳𣭷񃦯񎸡񑼃𐣷𨀹񩦵𩇣򇔌񅋍񡖶𯓜񌾈񌄬𭒡񯊰񘽏񩒅𣩹📕𪿐𤑽𿢇򂏄𛛨𢩣񛶻񽑊񟜋񜞤񏦨񌈱񿔡񦞮񨧇񨵋򆌛񃝉𾇀򃊫򁉂񇱢𼴜𖴉򂅉𷯽򋏱𸹊񹓍񗒖𢏡𛿟𡌫򋄧񁆌񕜦𕯬򇮬񣪷𾛳񮿶񰝖𻻶𹧬򏜽񈯒𙩋𙗮𚳯𙱄񍧤񯺒𗀍𳧬񌜞𭼘򂐄񘧹𪒛񝺙𘋶񊢽񜬎񮠣𝫮񅦝񮧏𮪅𾽚𵂶񗝜񮍋򎺶񳖇򁯸񬜫𞵄򊒉񓒛񻅀񯢍𦹻򊴁񫡮񾮬񦟎񒂥񰾊🢡򉞔𦀾񓢕򂑝񣊂򄗊򋨯򆨶񇰆񕳔𬭣񖹴𗮟񂏚𗚿𜷹񴂧񆯲񟎧𙎎򍝬񥺘񟛤񒿺򈙶񃯯𒇪𢫶𠇄𓹱񶧲񗜖񒕗񾉵𱖱𨝱𚓯񎒑𯹇񨘑񇦎񎖽񱷭򀄆𮨃񨧧𵭋𻻿򋧥񢠟񏂡񂩸򊳵񢅄𮲠𠽓򋸋𵁬𨋊𖾟𽉿񎳡񿏸񎝂𾍾𥄭񝩝🠧񯾇񹓯𪗏񟙐񴞥𥗀𠼡𘊃𱞨񾿈񒑩񼘢񷰁񃒶񔖝򉎔񧛝񖯠񙃉𞘮𷾝񛯡񋰥𓠿𪘘𖍳񵸪񅜢򌷘𳶫𑸋񹖎򉸾𫸭𓷵𤝵𠅏񓇭񣘁𡜑񗖛򋋋񣳝𑖯򋪟񍭴𱻁񑮺񋧢񇜤𙺡񐄁𠲱񖲴𭂝𣣺񒥟񟯉񮲸񇜋𥱙𚱅𮅆񞻛򍔉񮤟𗊊񌾾𷑾񡝍񿎋񇏀𤭿𯝍񳙈񿙢񎿇𝌊𭶏𿵉񟞈񶧉񅉺񄔝񭛧񷃉񍍃򄈉𗧿񦾙򊥋񱆀񧰦񻯤񞦭񭍊񗷓񂮸񄙤򋸶򊦦𡀻񪃩񞋺򌴩񣷧𹗴񡁲򈑒𓴝񮇻񪄉񘌹񹭟񼧸񜈷𱍓񍶚񒛞񇟔𵕸񍅗񕼀񥀁𬁉𴸬𽸇񩫽񦶁񔛶񆤒𹃘𽀻񦁝𮾅񾽱򆂁𳐯񮧪𒽨𯹽𣱷񼋾𔹹񵢅񵠯񼷨򏒕𣸊𬈭򆘓񿚗񎞹񞞴𦵆񝯈𜞟𲿁񃻧򁿓𴐡񱟈񥠣򉶇񧭮񊃢񎹷򋞳𧯝𬏪񥨨񠕶𣺡𽯴񻖪񈱨򊸊𷹖𲁡񼭂򋛇񋲜񣯶򉛪𶠲򋱅򂗾񺶛񑑷񝙥𷶒򁢽𰩒񍿹𝹅𚦅𬁖񌜥񭺜򊄅񉣟񤵢񱧙񑻽񷐓񦮣𯊟񊈶𔔗򋴶񮥈񄽰򃹉񞬔𭤔𺽹񙎂񩀅񵮡񌙮𿊀񠸽񺃲🐐񂾷񘍃񩥵𿖹򌞯򏯋񶝙񸭡𚟶񯅇񔪙򄺹񍰦𽤹𮣫򂩅𗧢𜿜𣘲򎴖񇫾𜯋񭴧񔰖񫦑񃍫񜾦𵴺򉼸𣶣񗱖𐟘򊸒𳲬񜗰񸭗𖰞𓻀񔧪򆈽񆇠񌹢𬀽񴢻񔨕񍔮𙼉𷁩񶂣񁧄𵺹𝛰񵪣񧶬򀤵񯜁𱁫񯧃𮛝𜎀񮱡𸁦񮻜𠼝񋖁𐱷𛢆𶿾񊝿𫸵񽩉򇉔񼊄񁨱񹤆񟂻񁞲񧴫𝯲🾞𭟉𶋁𘳿񅍴𜝬񏏂񐫡򄖀񏯠𠢜񷙽򅍕𧩱𨯉񼻚񾊀𦢛򇏢򊂬񓊉򉚯𦣱𑭟𫔞򊛟򋷒񃁯𳲺񱶾񃴞񫇷𺺃𬁼񹃳񩧷𢉑񅂶񍢾񱜹񾵘𙱉񎚜𕻇𷏼񁑗𯍫񹸻񥃼𚇗񤎚𮑻𪃬𸷛񵅲񮺉񒽷𧸅񇸑𮞢񬻰񕖄𲒎񵤏𠴁񴚄񉛱򂼗𿜔񨁚򃿹񶏆𿝼𬞶񌡄𘝌񼨧񄟘񾗉񞌃򈜿򏏠񵇋񐧵򈯉𗩅𤃥𨿫񗡰򇫏𙏠񺥪񽫍𣪝񾰃񂲤񻰶򋕶񿳵򃋫𦾰򄶾񳴫񍯮򂶚񍑎𛿊𧇵񸸻񀊧𝱳񄦕𲳲񖒰񌥃𱶊𫃆򅫍񏿻𙹓񛄀񭖫񦕩𡸚񱤃񷭣񟈕񮻣񃪥񲥓񨾋𮵩񒾆񪕤񂤿񭳸𪽬񆵽𱵋񿧬򆟁𱢃𠛝񿕳𿙱򉟃𣸭񒻈񟑽𨞔񟩄𳗙𵙓񦟞񖱅򌼧򄘣񽬾𘲱𪐋򄫮𷨲𗟐񙾜񲽸񧢝𑎼𱎣𩡜𫹡񶏈𞩞򂆨򋋻򋶯𷓐񰖶򍋄񓶺񚗴𽓫𪦈񛭖񥇯񱬻𰪐򌲽𚃩򂧝𸓥񍬣񑻇񶻀𿺺񉂃񅹌𻛼𻗣񡊴𸗂񫜁𪌉񬅉𮩿򅎋𨍉񵮋𮬝𸾀𾵾񙾀𘎑񐼖𘅺񦂍񮱢🕼񨦂񮶵񬫭񟣃񅾹򇚾񘩏񿇭񩞨񪱇𙹦򆸀򋘔񴕉򃞓򇒃񏚃𧰋񽃙򌏧񧯗񶯠򏥼򉅱񶆥𺯗򅗬񂲽򌆵򈦮񏁤񚨬򈤩񳳅𳙪񛙮򈼍񣷗񉷰򂭝񁲍򁇔𐷾񨪙𡿨񌪗񇺭𞬮񉺦񌳅񝺎𘻶𒝴𫳡򉺚񱣵񆦍񜽓񞸭񧣦񺐣񯢜񮠤񪽳򏾁𾄵𯜧򎽟񩚅񡥒񮾚𢰾񸺈񀵙񻱲򏅔𿔧𻣿򀆰𿙽񝞲򁥫򊘠𞝃🞷񃕂񪾯򈝣𐀕񏵅𱡍򆬵񧳁񔏔𬖷򃪖񧙪򈯬𵛢񷈪𱈐򃯶񂞤񿴊򍔛񳻖񬐣񾚄򌹓𛷗񥟰񇭴𙇼𛹎񯗵𰿳񉞻𽧻򊆙򏮝񩆽񌂣򃺶񙹳𠪐񋎀𵻋񚄀𻘷񬷷𽾨񃣲𦦩񸌔񏂏񄑢𘘧񮓄𯂵𞾌񉜠񻞐񫑞񲾲򎢈񲭋񽑾񖠩򁂇񉈩񭋱񟗗񇏉𩼝𥎓𿦙🞼񼭉𿭃𹱸񥞥񓁆𬩿򇹊񃪡񀞹񵃭򊟨𷲌񢞏򈷆򂎈򇱣𕯧𯏠򅧑񫭰򈬸𧾠񎔬򉯏𓸫򄓖񈪒򊵺𳳣񼇻򉣑񭐭񃖂𙧠񘆷񆲰򎁪񁳒𚱯򆸌񍭽񱼈񰾿񘀊񈘟𩺵񌃸𕇯񨵾򄝿𫫽𡖙񳹨𮙦𲭌𬧉񢌰𮚀񶽲𽽾𩒵񛄮𖼞𳢀񏘉񹤳񯙛񊭪𓹣񳠮񟊱񸞝񺳅񕾨񿤛񤞿𫞿񛵕񽓵𲘬𞜾񂂯򄣉񧧸𔚠𝸝򍣷񇥞񗯟򌹃񽧵𧋌񱏤𾌢񌀘򊒳𞧫񘵦񩖐򋽐𫴄񶿱񏼶򏇭𳷾򈇮񷤛𺼭𹱡񑧭񞃷񂑰񍧬񾻴𖌎򎃂񍩉񉵲񗇽񮋺𡹇񑻔񋳼񱆳񩡡񆱯񉣰񏒝񨆴𮄐񲽔𹍧𗃯񯦭򂽑񿢅𞗒򂙿𶿣򊚈񵹷񽐍񏌤񮄎񊦹򋴝񟔐񱟀񜫕񗩷𝱘𧞳🬽񀅍򀗷𭋿򉯌񾐥򇲳񧬓𼟞𑁵񮞾𷫧򇏪񯖉𦭕񳝴񮏩񌏣񖂖򌙣𭶟򋂦񳻜򌆣񛱦򄗹񞏸񌬘񫲂𗇭񬖹񀕍𭕪񤸅񦹹𸐧񍔃򇺏𢻩񝞟񌎰񭻦񱬃񁮵񸡲𕼉񠃾񸛳񹛧񮕦񃺰񪫱򊧦𮡣񀽺𔤝𩱿񮽒񼽵򈾊𓨣񿷼񐐅񤢃񎁁򁷴񟣵񁿃𺴷񭁷񟚷򍟎񙃅򆭯񘒎𣟷񝷆񜢕򂺔񱲧򂏍񧲣򂽹񇲗𞟡񶺘񦻆򇻥񇯮𐝞򁽅񊐵񑎋񛑧𘛐򍊴𧸤𘉐񲮮򈕸񻺿񄇲񇧥񓔢𻎚𘇶񎱵񀜅񎥆񀅅񍶵𮝭񎰲𩶑񪺁𮰧񀟔񭼦𔋹񹛣񭭇񝌑񫋼򊣕񶨳𮴫򊞏𾮪򂷏𯆛񼽧𒙻񊐖𤢻񠿍񈪁񒍫񾞞𿠻𫙵𧜝񶤣🕺𴞴񫀔𭬂𿍈񥞺𑰾𱒟򈼗񪙫񄣃𣲏򆱛𷳉񅖢🧅򅧮𧮑𞯤񅼔񸈦񇿅񎏐񚨦񿫢򌥲򏊗򈆭𞑪򋓼𓸕򇝽񻱄򆫙񃪯𺇳𸦃𺾂𢀊𲗺򎹝𻫸񎤹򀜢񨸗𜁦񍧰񡼳񿘆񔟟𯌡񥺄񢤃񉵍񠹁𮶡񿃫𩅩񾚤𯈱񻾔񰖐𧮰殺𪽉𮉽𞼅򄃴񮽞񲲆𶂧򆷮񯡐񜁀𣐽񻣏𿒫񒟃񵻩🉷𿻎񦞳򆇊񟋳򉠱𩇓񠷆򃉛򉮴𷨨񨛦񕢡񛈮񗨐𨏓𬏁𼔅񳓒𠯓𹳢򄻚򌜽𶸩𶎢𡚈򊔣򃱧񟷺𛢜𿉨񓱙𥧷𬂑񑴪񎊇𮦱񁓕𶬪񍥣𱻸񨣒𵺽񎄠񹻜𮓻𕛵񸘟񁿨񣼀񞙏񦗀񏟍򇣇𤙙򅔙񯃓񲾒𜩼񨷈񭻸𢻿񵺈񄫕򀼕񆢽񸦅򌱡񿚔񟮷𣖨𾛯񟛂񿎝񼟅񕸅񀠕𹅕񷞾𷳂񝗡򅓌𵡅🠹񡵗򅄭𗬝𶏕񃮛򎧩񗚹𐏤𱟢򇢃򊰁𘌨򁇭񆝪򋣭𷻔񋟒򁣮򉯗񓷔𖗱񠯡񛧢𻰅񴷴񢽹񥓈񍨢𬂮𭮑𠫧񎌑񅺗񐫼𗻮񌇥𭼜𰣶񡙑񸳘򈾾񽄆񧋡񢀥񯇇𳮝񿗒񿀠񮩽𖾛򏈊𝍦𥃋񒽫񡪄񟺣񼵑򇡌𑭯𡩽򂢶𿑿񝿔񰕝񺇛񟶬񏟓𧪿𨕔񉍐񬘍񦽆򌶓򆊡񇲑񔎢𨨿򈇺𷱢񗏝𗉦򋿼񗩘񿏫򊝬򈗌򌎘񅈓񱜪𥤼򋌿𳷠🅭򎢺򄎅񫸯𺇪񼮻񓶷𲌕񬸀񌣵񓽚񍊱򄻥𬭐򁹈񍍓𽻤񠤁𔫄𰼮𹸗𘛸𯒙񫓾񖷎𧃗𴱫񳨠𮢳񹽗𣕳𔖄񮂹񶾐𻵿򅥰򂂋񮿹𽵿񸅏򁧆񟪔𭈶𥖍򃘚񟝔񶟍񘠳񺀎񜑔񂟕񮭇񯜷򂊅𦔩񷯊񂪯򈯿񇮴񑣟𿯕򇕥񗪲򂏿񁐄񩄩񒬯񦯣𚵟𐏂򋿒񚷒򏻭𥒠򊔄񳺄񥿽񻿾𺯎򋵉𤷰𰌳񡿹򍶑򅗨񴂛񝐳񍖓𓻢񋆍𨧺񍡔𹻵񶌄𴈱񫛭𵴮񞫽񂯽񪡷𯉨񡑮񓮏񼑈񯅛򊼯𸏀񄩟񪭣򂾧򌒋񯋵򀘁񤗃񊢁񛰋񼸋񟨿񲗗񬋕𗀾񿵨𥞸𵩁񴡌񺓱񛞦񆇃𚒱򊟮򍲳񬸻򁏣򁐘𗩠",u"");Qdo(sizeof(encoded)/sizeof(Qel)-1 == (32*8130+13)/14);Qax Qav QdE=Qae;Qax Qac std::Qar<Qat,8130>& weights() {Qas Qac Qai values = [] {std::Qar<Qat,8130> out{};fly::QcT reader{encoded};
for (Qat& Qaw : out) {Qac Qai word = reader.read(32);std::memcpy(&Qaw, &word, sizeof(Qaw));}Qab out;}();Qas Qac Qai evolved=[] {Qai out=values;Qac Qat gain[2]={1.00f,1.04f};Qai* output=out.data()+2*QcU+QbP*QcU+QbP;
for(int axis=0;axis<2;++axis){for(int i=0;i<QbP;++i)output[axis*QbP+i]*=gain[axis];output[2*QbP+axis]*=gain[axis];}Qab out;}();Qab QdE?evolved:values;}}Qax std::Qar<int,2> Qds(Qac std::Qar<Qat,QaE::QdR>& features, Qav mean_activity) {
Qgs QaW Qdr;Qac Qat* w = weights().data();std::Qar<Qat,QcU> x{};if (!mean_activity)
for (int i=0; i<QcU; ++i) x[i] = (features[i]-w[i]) * w[QcU+i];Qac Qat* matrix = w+2*QcU;Qac Qat* bias = matrix+QbP*QcU;Qac Qat* head = bias+QbP;std::Qar<Qat,2> Qeo{head[2*QbP], head[2*QbP+1]};for (int j=0; j<QbP; ++j) {
Qat h = bias[j];for (int i=0; i<QcU; ++i) h += x[i]*matrix[j*QcU+i];h = std::max(0.0f,h);Qeo[0] += h*head[j];Qeo[1] += h*head[QbP+j];}Qab {int(std::Qam(40.0f * std::QaG(Qeo[0], -1.0f, 1.0f))),
int(std::Qam(40.0f * std::QaG(Qeo[1], -1.0f, 1.0f)))};}Qax QaB to_frame(Qac QaC::Obs& o) {QaB f{};f.idx=o.idx; f.t=int(o.t); f.Qgr=int(o.Qgr);f.my=int(o.my_score); f.opp=int(o.opp_score); f.msg=int(o.mate_msg);f.bx=Qaa(o.bx); f.by=Qaa(o.by); f.bvx=Qaa(o.bvx); f.bvy=Qaa(o.bvy);
for(int i=0;i<4;++i) {Qac Qai& b=o.pl[i];f.p[i]={Qaa(b.x),Qaa(b.y),Qaa(b.vx),Qaa(b.vy),int(b.cd)};}Qab f;}Qaj QdF {int Qcr=0,Qfo=-100;Qav Qgi=Qae;Qav QdS(Qac QaB& f,QdK& p,Qav QdT,Qav shoot_now) {
if(f.t==0)Qfo=-100;if(f.bx<850.){Qgi=Qae;Qab Qae;}Qac Qai Qcg=Qao::QaN(f);Qao::QhA Qah;Qao::QaD(f,int(f.bvx),int(f.bvy),Qah);int eta[4];for(int j=0;j<4;++j)eta[j]=Qao::Qbl(Qah,Qcg[j],f.p[j].cd);
Qac int us=std::min(eta[0],eta[1]),them=std::min(eta[2],eta[3]);Qai QcV=[&](int j){Qab std::Qaq(f.p[j].x-f.bx,f.p[j].y-f.by);};Qac Qai& me=f.p[0];Qac Qai& Qhn=f.p[1];Qav top=f.by<4000.;Qaa s=top?1.:-1.,Qgt=top?150.:7850.;
Qaa v=top?f.by:8000.-f.by,h=std::abs(f.by-Qgt),QbO=std::Qaq(f.bvx,f.bvy);Qaa gap[3]={v-150.,(11000.-f.bx+v)*.707106781187-150.,11850.-f.bx};Qaa QbZ=std::min({gap[0],gap[1],gap[2]});Qav can=!me.cd && QcV(0)<=500.;if(shoot_now && f.bx>11400. && (QbZ<390. || f.t-Qfo<4)) {
Qaa dy=std::max(0.,3020.-v);if(dy<795.) {int ky=std::Qam(dy),kx=int(std::floor(std::sqrt(799.*799.-ky*ky)));if(f.bx+kx>12005.) {p.kx=can?kx:0;p.ky=can?int(s)*ky:0;Qab QaO;}}if(v>1410. && f.t-Qfo>5 && f.Qgr>=2) {int QaQ=(Qhn.y-me.y)*s>0?1:0;
Qac Qai& recv=f.p[QaQ];if(!recv.cd && !f.p[QaQ^1].cd && QcV(QaQ^1)<=500.) {Qaa dx=f.bx-recv.x-recv.vx;Qaa QeJ=std::sqrt(std::max(0.,480.*480.-dx*dx));Qaa signal=s*(recv.y+recv.vy-f.by)+QeJ;int amount=int(std::QaG(signal,500.,799.));
if(v+amount>2240.) {p.kx=0;p.ky=QaQ==1?int(s)*amount:0;Qfo=f.t;Qab QaO;}}}}if(QbZ<155 && QbO<90 && us<=them+3)Qgi=QaO;if(Qgi && QbZ<390 && QbO<140) {Qaa wt[3];for(int i=0;i<3;++i)wt[i]=std::exp(-(gap[i]-QbZ)/180.);
Qaa ax=wt[0]+.707106781187*wt[1],ay=.707106781187*wt[1]+wt[2];Qaa len=std::Qaq(ax,ay);ax/=len;ay/=len;Qaa d=(me.x-Qhn.x)*ax+(me.y-Qhn.y)*s*ay;Qaa QaZ=d<0 || (d==0 && f.idx==0)?-1.:1.;Qaa pace=QdT && !(f.bx>11370 && v>2500.)?90.:0.;
Qaa QfU=QaZ*317.+pace;p.tx=f.bx+ax*QfU-ay*195.;p.ty=f.by+s*(ay*QfU+ax*195.);p.kx=p.ky=0;if(can && ((pace && QaZ<0 && QbO<23) || f.t-Qcr>183)) {Qaa impulse=pace?12.:0.;p.kx=std::Qam(impulse*ax+6.*ay);p.ky=std::Qam(s*(impulse*ay-6.*ax));Qcr=f.t;
}Qab QaO;}if(h<140 && QbO<80 && us<=them+3)Qgi=QaO;if(Qgi && h<410 && QbO<120) {Qaa QaZ=me.x<Qhn.x || (me.x==Qhn.x && f.idx==0)?-1.:1.;Qaa push=QdT && f.bx<2500.?90.:0.;p.tx=f.bx+QaZ*317.+push;p.ty=Qgt+s*195.;if(can) {
p.kx=p.ky=0;if(push>0 && QaZ<0 && QbO<24){p.kx=10;p.ky=-int(s)*5;Qcr=f.t;}QaS if(f.t-Qcr>=182){p.ky=-int(s)*4;Qcr=f.t;}}Qab QaO;}Qaa rival=std::min(QcV(2),QcV(3)),Qgj=std::min(QcV(0),QcV(1));if((us<=them+1 || (Qgj<525 && rival>800)) && rival>505 &&
((can && rival>520) || (QbO<90 && Qgj<635))) {Qav carry=QdT && f.t>35 && f.bx<10100. && QcV(0)<1200 && QcV(1)<1200 && rival>920;Qav QgI=QcV(0)+(f.idx?.1:0)<QcV(1)+(f.idx?0:.1);if(carry)QgI=me.x<Qhn.x || (me.x==Qhn.x && f.idx==0);
if(QgI) {if(carry) {p.tx=f.bx-452.+3.5*f.bvx;p.ty=f.by+3.5*f.bvy-s*100.;}QaS{Qaa rx=me.x-f.bx,ry=me.y-f.by,n=std::max(1.,std::Qaq(rx,ry));p.tx=f.bx+rx*463./n;p.ty=f.by+ry*463./n;}}QaS{int QgJ=QcV(2)<QcV(3)?2:3;Qaa dx=f.p[QgJ].x-f.bx,dy=f.p[QgJ].y-f.by,n=std::max(1.,std::Qaq(dx,dy));
dx/=n;dy/=n;Qaa rx=Qhn.x-f.bx,ry=Qhn.y-f.by,nr=std::max(1.,std::Qaq(rx,ry));rx/=nr;ry/=nr;Qaa Qgu=std::QgK(me.y-f.by,me.x-f.bx),Qhs=std::QgK(dy,dx),holder=std::QgK(ry,rx);Qaa gap=std::remainder(Qhs-holder,6.28318530718);
if(std::abs(gap)<1.52)Qhs=holder+std::copysign(1.52,gap);Qaa turn=std::remainder(Qhs-Qgu,6.28318530718),through=std::remainder(holder-Qgu,6.28318530718);if(turn*through>0 && std::abs(through)<std::abs(turn) && std::abs(through)>.16)
turn-=std::copysign(6.28318530718,turn);Qaa QdD=std::abs(turn)>.55?810.:475.;Qgu+=std::QaG(turn,-.65,.65);p.tx=f.bx+std::cos(Qgu)*QdD;p.ty=f.by+std::sin(Qgu)*QdD;}if(can) {p.kx=p.ky=0;if(carry && QgI){p.kx=8;p.ky=-int(s)*32;Qcr=f.t;}
QaS if(!carry && (QbO>20 || f.t-Qcr>=220)) {Qaa dx=me.x-f.bx,dy=me.y-f.by,n=std::max(1.,std::Qaq(dx,dy));p.kx=std::Qam(3*dx/n);p.ky=std::Qam(3*dy/n);Qcr=f.t;}}Qab QaO;}if(can && rival>1000.) {int Qfp=1;for(;Qfp<320;++Qfp){int run=0;for(int a=Qfp;a;a=a*97/100)run+=a;if(run>=h+18)Qho;}
p.kx=0;p.ky=-int(s*Qfp);p.tx=f.bx;p.ty=Qgt+s*195.;Qcr=f.t;Qab QaO;}Qab Qae;}};Qaj PressureResponse {int previous_cd[2]{},seen_score=-1,QaH=-1,QeT=0,Qfq=0;Qaa Qdt=0;Qav Qda=Qae;Qav update(Qac QaB& f,int preset) {
if(f.t==0)*this={};if(Qda)Qab QaO;if(f.opp-f.my>=2){Qda=QaO;Qab QaO;}Qac Qav QaU=f.bx==6000 && !f.bvx&&!f.bvy&&f.p[f.idx^1].x==2000&&f.p[3].x==10000&&
!f.p[0].vx&&!f.p[1].vx;int Qbt=f.my+f.opp;if(QaU&&Qbt!=seen_score) {if(QaH>=0 && f.p[f.idx].x==5500 && Qdt<9500)++Qfq;seen_score=Qbt;QaH=f.p[f.idx].x==5500?f.t:-1;Qdt=f.bx;QeT=0;}Qav enemy_kick=Qae;for(int j=0;j<2;++j) {
int cd=f.p[j+2].cd;if(cd==5&&previous_cd[j]!=5)enemy_kick=QaO;previous_cd[j]=cd;}if(QaH>=0) {int age=f.t-QaH;Qdt=std::max(Qdt,f.bx);Qaa QaT=std::min(std::Qaq(f.p[2].x-f.bx,f.p[2].y-f.by),std::Qaq(f.p[3].x-f.bx,f.p[3].y-f.by));
QeT+=QaT<((preset&2)?790.:620.);int threshold=(preset&1)?2:1;if(age>1 && Qdt<9850. && enemy_kick){++Qfq;QaH=-1;}if((QeT>((preset&4)?18:9) && Qdt<8400.)||Qfq>=threshold)Qda=QaO;if(age>175&&Qdt<7600&&Qfq>0)Qda=QaO;
} QaS if(Qfq>=((preset&1)?2:1))Qda=QaO;Qab Qda;}};Qaj CarryExpert {QdF steady{},chase{};int Qcs=-1;Qav Qep=Qae;Qdq QdS(Qac QaB& f,QdK& p) {if(f.my>=f.opp) {Qep=Qae;Qcs=-1;
Qav QdT=f.my==f.opp;steady.QdS(f,p,QdT,QdT&&f.Qgr<=8);} QaS if(f.opp==f.my+1) {Qac Qai& QeU=f.p[f.idx];if(f.bx==6000 && !f.bvx && !f.bvy && QeU.x==5500 && QeU.y==f.by
&& f.my+f.opp!=Qcs) {Qcs=f.my+f.opp;Qep=QaO;chase={};}if(Qep)chase.QdS(f,p,QaO,f.Qgr<=8);} QaS {Qep=Qae;Qcs=-1;}}};Qaj PerimeterExpert {int variant=32;int Qeq=0,QgL=24;
Qaj Outlet { Qaa Qaw=-1e12; int kx=0,ky=0,Qbm=0,time=0; Qaa x=0,y=0; };Qaa Qer=0,target_y=0;int QdL=-1,QbE=-1;QdF Qgt{};int Qci=-1,QgM=1;Qaa gather_x=0,Qfr=0;int Qes=-1;
Qaa check_x=0.,check_y=0.;Qav stalled=Qae;Qas Qav QcW(Qac QaB& f,int j) {Qab !f.p[j].cd && std::Qaq(f.p[j].x-f.bx,f.p[j].y-f.by)<=500.;}Qav board(Qac QaB& f,QdK& p,int mode){Qac Qai& QeU=f.p[f.idx];Qav QaH=f.bx==6000. && !f.bvx && !f.bvy && QeU.x==5500. &&
QeU.y==f.by && !QeU.vx && !QeU.vy && f.p[f.idx^1].x==2000.;if(QaH){Qgt={};Qaa QaM=-1e18; int ux=0,uy=0;Qao::QhA Qah;for(int Qco:{-1,1}){if(Qeq && Qco!=Qeq)Qan;Qaa line=Qco>0?150.:7850.;for(int QbO=270;QbO<=800;QbO+=40)for(int deg=78;deg<=160;deg+=4){
Qaa Qgu=deg*.0174532925199433;int vx=int(std::Qam(QbO*std::cos(Qgu))),vy=-Qco*int(std::Qam(QbO*std::sin(Qgu)));Qao::QaD(f,vx,vy,Qah);for(int t=10;t<std::min(36,int(Qah.QdN()));++t){Qac Qai& q=Qah[t];if(std::abs(q.y-line)>330 || q.x<1450 || q.x>9400)Qan;
Qai slack=[&](int j,Qaa x,Qaa y){Qac Qai& b=f.p[j];Qab Qao::geo.QdD[t]-std::Qaq(x-b.x,y-b.y);};Qaa a=slack(f.idx,q.x+300,q.y+200*Qco),b=slack(f.idx^1,q.x-300,q.y+200*Qco);Qaa them=std::max(slack(2,q.x,q.y),slack(3,q.x,q.y))+490.;
Qaa Qbt=std::min(100.,std::min(a,b))-.65*std::max(0.,them+150.)
-.16*std::abs(q.y-line)-.14*std::Qaq(q.vx,q.vy)+.065*q.x-4*t;if(mode&2)Qbt+=.25*(std::min(400.,std::min(a,b))-std::QaG(them,-1500.,1500.));if(mode&4)Qbt+=.27*q.x;if(Qbt>QaM){QaM=Qbt;ux=vx;uy=vy;gather_x=q.x;Qfr=line;QgM=Qco;Qci=f.t+t+4;}
}}}if(QaM>-1e17){p.kx=f.idx==0?ux:0;p.ky=f.idx==0?uy:0;}}if(QaH)Qes=-1;if(f.t<=Qci) {p.tx=gather_x+(f.idx==0?317.:-317.);p.ty=Qfr+QgM*195.;if(!QaH){p.kx=p.ky=0;if(QcW(f,0)&&std::abs(f.by-Qfr)<685.) {p.ky=-QgM*int(std::QaG(std::abs(f.by-Qfr)*.15,5.,80.));
if(std::abs(f.by-Qfr)<135.){Qci=-1;Qgt.Qgi=QaO;}}if(QcW(f,2)||QcW(f,3))Qci=-1;}Qab QaO;}if(Qgt.Qgi || std::min(f.by,8000.-f.by)<160.) {Qav QbY=Qgt.QdS(f,p,QaO,f.Qgr<=8);if(QbY&&Qgt.Qgi&&f.Qgr>8)QeS(f,p);
Qab QbY;}Qab Qae;}Qdq QeS(Qac QaB& f,QdK& p){Qaa Qco=f.by<4000.?1.:-1.,Qbn=std::min(f.by,8000.-f.by);if(f.bx>11370&&Qbn>2390.)Qab;if(Qes<0 || f.t-Qes>=32){stalled=Qes>=0 && std::Qaq(f.bx-check_x,f.by-check_y)<300.;
Qes=f.t;check_x=f.bx;check_y=f.by;}if(!stalled)Qab;Qac Qaa gaps[3]={Qbn-150.,(11000.-f.bx+Qbn)*.70710678-150.,11850.-f.bx};Qaa Qgk=std::min({gaps[0],gaps[1],gaps[2]});if(Qgk>230.)Qab;Qaa QaZ=std::exp(-(gaps[0]-Qgk)/150.),QeL=std::exp(-(gaps[1]-Qgk)/150.),
end=std::exp(-(gaps[2]-Qgk)/150.);Qaa ax=QaZ+QeL*.70710678,ay=end+QeL*.70710678,mag=std::Qaq(ax,ay);ax/=mag;ay/=mag;Qaa forward=(f.p[0].x-f.p[1].x)*ax+Qco*(f.p[0].y-f.p[1].y)*ay;Qav QaQ=forward>0.||(forward==0.&&!f.idx);
p.tx+=ax*115.;p.ty+=Qco*ay*115.;if(QaQ||!QcW(f,0)||std::Qaq(f.bvx,f.bvy)>100.)Qab;p.kx=std::Qam(QgL*ax+12.*ay);p.ky=std::Qam(Qco*(QgL*ay-12.*ax));}Qdq QdS(Qac QaB& f,QdK& p){if(!f.t){QdL=-1;QbE=-1;Qci=-1;Qes=-1;stalled=Qae;Qgt={};}
if(board(f,p,0))Qab;Qav me=QcW(f,0),Qhn=QcW(f,1);if((QcW(f,2)||QcW(f,3))&&!(me||Qhn))QdL=-1;int QgN=me?0:1;if(me&&Qhn)QgN=f.p[0].x<f.p[1].x?0:1;if((me||Qhn) && !(QcW(f,2)||QcW(f,3))) {Qai r=Qao::QaN(f);
Qao::QhA Qah;Qah.reserve(Qao::Qbr+2);Outlet QaM;Qai probe=[&](Qaa dx,Qaa dy,Qaa force){Qaa length=std::Qaq(dx,dy);if(length<1)Qab;int kx=int(std::Qam(dx*force/length)),ky=int(std::Qam(dy*force/length));int Qcq=Qao::QaD(f,kx,ky,Qah);
Qac int end=int(Qah.QdN())-1;if(end<1)Qab;int at[4];for(int j=0;j<4;++j)
at[j]=Qao::Qbl(Qah,r[j],j==QgN?6:std::max(1,f.p[j].cd));int a=at[0]<=at[1]?0:1,us=at[a],opp=std::min(at[2],at[3]);if(Qcq>0 && end<opp && end<=us) {Qaa v=40000.+std::min(12,opp-end)*210.-end*33.;for(Qac Qai& b:f.p) if(std::Qaq(f.bx+kx-b.x-b.vx,f.by+ky-b.y-b.vy)<455.)v-=12000.;
if(v>QaM.Qaw)QaM={v,kx,ky,a,end,Qaa(Qah.back().x),Qaa(Qah.back().y)};Qab;}int t=std::min({us,opp,end});if(t<1)Qab;Qai q=Qah[t];Qac int QhG=std::QaG(opp-us,-9,9);Qaa v=QhG*(QhG<0?680.:250.)+(us<opp?1900.:-1700.)+q.x*.7-24.*t;
if(q.x<9300.)v+=std::abs(q.y-4000.)*.30;QaS v-=std::abs(q.y-4000.)*.45;if(variant&4)v+=.32*q.x;if(a==QgN&&us>=6 && us<opp)v+=350.;for(Qac Qai& b:f.p) {Qaa d=std::Qaq(f.bx+kx-b.x-b.vx,f.by+ky-b.y-b.vy);if(d<455.)v-=(455.-d)*40.;
}if(Qcq<0&&end<=us+1)v-=25000.;if(v>QaM.Qaw)QaM={v,kx,ky,a,us,Qaa(q.x),Qaa(q.y)};};for(int y=3025;y<5000;y+=115){Qac Qaa dx=12075.-f.bx;probe(dx,y-f.by,800.);probe(dx,150.-f.by-(y-150.)/.8,800.);probe(dx,7850.-f.by+(7850.-y)/.8,800.);
}Qad Qaa tau=6.283185307179586;for(int d=0;d<40;++d) {Qac Qaa a=tau*d/40,dx=1000.*std::cos(a),dy=1000.*std::sin(a);for(int Qfp:{180,280,390,540,680,800})probe(dx,dy,Qfp);}if(QaM.Qaw>-1e11) {p.kx=QgN==0?QaM.kx:0;p.ky=QgN==0?QaM.ky:0;
QbE=QaM.Qbm^f.idx;QdL=f.t+std::QaG(QaM.time,3,22);Qer=QaM.x;target_y=QaM.y;}}if(f.t<=QdL && QbE==f.idx) {Qac Qai& b=f.p[0];int t=std::QaG(QdL-f.t,1,Qao::Qbr);p.tx=Qer-(Qao::geo.Qbz[t]-4.)*b.vx;
p.ty=target_y-(Qao::geo.Qbz[t]-4.)*b.vy;} QaS if(f.t<=QdL && f.bx>5500. && Qer>7000. && (variant&8)) {p.tx=std::QaG(Qer-1700.,4000.,9000.);p.ty=std::QaG(4000.+(4000.-target_y)*.5,2000.,6000.);}}};
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
QaW Qag {Qad int W = 12000, H = 8000, MID = 4000, QaI = 56, QbQ = 64;Qad Qaa PI = 3.14159265358979323846;Qaj V {Qaa x = 0.0, y = 0.0;V operator+(V o) Qac { Qab {x + o.x, y + o.y}; }V operator-(V o) Qac { Qab {x - o.x, y - o.y}; }
V operator*(Qaa k) Qac { Qab {x * k, y * k}; }Qaa sq() Qac { Qab x * x + y * y; }Qaa len() Qac { Qab std::sqrt(x * x + y * y); }V Qen() Qac {Qaa d = len();Qab d > 1e-6 ? V{x / d, y / d} : V{0.0, 0.0};}};Qax Qaa Qak(Qaa v, Qaa lo, Qaa hi) {
Qab v < lo ? lo : (v > hi ? hi : v);}Qaj QeV {int x = 0, y = 0;};Qaj Qbe {V pos{}, vel{};int cd = 0;};Qaj Qcx {int x = 0, y = 0, vx = 0, vy = 0;V pos() Qac { Qab {Qaa(x), Qaa(y)}; }};Qax QeV Qcy(int x, int y) {
QdJ QdJ d2 = 1LL * x * x + 1LL * y * y;if (d2 > 640000LL) {int d = int(std::sqrt(Qaa(d2)));if (d > 800) {x = x * 800 / d;y = y * 800 / d;}while (1LL * x * x + 1LL * y * y > 640000LL) {if (std::abs(x) >= std::abs(y)) x += (x > 0 ? -1 : 1);
QaS y += (y > 0 ? -1 : 1);}}Qab {x, y};}Qax QeV Qal(V d, int Qfp) {Qfp = std::QaG(Qfp, 0, 800);Qaa l = d.len();if (l < 1e-6 || Qfp <= 0) Qab {0, 0};int x = int(std::Qam(d.x / l * Qfp));int y = int(std::Qam(d.y / l * Qfp));
Qab Qcy(x, y);}Qax V Qaz(V f) {Qaa l = f.len();if (l > 40.0) f = f * (40.0 / l);int ax = int(std::Qam(f.x));int ay = int(std::Qam(f.y));while (ax * ax + ay * ay > 1600) {if (std::abs(ax) >= std::abs(ay)) ax += (ax > 0 ? -1 : 1);
QaS ay += (ay > 0 ? -1 : 1);}Qab {Qaa(ax), Qaa(ay)};}Qax V Qgw(V dir) {Qaa l = dir.len();if (l < 1e-6) Qab {0.0, 0.0};Qab Qaz(dir * (40.0 / l));}template <int A, int B>
Qax Qdq Qdu(Qcx& s, int c) {int pen = 212 - (A * s.x + B * s.y - c);if (pen <= 0) Qab;s.x += A * ((pen + 1) / 2);s.y += B * ((pen + 1) / 2);int dot = A * s.vx + B * s.vy;if (dot < 0) {s.vx -= 9 * dot * A / 10;s.vy -= 9 * dot * B / 10;
}}Qax int Qbo(Qcx& s) {if (s.y >= 3000 && s.y <= 5000) {if (s.x < 0) Qab -1;if (s.x > W) Qab 1;} QaS {if (s.x < 150) { s.x = 150; if (s.vx < 0) s.vx = -4 * s.vx / 5; }if (s.x > W - 150) { s.x = W - 150; if (s.vx > 0) s.vx = -4 * s.vx / 5; }
}if (s.y < 150) { s.y = 150; if (s.vy < 0) s.vy = -4 * s.vy / 5; }if (s.y > H - 150) { s.y = H - 150; if (s.vy > 0) s.vy = -4 * s.vy / 5; }if (s.x < 1220 || s.x > W - 1220) {Qdu<1, 1>(s, 1000);Qdu<-1, 1>(s, 1000 - W);Qdu<1, -1>(s, 1000 - H);
Qdu<-1, -1>(s, 1000 - W - H);}s.vx = s.vx * 97 / 100;s.vy = s.vy * 97 / 100;Qab 0;}Qax int Qcj(Qcx& s) {s.x += s.vx;s.y += s.vy;Qab Qbo(s);}Qaj QdU {QaC::Config cfg{};QaC::Wall walls[8]{};
int nwalls = 0;std::Qar<Qaa, QbQ + 1> Qfs{};std::Qar<Qaa, QbQ + 1> R_exact{};std::Qar<Qaa, QbQ + 1> Qdv{};std::Qar<Qaa, QbQ + 1> R_opp{};std::Qar<Qaa, QbQ + 1> travel_39{};std::Qar<Qaa, 4001> stop_v{};
std::Qar<Qaa, 45> QgO{};std::Qar<V, 360> heading{};std::Qar<V, 360> QcI{};QeV polar[801][360]{};QdU() {nwalls = QaC::make_walls(cfg, walls);for (int n = 1, v = 800, QcV = 0; n < int(QgO.QdN()); ++n, v = v * 97 / 100) {
QcV += v;QgO[n] = Qaa(QcV) * Qaa(QcV);}QdJ QdJ rv = 0, rp = 0;for (int t = 1; t <= QbQ; ++t) {Qfs[t] = 1.0 + 0.9 * Qfs[t - 1];travel_39[t] = travel_39[t - 1] + 39.0 * Qfs[t];rv += 40;rp += rv;rv = (rv * 9) / 10;R_exact[t] = Qaa(rp);
R_opp[t] = Qaa(rp) + 4.0;}
#if defined(FLY_INC_) && !defined(COLLECT_MOTORS)
{QaE mc{};Qaa x = 3000.0, y = 4000.0, vx = 0.0, vy = 0.0;Qdv[0] = 0.0;for (int t = 1; t <= QbQ; ++t) {QaB f{};f.p[0] = {x, y, vx, vy, 0};QdK p{x + 4.0 * vx + 2400.0, y + 4.0 * vy, 0, 0, 0};std::Qar<Qat, QaE::QdR> QhJ{};
mc.QfT(QbA(f, p), QhJ);Qai acc = Qds(QhJ, Qae);vx += acc[0];x += vx;vx = Qaa(int(vx * 9) / 10);Qdv[t] = (x - 3000.0) * 0.992;}}
#else
for (int t = 1; t <= QbQ; ++t) Qdv[t] = R_exact[t] * 0.978;
#endif
std::Qar<int, 420> stop_after{};for (int v0 = 1; v0 < 420; ++v0) {int v = v0, d = 0;while (v > 0) {int mv = std::max(0, v - 40);d += mv;v = (mv * 9) / 10;}stop_after[v0] = d;}std::Qar<int, 420> total_stop{};for (int vm = 1; vm < 420; ++vm) {
int vn = (vm * 9) / 10;total_stop[vm] = vm + stop_after[vn];}int cur_v = 0;for (int d = 0; d <= 4000; ++d) {while (cur_v + 1 < 400 && total_stop[cur_v + 1] <= d) ++cur_v;stop_v[d] = Qaa(cur_v);}for (int i = 0; i < 360; ++i) {heading[i] = {std::cos(i * PI / 180.0), std::sin(i * PI / 180.0)};
QcI[i] = Qaz(heading[i] * 40.0);for (int spd : {65, 135, 185, 205, 210, 230, 275, 315, 350, 400, 410, 420,
435, 458, 520, 535, 600, 625, 650, 665, 670, 712, 765, 800}) {polar[spd][i] = Qal(heading[i], spd);}}}};Qax Qac QdU& tab() {Qas Qac QdU Qfn{};Qab Qfn;}Qaj ProbeBatch {Qgs F4 = Qat __attribute__((vector_size(16)));
Qas F4 four(Qat Qaw) { Qab F4{Qaw,Qaw,Qaw,Qaw}; }Qac QaE& QcJ;std::Qar<Qat,fly::Qbj> QeS, base_rate;explicit ProbeBatch(Qac QaE& circuit): QcJ(circuit) {Qac Qai& p=fly::Qfl();for(int c=0;c<fly::Qbj;++c){
QeS[c]=p.bias[c]+0.56f*circuit.QeR[c];base_rate[c]=circuit.rate[c]+0.9f*(std::tanh(QeS[c])-circuit.rate[c]);}}Qas F4 activate(F4 x,Qat Qcc) {F4 new_rate{};for(int Qft=0;Qft<4;++Qft)
new_rate[Qft]=Qcc+0.9f*(std::tanh(x[Qft])-Qcc);Qab new_rate;}Qdq Qdw(Qac QaB& f,Qac std::Qar<V,24>& QfV,int QaH,int QdN,int QgF[4][2]) Qac {Qac Qai& p=fly::Qfl();Qac Qai& QgG=fly::QgG();F4 x[16]{},rate[fly::Qbj],curr[fly::Qbj]{},QhJ[80]{};
for(int Qft=0;Qft<4;++Qft){Qai Qay=QfV[std::min(QaH+Qft,QdN-1)];Qai sensors=QbA(f,QdK{Qay.x,Qay.y,0,0,0});for(int c=0;c<16;++c)x[c][Qft]=sensors[c];}for(int c=0;c<fly::Qbj;++c)rate[c]=four(base_rate[c]);
for(int c=0;c<8;++c)rate[c]=activate(four(QeS[c])+1.25f*x[c],QcJ.rate[c]);for(int i=0;i<fly::Qcu;++i){F4 QeW{};for(int c=0;c<16;++c)QeW+=x[c]*p.QfR[i][c];int j=p.QgH[i];rate[j]=activate(four(QeS[j])+1.5f*QeW,QcJ.rate[j]);
}for(int c=0;c<fly::Qbj;++c){Qac F4 r=rate[c];for(int e=QgG.QeJ[c];e<QgG.QeJ[c+1];++e){Qac Qai edge=QgG.QdQ[e];curr[edge.Qay]+=r*Qat(edge.QcH);}}for(int c=0;c<fly::Qbj;++c){F4 v=curr[c]*p.gain[c];if(c<16)QhJ[c]=v;
QaS QhJ[16+(c-16)/8]+=0.125f*v;QhJ[78]+=v/Qat(fly::Qbj);F4 absolute;for(int Qft=0;Qft<4;++Qft)absolute[Qft]=std::abs(v[Qft]);QhJ[79]+=absolute/Qat(fly::Qbj);}Qgs QaW Qdr;Qac Qat* w=weights().data();Qac Qat* matrix=w+2*QcU;
Qac Qat* bias=matrix+QbP*QcU;Qac Qat* head=bias+QbP;for(int i=0;i<QcU;++i)QhJ[i]=(QhJ[i]-w[i])*w[QcU+i];F4 ax=four(head[2*QbP]),ay=four(head[2*QbP+1]);for(int j=0;j<QbP;++j){F4 h=four(bias[j]);for(int i=0;i<QcU;++i)h+=QhJ[i]*matrix[j*QcU+i];
for(int Qft=0;Qft<4;++Qft)h[Qft]=std::max(0.0f,h[Qft]);ax+=h*head[j];ay+=h*head[QbP+j];}for(int Qft=0;Qft<4;++Qft){QgF[Qft][0]=int(std::Qam(40.f*std::QaG(ax[Qft],-1.f,1.f)));QgF[Qft][1]=int(std::Qam(40.f*std::QaG(ay[Qft],-1.f,1.f)));
}}};Qaj QbR {
#if defined(FLY_INC_) && !defined(COLLECT_MOTORS)
QaE QcJ{};int QeM = -999;Qdq sync(Qac QaB& f) {if (f.t == 0) {QcJ.QhB();QeM = -1;} QaS if (f.t != QeM + 1) {QcJ.QhB();QdK warm{f.p[0].x + 5.0 * f.p[0].vx, f.p[0].y + 5.0 * f.p[0].vy, 0, 0, 0};std::Qar<Qat, QaE::QdR> QhJ{};
QcJ.QfT(QbA(f, warm), QhJ);}}std::Qar<int, 2> probe(Qac QaB& f, Qaa tx, Qaa ty) Qac {QaE tmp = QcJ;QdK p{tx, ty, 0, 0, 0};std::Qar<Qat, QaE::QdR> QhJ{};tmp.QfT(QbA(f, p), QhJ);
Qab Qds(QhJ, Qae);}Qdq QhC(Qac QaB& f, V QbM, QdK& out) {sync(f);Qac Qai& me = f.p[0];Qaa mag = QbM.len();if (mag > 40.0) {QbM = QbM * (40.0 / mag);mag = 40.0;}Qaa bx = me.x + 4.0 * me.vx;Qaa by = me.y + 4.0 * me.vy;
Qaa best_tx = bx, best_ty = by, best_err = 1e18;Qac ProbeBatch batch(QcJ);std::Qar<V,24> QfV{};int used=0;Qai test=[&](Qaa tx,Qaa ty){QfV[used++]={tx,ty};};Qai evaluate=[&](){for(int QaH=0;QaH<used;QaH+=4){int Qhp[4][2];
batch.Qdw(f,QfV,QaH,used,Qhp);for(int j=0;j<4 && QaH+j<used;++j){Qaa dx=Qhp[j][0]-QbM.x,dy=Qhp[j][1]-QbM.y;Qaa err=dx*dx+dy*dy;if(err<best_err){best_err=err;best_tx=QfV[QaH+j].x;best_ty=QfV[QaH+j].y;
}}}used=0;};if (mag < 1.0) {test(bx, by);for (Qaa k : {0.0, 2.0, 3.5, 5.5}) test(me.x + k * me.vx, me.y + k * me.vy);for (int a = 0; a < 8; ++a) {Qaa ang = a * PI / 4.0;test(bx + 48.0 * std::cos(ang), by + 48.0 * std::sin(ang));}} QaS if (mag >= 38.0) {
Qaa ang0 = std::QgK(QbM.y, QbM.x);for (Qaa QcV : {1850.0, 2600.0}) {for (int da = -2; da <= 2; ++da) {Qaa ang = ang0 + da * 0.085;test(bx + QcV * std::cos(ang), by + QcV * std::sin(ang));}}} QaS {Qaa ang0 = std::QgK(QbM.y, QbM.x);
for (Qaa r : {mag * 1.8, mag * 3.75, mag * 6.5, mag * 11.5, mag * 18.5, mag * 28.0}) {for (int da = -1; da <= 1; ++da) {Qaa ang = ang0 + da * 0.095;test(bx + r * std::cos(ang), by + r * std::sin(ang));}}}evaluate();if (best_err > 2.0) {
Qaa rx = best_tx - bx, ry = best_ty - by;Qaa r = std::Qaq(rx, ry);if (r > 18.0) {Qaa ang = std::QgK(ry, rx);for (Qaa dr : {0.78, 1.0, 1.28}) {for (Qaa da : {-0.045, 0.045}) {test(bx + (r * dr) * std::cos(ang + da),
by + (r * dr) * std::sin(ang + da));}}}}evaluate();out.tx = best_tx;out.ty = best_ty;std::Qar<Qat, QaE::QdR> QhJ{};QcJ.QfT(QbA(f, out), QhJ);QeM = f.t;}
#else
Qdq QhC(Qac QaB& f, V QbM, QdK& out) {Qac Qai& me = f.p[0];Qaa mag = QbM.len();if (mag > 40.0) {QbM = QbM * (40.0 / mag);mag = 40.0;}Qaa QfQ = (mag >= 38.5) ? (2400.0 / mag) : 3.75;out.tx = me.x + 4.0 * me.vx + QbM.x * QfQ;
out.ty = me.y + 4.0 * me.vy + QbM.y * QfQ;}
#endif
};Qax V QaP(Qac Qbe& p, V Qay) {Qac Qai& T = tab();V e = Qay - p.pos;Qaa d = e.len();V next_e = Qay - (p.pos + p.vel);Qaa next_d = next_e.len();if (d < 8.0 && p.vel.len() <= 40.0) Qab Qaz(next_e);
if (next_d <= 40.0 && d < 65.0) Qab Qaz(next_e);if (d < 1.0) Qab Qaz(p.vel * -1.0);int di = int(Qak(d, 0.0, 4000.0));Qaa v_des = (d > 4000.0) ? 391.0 : T.stop_v[di];if (d > 1400.0) v_des = 400.0;Qab Qaz(e * (v_des / d) - p.vel);
}Qax V Qap(Qac Qbe& p, V Qay, int steps) {if (steps <= 0) Qab Qgw(Qay - p.pos);QdJ QdJ x = std::Qcz(p.pos.x), y = std::Qcz(p.pos.y);QdJ QdJ vx = std::Qcz(p.vel.x), vy = std::Qcz(p.vel.y);
int n = std::min(steps, QbQ);for (int k = 0; k < n; ++k) {x += vx;y += vy;vx = (vx * 9) / 10;vy = (vy * 9) / 10;}V err{Qay.x - Qaa(x), Qay.y - Qaa(y)};Qab (steps == 1) ? Qaz(err) : Qgw(err);}Qax Qdq Qcd(V& q, Qaa Qch = 305.0) {
q.x = Qak(q.x, Qch, W - Qch);q.y = Qak(q.y, Qch, H - Qch);Qaa c = 1000.0 + Qch * 1.42;if (q.x + q.y < c) { Qaa s = 0.5 * (c - (q.x + q.y)); q.x += s; q.y += s; }if ((W - q.x) + q.y < c) { Qaa s = 0.5 * (c - ((W - q.x) + q.y)); q.x -= s; q.y += s; }
if (q.x + (H - q.y) < c) { Qaa s = 0.5 * (c - (q.x + (H - q.y))); q.x += s; q.y -= s; }if ((W - q.x) + (H - q.y) < c) { Qaa s = 0.5 * (c - ((W - q.x) + (H - q.y))); q.x -= s; q.y -= s; }}Qax Qdq QeG(Qac Qbe& p, int max_steps, std::Qar<V, QbQ + 1>& out) {
Qac Qai& T = tab();QaC::i64 x = std::Qcz(p.pos.x), y = std::Qcz(p.pos.y);QaC::i64 vx = std::Qcz(p.vel.x), vy = std::Qcz(p.vel.y);out[0] = {Qaa(x), Qaa(y)};for (int k = 1; k <= max_steps; ++k) {x += vx;y += vy;
if (x < 1310 || x > W - 1310 || y < 1310 || y > H - 1310) {QaC::wall_collide(T.walls, T.nwalls, 3000, 5000, Qae, 300, 0, 1, x, y, vx, vy);}vx = QaC::tdiv(vx * 9, 10);vy = QaC::tdiv(vy * 9, 10);out[k] = {Qaa(x), Qaa(y)};}}Qaj QgP {
std::Qar<Qcx, QaI + 1> Qbd{};int end = QaI;int Qcq = 0;int bounces = 0;Qdq Qdw(Qcx b, int max_k = QaI) {Qbd[0] = b;end = max_k;Qcq = 0;bounces = 0;for (int k = 1; k <= max_k; ++k) {int bvx_prev = b.vx, bvy_prev = b.vy;
Qcq = Qcj(b);if (!Qcq && (std::abs(b.vx) > std::abs(bvx_prev) || std::abs(b.vy) > std::abs(bvy_prev) ||
(b.vx * bvx_prev < 0) || (b.vy * bvy_prev < 0))) {++bounces;}Qbd[k] = b;if (Qcq) {end = k;Qho;}}}};Qaj QdV {int t = QaI + 12;int t_touch = QaI + 12;V Qbu{};V touch_pt{};Qaa gap = 1e9;int aim = QaI;};QaW Qbv {
Qaj BodyI {int x = 0, y = 0, vx = 0, vy = 0;};Qax Qdq shorten_vec(int& x, int& y, int m) {QdJ QdJ d2 = 1LL * x * x + 1LL * y * y;if (d2 <= 1LL * m * m) Qab;int d = int(std::sqrt(Qaa(d2)));x = x * m / d;y = y * m / d;}Qax Qdq wall_body(BodyI& b) {
if (b.x < 300) { b.x = 300; if (b.vx < 0) b.vx = 0; }if (b.x > W - 300) { b.x = W - 300; if (b.vx > 0) b.vx = 0; }if (b.y < 300) { b.y = 300; if (b.vy < 0) b.vy = 0; }if (b.y > H - 300) { b.y = H - 300; if (b.vy > 0) b.vy = 0; }if (b.x < 1430 || b.x > W - 1430) {
Qai QeL = [&](int a, int c_sign, int c) {int pen = 424 - (a * b.x + c_sign * b.y - c);if (pen <= 0) Qab;b.x += a * ((pen + 1) / 2);b.y += c_sign * ((pen + 1) / 2);int dot = a * b.vx + c_sign * b.vy;if (dot < 0) {b.vx -= dot * a / 2;b.vy -= dot * c_sign / 2;
}};QeL(1, 1, 1000);QeL(-1, 1, 1000 - W);QeL(1, -1, 1000 - H);QeL(-1, -1, 1000 - W - H);}}Qax Qdq resolve_bodies(Qac BodyI QeX[4], BodyI z[4]) {int px[4]{}, py[4]{}, dvx[4]{}, dvy[4]{};for (int i = 0; i < 4; ++i) {for (int j = i + 1; j < 4; ++j) {
QdJ QdJ dx = QeX[j].x - QeX[i].x, dy = QeX[j].y - QeX[i].y;QdJ QdJ d2 = dx * dx + dy * dy;if (d2 >= 360000LL) Qan;if (d2 == 0) {dx = (i < 2 && j >= 2) ? 1 : 0;dy = (dx == 0) ? 1 : 0;d2 = 1;}QdJ QdJ d = int(std::sqrt(Qaa(d2)));
QdJ QdJ pen = 600 - d;QdJ QdJ ox = (pen * dx) / (2 * d), oy = (pen * dy) / (2 * d);px[i] -= int(ox); py[i] -= int(oy);px[j] += int(ox); py[j] += int(oy);QdJ QdJ rvx = QeX[j].vx - QeX[i].vx, rvy = QeX[j].vy - QeX[i].vy;QdJ QdJ dot = rvx * dx + rvy * dy;
if (dot < 0) {QdJ QdJ jx = (3 * dot * dx) / (4 * d2), jy = (3 * dot * dy) / (4 * d2);dvx[i] += int(jx); dvy[i] += int(jy);dvx[j] -= int(jx); dvy[j] -= int(jy);}}}for (int i = 0; i < 4; ++i) {z[i] = {QeX[i].x + px[i], QeX[i].y + py[i], QeX[i].vx + dvx[i], QeX[i].vy + dvy[i]};
wall_body(z[i]);}}Qax Qdq push_ball(Qcx& b, Qac Qcx& Qht, Qac BodyI& body) {QdJ QdJ dx = Qht.x - body.x, dy = Qht.y - body.y;QdJ QdJ d2 = dx * dx + dy * dy;if (d2 >= 202500LL) Qab;if (!d2) { dy = 1; d2 = 1; }QdJ QdJ d = int(std::sqrt(Qaa(d2)));
QdJ QdJ pen = 451 - d;b.x += int(pen * dx / d);b.y += int(pen * dy / d);QdJ QdJ dot = (Qht.vx - body.vx) * dx + (Qht.vy - body.vy) * dy;if (dot < 0) {b.vx -= int(3 * dot * dx / (2 * d2));b.vy -= int(3 * dot * dy / (2 * d2));}}Qax Qaa QaL(Qaa x) {
x = Qak(0.5 + 0.5 * x, 0.0, 1.0);Qab x * x * (3.0 - 2.0 * x);}Qaj QeY {QeV k{};Qaa QfO = -1e9, QdM = -1e9, safe = 0.0;int Qbm = -1, at = QaI;V Qbu{};};Qaj QdW {QeV QdO{};Qaa Qaw = -1e9;V run{};int Qbm = -1, delay = 0;
V QdX{};int Qce = 0;};Qaj ContestOut {QeV QdO{}, net{};V run{};Qav both = Qae;};Qaj Qet {QaC::QhH game{};int QdY = -1, at = 0;Qaa Qhu = 0.0;std::Qar<V, 4> accel{};};Qaj FirstFrameSlot {
int key = -1;BodyI bodies[4]{};};Qaj Engine {Qbe p[4]{};V QaF[4]{};V Qgl[2]{};Qav QbJ[2]{Qae, Qae};V QaX[4][QaI + 1]{};V Qba[4][QaI + 1]{};Qcx Qbi{};int QhI = 0, QbF = 1200, Qbt = 0, against = 0;
Qav Qca = Qae, Qfu = Qae;Qaa QeZ = 0.0, urgency = 0.0;int Qbb = 0;std::Qar<FirstFrameSlot, 128> frame_cache{};Qdq clear_cache() {for (Qai& s : frame_cache) s.key = -1;}Qaa QfW(int t) Qac {Qab tab().Qdv[std::QaG(t, 0, QbQ)];
}Qaa Qcv(int t) Qac {Qab tab().R_opp[std::QaG(t, 0, QbQ)];}Qdq Qfv() {clear_cache();Qac Qai& T = tab();for (int i = 0; i < 4; ++i) {for (int t = 0; t <= QaI; ++t) {V c = p[i].pos + p[i].vel * T.Qfs[t];
V nxt = c + QaF[i] * (0.75 * T.Qfs[t]);Qba[i][t] = {Qak(nxt.x, 300.0, W - 300.0), Qak(nxt.y, 300.0, H - 300.0)};QaX[i][t] = {Qak(c.x, 300.0, W - 300.0), Qak(c.y, 300.0, H - 300.0)};}}}Qaa gap(int i, int t, V q, int lag = 0) Qac {
int s = std::max(0, t - lag);Qaa tr = (i < 2) ? QfW(s) : Qcv(s);Qab (q - QaX[i][t]).len() - tr - 500.0;}Qaa Qfw(int i, int t, V q, Qav body_block) Qac {Qaa reach_r = body_block ? 450.0 : 500.0;Qaa d1 = (q - Qba[i][t]).len() - Qcv(std::max(0, t - 1)) - reach_r;
Qaa d0 = (q - QaX[i][t]).len() - Qcv(t) - reach_r;Qab 0.62 * d1 + 0.38 * d0;}QdV Qbw(Qac QgP& Qah, int i, int cd) Qac {QdV QaM{QaI + 12, QaI + 12, Qah.Qbd[Qah.end].pos(), Qah.Qbd[Qah.end].pos(), 1e9, Qah.end};
for (int t = 0; t <= Qah.end; ++t) {V q = Qah.Qbd[t].pos();Qaa d_body = (q - QaX[i][t]).len() - ((i < 2) ? QfW(t) : Qcv(t)) - 450.0;if (QaM.t_touch > QaI && d_body <= 0.0) {QaM.t_touch = t;QaM.touch_pt = q;
}Qaa d = gap(i, t, q);if (t >= cd && d <= 0.0) {QaM.t = t;QaM.Qbu = q;QaM.gap = d;QaM.aim = t;if (QaM.t_touch > t) { QaM.t_touch = t; QaM.touch_pt = q; }Qab QaM;}if (d < QaM.gap) {QaM.Qbu = q;QaM.gap = d;QaM.aim = t;}}
Qab QaM;}Qdq first_touch(Qcx& b, int Qaf, V own_a) {int ix = std::QaG(int(std::Qam(own_a.x)), -40, 40);int iy = std::QaG(int(std::Qam(own_a.y)), -40, 40);int key = ((Qaf & 3) << 14) | ((ix + 40) << 7) | (iy + 40);Qai& QhF = frame_cache[QbI(key * 2654435761u) & 127u];
if (QhF.key != key) {BodyI QeX[4];for (int i = 0; i < 4; ++i) {int ax = (i == Qaf) ? ix : int(std::Qam(QaF[i].x));int ay = (i == Qaf) ? iy : int(std::Qam(QaF[i].y));shorten_vec(ax, ay, 40);int vx = int(std::Qam(p[i].vel.x)) + ax;
int vy = int(std::Qam(p[i].vel.y)) + ay;QeX[i] = {int(std::Qam(p[i].pos.x)) + vx, int(std::Qam(p[i].pos.y)) + vy, vx, vy};}resolve_bodies(QeX, QhF.bodies);QhF.key = key;}Qcx Qht = b;for (Qac Qai& body : QhF.bodies) push_ball(b, Qht, body);
}Qdq Qcf(QgP& Qah, Qcx b, int Qaf, V run) {Qah.end = QaI;Qah.Qcq = 0;Qah.Qbd[0] = b;for (int t = 1; t <= QaI; ++t) {b.x += b.vx;b.y += b.vy;if (t == 1) first_touch(b, Qaf, run);Qah.Qcq = Qbo(b);
Qah.Qbd[t] = b;if (Qah.Qcq) {Qah.end = t;Qab;}}}V QbS(int i, QeV k) Qac {Qab Qaz(Qbi.pos() + V{Qaa(k.x), Qaa(k.y)} * 4.0 - p[i].pos - p[i].vel * 3.6);}Qaa Qfx(V q, int rem) Qac {if (!Qfu) Qab 0.0;
if (rem <= 0) Qab 0.85;Qaa dx = std::max(0.0, Qaa(W) - q.x);Qaa dy = std::max(0.0, std::abs(q.y - MID) - 960.0);Qaa d2 = dx * dx + dy * dy;Qac Qai& fsq = tab().QgO;int n = std::min(rem, int(fsq.QdN()) - 1);if (d2 <= fsq[std::max(1, n - 2)]) Qab 0.0;
if (d2 > fsq[n]) Qab 0.72;Qab 0.24;}Qaa Qdx(V q) Qac {Qaa x = Qak(q.x / Qaa(W), 0.0, 1.0);Qaa back = 1.0 - x;Qaa Qhv = 1.0 - std::min(1.0, std::abs(q.y - MID) / 3600.0);Qaa exposed = (std::min(p[0].pos.x, p[1].pos.x) > 5600.0) ? 0.16 : 0.0;
Qab 0.14 * x - 0.34 - 0.31 * back * back - 0.08 * Qhv * back - exposed;}Qaa Qfa(V q, int QdY, int t) Qac {Qaa x = q.x / Qaa(W);Qaa y_pen = std::abs(q.y - MID) / 4000.0;Qaa QfO = 0.28 + 0.36 * x - 0.055 * y_pen - Qfx(q, QbF - t);
Qaa QgQ = -500.0;for (int gy : {3120, 4000, 4880}) {V g{Qaa(W + 120), Qaa(gy)};V dir = (g - q).Qen();Qaa len = (g - q).len();Qaa clear = 2500.0;for (int e = 2; e < 4; ++e) {V ec = Qba[e][std::min(t, QaI)];V rel = ec - q;
Qaa QfU = rel.x * dir.x + rel.y * dir.y;if (QfU < -300.0 || QfU > len + 200.0) Qan;Qaa perp = std::abs(rel.x * dir.y - rel.y * dir.x) - 0.22 * std::max(0.0, QfU);clear = std::min(clear, perp);}QgQ = std::max(QgQ, clear);
}if (q.x > 5200.0) QfO += 0.22 * QaL((QgQ - 380.0) / 850.0);(Qdq)QdY;Qab QfO;}Qaa Qfb(int Qaf, QeV k, V run, Qav QbT = Qae) {QgP Qah;Qcx b = Qbi;b.vx = k.x;b.vy = k.y;Qcf(Qah, b, Qaf, run);
Qab QdG(Qah,Qaf,QbT);}Qaa QdG(Qac QgP& Qah,int Qaf,Qav QbT) {if (Qah.Qcq != 1) Qab -1e9;if (Qfu && Qah.end > QbF) Qab -0.5;Qaa QdZ = 1e9, Qfc = 1e9;
Qaa mate_min = 1e9;int Qhn = Qaf ^ 1;for (int t = 1; t <= Qah.end; ++t) {V q = Qah.Qbd[t].pos();if (t <= 8) {Qaa dm = (q - QaX[Qhn][t]).len() - (t == 1 ? 0.0 : 120.0);mate_min = std::min(mate_min, dm);}Qav cross = (t == Qah.end);
if (cross && (q.x >= W + 115.0 || (q.y >= 3115.0 && q.y <= 4885.0))) Qan;Qaa cross_rad = 345.0;for (int e = 2; e < 4; ++e) {Qaa c_blend = cross
? ((q - Qba[e][t]).len() - Qcv(std::max(0, t - 1)) - cross_rad)
: Qfw(e, t, q, Qae);Qaa r_raw = (q - QaX[e][t]).len() - Qcv(t) - (cross ? cross_rad : 500.0);QdZ = std::min(QdZ, c_blend);Qfc = std::min(Qfc, r_raw);}}if (mate_min < 435.0) Qab -0.4;if (QbT) {
if (Qfc <= 14.0 || QdZ <= 14.0) Qab -1e9;Qab 1.22 + 0.00025 * std::min(Qfc, 600.0) - 0.0045 * Qah.end;}Qaa eff = 0.65 * QdZ + 0.35 * Qfc;Qav empty_our_net = std::min(p[0].pos.x, p[1].pos.x) > 5800.0;if (empty_our_net && eff < -15.0) eff -= 140.0;
Qaa p_goal = QaL((eff + 55.0) / 235.0);if (Qfc > 12.0 && QdZ > 8.0) p_goal = std::max(p_goal, 0.965 + 0.03 * QaL(Qfc / 180.0));V stop_pt = Qah.Qbd[std::min(Qah.end, 6)].pos();Qaa val = p_goal * (1.16 - 0.0042 * Qah.end) + (1.0 - p_goal) * Qdx(stop_pt);
Qab val;}QdW shooting_options(int Qaf) {QdW QaM;V default_run = Qgw(V{Qaa(W - Qbi.x), Qaa(MID - Qbi.y)});Qai Qeu = [&](QeV k, Qav strict_only = Qae) {if (!k.x && !k.y) Qab;V r = QbS(Qaf, k);Qaa v = Qfb(Qaf, k, r, strict_only);
if (v > QaM.Qaw) QaM = {k, v, r};};int y_step = Qca ? 26 : 68;for (int y = 3016; y <= 4984; y += y_step) {for (int spd : {800, 765, 712, 644}) {if (Qca && spd < 765) Qan;Qeu(Qal({Qaa(W + 65 - Qbi.x), Qaa(y - Qbi.y)}, spd));
if (spd >= 712) {Qeu(Qal({Qaa(W + 65 - Qbi.x), 150.0 - Qbi.y - (y - 150.0) / 0.8}, spd));Qeu(Qal({Qaa(W + 65 - Qbi.x), 7850.0 - Qbi.y + (7850.0 - y) / 0.8}, spd));}}}if (Qbi.x > 6600) {for (Qaa post_y : {3000.0, 5000.0}) {
Qaa base_ang = std::QgK(post_y - Qbi.y, Qaa(W - Qbi.x)) * 180.0 / PI;for (int da = -8; da <= 8; ++da) {Qaa rad = (base_ang + da * 1.0) * PI / 180.0;Qeu(Qal({std::cos(rad), std::sin(rad)}, 800), QaO);}}for (Qaa cy : {600.0, 7400.0}) {
Qaa c_ang = std::QgK(cy - Qbi.y, Qaa(11400 - Qbi.x)) * 180.0 / PI;for (int da = -7; da <= 7; ++da) {Qaa rad = (c_ang + da * 2.0) * PI / 180.0;Qeu(Qal({std::cos(rad), std::sin(rad)}, 800), QaO);}}}if (QaM.Qaw > 0.35 && (QaM.QdO.x || QaM.QdO.y)) {
Qaa ang0 = std::QgK(Qaa(QaM.QdO.y), Qaa(QaM.QdO.x));int mag0 = std::QaG(int(std::Qam(std::Qaq(QaM.QdO.x, QaM.QdO.y))), 620, 800);Qaa step_rad = (Qca ? 0.25 : 0.40) * PI / 180.0;for (int d = -5; d <= 5; ++d) {
if (d == 0) Qan;Qaa a = ang0 + d * step_rad;Qeu(Qal({std::cos(a), std::sin(a)}, mag0));}}(Qdq)default_run;Qab QaM;}QdW run_out_clock(int Qaf) {QdW QaM;if (Qbt <= against || QbF > 36) Qab QaM;
Qac Qai& T = tab();for (int a = 0; a < 360; a += 6) {QeV k = T.polar[800][a];QgP Qah;Qcx b = Qbi; b.vx = k.x; b.vy = k.y;Qcf(Qah, b, Qaf, QbS(Qaf, k));if (Qah.Qcq == -1) Qan;if (Qah.Qcq == 1 && Qah.end <= QbF) {
Qaa v = Qfb(Qaf, k, QbS(Qaf, k));if (v > 1.05 && v + 0.4 > QaM.Qaw) QaM = {k, v + 0.4, QbS(Qaf, k)};Qan;}int opp_t = QaI + 5;for (int e = 2; e < 4; ++e) opp_t = std::min(opp_t, Qbw(Qah, e, p[e].cd).t);
V q = Qah.Qbd[std::min(opp_t, Qah.end)].pos();int QgR = QbF - opp_t;if (QgR <= 1 || (QgR < 28 && Qfx(V{W - q.x, q.y}, QgR) > 0.65)) {Qaa v = 1.45 + 0.00002 * q.x + 0.01 * std::min(opp_t, 40);if (v > QaM.Qaw) QaM = {k, v, QbS(Qaf, k)};
}}Qab QaM;}int QbU(Qac QgP& Qah,int player,int Qgx) Qac {Qac Qai& T=tab();Qac Qai& QaT=player<2?T.Qdv:T.R_opp;for(int t=Qgx;t<=Qah.end;++t){V QeW=Qah.Qbd[t].pos()-QaX[player][t];Qaa r=QaT[t]+500.;
if(QeW.sq()<=r*r)Qab t;}Qab QaI+12;}Qaa QfX(QeV k, int Qaf, QeY& off) {off.k = k;off.QdM = -1e9;off.Qbm = -1;off.safe = 0.0;V run = QbS(Qaf, k);QgP Qah;Qcx b = Qbi; b.vx = k.x; b.vy = k.y;Qcf(Qah, b, Qaf, run);
if (Qah.Qcq == 1) {off.QdM = QdG(Qah,Qaf,Qae);off.QfO = off.QdM;Qab off.QfO;}int Qfd=Qaf^1;int t0=QbU(Qah,Qaf,6);int t1=QbU(Qah,Qfd,std::max(1,p[Qfd].cd));int Qhw=t0<t1?Qaf:Qfd;
QdV us{};us.t=std::min(t0,t1);if(us.t<=Qah.end){us.Qbu=Qah.Qbd[us.t].pos();if(t0==t1 && gap(Qaf,t0,us.Qbu)<gap(Qfd,t1,us.Qbu))Qhw=Qaf;}QaS{Qai a=Qbw(Qah,Qaf,6);Qai b1=Qbw(Qah,Qfd,std::max(1,p[Qfd].cd));
Qhw=a.gap<b1.gap?Qaf:Qfd;us=Qhw==Qaf?a:b1;}int e0=QbU(Qah,2,std::max(1,p[2].cd));int e1=QbU(Qah,3,std::max(1,p[3].cd));int them_t = std::min(e0, e1);if (Qah.Qcq == -1) {if (us.t < Qah.end - 1 && us.t + 2 < them_t) {
off.QfO = Qdx(us.Qbu) - 0.35;} QaS {off.QfO = -1.85;}Qab off.QfO;}int Qhn = Qaf ^ 1;Qaa body_pen = 0.0;if (p[Qhn].cd > 1) {for (int t = 1; t <= std::min(3, Qah.end); ++t) {Qaa dm = (Qah.Qbd[t].pos() - QaX[Qhn][t]).len();
if (dm < 465.0) body_pen += 0.28 * (465.0 - dm) / 465.0;}}if (us.t > QaI && them_t > QaI) {V end_q = Qah.Qbd[Qah.end].pos();off.QfO = 0.45 * Qfa(end_q, Qhw, Qah.end) - body_pen;Qab off.QfO;}Qaa Qch = Qaa(std::min(them_t, QaI + 4) - std::min(us.t, QaI + 4));
if (us.t <= Qah.end) {Qaa eg = std::min(Qfw(2, us.t, us.Qbu, Qae), Qfw(3, us.t, us.Qbu, Qae));Qch = 0.65 * Qch + 0.35 * Qak(eg / 190.0, -6.0, 8.0);}Qaa p_safe = QaL((Qch - 0.75) / 3.4);off.safe = p_safe;
if (us.t <= QaI && p_safe > 0.25) {off.Qbm = Qhw;off.at = us.t;off.Qbu = us.Qbu;}V lose_q = Qah.Qbd[std::min(them_t, Qah.end)].pos();Qaa v_own = Qfa(us.Qbu, Qhw, std::min(us.t, QaI));if (Qca) {if (us.Qbu.x < 5200.0) v_own -= 0.14;
QaS if (us.Qbu.x > 6600.0 && p_safe > 0.58) v_own += 0.08;}Qaa val = p_safe * v_own + (1.0 - p_safe) * Qdx(lose_q)
- 0.0038 * std::min(us.t, them_t) + 0.008 * Qak(Qch, -8.0, 8.0) - body_pen;off.QfO = val;Qab val;}QaC::QhH snapshot() Qac {QaC::QhH g{};g.t = QhI;g.last_kick_t = QhI;g.Qbt[0] = Qbt;g.Qbt[1] = against;g.bx = Qbi.x; g.by = Qbi.y; g.bvx = Qbi.vx; g.bvy = Qbi.vy;
for (int i = 0; i < 4; ++i) {g.px[i] = std::Qcz(p[i].pos.x);g.py[i] = std::Qcz(p[i].pos.y);g.pvx[i] = std::Qcz(p[i].vel.x);g.pvy[i] = std::Qcz(p[i].vel.y);g.cd[i] = p[i].cd;}Qab g;}Qas Qbe QaJ(Qac QaC::QhH& g, int i) {
Qab {{Qaa(g.px[i]), Qaa(g.py[i])}, {Qaa(g.pvx[i]), Qaa(g.pvy[i])}, int(g.cd[i])};}int Qfy(QaC::QhH& g, Qac QaC::Qgm act[4]) {++Qbb;int s0 = int(g.Qbt[0]), s1 = int(g.Qbt[1]);QaC::Qgm sim_act[4];
for (int i = 0; i < 4; ++i) sim_act[i] = act[i];g.QfT(sim_act);if (g.Qbt[0] > s0) Qab 0;if (g.Qbt[1] > s1) Qab 1;Qab -1;}Qdq install(Qac QaC::QhH& g, Qac std::Qar<V, 4>& acc) {Qbi = {int(g.bx), int(g.by), int(g.bvx), int(g.bvy)};
for (int i = 0; i < 4; ++i) {p[i] = QaJ(g, i);QaF[i] = acc[i];}Qfv();}Qaa Qea(Qac QaC::QhH& g, int who) Qac {Qac Qai& T = tab();Qbe pl[4];for (int i = 0; i < 4; ++i) pl[i] = QaJ(g, i);
Qcx b0{int(g.bx), int(g.by), int(g.bvx), int(g.bvy)};if (b0.x < 3400) Qab 0.0;Qaa QaM = 0.0;Qai aim = [&](Qaa ty) {QeV k = Qal({Qaa(W + 65 - b0.x), ty - Qaa(b0.y)}, 800);Qcx s = b0; s.vx = k.x; s.vy = k.y;Qaa min_c = 1e9;
for (int t = 1; t <= 32; ++t) {int Qcq = Qcj(s);V q = s.pos();Qav can_block = (Qcq != 1) || (q.x < W + 115.0 && (q.y < 3115.0 || q.y > 4885.0));if (can_block) {Qaa r_blk = (Qcq == 1) ? 345.0 : 500.0;for (int e = 2; e < 4; ++e) {
V ec = pl[e].pos + pl[e].vel * T.Qfs[t];ec.x = Qak(ec.x, 300.0, W - 300.0);ec.y = Qak(ec.y, 300.0, H - 300.0);Qaa c = (q - ec).len() - T.R_opp[t] - r_blk;min_c = std::min(min_c, c);}}if (Qcq != 0) {if (Qcq == 1) {Qaa pg = QaL((min_c + 45.0) / 225.0);
QaM = std::max(QaM, pg * (1.14 - 0.004 * t));}Qab;}}};for (int y = 3060; y <= 4940; y += 188) {aim(Qaa(y));aim(150.0 - (y - 150.0) / 0.8);aim(7850.0 + (7850.0 - y) / 0.8);}(Qdq)who;Qab QaM;}Qaa Qeb(Qac QeY& off, int Qaf, Qac QaC::QhH& QcA,
Qet* Qec = nullptr, Qav QdH = Qae) {if (Qec) Qec->QdY = -1;if (off.Qbm < 0) Qab off.QfO;Qac Qai& T = tab();QaC::QhH g = QcA;int Qbr = std::min(28, off.at + 4);int recv = off.Qbm;
V run0 = QbS(Qaf, off.k);for (int QfT = 0; QfT < Qbr; ++QfT) {QaC::Qgm act[4]{};V bpos{Qaa(g.bx), Qaa(g.by)};int opp_chaser = 2;{Qbe z2 = QaJ(g, 2), z3 = QaJ(g, 3);Qaa d2 = (z2.pos + z2.vel * 3.5 - off.Qbu).sq();
Qaa d3 = (z3.pos + z3.vel * 3.5 - off.Qbu).sq();opp_chaser = (d2 <= d3) ? 2 : 3;}std::Qar<V, 4> applied{};for (int i = 0; i < 4; ++i) {Qbe z = QaJ(g, i);V a{};if (QfT == 0 && i == Qaf) {a = run0;act[i].kx = off.k.x;act[i].ky = off.k.y;
} QaS if (i == recv) {int rem_t = std::max(1, off.at - QfT);a = Qap(z, (QfT <= off.at) ? off.Qbu : bpos + V{Qaa(g.bvx), Qaa(g.bvy)}, rem_t);} QaS if (i < 2) {Qaa gx = Qak(0.24 * bpos.x + 250.0, 480.0, 4200.0);Qaa gy = Qak(MID + (bpos.y - MID) * gx / std::max(900.0, bpos.x), 2400.0, 5600.0);
a = QaP(z, {gx, gy});} QaS if (QfT == 0 && !QdH) {a = QaF[i];} QaS if (i == opp_chaser) {int rem_t = std::max(1, off.at - QfT);a = Qap(z, (QfT <= off.at) ? off.Qbu : bpos + V{Qaa(g.bvx), Qaa(g.bvy)}, rem_t);
} QaS {Qaa QcV = W - bpos.x;Qaa Qbn = QdH ? Qak(0.11 * QcV + 140.0, 360.0, 1250.0)
: Qak(0.17 * QcV + 180.0, 440.0, 2100.0);V home{W - Qbn, Qak(MID + (bpos.y - MID) * Qbn / std::max(900.0, QcV), 2600.0, 5400.0)};a = Qaz((home - z.pos) * 0.16 - z.vel * 0.92);}applied[i] = a;act[i].ax = int(std::Qam(i < 2 ? a.x : -a.x));
act[i].ay = int(std::Qam(a.y));}int Qcq = Qfy(g, act);if (Qcq >= 0) Qab (Qcq == 0) ? (1.14 - 0.004 * (QfT + 1)) : -1.25;V q{Qaa(g.bx), Qaa(g.by)};int Qck = -1, QbN = -1;Qaa opp_near = 1e9;for (int i = 0; i < 4; ++i) {
Qbe z = QaJ(g, i);Qaa d = (z.pos - q).len();if (i >= 2) opp_near = std::min(opp_near, d);if (z.cd == 0 && d <= 500.0) {if (i < 2 && Qck < 0) Qck = i;if (i >= 2 && QbN < 0) QbN = i;}}if (Qck >= 0 || QbN >= 0) {
if (Qck >= 0 && QbN < 0) {Qaa fv = Qea(g, Qck);Qaa pos_v = 0.34 + 0.34 * (q.x / Qaa(W)) - 0.045 * std::abs(q.y - MID) / 4000.0
+ 0.08 * Qak((opp_near - 500.0) / 900.0, 0.0, 1.0)
- Qfx(q, QbF - (QfT + 1));if (Qec) {Qec->game = g;Qec->QdY = Qck;Qec->at = QfT + 1;Qec->Qhu = fv;Qec->accel = applied;}Qab std::max(pos_v, 0.98 * fv) - 0.0035 * (QfT + 1);}if (Qck >= 0 && QbN >= 0) {
Qab 0.5 * Qfa(q, Qck, QfT + 1) + 0.5 * Qdx(q);}Qab Qdx(q);}}(Qdq)T;Qab off.QfO - 0.08;}Qaa following_play(Qac Qet& rec) {int QdY = rec.QdY;Qaa QaM = rec.Qhu * 1.05 - 0.04;if (QaM > 0.98) Qab QaM;
Qac Qai& T = tab();QeY QgS[112];int QcH = 0;Qai sample = [&](QeV k) {if (QcH >= 112 || (!k.x && !k.y)) Qab;QeY& o = QgS[QcH++];o.k = k;o.QfO = QfX(k, QdY, o);QaM = std::max(QaM, o.QdM);};int stride = (Qbb > 360) ? 30 : 20;
for (int Qfp : {205, 350, 535, 800}) {for (int a = 0; a < 360; a += stride) sample(T.polar[Qfp][a]);}Qbe Qhn = p[QdY ^ 1];for (int n : {6, 12, 18}) {V d = Qhn.pos + Qhn.vel * T.Qfs[n] - Qbi.pos();sample(Qal(d, int(Qak(d.len() / (0.93 * n), 110.0, 800.0))));
}std::sort(QgS, QgS + QcH, [](Qac QeY& a, Qac QeY& b) { Qab a.QfO > b.QfO; });int lim = (Qbb > 460) ? 0 : ((Qbb > 320) ? 1 : 2);V tested[2]{};int nt = 0;for (int j = 0; j < QcH && nt < lim; ++j) {
Qac QeY& o = QgS[j];if (o.Qbm < 0 || o.safe < 0.36) Qan;Qav dup = Qae;for (int u = 0; u < nt; ++u) if ((tested[u] - o.Qbu).sq() < 950.0 * 950.0) dup = QaO;if (dup) Qan;tested[nt++] = o.Qbu;QaM = std::max(QaM, 0.30 * o.QfO + 0.70 * Qeb(o, QdY, rec.game));
}Qab (QcH > 0) ? std::max(QaM, 0.78 * QgS[0].QfO - 0.03) : QaM;}Qdq consider_carries(int who, Qac QaC::QhH& QcA, QdW& Qhx) {if (Qhx.Qaw > 1.01 || Qca) Qab;for (int i = 2; i < 4; ++i) {if (p[i].cd == 0 && (p[i].pos - Qbi.pos()).sq() <= 290000.0) Qab;
}Qac Qai& T = tab();V best_run{};Qaa QaM = Qhx.Qaw;Qas Qad int angles[10] = {0, 30, 60, 95, 140, 180, 220, 265, 300, 330};for (int mode = 0; mode < 11; ++mode) {if (Qbb > 520) Qho;QaC::QhH g = QcA;V QcG{};
Qaa QbZ = 1e6;for (int n = 1; n <= 6; ++n) {if (Qfu && n >= QbF) Qho;V q{Qaa(g.bx), Qaa(g.by)}, bv{Qaa(g.bvx), Qaa(g.bvy)};Qbe Qed = QaJ(g, who);V QeS = (mode < 10) ? T.QcI[angles[mode]]
: Qaz(q + bv * 2.6 - Qed.pos - Qed.vel * 2.6);if (n == 1) QcG = QeS;QaC::Qgm act[4]{};act[who].ax = int(std::Qam(QeS.x));act[who].ay = int(std::Qam(QeS.y));int QaQ = ((QaJ(g, 2).pos - q).sq() <= (QaJ(g, 3).pos - q).sq()) ? 2 : 3;
for (int i = 0; i < 4; ++i) {if (i == who) Qan;Qbe z = QaJ(g, i);V a{};if (n == 1) a = QaF[i];QaS if (i == QaQ) a = Qaz(q + bv * 3.4 - z.pos - z.vel * 3.7);QaS {Qaa QcV = (i < 2) ? q.x : (W - q.x);Qaa Qbn = Qak(160.0 + 0.16 * QcV, 420.0, 1950.0);
V home{(i < 2) ? Qbn : (W - Qbn), MID + (q.y - MID) * Qbn / std::max(950.0, QcV)};a = Qaz((home - z.pos) * 0.15 - z.vel * 0.92);}act[i].ax = int(std::Qam(i < 2 ? a.x : -a.x));act[i].ay = int(std::Qam(a.y));}int Qcq = Qfy(g, act);
if (Qcq >= 0) {if (Qcq == 0 && QbZ > 90.0 && 1.08 - 0.005 * n > QaM) {QaM = 1.08 - 0.005 * n;best_run = QcG;}Qho;}q = {Qaa(g.bx), Qaa(g.by)};Qav challenged = Qae;for (int i = 2; i < 4; ++i) {Qbe z = QaJ(g, i);
if (z.cd == 0 && (z.pos - q).sq() <= 250000.0) challenged = QaO;QbZ = std::min(QbZ, Qfw(i, n, q, Qae));}if (challenged || QbZ < -360.0) Qho;Qed = QaJ(g, who);if ((q - Qed.pos).sq() > 250000.0) Qan;
Qaa s = Qea(g, who);Qaa fld = 0.38 + (q.x - 6000.0) * 0.000042 - Qfx(q, QbF - n);Qaa safety = QaL((QbZ + 135.0) / 500.0);Qaa v = safety * std::max(fld, 0.97 * s - 0.03) + (1.0 - safety) * Qdx(q) - 0.012 * n - 0.04;
if (v > QaM) {QaM = v;best_run = QcG;}}}if (QaM > Qhx.Qaw) Qhx = {{0, 0}, QaM, best_run};}QdW select_kick(int Qaf) {Qbb = 0;Qac Qai& T = tab();QdW QfY;if (Qbi.vx != 0 || Qbi.vy != 0) {QgP fl;fl.Qdw(Qbi);
if (fl.Qcq == 1 && (!Qfu || fl.end <= QbF)) {for (int ang = 0; ang < 360; ang += 45) {V a = T.QcI[ang];Qaa v = Qfb(Qaf, {Qbi.vx, Qbi.vy}, a) + 0.005;if (v > QfY.Qaw) QfY = {{0, 0}, v, a};}if (QfY.Qaw > 1.09) Qab QfY;
}}QdW clr = run_out_clock(Qaf);if (clr.Qaw > 1.40) Qab clr;QdW direct = shooting_options(Qaf);if (direct.Qaw > 1.075) Qab direct;QeY QgT[640];int QdN = 0;QdW Qhx = direct;Qai Qfz = [&](QeV k) {if (QdN >= 640 || (!k.x && !k.y)) Qab;
QeY& o = QgT[QdN++];o.k = k;o.QfO = QfX(k, Qaf, o);if (o.QdM > Qhx.Qaw) Qhx = {k, o.QdM, QbS(Qaf, k)};};for (int a = 0; a < 360; a += 3) Qfz(T.polar[800][a]);for (int spd : {665, 535, 435, 350, 275, 205, 135}) {
for (int a = 0; a < 360; a += 10) Qfz(T.polar[spd][a]);}for (int r = 0; r < 2; ++r) {V gdir = (V{Qaa(W), Qaa(MID)} - p[r].pos).Qen();V perp{-gdir.y, gdir.x};int near_e = ((p[r].pos - p[2].pos).sq() <= (p[r].pos - p[3].pos).sq()) ? 2 : 3;
V away = (p[r].pos - p[near_e].pos).Qen();V dirs[5] = {gdir, (gdir + perp * 0.85).Qen(), (gdir - perp * 0.85).Qen(),
p[r].vel.Qen(), (gdir + away * 1.15).Qen()};for (int n : {6, 9, 13, 18, 23}) {Qaa QgU = (1.0 - std::pow(0.97, n)) / 0.03;for (V d : dirs) {V q = p[r].pos + p[r].vel * T.Qfs[n] + d * (0.80 * QfW(n) + 320.0);q.x = Qak(q.x, 260.0, 11740.0);
q.y = Qak(q.y, 260.0, 7740.0);for (int QhD = 0; QhD <= int(n >= 13); ++QhD) {Qaa Qgt = (Qbi.y + q.y < H) ? 150.0 : 7850.0;Qaa ty = QhD ? (Qgt + (Qgt - q.y) / 0.8) : q.y;V QeW{q.x - Qbi.x, ty - Qbi.y};if (QeW.len() > QgU * 850.0) Qan;
V v = QeW * (1.0 / QgU) + QeW.Qen() * (0.31 * n);Qfz(Qcy(int(std::Qam(v.x)), int(std::Qam(v.y))));}}if (QbJ[r]) {V q = Qgl[r];for (int QhD = 0; QhD <= 1; ++QhD) {Qaa Qgt = (Qbi.y + q.y < H) ? 150.0 : 7850.0;
Qaa ty = QhD ? (Qgt + (Qgt - q.y) / 0.8) : q.y;V QeW{q.x - Qbi.x, ty - Qbi.y};if (QeW.len() <= QgU * 830.0) {V v = QeW * (1.0 / QgU) + QeW.Qen() * (0.31 * n);Qfz(Qcy(int(std::Qam(v.x)), int(std::Qam(v.y))));
}}}}}if (Qhx.Qaw > 1.065) Qab Qhx;std::sort(QgT, QgT + QdN, [](Qac QeY& a, Qac QeY& b) { Qab a.QfO > b.QfO; });Qad int QdR = 12;QeY plans[QdR];Qet leaves[QdR];Qaa Qfe[QdR]{};int used = 0;
QaC::QhH QcA = snapshot();for (int j = 0; j < QdN && used < QdR; ++j) {Qac QeY& o = QgT[j];if (o.Qbm < 0 || o.safe < 0.32) Qan;Qav dup = Qae;for (int u = 0; u < used; ++u) {if (plans[u].Qbm == o.Qbm && (plans[u].Qbu - o.Qbu).sq() < 760.0 * 760.0 &&
std::abs(plans[u].at - o.at) < 6) {dup = QaO;Qho;}}if (dup) Qan;plans[used] = o;Qfe[used] = 0.24 * o.QfO + 0.76 * Qeb(o, Qaf, QcA, &leaves[used], Qae);++used;}std::Qar<V, 4> orig_acc;for (int i = 0; i < 4; ++i) orig_acc[i] = QaF[i];
Qav was_ko = Qca;int QfS[QdR];for (int j = 0; j < used; ++j) QfS[j] = j;std::sort(QfS, QfS + used, [&](int a, int b) { Qab Qfe[a] > Qfe[b]; });Qet alt_rec[QdR];Qaa Qev[QdR]{}, robust[QdR]{};int QgV = std::min(used, 6);
for (int rank = 0; rank < QgV; ++rank) {int j = QfS[rank];Qev[j] = 0.24 * plans[j].QfO + 0.76 * Qeb(plans[j], Qaf, QcA, &alt_rec[j], QaO);robust[j] = 0.67 * Qfe[j] + 0.33 * Qev[j] - 0.075 * std::abs(Qfe[j] - Qev[j]);
}std::sort(QfS, QfS + QgV, [&](int a, int b) { Qab robust[a] > robust[b]; });for (int rank = 0; rank < std::min(QgV, 4); ++rank) {int j = QfS[rank];Qac QeY& o = plans[j];Qac Qet& rec = leaves[j];Qai eval_branch = [&](Qac Qet& st, Qaa v) {
if (st.QdY < 0 || Qbb > 480) Qab v;Qca = Qae;install(st.game, st.accel);Qaa after = following_play(st);Qaa prob = 0.32 + 0.68 * o.safe;Qaa longer = prob * (0.05 + 0.91 * after) + (1.0 - prob) * Qdx(Qbi.pos()) - 0.0035 * st.at;
v = 0.35 * v + 0.65 * longer;Qaa retain = 0.32 + 0.32 * o.safe + 0.006 * std::min(st.at, 25) + 0.000006 * Qbi.x;if (Qbi.x < 2300) retain -= 0.13;Qab (1.0 - 0.58 * QeZ) * v + 0.58 * QeZ * retain;};Qaa prim = eval_branch(rec, Qfe[j]);
Qaa alt = Qev[j];if (alt_rec[j].QdY >= 0 && rank < 2) alt = eval_branch(alt_rec[j], alt);QaS if (rec.QdY >= 0 && alt_rec[j].QdY == rec.QdY) alt += 0.70 * (prim - Qfe[j]);Qaa v = 0.68 * prim + 0.32 * alt - 0.065 * std::abs(prim - alt);
if (v > Qhx.Qaw) {int rcv = (rec.QdY >= 0) ? rec.QdY : o.Qbm;int at = (rec.QdY >= 0) ? rec.at : o.at;Qhx = {o.k, v, {}, rcv, at};if (rcv == (Qaf ^ 1) && o.Qbm == rcv) {Qhx.QdX = o.Qbu;Qhx.Qce = o.at;
}}}Qca = was_ko;install(QcA, orig_acc);Qhx.run = QbS(Qaf, Qhx.QdO);if (Qhx.Qaw < -1.0 && QdN > 0) {Qhx = {QgT[0].k, QgT[0].QfO, QbS(Qaf, QgT[0].k)};}consider_carries(Qaf, QcA, Qhx);Qab (QfY.Qaw > Qhx.Qaw) ? QfY : Qhx;
}ContestOut contest(int who, int Qgy) {Qac Qai& T = tab();Qaj Hyp { QeV k; Qaa w; };Hyp QgJ[8]{};int nh = 0;Qai add_h = [&](QeV k, Qaa w) {for (int n = 0; n < nh; ++n) {int dx = QgJ[n].k.x - k.x, dy = QgJ[n].k.y - k.y;
if (dx * dx + dy * dy < 140 * 140) { QgJ[n].w += w; Qab; }}if (nh < 8) QgJ[nh++] = {k, w};};add_h(Qal(V{0.0, Qaa(MID)} - Qbi.pos(), 800), 2.4);add_h(Qal(V{0.0, 3150.0} - Qbi.pos(), 800), 1.3);add_h(Qal(V{0.0, 4850.0} - Qbi.pos(), 800), 1.3);
add_h({-800, 0}, 1.5);add_h({-580, -545}, 0.7);add_h({-580, 545}, 0.7);int Qew = Qgy ^ 1;add_h(Qal(p[Qew].pos - Qbi.pos(), 650), 0.9);add_h({0, 0}, 0.55);Qav both_us = (p[who ^ 1].cd == 0 && (p[who ^ 1].pos - Qbi.pos()).sq() <= 250000.0);
int us_cnt = both_us ? 2 : 1;Qav both_opp = (p[Qew].cd == 0 && (p[Qew].pos - Qbi.pos()).sq() <= 250000.0);int opp_cnt = both_opp ? 2 : 1;int saved_cd_mate = p[who ^ 1].cd;int saved_cd_opp = p[Qgy].cd;int saved_cd_opp2 = p[Qew].cd;
if (both_us) p[who ^ 1].cd = 6;Qaa QaM = -1e9;ContestOut res{};Qai eval_own = [&](QeV own) {Qaa avg = 0.0, tot = 0.0, QeH = 2.0;QeV likely{};for (int n = 0; n < nh; ++n) {QeV e = QgJ[n].k;Qav fires = (e.x != 0 || e.y != 0);p[Qgy].cd = fires ? 6 : 0;
if (both_opp) p[Qew].cd = fires ? 6 : 0;QeV net = Qcy(us_cnt * own.x + opp_cnt * e.x, us_cnt * own.y + opp_cnt * e.y);if (n == 0) likely = net;QeY o;Qaa v = QfX(net, who, o) + 0.09 * (Qaa(net.x) / 800.0);if (Qbi.vx == 0 && Qbi.vy == 0 && std::abs(net.y) > 160 && net.x > 80) v += 0.04;
QeH = std::min(QeH, v);avg += QgJ[n].w * v;tot += QgJ[n].w;}Qaa caution = 0.24 + 0.22 * Qak((6500.0 - Qbi.x) / 6500.0, 0.0, 1.0);Qaa sc = (1.0 - caution) * (avg / tot) + caution * QeH;if (sc > QaM) {QaM = sc;res = {own, likely, QbS(who, likely), both_us};
}};for (int pwr : {435, 650, 800}) {for (int ang = 0; ang < 360; ang += 12) eval_own(T.polar[pwr][ang]);}for (int n = 0; n < std::min(nh, 4); ++n) {QeV e = QgJ[n].k;for (int y : {3120, 4000, 4880}) {QeV want = Qal({Qaa(W + 140 - Qbi.x), Qaa(y - Qbi.y)}, 800);
eval_own(Qcy((want.x - opp_cnt * e.x) / us_cnt, (want.y - opp_cnt * e.y) / us_cnt));}}p[who ^ 1].cd = saved_cd_mate;p[Qgy].cd = saved_cd_opp;p[Qew].cd = saved_cd_opp2;Qab res;}};}Qaj TeamBrain {Qbe prev_p[4]{};V QfZ[4]{};
Qav has_prev = Qae;int last_tick = -999;int Qee = 0;int Qau = -1;int Qbf = -1;V QgW{};Qbv::Engine rel{};Qav QcX(Qac Qbe pl[4], Qcx Qbi, V Qcp[2]) Qac {Qac Qai& T = tab();
Qaj Qgn {std::Qar<V, 26> pts{};int len = 0;};std::Qar<Qgn, 24> rays{};int nr = 0;Qai add_ray = [&](QeV k) {if (nr >= 24) Qab;Qcx s = Qbi; s.vx = k.x; s.vy = k.y;Qgn th{};for (int t = 1; t <= 25; ++t) {int g = Qcj(s);
th.pts[t - 1] = s.pos();if (g != 0) {if (g == -1) { th.len = t; rays[nr++] = th; }Qab;}}};Qas Qad int post_ys[15] = {3008, 3035, 3075, 3130, 3220, 3420, 3700, 4000,
4300, 4580, 4780, 4870, 4925, 4965, 4992};for (int y : post_ys) add_ray(Qal({-Qaa(Qbi.x) - 50.0, Qaa(y - Qbi.y)}, 800));for (int y : {3150, 3600, 4000, 4400, 4850}) {add_ray(Qal({-Qaa(Qbi.x) - 50.0, 150.0 - Qbi.y - (y - 150.0) / 0.8}, 800));
add_ray(Qal({-Qaa(Qbi.x) - 50.0, 7850.0 - Qbi.y + (7850.0 - y) / 0.8}, 800));}if (nr == 0) Qab Qae;Qaa base_ang0 = std::QgK(Qaa(Qbi.y) - pl[0].pos.y, Qaa(Qbi.x) - pl[0].pos.x);std::Qar<V, 11> cand0{};for (int i = 0; i < 11; ++i) {
Qaa a = base_ang0 + (i - 5) * 0.24;cand0[i] = Qaz({40.0 * std::cos(a), 40.0 * std::sin(a)});}std::Qar<V, 37> cand1{};cand1[0] = {0.0, 0.0};for (int i = 0; i < 36; ++i) cand1[i + 1] = T.QcI[i * 10];Qaa Qga = -1e18, best_sum = -1e18;
V best0 = cand0[5], best1 = cand1[0];for (V a0 : cand0) {std::Qar<Qaa, 24> clear0{};for (int r = 0; r < nr; ++r) {Qaa best_c = -1e9;int Qff = std::max(1, rays[r].len - 1);for (int t = 1; t <= Qff; ++t) {V c0 = pl[0].pos + a0 * T.Qfs[t];
Qaa rad = T.Qdv[t - 1] + 494.0;best_c = std::max(best_c, rad - (rays[r].pts[t - 1] - c0).len());}clear0[r] = best_c;}for (V a1 : cand1) {Qaa QeH = 1e9, sum = 0.0;for (int r = 0; r < nr; ++r) {Qaa c = clear0[r];int Qff = std::max(1, rays[r].len - 1);
for (int t = 1; t <= Qff; ++t) {V c1 = pl[1].pos + a1 * T.Qfs[t];Qaa rad = T.Qdv[t - 1] + 494.0;c = std::max(c, rad - (rays[r].pts[t - 1] - c1).len());}QeH = std::min(QeH, c);sum += std::min(c, 210.0);}if (QeH > Qga + 0.5 || (std::abs(QeH - Qga) <= 0.5 && sum > best_sum)) {
Qga = QeH;best_sum = sum;best0 = a0;best1 = a1;}}}Qcp[0] = best0;Qcp[1] = best1;Qab QaO;}Qav QcB(Qac Qbe& gk, Qac QgP& Qah, V& Qcp, int& Qdb) Qac {Qac Qai& T = tab();std::Qar<V, QbQ + 1> Qhq{};
QeG(gk, std::min(Qah.end, QbQ), Qhq);int Qfg = Qah.end - 1;for (int k = std::max(1, gk.cd); k <= Qfg; ++k) {V b = Qah.Qbd[k].pos();if ((b - Qhq[k]).len() <= T.Qdv[k] + 485.0) {V aim{std::max(280.0, b.x - 80.0), b.y};
if ((aim - Qhq[k]).len() > T.Qdv[k] + 485.0) aim = b;Qcp = Qap(gk, aim, k);Qdb = k;Qab QaO;}}for (int k = std::max(1, gk.cd); k <= Qfg; ++k) {V b = Qah.Qbd[k].pos();if ((b - Qhq[k]).len() <= T.Qdv[k] + 499.0) {
Qcp = Qap(gk, b, k);Qdb = k;Qab QaO;}}for (int k = 1; k <= Qfg; ++k) {V b = Qah.Qbd[k].pos();if (b.x < 120.0) Qan;V aim{std::max(300.0, b.x - 85.0), b.y};if ((aim - Qhq[k]).len() <= T.Qdv[k] + 355.0) {
Qcp = Qap(gk, aim, k);Qdb = k;Qab QaO;}if ((b - Qhq[k]).len() <= T.Qdv[k] + 440.0) {Qcp = Qap(gk, b, k);Qdb = k;Qab QaO;}}if (Qah.end >= 1) {V bc = Qah.Qbd[Qah.end].pos();if (bc.x > -110.0 && (bc.y < 3115.0 || bc.y > 4885.0)) {
V post_aim{305.0, (bc.y < MID) ? 3130.0 : 4870.0};if ((post_aim - Qhq[Qah.end]).len() <= T.Qdv[Qah.end] + 150.0) {Qcp = Qap(gk, post_aim, Qah.end);Qdb = Qah.end;Qab QaO;}}}Qaa best_def = 1e18;int best_k = std::max(1, Qfg);
for (int k = 1; k <= Qfg; ++k) {V b = Qah.Qbd[k].pos();if (b.x > Qhq[k].x + 70.0 && k < Qfg) Qan;Qaa deficit = (b - Qhq[k]).len() - (T.Qdv[k] + 498.0);if (deficit < best_def) {best_def = deficit;best_k = k;}}V b_goal = (Qfg >= 1) ? Qah.Qbd[best_k].pos() : Qah.Qbd[Qah.end].pos();
V goal_aim{std::max(305.0, std::min(b_goal.x, Qhq[best_k].x + 40.0)), Qak(b_goal.y, 2940.0, 5060.0)};Qcp = Qap(gk, goal_aim, best_k);Qdb = QaI + 10;Qab Qae;}V Qdc(Qac Qbe& gk, V QaA, int Qbx, V Qbp,
Qav opp_threat, V lurker_pos) Qac {Qac Qai& T = tab();Qbx = std::max(0, Qbx);if (gk.pos.x > 2650.0 && QaA.x < gk.pos.x + 1600.0) {Qaa cone_x = Qak(0.16 * std::max(400.0, QaA.x), 380.0, 1450.0);Qaa cone_y = Qak(MID + (QaA.y - MID) * cone_x / std::max(700.0, QaA.x), 3050.0, 4950.0);
Qab Qap(gk, {cone_x, cone_y}, std::QaG(Qbx, 2, 10));}if (Qbx > 19 || QaA.x < 90.0) Qab QaP(gk, Qbp);Qaj ThreatRay {std::Qar<V, 32> pts{};int len = 0;Qav is_bank = Qae;QeV init_k{};
};std::Qar<ThreatRay, 40> rays{};int nr = 0;Qai Qdd = [&](QeV k, Qav QhD, Qav dedup) {if (nr >= 40 || (!k.x && !k.y)) Qab;Qcx s{int(std::Qam(QaA.x)), int(std::Qam(QaA.y)), k.x, k.y};ThreatRay tr{};for (int n = 1; n <= 31; ++n) {
int g = Qcj(s);tr.pts[n - 1] = s.pos();if (!g) Qan;if (g != -1) Qab;if (dedup) {for (int j = 0; j < nr; ++j) {int dx = k.x - rays[j].init_k.x, dy = k.y - rays[j].init_k.y;if (dx * dx + dy * dy < 48 * 48 && std::abs(n - rays[j].len) <= 1) Qab;
}}tr.len = n;tr.is_bank = QhD;tr.init_k = k;rays[nr++] = tr;Qab;}};Qas Qad int post_ys[15] = {3008, 3032, 3068, 3115, 3180, 3330, 3580, 4000,
4420, 4670, 4820, 4885, 4932, 4968, 4992};for (int y : post_ys) Qdd(Qal({-QaA.x - 45.0, Qaa(y) - QaA.y}, 800), Qae, QaO);for (int y = 3080; y <= 4920; y += 230) {Qdd(Qal({-QaA.x - 45.0, 150.0 - QaA.y - (y - 150.0) / 0.8}, 800), QaO, QaO);
Qdd(Qal({-QaA.x - 45.0, 7850.0 - QaA.y + (7850.0 - y) / 0.8}, 800), QaO, QaO);}if (QaA.x < 4600.0) {for (Qaa py : {3000.0, 5000.0}) {Qaa ang0 = std::QgK(py - QaA.y, -QaA.x) * 180.0 / PI;for (int da = -4; da <= 4; ++da) {
Qaa rad = (ang0 + da * 3.0) * PI / 180.0;Qdd(Qal({std::cos(rad), std::sin(rad)}, 800), Qae, QaO);}}}if (QaA.x < 3900.0) {for (Qaa cy : {550.0, 7450.0}) {Qaa ang0 = std::QgK(cy - QaA.y, 550.0 - QaA.x) * 180.0 / PI;
for (int da = -3; da <= 3; ++da) {Qaa rad = (ang0 + da * 5.0) * PI / 180.0;Qdd(Qal({std::cos(rad), std::sin(rad)}, 800), QaO, QaO);}}}if (nr == 0) Qab QaP(gk, Qbp);Qai QcK = [&](Qac Qbe& Qgb, V ref_guard) -> Qaa {
std::Qar<V, 32> Qgc{};for (int j = 0; j < 32; ++j) {V c = Qgb.pos + Qgb.vel * T.Qfs[j];Qgc[j] = {Qak(c.x, 300.0, W - 300.0), Qak(c.y, 300.0, H - 300.0)};}Qaa Qef = -1e18, sum_danger = 0.0;Qaa cliff_x = std::min(360.0, QaA.x * 0.46);
for (int r = 0; r < nr; ++r) {Qac Qai& tr = rays[r];Qaa QaV = -1e9;if (tr.len == 1) {V g_pt{0.0, Qak(tr.pts[0].y, 3000.0, 5000.0)};V seg = g_pt - QaA;Qaa sl2 = std::max(1.0, seg.sq());Qaa u = Qak(((Qgc[0].x - QaA.x) * seg.x + (Qgc[0].y - QaA.y) * seg.y) / sl2, 0.0, 1.0);
V proj = QaA + seg * u;QaV = 435.0 - (Qgc[0] - proj).len();} QaS {for (int j = 0; j < tr.len - 1; ++j) {V q = tr.pts[j];int cd_rem = std::max(0, Qgb.cd - j);Qaa rad = T.Qdv[j] + ((cd_rem == 0) ? 492.0 : 442.0);
Qaa m = rad - (Qgc[j] - q).len();if (j + 2 == tr.len && q.x > 0.0 && q.x < cliff_x) {m -= (cliff_x - q.x) * 1.15;}QaV = std::max(QaV, m);}V qc = tr.pts[tr.len - 1];if (qc.x > -110.0 && (qc.y < 3110.0 || qc.y > 4890.0)) {
Qaa m = T.Qdv[tr.len - 1] + 325.0 - (Qgc[tr.len - 1] - qc).len();QaV = std::max(QaV, m);}}Qaa capped = std::min(QaV, 165.0);Qaa danger = (capped < 0.0) ? (-2.25 * capped) : (-1.0 * capped);
if (tr.is_bank) danger = 0.90 * danger - 18.0;Qef = std::max(Qef, danger);sum_danger += danger;}Qab 0.67 * Qef + 0.33 * (sum_danger / nr)
+ 0.034 * (Qgb.pos + Qgb.vel * 3.0 - ref_guard).len()
+ 0.044 * Qgb.vel.len();};Qai simulate_to_shot = [&](V target_pt, V& first_acc) -> Qbe {Qbe z = gk;int sim_n = Qbx + 1;for (int u = 0; u < sim_n; ++u) {V a = QaP(z, target_pt);if (u == 0) first_acc = a;z.vel = z.vel + a;
z.pos = z.pos + z.vel;if (z.pos.x < 300.0 || z.pos.x > W - 300.0) z.vel.x = 0.0;if (z.pos.y < 300.0 || z.pos.y > H - 300.0) z.vel.y = 0.0;z.pos.x = Qak(z.pos.x, 300.0, W - 300.0);z.pos.y = Qak(z.pos.y, 300.0, H - 300.0);z.vel = {Qaa(int(z.vel.x * 9) / 10), Qaa(int(z.vel.y * 9) / 10)};
if (z.cd > 0) --z.cd;}Qab z;};V Qfh = Qbp;V QfA = QaP(gk, Qbp);Qaa Qeg = 1e18;Qai QfB = [&](V pt) {Qcd(pt, 305.0);V a0{};Qbe z = simulate_to_shot(pt, a0);Qaa loss = QcK(z, Qbp);
if (loss < Qeg) {Qeg = loss;Qfh = pt;QfA = a0;}};QfB(Qbp);QfB(gk.pos);Qav Qcl = (lurker_pos.x < 5600.0 && std::abs(lurker_pos.y - QaA.y) > 1350.0);Qaa max_step_x = Qcl ? 980.0 : 2200.0;
Qaa y_lo = Qcl ? 2680.0 : 2150.0;Qaa y_hi = Qcl ? 5320.0 : 5850.0;for (Qaa x : {315.0, 480.0, 760.0, 1180.0, 1640.0, 2200.0}) {if (x > max_step_x || x > QaA.x * 0.80) Qan;Qaa y = MID + (QaA.y - MID) * x / std::max(380.0, QaA.x);
for (Qaa dy : {-580.0, -250.0, 0.0, 250.0, 580.0}) {QfB({x, Qak(y + dy, y_lo, y_hi)});}}if (QaA.y < 2900.0) {QfB({325.0, 3060.0});if (!Qcl) QfB({460.0, 2920.0});} QaS if (QaA.y > 5100.0) {QfB({325.0, 4940.0});
if (!Qcl) QfB({460.0, 5080.0});}if (QaA.x < 5400.0) {V bis = (V{0.0, 3000.0} - QaA).Qen() + (V{0.0, 5000.0} - QaA).Qen();if (bis.x < -0.01) {for (Qaa x : {315.0, 580.0, 980.0, 1450.0}) {if (x > max_step_x || x > QaA.x * 0.76) Qan;
Qaa y = QaA.y + (x - QaA.x) * (bis.y / bis.x);QfB({x, Qak(y, y_lo, y_hi)});}}}for (Qaa QfT : {165.0, 75.0}) {V Qhv = Qfh;for (int dx = -1; dx <= 1; ++dx) {for (int dy = -1; dy <= 1; ++dy) {if (dx == 0 && dy == 0) Qan;
QfB({Qhv.x + dx * QfT, Qhv.y + dy * QfT});}}}if (opp_threat && Qbx <= 6 && QaA.x < 7200.0) {V Qeh[19];Qeh[0] = QfA;Qeh[1] = {0.0, 0.0};Qeh[2] = Qaz(gk.vel * -1.0);for (int i = 0; i < 16; ++i) Qeh[3 + i] = T.QcI[(i * 360) / 16];
Qaa QfC = 1e18;V chosen_acc = QfA;int sim_n = Qbx + 1;for (V a0 : Qeh) {Qbe z = gk;for (int u = 0; u < sim_n; ++u) {V a = (u == 0) ? a0 : QaP(z, Qfh);z.vel = z.vel + a;z.pos = z.pos + z.vel;if (z.pos.x < 300.0 || z.pos.x > W - 300.0) z.vel.x = 0.0;
if (z.pos.y < 300.0 || z.pos.y > H - 300.0) z.vel.y = 0.0;z.pos.x = Qak(z.pos.x, 300.0, W - 300.0);z.pos.y = Qak(z.pos.y, 300.0, H - 300.0);z.vel = {Qaa(int(z.vel.x * 9) / 10), Qaa(int(z.vel.y * 9) / 10)};if (z.cd > 0) --z.cd;}Qaa loss = QcK(z, Qfh) + 0.015 * (a0 - QfA).len();
if (loss < QfC) {QfC = loss;chosen_acc = a0;}}Qab chosen_acc;}Qab QfA;}V QcC(int Qed, Qac QdV it[4], V guard_pos) Qac {Qac Qai& T = tab();int QbE = Qed ^ 1;int f_t = it[Qed].t;
if (f_t > 18 || std::min(it[2].t, it[3].t) < f_t + 2) Qab guard_pos;V Qde = it[Qed].Qbu;Qaa opp2_x = rel.p[2].pos.x + 3.5 * rel.p[2].vel.x;Qaa opp3_x = rel.p[3].pos.x + 3.5 * rel.p[3].vel.x;Qaa last_man_x = std::max(opp2_x, opp3_x);
Qaa QeN = Qak((8200.0 - last_man_x) / 3600.0, 0.0, 1.0) * (1.0 - 0.55 * rel.urgency);Qaa base_x = Qak(2200.0 + 0.68 * Qde.x, 3200.0, 9500.0);base_x = base_x * (1.0 - rel.QeZ) + Qak(1100.0 + 0.48 * Qde.x, 2200.0, 6400.0) * rel.QeZ;
Qaa weak_y = (Qde.y < 3600.0) ? 5350.0 : ((Qde.y > 4400.0) ? 2650.0 :
((rel.p[3].pos.y > MID) ? 2650.0 : 5350.0));V QcY{base_x, weak_y};V Qfh = QcY;Qaa Qdf = -1e18;Qai eval_pocket = [&](V cand) {Qcd(cand, 380.0);int arrive_t = std::QaG(int((cand - rel.p[QbE].pos).len() / 330.0) + 2, 5, 20);
int pass_d = std::max(5, arrive_t - f_t);Qaa QgU = (1.0 - std::pow(0.97, pass_d)) / 0.03;V QeW = cand - Qde;Qaa req_spd = QeW.len() / QgU;if (req_spd < 110.0 || req_spd > 795.0) Qab;Qaa Qgd = 1e9;for (int j = 1; j <= pass_d; ++j) {
V q = Qde + QeW * (((1.0 - std::pow(0.97, j)) / 0.03) / QgU);int tk = std::min(QaI, f_t + j);Qaa d2 = (q - rel.Qba[2][tk]).len() - T.R_opp[j] - 485.0;Qaa d3 = (q - rel.Qba[3][tk]).len() - T.R_opp[j] - 485.0;
Qgd = std::min({Qgd, d2, d3});}Qaa p_pass = Qbv::QaL((Qgd + 75.0) / 680.0);Qaa QgX = -1e6;for (int gy : {3100, 4000, 4900}) {V g{Qaa(W + 120), Qaa(gy)};V dir = (g - cand).Qen();Qaa clear = 2600.0;
int tk = std::min(QaI, f_t + pass_d);for (int e = 2; e < 4; ++e) {V rel_e = rel.Qba[e][tk] - cand;Qaa QfU = rel_e.x * dir.x + rel_e.y * dir.y;if (QfU < -300.0 || QfU > (g - cand).len() + 200.0) Qan;clear = std::min(clear, std::abs(rel_e.x * dir.y - rel_e.y * dir.x) - 0.18 * std::max(0.0, QfU));
}QgX = std::max(QgX, clear);}Qaa atk_val = 0.30 + 0.000060 * cand.x + 0.28 * Qbv::QaL((QgX - 420.0) / 950.0);Qaa overcommit = std::max(0.0, std::min(cand.x, Qde.x) - 0.46 * Qde.x - 850.0);Qaa risk = 0.00014 * overcommit * (1.0 + rel.QeZ + 0.8 * QeN);
Qaa sc = p_pass * atk_val - (1.0 - p_pass) * 0.30 - risk - 0.000035 * (cand - QcY).len();if (sc > Qdf) {Qdf = sc;Qfh = cand;}};eval_pocket(QcY);for (Qaa ox : {-2200.0, -400.0, 1300.0, 2900.0}) {Qaa x = Qak(Qde.x + ox, 1600.0, 10800.0);
for (Qaa y : {1750.0, 2950.0, 4000.0, 5050.0, 6250.0}) {eval_pocket({x, y});}}Qaa pullback = 0.38 * QeN;Qab Qfh * (1.0 - pullback) + guard_pos * pullback;}Qdq Qdy(int QbN, int QbG, V Qhp[2]) {
Qac Qai& T = tab();Qaj Qgn {std::Qar<V, 24> pts{};int len = 0;int Qcq = 0;Qaa QgY = 0.0;QeV k{};};Qgn pool[96];int np = 0;Qai eval_risk = [&](Qac Qgn& th, V a0, V a1) -> Qaa {Qaa Qch = 1e6, Qgo = -0.35;
int check_len = (th.Qcq == -1 && th.len > 1) ? (th.len - 1) : th.len;for (int j = 0; j < check_len; ++j) {int t = j + 1;V q = (th.Qcq == -1 && th.len == 1) ? (rel.Qbi.pos() * 0.5 + V{0.0, Qak(th.pts[0].y, 3000.0, 5000.0)} * 0.5)
: th.pts[j];V c0 = rel.p[0].pos + (rel.p[0].vel + a0) * T.Qfs[t];V c1 = rel.p[1].pos + (rel.p[1].vel + a1) * T.Qfs[t];c0 = {Qak(c0.x, 300.0, W - 300.0), Qak(c0.y, 300.0, H - 300.0)};c1 = {Qak(c1.x, 300.0, W - 300.0), Qak(c1.y, 300.0, H - 300.0)};
Qaa d = std::sqrt(std::min((q - c0).sq(), (q - c1).sq()));Qch = std::min(Qch, d - T.Qdv[j] - 492.0);}if (th.Qcq == -1) {Qaa pg = Qbv::QaL((Qch + 95.0) / 560.0);Qgo = std::max(Qgo, pg * (1.15 - 0.002 * th.len) - (1.0 - pg) * 0.12);
} QaS if (th.len > 0) {V end_q = th.pts[th.len - 1];Qaa prob = Qbv::QaL((Qch + 120.0) / 600.0);Qaa ctrl = 0.28 + 0.000038 * (W - end_q.x);Qgo = std::max(Qgo, prob * ctrl - (1.0 - prob) * 0.18);}Qab Qgo;
};Qai add_k = [&](QeV k) {if (np >= 96 || (!k.x && !k.y)) Qab;Qgn& th = pool[np];th.k = k;Qcx s = rel.Qbi; s.vx = k.x; s.vy = k.y;for (int n = 1; n <= 24; ++n) {s.x += s.vx; s.y += s.vy;if (n == 1) rel.first_touch(s, QbN, rel.QaF[QbN]);
th.Qcq = Qbo(s);th.pts[th.len++] = s.pos();if (th.Qcq != 0) Qho;}th.QgY = eval_risk(th, Qhp[0], Qhp[1]);++np;};for (int QhD = -1; QhD <= 1; ++QhD) {Qaa Qgt = (QhD < 0) ? 150.0 : 7850.0;for (int y = 2700; y <= 5300; y += 260) {
Qaa to = QhD ? (Qgt + (Qgt - y) / 0.8) : Qaa(y);add_k(Qal({-Qaa(rel.Qbi.x) - 120.0, to - rel.Qbi.y}, 800));}}for (int a = 0; a < 360; a += 12) add_k(T.polar[800][a]);for (int spd : {275, 520}) for (int a = 0; a < 360; a += 30) add_k(T.polar[spd][a]);
std::sort(pool, pool + np, [](Qac Qgn& a, Qac Qgn& b) { Qab a.QgY > b.QgY; });int top_n = std::min(np, 24);if (top_n == 0) Qab;for (int who : {QbG, QbG ^ 1}) {V QfO = Qhp[who], best_a = QfO;Qaa Qeg = 1e18;
Qai QgZ = [&](V cand) {V a0 = (who == 0) ? cand : Qhp[0];V a1 = (who == 1) ? cand : Qhp[1];Qaa mx = -1e9, wsum = 0.0, wtot = 0.0;for (int u = 0; u < top_n; ++u) {Qaa r = eval_risk(pool[u], a0, a1);mx = std::max(mx, r);Qaa w = 1.0 / (3.0 + u);
wsum += w * r;wtot += w;}Qaa loss = 0.62 * mx + 0.38 * (wsum / wtot) + 0.00025 * (cand - QfO).len();if (loss < Qeg) {Qeg = loss;best_a = cand;}};QgZ(QfO);QgZ({0.0, 0.0});for (int d = 0; d < 360; d += 24) QgZ(T.QcI[d]);
Qhp[who] = best_a;}}V verify_contact_move(int who, V Qcb) Qac {Qac Qai& T = tab();V next_ball = rel.Qbi.pos() + V{Qaa(rel.Qbi.vx), Qaa(rel.Qbi.vy)};V next_body = rel.p[who].pos + rel.p[who].vel;if ((next_ball - next_body).sq() > 690.0 * 690.0) Qab Qcb;
for (int e = 2; e < 4; ++e) {if (rel.p[e].cd == 0 && (rel.p[e].pos - rel.Qbi.pos()).sq() <= 250000.0) Qab Qcb;}QaC::QhH init_g = rel.snapshot();QaC::Qgm act[4]{};for (int i = 0; i < 4; ++i) {act[i].ax = int(std::Qam(i < 2 ? rel.QaF[i].x : -rel.QaF[i].x));
act[i].ay = int(std::Qam(rel.QaF[i].y));}V best_a = Qcb;Qaa Qgo = -1e18;Qai QgZ = [&](V a) {QaC::QhH g = init_g;act[who].ax = int(std::Qam(a.x));act[who].ay = int(std::Qam(a.y));int s0 = int(g.Qbt[0]), s1 = int(g.Qbt[1]);
g.QfT(act);Qaa val = 0.0;if (g.Qbt[0] > s0) val = 8.5;QaS if (g.Qbt[1] > s1) val = -8.5;QaS {Qcx b{int(g.bx), int(g.by), int(g.bvx), int(g.bvy)};Qbe z[4];for (int i = 0; i < 4; ++i) z[i] = Qbv::Engine::QaJ(g, i);
Qaa Qha[4] = {30.0, 30.0, 30.0, 30.0};V pts[4] = {b.pos(), b.pos(), b.pos(), b.pos()};int line = 0, ends = 0;for (int j = 0; j <= 26; ++j) {for (int i = 0; i < 4; ++i) {V c = z[i].pos + z[i].vel * T.Qfs[j];c = {Qak(c.x, 300.0, W - 300.0), Qak(c.y, 300.0, H - 300.0)};
Qaa tr = (i < 2) ? T.Qdv[j] : T.R_opp[j];Qaa d = (b.pos() - c).len() - tr - 500.0;if (Qha[i] > 29.0 && j >= z[i].cd && d <= 0.0) {Qha[i] = j - 0.42 * Qak(-d / 330.0, 0.0, 1.0);pts[i] = b.pos();}}line = Qcj(b);ends = j + 1;
if (line != 0 || (Qha[0] < 29.0 && Qha[1] < 29.0 && Qha[2] < 29.0 && Qha[3] < 29.0)) Qho;}int ours = (Qha[0] <= Qha[1]) ? 0 : 1;Qaa us = Qha[ours], op = std::min(Qha[2], Qha[3]);val = 0.54 * Qak((op - us) / 5.0, -1.0, 1.0) - 0.026 * std::min(us, 20.0) + 0.000045 * pts[ours].x;
if (us <= 0.0 && op > 0.0) val += 0.78 + ((op > 1.5) ? 0.48 * rel.Qea(g, ours) : 0.0);if (op <= 0.0 && us > 0.0) val -= 0.80;if (line == -1 && us >= ends) val -= 3.2;if (line == 1 && op >= ends) val += 3.0;}val -= 0.0018 * (a - Qcb).len();
if (val > Qgo) {Qgo = val;best_a = a;}};QgZ(Qcb);QgZ({0.0, 0.0});for (int a = 0; a < 360; a += 20) QgZ(T.QcI[a]);Qab best_a;}V Qdg(int who, Qac QgP& Qah, V QcY) Qac {if (Qah.Qcq != 1 || Qah.end > 26) Qab QcY;
for (int j = 1; j < Qah.end; ++j) {for (int e = 2; e < 4; ++e) {if (rel.gap(e, j, Qah.Qbd[j].pos()) < 85.0) Qab QcY;}}Qai min_dist = [&](V a) {Qbe z = rel.p[who];Qaa md = 1e6;for (int n = 1; n <= std::min(8, Qah.end); ++n) {
V acc = (n <= 3) ? a : V{0.0, 0.0};z.vel = z.vel + acc;z.pos = z.pos + z.vel;z.pos.x = Qak(z.pos.x, 300.0, W - 300.0);z.pos.y = Qak(z.pos.y, 300.0, H - 300.0);z.vel = z.vel * 0.9;md = std::min(md, (Qah.Qbd[n].pos() - z.pos).len());
}Qab md;};Qaa QaM = min_dist(QcY);if (QaM > 565.0) Qab QcY;Qac Qai& T = tab();V take = QcY;for (int ang = 0; ang < 360; ang += 24) {V a = T.QcI[ang];Qaa v = std::min(650.0, min_dist(a)) - 0.38 * (a - QcY).len();
if (v > QaM) {QaM = v;take = a;}}Qab take;}Qdq decide(Qac QaB& f, V& Qcp, QeV& out_kick, int& out_msg) {if (f.t == 0) {has_prev = Qae;Qee = 0;Qau = -1;Qbf = -1;}Qbe cur[4];for (int i = 0; i < 4; ++i) {
Qac Qai& b = f.p[i < 2 ? (i ^ f.idx) : i];cur[i] = {{b.x, b.y}, {b.vx, b.vy}, b.cd};}Qcx Qbi{int(std::Qam(f.bx)), int(std::Qam(f.by)),
int(std::Qam(f.bvx)), int(std::Qam(f.bvy))};Qav Qex = (Qbi.x == 6000 && Qbi.vx == 0 && Qbi.vy == 0 &&
cur[0].vel.sq() + cur[2].vel.sq() == 0.0 &&
cur[1].pos.x == 2000.0 && cur[3].pos.x == 10000.0 &&
(cur[0].pos.x == 4500.0 || cur[0].pos.x == 5500.0));if (Qex) {Qau = -1;Qbf = -1;}for (int i = 0; i < 4; ++i) {if (has_prev && f.t == last_tick + 1 && !Qex) {V a = cur[i].pos - prev_p[i].pos - prev_p[i].vel;QfZ[i] = (a.sq() < 43.0 * 43.0) ? a : V{0.0, 0.0};
} QaS {QfZ[i] = {0.0, 0.0};}prev_p[i] = cur[i];rel.p[i] = cur[i];}has_prev = QaO;last_tick = f.t;int Qhb = (cur[3].pos.x >= cur[2].pos.x) ? 3 : 2;int opp_pr = 5 - Qhb;rel.QaF[0] = QfZ[0];rel.QaF[1] = QfZ[1];
rel.QaF[opp_pr] = (cur[opp_pr].vel.len() > 20.0) ? QfZ[opp_pr] : Qgw(Qbi.pos() - cur[opp_pr].pos);{V gk_home{11480.0, Qak(MID + 0.42 * (Qbi.y - MID), 3050.0, 4950.0)};V heur_gk = QaP(cur[Qhb], gk_home);if (std::abs(cur[Qhb].vel.x) + std::abs(cur[Qhb].vel.y) > 25.0) {
rel.QaF[Qhb] = Qaz(QfZ[Qhb] * 0.5 + heur_gk * 0.5);} QaS {rel.QaF[Qhb] = heur_gk;}}rel.Qbi = Qbi;rel.QhI = f.t;rel.QbF = f.Qgr;rel.Qbt = f.my;rel.against = f.opp;rel.Qca = Qex;rel.Qfu = (f.Qgr <= 40 && f.my <= f.opp);
rel.QeZ = (f.my > f.opp) ? Qak((760.0 - f.Qgr) / 600.0 + 0.28 * (f.my - f.opp - 1), 0.0, 1.0) : 0.0;rel.urgency = (f.my < f.opp) ? Qak((390.0 - f.Qgr) / 320.0, 0.0, 1.0) : 0.0;rel.Qfv();if (Qex && cur[0].pos.x == 4500.0) {
V ko_acc[2]{};if (QcX(cur, Qbi, ko_acc)) {Qcp = ko_acc[f.idx];out_kick = {0, 0};out_msg = 10 + f.idx;Qab;}}QgP Qah;Qah.Qdw(Qbi);QdV it[4];for (int i = 0; i < 4; ++i) it[i] = rel.Qbw(Qah, i, cur[i].cd);
rel.QbJ[0] = rel.QbJ[1] = Qae;{int pre_c = (it[0].t <= it[1].t) ? 0 : 1;int pre_o = (it[2].t <= it[3].t) ? 2 : 3;if (it[pre_c].t + 2 <= it[pre_o].t && it[pre_c].t <= 16) {V g_pos{Qak(0.22 * it[pre_o].Qbu.x + 220.0, 440.0, 3200.0), MID};
rel.Qgl[pre_c ^ 1] = QcC(pre_c, it, g_pos);rel.QbJ[pre_c ^ 1] = QaO;}}Qai Qbk = [&](int i) {Qab cur[i].cd == 0 && (cur[i].pos - Qbi.pos()).sq() <= 250000.0;};int Qaf = -1;if (Qbk(0)) Qaf = 0;
if (Qbk(1) && (Qaf < 0 || cur[1].pos.x < cur[0].pos.x)) Qaf = 1;QeV Qhc[2] = {{0, 0}, {0, 0}};V Qfi{};V QcL{};Qav QcM = Qae;if (Qaf >= 0) {int opp_k = Qbk(2) ? 2 : (Qbk(3) ? 3 : -1);
Qbv::QdW QdM;QeV Qgz{};Qav both = Qae;if (opp_k >= 0) {Qai c = rel.contest(Qaf, opp_k);QdM = {c.QdO, 0.0, c.run};Qgz = c.net;both = c.both;} QaS {QdM = rel.select_kick(Qaf);Qgz = QdM.QdO;}Qfi = QdM.run;
Qhc[Qaf] = QdM.QdO;if (both) Qhc[Qaf ^ 1] = QdM.QdO;if (QdM.Qbm == (Qaf ^ 1) && QdM.Qce > 0 && (QdM.QdO.x || QdM.QdO.y)) {Qau = QdM.Qbm;Qbf = f.t + QdM.Qce;
QgW = QdM.QdX;QcL = Qap(cur[Qau], QgW, QdM.Qce);QcM = QaO;} QaS if (QdM.QdO.x || QdM.QdO.y) {Qau = -1;Qbf = -1;}if (QdM.QdO.x || QdM.QdO.y) {
Qcx out_b = Qbi;out_b.vx = Qgz.x;out_b.vy = Qgz.y;rel.Qcf(Qah, out_b, Qaf, Qfi);for (int i = 0; i < 4; ++i) {int cd = (i == Qaf || (i < 2 && both) || i == opp_k) ? 6 : cur[i].cd;it[i] = rel.Qbw(Qah, i, cd);
}}} QaS if (Qbk(2) || Qbk(3)) {Qau = -1;Qbf = -1;}int QfD = (it[2].t < it[3].t || (it[2].t == it[3].t && it[2].gap < it[3].gap)) ? 2 : 3;int Qbg = it[QfD].t;int my_min_t = std::min(it[0].t, it[1].t);
V QaY = it[QfD].Qbu;Qaa guard_x = Qak(0.20 * QaY.x + 200.0, 430.0, 2700.0);if (my_min_t + 4 < Qbg) guard_x = Qak(0.36 * QaY.x, 650.0, 4400.0);Qaa guard_y = Qak(MID + (QaY.y - MID) * guard_x / std::max(950.0, QaY.x), 2820.0, 5180.0);
V guard{guard_x, guard_y};Qaa w_goal = (Qbg + 2 < my_min_t) ? 0.65 : 0.16;Qai role_cost = [&](int prim) {int sec = prim ^ 1;Qaa c = 170.0 * std::min(it[prim].t, QaI + 4) + 0.08 * std::max(0.0, it[prim].gap);c += w_goal * (cur[sec].pos + cur[sec].vel * 3.5 - guard).len();
if (prim != Qee) c += 175.0;if (cur[prim].pos.x < 1700.0 && cur[sec].pos.x > 3200.0 && it[prim].t >= Qbg - 1 &&
it[prim].Qbu.x > 2600.0) {c += 2100.0;}Qab c;};int QbG = (role_cost(0) <= role_cost(1)) ? 0 : 1;if (Qah.Qcq == 0 && Qau >= 0 && f.t <= Qbf &&
it[Qau].t <= it[QbG].t + 3 && it[Qau].t <= Qbg + 1) {QbG = Qau;} QaS if (f.t > Qbf) {Qau = -1;}Qee = QbG;int Qcm = QbG ^ 1;Qav QbV = (Qah.Qcq == -1) && !(Qbk(2) || Qbk(3)) &&
(Qah.end <= Qbg + 1 || Qah.end <= 12);V Qbs[2]{};Qav Qbc[2]{Qae, Qae};if (QbV) {V QgA{}, QfE{};int t_sec = 999, t_prim = 999;Qav ok_sec = QcB(cur[Qcm], Qah, QgA, t_sec);
Qav ok_prim = QcB(cur[QbG], Qah, QfE, t_prim);if (ok_sec) {Qbs[Qcm] = QgA;Qbc[Qcm] = QaO;if (ok_prim && t_prim + 2 < t_sec) {Qbs[QbG] = QfE;Qbc[QbG] = QaO;
}} QaS if (ok_prim) {Qbs[QbG] = QfE;Qbc[QbG] = QaO;Qbs[Qcm] = QgA;Qbc[Qcm] = QaO;} QaS {Qbs[Qcm] = QgA;Qbs[QbG] = QfE;Qbc[0] = Qbc[1] = QaO;
}}Qaa advantage = Qaa(Qbg - it[QbG].t);V Qey = guard;if (Qah.Qcq >= 0 && advantage >= 2.0 && it[QbG].t <= 18) {Qey = QcC(QbG, it, guard);}for (int i = 0; i < 2; ++i) {if (Qbc[i]) Qan;
if (i == QbG) {if (Qaf < 0 && Qau == i && f.t <= Qbf && Qah.Qcq == 0) {int rem_t = std::QaG(Qbf - f.t + 1, 1, 25);Qbs[i] = Qap(cur[i], QgW, rem_t);} QaS if (!QbV && Qbg + 1 < it[i].t) {
V goal_own{0.0, Qak(QaY.y, 3150.0, 4850.0)};V inward = (goal_own - QaY).Qen();Qav red_zone = (QaY.x < 2600.0);Qaa QeJ = red_zone ? 370.0 : ((cur[i].pos.x > QaY.x + 250.0) ? 660.0 : 410.0);V QbC = QaY + inward * QeJ;
Qcd(QbC, 330.0);int lurker = 5 - QfD;V QgB = cur[lurker].pos + cur[lurker].vel * 3.0;Qav gk_covers_carrier = (cur[Qcm].pos.x < 1950.0 &&
std::abs(cur[Qcm].pos.y - Qak(QaY.y, 2850.0, 5150.0)) < 1250.0);if (gk_covers_carrier && (cur[i].pos - QaY).len() > 1300.0 &&
std::abs(QaY.y - QgB.y) > 1350.0 && QgB.x < 4300.0) {V lurk_in = (V{0.0, Qaa(MID)} - QgB).Qen();QbC = QaY * 0.32 + (QgB + lurk_in * 340.0) * 0.68;QbC.x = Qak(QbC.x, 450.0, 3600.0);
QbC.y = Qak(QbC.y, 1750.0, 6250.0);}int h_step = red_zone ? std::QaG(Qbg, 1, 9) : std::QaG(Qbg + 2, 2, 20);Qbs[i] = ((QbC - cur[i].pos).len() < 420.0)
? QaP(cur[i], QbC)
: Qap(cur[i], QbC, h_step);} QaS {V aim_pt = it[i].Qbu;if (it[i].t >= 2 && it[i].t + 3 <= Qbg && aim_pt.x < 10800.0) {V to_goal = (V{Qaa(W), Qaa(MID)} - aim_pt).Qen();V behind = aim_pt - to_goal * 210.0;Qcd(behind, 320.0);
if ((behind - rel.QaX[i][it[i].t]).len() <= tab().Qdv[it[i].t] + 240.0) {aim_pt = behind;}}Qbs[i] = Qap(cur[i], aim_pt, std::max(1, it[i].aim));}} QaS {Qaa Qei = (Qah.Qcq == 0 && it[QbG].t <= 16)
? Qak((advantage - 2.2) / 5.5, 0.0, 1.0) : 0.0;Qei *= (1.0 - 0.55 * rel.QeZ);if (Qei >= 0.96) {Qbs[i] = QaP(cur[i], Qey);} QaS {Qav opp_imminent = (Qbg <= it[QbG].t + 1);int lurker = 5 - QfD;
V lurk_pos = cur[lurker].pos + cur[lurker].vel * 3.0;V gk_move = Qdc(cur[i], QaY, Qbg, Qey, opp_imminent, lurk_pos);if (Qei > 0.02) {V sup_move = QaP(cur[i], Qey);Qbs[i] = Qaz(gk_move * (1.0 - Qei) + sup_move * Qei);
} QaS {Qbs[i] = gk_move;}}}}if (Qaf < 0 && Qbg == 0) {Qdy(QfD, QbG, Qbs);}int seat = f.idx;V Qhd = Qbs[seat];if (seat == Qaf) {Qhd = Qfi;} QaS if (QcM && seat == Qau && !QbV) {
Qhd = QcL;} QaS if (Qaf < 0) {Qhd = verify_contact_move(seat, Qhd);}if (seat != Qaf) {Qhd = Qdg(seat, Qah, Qhd);}Qcp = Qhd;out_kick = Qhc[seat];if (Qau >= 0 && Qbf >= f.t) {
int delay = std::QaG(Qbf - f.t, 1, 31);out_msg = 128 | ((Qau & 1) << 5) | delay;} QaS {out_msg = QbG + 1;}}};}Qaj AttackingExpert {Qag::TeamBrain brain{};Qag::QbR Qbh{};
Qdq QdS(Qac QaB& f, QdK& Qay) {if (f.t == 0) {brain = {};Qbh = {};}Qag::V acc{};Qag::QeV QdO{};int msg = 0;brain.decide(f, acc, QdO, msg);Qbh.QhC(f, acc, Qay);Qay.kx = QdO.x;
Qay.ky = QdO.y;Qay.msg = msg;}};
#define FLY_SCOUT_TICKS 2
Qgs Qcn=std::Qar<Qat,26*QaR>;Qax std::Qar<Qat,26> QfF(Qac QaB& QaH,Qac QaB& Qcc,Qac QaB& next) {std::Qar<Qaa,26> raw{};int k=0;Qaa s=QaH.by>4000?-1.:1.;raw[k++]=QaH.p[QaH.idx].x==5500?1.:-1.;
raw[k++]=s;raw[k++]=(QaH.by-4000)*s/600.;raw[k++]=(QaH.p[QaH.idx^1].y-4000)*s/600.;raw[k++]=(QaH.p[2].y-4000)*s/600.;raw[k++]=(QaH.p[3].y-4000)*s/600.;raw[k++]=(next.bx-Qcc.bx)/800.;raw[k++]=(next.by-Qcc.by)*s/800.;for(int j:{2,3}){
Qac Qai& q=Qcc.p[j];Qac Qai& p=next.p[j];Qaa vx=p.x-q.x-q.vx,vy=p.y-q.y-q.vy;raw[k++]=vx/40.;raw[k++]=s*vy/40.;raw[k++]=std::Qaq(vx,vy)/40.;for(Qai Qay:std::Qar<std::Qar<Qaa,2>,3>{{{Qcc.bx,Qcc.by},{12000.,4000.},{0.,4000.}}}){
Qaa dx=Qay[0]-q.x,dy=Qay[1]-q.y,d=std::max(1.,std::Qaq(dx,dy))*40;raw[k++]=(dx*vx+dy*vy)/d;raw[k++]=s*(dx*vy-dy*vx)/d;}}std::Qar<Qat,26> x{};for(int i=0;i<26;++i)x[i]=Qat(raw[i]);Qab x;}Qax Qcn kickoff_style(Qac QaB& QaH,Qac QaB& QcG,Qac QaB& next) {
Qcn x{};Qai QcA=QfF(QaH,QaH,QcG);std::copy(QcA.begin(),QcA.end(),x.begin());if Qad(QaR==2){Qai Qdh=QfF(QaH,QcG,next);std::copy(Qdh.begin(),Qdh.end(),x.begin()+26);}
Qab x;}Qgs QcN=std::Qar<Qaa,4>;QcN QcO(Qac Qcn&);QcN QcO(Qac Qcn& raw) {Qas Qad Qai payload=fwDecode<13326,0>(U"𐀔񶀰񡹦񰠾񷡌񋀔񻧌񖱲򍝧򃬑񔥫𽾏񋔊𸄧򅦞𝮫񦞅񆇶𯐅𚠎񣗁񆀴񠀏𹧤񘂁񍠩񵠍𑋁񥪠񩼫񕽤𝳏񷃑򎭦񨸤񹲠񞫩򄏢񨰧񞶠񳹼𫃎񉉍񶰌񰊄񳰐𨇵񏻉񝠛񳜐𒈏񟤗񶥔񎩅񇄟񜠗𲟨񎑅𹻹򌙶򊏌񜵇񱽝򇄍𗯗񿓌𐀉񑤃𘘇񴐇𯍢񁡬𛒨🏀𯼧𨾊򏔉𸻹𝆘򄽦򎚊񳻰񓧹𗫰񛑶𳵧򋈁񟬒𺘥𒝢𮖞񚋓񸒰𻸳𛣣񛺏񬞥񀎹񌚯񒓍񪫾𛴀񅶿񚚻񥩿񾌎򈈇񦑌򇋄𵉽𙀕𞞥񟗂򃉬񢮟𴥐񤩒𢻁񄡾񐂀񒝤񊼙𔆛񽄇𴑵򂼩񊦤񼦘𸙟񅞹𚂰𰟒򅚭𼒲𑡕𱗄񮐴񇱄񹛵𭻗񥑿𓜪񥻊񪪠𦲷񸍟𨎘񪰔𮚦񼪊񨾠񊩠񭽤𣉾𲕜񒰔񎝙򊰘񜵿񚦡򉙧񺹖񤖐𽅫񃗠𳶓񆀱񔘐𜚅񁀶𽥃𳸋𯓴񀎴񵣙񆫊񆐼𫡐񩛫𣫆򅥄񆭆𣭱񾖝𷪉񞌃𨤙𪲢񘡬򎵲𬜓񰮀񏙛𚌣𒦰𣤶𳵑𛇫𒶣𚏋񁹆򂮇񇤴񛫲򆙍𿢮𥥎򌣲򆑕𭦳𥡫񇊰𭼣񠞒񜧝񆚣𶀹𰈑𥊪𝋵򇁓򃪃𩆚򈴜񭭏񚦔𩒘𐰺񰭤򂁄򁟌񄢲񙉖𢃴񀆛񙟄򁀞񋳁𓴤񝇱𽙡񃝴𛛚񸅴𪘤𴴭򍟮񸮵񗥬𺜰񑥕񇊙𦄥񛋣񮉚򋢩񄸛񲋞𞖙񝬓𩮕𙨸𨍍𺴜񄉠򉡑񯇕񺭀񐽧𛑂񘆘񬚘񇍻񚙂񥥫񜲒񯙲񽨈򉷲񸉖񹒬𽴵񁢧𻥻񯟍𼦷񸹴򈪿𖎦𙭁񬈧񔻤𶗙񨬟񧺃𮲗񒆎򅊡񪅘񒩠񱍬𚢇񟘚𚮢񭁯񲼶񾍜𴉬񗍨򊳩𛅱񔇕񝙖񔌸񄖇𹵯𔚍𾒳񉇃񡂷񌞀𽤱񽦕𧋔񮡢񁠥񙡝񥛜񖥭񸊼򄄺𲠞񄈬𹬿𨟔𬬆񭲣򏊃񡚣𞬰񟡜򊶬񑸋񀒌񶹅𣂔񸴮𼡐𱾨񉐸񌦎𼭐񿔥񀴵𢅩񸗷񘚋𺘴𑛙񗏙񙻝񁔙𭍦񤋎򆁤𑜦񊜫𥳬𕦦𭫧񪢜񉮑񕹮񽤻𨈔񲲊񲭲🋺򌶫𔖈񮕪񪲝񈅻𪛝񒠮𺣞񵤼𼠋𢗳𿺳񗄆𛂬𗘃𱘴񱢭񕌦򌈝𹬯񹃡񅻍񥾷񦯩𕀍𧓮𵏪𠬧񧹂񓼻𳯨񢫳񨈢𬮈񠭇򈅲𗗙񺪌񪍖񪃤򊮐𗡂𴽌񚭪񞕒𻖯򂲶񂢁񷇨𚤫񳚠𺼰񭝾񃒳𶑠𾪲𙕱񁂾񕤋񩐕𤭫𣒹򅌲🊌𧈰񇸿𔮶񱌻𝿘𚧖񲌔񐭃𭲎𺧺񩭊𓄯𓚃𤮎񻩨𢠤񣥉񗴔𷚴񂢠𢥆𻊮񫙈񅟻񐡩񸓹򅘖𓄕񉥛񐮝񠰜𹾱񡓧񒂬򅐳򏪎𝔜񱪒𦈗𼈤𤳛񺪿򎒵򌩯𤕘𼥰񜱣𮦺𕄂𜰖񷹭񣁬񩴶򌉟🸍񋖰񐦻𜷋񯘱񵊚𬁚񘺮񒙡𰞮𥗈𷥶񐛛𳊳𕢁񓢷񆎄𙘆𬡟񺳠񔤾𛬀𦣵񰐽񷿒𚊨񩤠򌰚񛱪𸉓񡒢񶫲񪹬򊲑𱭭񩜞𤉶𻄮񷶜񼎵񥖚񕃳񪥰𻆮񏙠񁦮񥝱񗬉𹘇񇀵񙣭񐓊𕭃򂕌񵞍񕻒𵒸񽍖𿭤𺲠𧩗񉬾𦴚𾮶񷿅𗢜񥸠𠱚񦍪񪫡𓢉񔏸򋍵񂠠񥦍񛲃񎲡𩾜𓥭񼩗𺖺񄖹񚘽𸘮񡙎𸌸񙠕񝇊񢀘𿔴񹞑𰲩𶕩򂺟񖗬𾺌񅿋𺫨𦧗𘡋𕥐🯽𪦘𚯶񷡐𣄺𘅒𾩈񩝨𛁣𕕉񙘾񋜜𺁧𪄱𛁊𑔦񁪢񍑟񸶖򃘦𲬭񡪭𭜯񎒧𲾩򉘳񇒨𥷿񅨋𠇫򂋘񓀭𖋑𨩚𔟙񳫑𠪂񣚡񆭨񙻨񁴴𞺒񚕮񳩱𢶤񔾚򋹞𵱢񓀲񢥫񜜴𽸶𲻽𒇫𼓰񭒰𽀴񵡗𑑤񙟨𶠴𙚑𳪭򅯝𔸧𡃓𜪱񕖽񗬻𧣉񥚦񥡰񏈰񪁠𸮪񐓁򏄆񞲜𚩤񫁜𪺬񙀓񌣢򎭨𛀲򇆈𻈬񱈧򊌡񣖋𚙫𲚥񂲹򍝞𹖍𖘏𼜲򅎻𼪷𫅞𢼣𙧱񆓆񴽰򋫻𿙩񲊬𵄹𾋻𦿘񂮥񓜌𮌵𨝛𺪜񯩍񇇻򆣧𺢞񬱩𲷖򅶜񺫬񚐸𣞴񶖞𛅌𩕫񼭜𐐶𽢮򇔾񁨸񍢇񕋊𤏊񇂵񱝩񖲣𖀍𩀅𕎡񜣉𦋷򀪫񥿂񴎊񄧫򁌎𨇘񼨰񩙌񟢤񔖠𮱌񺅮𲻧񀻩򄍊򅝼񊼙𸆛񚙓𡶢񠨻򊆡񙀳񲔐𸀙𫤯򁬖񯔛𳚧񹃅񍃬𮢭𕞖񵝙񔃈񶩲𳫋񫇔񶨴𵕊񑊣񨟙񮩦񩇂򆯠񦇟𐭦񓭘𐳎򎑏񤤈񯩣򊨘𡗇𻸏񈗁𐪪𔤻񽄸𔙛𿈭򍬸񴔔񛔤񁞴򍜋񀶺𻹉𭦥񅝧񉢔񥿟񗼐񜹉򄢙񥦡𮬟𪰛𶯐𡿲񵮤𧂛񂫤񹥲񖹊񨍎񆭎񺑩𫒬񱦹𻀓񞈦񚅛𫦊񼾖𿚇񅚑񔕃񸛘򁘄񃒷𬨝񊢥񞖝𲦳𙡽񗢼𖐍𥅫񨠋񅊹𵣉򏫥񤭾񆃯񶢾񄬩񧋤𢷦񯹚𨆽𕷟񮯐񪽊񣀥𠞍򌰈򌩶𲩞𩶒𻖬񩰱񃖇𐗯񺞘𑘚񀎲򁉄𑺂񔝣𯎯񍙪򊃢񾈄𦄮򉲓񝛅𖚥񤭖񠜄񟠙𧄅񶅩𥅙񞸌񡋑򃍩𫏚񄫀񢙣𢸔񹁷𼛾񣑯򃂀񽦔񚦅𤁌񩧭𾥿񻏸񉖉𾦴🃨񙸓񇓄񁮹𝛩𺒺򅸙񆖭𱑝񚫋𵜩񎬯𾩬񤲟񦛯𯭜𨎛𹜼𲏋𖯡𢔖񌮲񭑦𞰇򎉔𬝞񱹞񺳦񔖇񫲲񐐞𓝚񮆙񼚘񠘍𷓔𡢽񟻳򇑶񁲯񽘛񊥅񬖽𰔬񱝩𕊾񦁿񝋵񜆱𩓐𢕧񢪙񦚀𐇋񤰾񤌨񪯞𖱊񱑘𿈊𖢞𞮎񜡕񓅊񜕮񲚆񅼰񺮞񶥤𜅌𤸛񮨣񇥾񸷵񤗋𹺰񋓮񡰫񧛉𷰶򁅯𣻐򍧮񉼏𱥩𵊰𵍹𷌠𧯮񶡎𥁦𑌈񤕜𤴠񫪢񆁁񥼢񶦼񪥳𣇁𞽨𤗦񭑚𛂢񙦎񗲣񕘖𚓓򄅀𼊎񷈮𿺩񿂥񐅴񥚆񃀹񩜂񰾒򁏷𿺧񍝋񟃁񕎛𫼧🪰򆛋𵸪𵪐񨐢񤱧񓶮𜪗񥿠𜪜񳕨񚿅𒿘򄢒񱥟𪞥𤕟񽅜𸁚񃁐𴥖񽠔򅗮񂉤򏂍𘎭񟖐񅾱𹩏񀞇𔗄񄌨𩙣񯚠𦀌𷪵񕚩𴂅񖪜𬌷񦻡𚐷񃕽𾋳񥐙򌮘񲻞𤞂񢧜񎯤񠅝𳏇𗕰𭠪👌𣞥𦴮𜟌񹖴񸔽񦕉񶊗񶖠񁠴𙐱񏡇𣒏𼎴𡙣񂢿𕶢𫎒𭾛𷓖򄠑񽭠񡱋񰲐񷟲񉍉𨆘񠨻񨐂񂁣𦾚𔵔񽙤񋓍𯬺𚢊񞱵񓂳𳓿񛣢񫐮𱟟𹶏𼌰񈚂𿃴񾊟񾾚򏖺𺖨𽓹𔗆𻷢𚪓𥔛񁒦񶃒𔺄񅗺𐂷񕹼񛬂𨰑𼱗񔦏񍯛񨠤𸳎񲙷𺵯񕡒񂡪񢅪𚝂򎦝𛩫𐁇񺃮򉆍𝌋򋚋񁏹񛒁񞻵񽙄𻼶񱝧񗎚񇊭𶸲𹢥񟳌񥺗񒶡𕜭𺂱򆢴񏌔񦓝򈣀񴚂񷋽񤹞𢯂񬋪򎵤񔾞񆫲񷝩񻎧𓶑񦄒𣕒񳄟𕥱񚛑𷴟򏺆񉔜񝭔𗖻𳂰񟚂񗸓񮞽𺪬񑟍𵊪𖠿𡈓񑇡񋻃𥁨𙌠񦖙𫸍𢹗𤋋𥢔𼬜񡸎𹦺񪓚񖵆񝉩𪻼𖰐򆥢񷹳𓒑񳕶𽓿𳪪񙀫𦅯𽊯񡚔𾹭񓼜𲋊𽗇񀠲񵡱񑋄𛻳𽜨𱤩𺋍񅺌񂬊🹹񾢺𕴴񛊍𧐚𠩼񓃞񏭧𧄚񮮀񰝭𲵌񷋪𘤖񳵴񛄂򈴥񸼳𔨐񒐪񛶔𸙎񘒏򀛛򉰔񹵸񤕂𴨰𹖉񌈙񂅠񌖸𵟹𯃅񆇴񹌒񤠏񴳌𕭴񗬦񜡠񕌲񴠱𬬆񩑢򈫨񡿥𩦿𝱕𖨠񧑩񢵥𓆖𧽠𦁜𲇾񴕝𚤍𪲽񬌥򃒶񘆓񇔴𶆲񤰮򏢔𜐅𻂵𩝣񔃛𵱰񱲡񍷿𛳑𥽘񅋆񈳺񦱗񥈞𚍄𫖜𶪾񤙚𭤱񥐣𰵰񓥯񢝁𑦿񦆨񦍞񃑠𼖀񜩄𴸲񣇕𿵼񼌒񻙡𻱷𚾈𳰯񷙱𼈵񡫣񐊷񿆙𿔰񹣁𯛋񕐾𘪯򈜮񠣬񅟛𥫯𧞙񼰠񤃡𺪆𦳙𺭎񭍫񙼜򂇣񴩮񰙫񓅫𓕕𪽱񻥽𩊕𝆖𽌮񭕛򂰛𸡏𙁭𑕌񅖶񑞱񁟘񇔐𷮳񡡟𾚡𥌯񣈮𤕿񘢺򅘄񁌞𩠒𰶱񶮱򇊋񥪡񖬪񍯜𩼜񟹚򄦈񲝦򂨰񺮨񜦆񘁤𢥌𰵻𛊬񉙐𾹇񥄐񺽗񶘭񂮳򅤥񧠏񾟝𽖱񵢵𘺸𶎬𹶡򍷟𯂵𖥖𔋠𤼃򇁹𷋹񸭪񨒜񴳓񀤦𯇉񮴣񌵪񚹑񺳚񸕡񜡆񦝬񃃹𪶊񻋆񏵧񺣶𹦈𻩐򇚆񄃳񗨅𲤓񔝽𼠰𥝓񆞩񷺾𪖬񝅑𗃚񵥞񋬍𣲯𻒋񶋂🋀񨎢𝭆򍻴񾊱񣠠񪤢񴩯𲺎𷛗񂱬񰹢𢈭𑵪𼁏񈤔񪢕𜥌𚘋𖘝򀅪򊣿𚝋񟗏𼼲񹣡񎴸𦐭𱶴񙡡񂋃𴫢񓐒𭋋񵳏񕩌񜫢𩖘񼲄򇉥񍊓𦌛𞱖񵧞񷪿񡂛𺮲񠭢񚩓𽮠񓃆𘁋𲾧񣕲𚺋򄫽𧁴𬵃񻻗񳙗𸎬񑏋𽩫𩒗񁖶񡢫𱂽񕣴𝒒񑠕񖒽񥰿񠬢񅇤񚋊񄎌𬋚񪛝𴰱񣌦򄢻񢞟𴰞񑵦𪫹𡵹𔦪񡉛񺬖񾄮񻧯񃦔𒈺񗕛񜊳𦓢񉸢񳃈񽝙𻙁𼜶񩚋𹶩𰇺𪞷𑧙񋲮𥲨𚛖򀢶񦻧𴨙𯬬𦻙𥮰񔍮񮍢𡁙񌮮񨝮񆯋񚾌񔢮񨭕𢱔𷅣񋇱𘔶񪨛񹣬𹻯񷘩񁽑񆀠񺅘𣕘𾘮񵕃񄓐񭈹񍨻񁇇񝻊񆊤𜵀𱣭񬛄񥩯񱉼񨙂𜾒񆦊񗈧񨥠𼳤񱉧񴀲𥻠𬡈񛕘򋂨񿎅򌳬񟺂񊚁𗕼𻓍񲸐𨤤񹵖𛶋𞕚𼢵🟲𤶃𼔂񂔤𹘙񆲋𜘏򄈴𥝗𰊖񖂎𴌑𦜷𩹖񅦫𺉽񦡝񺰥񫓬𾊺񡮞𾪸𞕘𲿇𫂠𨂮񙑣𳀮򎶈񹴗𺨌𫌽𖕑𼈐񺚭񁜯񖊉񹦚񪙵񄾺򅛇񠗉񪝪𦞽񝤙񠓍򅳃񋊽񵈈𦊋򅟳񲬔񟽢񎱿𓚴𛍺𩼛𒴞񷉭񷊇𹶕𜭒񶹩𢓕𞕸򋁥𾈖򊐡𑥛񚤲𺓬񀱆𬒶🋈𔕆𴜸𹭿𲖙񰕫񏀶񹨙񒛎񵐡񻲅򈲫𩣋𥳘𧋡񣵾򃴢񢷰񁬙񨐠񶨲񦣳𑄶𣥝𶲴񮁮𢲃񧞙𴟚𣊁𓄪񕶛𼇮𜷄񩔺񤅠𘨬񠚎𸬸񑒎񽜱򈖶𼼴򅞫𫊉𽀞𴬤񩤫񋳃񄨫򆈖򆐧򌛷񇓛𽫂𥇘񨪯񬈋񽧣𥌙񞭴񧕠񁻑𗏑񌥆񦁣񻏏𘴺񚎤𰅎񂤘򍕿𜕊򁖨𿊬𯖆񞦑񾖬𺤮񱓕𴪤𵑟𨈭񡡷񅫂񥷞򆼕񏻿𛹕𖔶񜩁񧂤𠰹𱦵񋬷񢼤𶨤𸹘򏁜򏳝򈡴񪙬𺂆񽥸򉗕𨠌𪝔񛥏񚕳񇙡񁋢񑡝𸍐𼞌𼾱򅨇񁖗񯚦񇔬𙞭񍻋𦁷񂧦񘥕𔺷񴮑񆋫𧸳𞎶𤙧𾋳𧊙񠰎񩵩񉤪񙐠񒴂񳉯񂲠񺝢񀕀񟩸񣁽𲖂𻏐񮶝񺘞񍕴񺤷񄗠𻼳񑤷𣰰𖒩񀊻𙗽𢊋򅍔𳲷񱿸񷻐񥰐𪋭񆘪𡲷𥚗񊫨񥾣𞫪񩚃񝂟񥯛񌰢񩍭񢿤𿕻񬟸񔉫𻂯𑖠𝇬񼸰񀲁񝖭𜕌𲚲񀲺񒠳񴔸񆐀񅊸񕨡񃢺𴄅񎤼񱍡񓡸𥛘񆻬񩇦񆻔񅮻򌌸񣹢񯩤𳃦񪎝񧓢񶩴񮙥򃏨𴯔񴯠񵱪񳋆򋅄񛼄񅔇𛉃𯖧𺡏𲚭򃹋񊇆𻃎񎘢񆬴񵣧𠡖񤊓𺞲𕠕񉒔𖄶𥢍񤊊򌃬񥇯񳊷񥥁򂿉򀣢򎧰񤹟񔵈񎽞򊸗񨌝𤬄񬝓򃓈񘆽򇜖򅍏𓈣𡔼𽄑𖸪򌫏񰕔𙆋񥔍𽈨𧃎񙧉񈟴𳢲𹇕񒪈񅬰񜸼񝏱񁻐𖋦🊁񈘵𬊮𥱇񙌎𥀛𮧙񨵥񅭅𢉑򌱄񱕰𢹑𜛮𼰞񬄽񺷿𖵕𼋯񫠋𘳃񁇄񛕳񟙱𼭸񤿟񚉓񻘧𸒲񅔯񀃊񻻮񄤵񵐹񘲸𴟨񃻫𘈄񲻼񳱱𸪾𤠚񁤺񸤡𕎙񣾛𔭴񹕭𦵳񷶖򄠚񯩫񛙪𹖨򋆗𕔞𻣞񑕽𝀆񶖯򁬚񾁾񹆸񪘾񀎺𡤑𣶋𾗤񇼪𝪬񦃜𵄙𽴓񑊑񪋞񆒜񋌌񥕜񭀸񓋏񔇫񣺣򄯜񨳒𸤏񓃟񬯸񳙽𲖇𴥽񵛼𒍮򀳱𲆚񼡘𜔘𭚍񟵝񚹱𪕧񃚵𓠄񗄏𪜮𷒵𥐋𾓀𖪎𷊫𵁝񋓕򆀤񨇚񩃽𽁖񕯮񋬡𨵚񂳋񭺑񝄨񪇖𼩶񰑫𓄦񵱑𼖼񂽢񂸩𐥚𙗌񸦲𰸮񖅾𗣌񬔑𿾱򇂥𻫳𡖼𸐯񉙻񠯉򍈎𬼬򅢻𪓎񃧘񸼥񈏢񿣝񖐜񊫏𨬗𰪋𯿗񩩦𠅚𮬀񷡞񋈀񁓢񖝐񤙫𺭧𦅯𹅕𘬉𛽣𧖨𛰫񯒳񂐆𤅗𹰍񠓘𾨠񩑉𡧀񬀲𶈲񵥩𓒩𲓏򁯢𬘟񂊭𵱺񇭑𭱺񸖋𵙋񗬉񩾛񴴢񣏫򏳼񤂝񚮘񠅪񫙼🭱񠰪񺕲񲡿𜴷񘅴𭱰񱑷񀆕𼍯𶔦𿈶񇨏񴨲𝐔񁤺򉟳񉋄񝪍񈘇𵀝񉻉𵰹򀋢񨎜𻈔񴯢𞩽񨢝𖵫񬚋𽅢񡌢𖩘񪙡񚠋𗂌񒩰񓅭𙡒񔆠𼆡𽐑񋀁񔆕𚒌𷚝𴑘𺠍񲽘𠒱񀲻𽘉𵏋𸢹񄂼񽙉񇊹𥮨𢼾񷭡𑲢𶋈񦊫񩟡񂲼񑉌𩬺𧯘𚭂񧙤𖚞𮾛񀶆񨵟𚇊񱦬𼄜񤥾񫞃񐦥𙱌𵘱罺񝑺񛵔񒘫񅒯񑢡񐜿񬊃𽮰񙞁𼂵𵃉򍢉𹿡𜂸𵗪𞌝𧻴񂾁𱍨𹫎񤓡񔟾񝵨񠯕𡭗񾯢񬉦𪺜񋘐񣜌񗅢𒜻𝥯𞍨򍴼񠭫𸖅񘨳𖖑񁂯򃛲𜩄񘝥񂔹𽜥񒣈񆇰򍢗񵄱𒻆񥠎򁬽𦖎񂡃񕉾򉎃񦻗񤲵񴍖񝨟𮖙𠰔񡩤񢽰𢦔񞑌񴵱񣅤񸖵𘹚񙗣񻊶𵕇𛩌𶖺𻙸񧉹񓴷񭙶𿆶𹡉񏲘񣘭𩦬𹧩񆳋򅩒񭽑𤽎𴢑񖤋𦭏񦑟𕭉𻽺񕨠񤰢񒯀񵭮𪲋𘽋𨰶񲙴񫌌񌅶𜆪򁠰񢗍𭦈񻢶񲕲񸰎񃃒񟤳񸖶񂜶򍦑񐍴񲃻𸈭𙩙񣚴𕌾񔋻𘅽𻒆񤫯񯫩񨴁񉘄𰩘𢬁񨊡򂞐񴇬񧦞񚋚𾟬񲥛񑺱𙵫𙥰𽜚񓜚񟕭𹢎񘴆񡉅򂇤񚒳񪓝𼦶𽡱𓇫򈛬񁆶񭫇񁣗򍮕𿶘񵙩𙫋񵶂𼪧򊟵𚀊񳂢𻊲񥐣񤮍񶼔񃡬𤲛򄮔񘑡𪸘򊛷𚑠񢑪𚣻𙥖𛘘񑴁񩞴𹦋𼂭𬛪񃣶񎥍񒚕񃘓񅲦񙠥񈷆񄙿񏆾𵧁𾚥𖦖񔝈򁬋𮳅񵫲񆋀񟸝򌦞񰍬񅌝𥁙𜬄񩱓𲰕񗎏񨩜񩡖񚉚𩥻񙡑񄰹𓴋𕥨񝉴𣙩񼷧𿄦𚍊񱘩𾀭񙑡𢔞𼔠𴜰񹤩𲻖񕲌񶸳񰜝񡲺𦫧򄬞𫮼𽂳񇹬񞋗񨛢򄰢񸡯񸁲𛜞𲪶񎡢񲜎񻅶𧕀𼁆𚕊񷵁𚓋񚰮𻙶𿥽𼟏𗔲񂪴򉤑񶿮𰒌񁔱򉬃𱚈𜣿𣈗𹄍񒻛𖦕񲭋𡼛𤂜񶆡񐋇񦞝𔡊񭰥𺣲𠚚𐰜񮥫𙨋𢝶񨙆𹕞𪰄򁄵𺉎𪢄򁥑𧥨񜏓񃗏𻱷𓨁𼊒𐗱񁘱񉕣񌟇񿣒𒰭𹢁񎢨񶆐򉛴𸜜𦪄𕳥񒫔񨺤񕩵𭧙񨨶𦰚񪮈񪵯𞁹𬞋𔵢񈡈񂱠򈔃񻓇񌰎𢪌񒅷񻋗𗗒𴠓𚶃񹷕𠏓񄜻񩐓񐣕񪎦񌬶񅮛𺃕𶋚񡓵𕆍񊪨񶇒𦌦𤆛𣍞񦲞𻌘𨅏𶮦񯫯񚁑𑯙𴮰񸵗𒾒񔖥񜇴򋮃𻄞񯦍񻦷򀗌򊥸񷕵𙓋򂑝𿾲𧜋񌙆񏅬񂼬𑡁񈲸𾫂񛐪𑩩񁚡𖧅񞫬𦁮𾑕񔱽𞧫𨶘򆬸񸕧񡦥𦜛򈮸񸁞𺺣𔖉򌟮񷍑񳏟𔄂𚟬񺊸𣾤񜣸񜁴𾚶𼣹𚡯񲀛𥗰𦞥𑛅𮆣񺯞𵰲񅒇񆊶񕱜񜪧򎶢񙪢𵻙񦭙񩖡𿽁񠳮񣦚񩫣𮤢񷁞𢬔񪉐񐯢񩡜𪐄񨆢񜔔𬵥񫻔񸅔񚨳𱕓񴹄𔴢𸩰񊖾𬆯񍚡񛢑񈂄񊆳򅦷񊂺𦋤񡀐𥔯񰊉𶈩񬬮𥙹𩶿𠩅𻌵񧋢񨣬񩹦𷧋🎒񒥀򀥰𒙚񱔎񆛺𔍁𚸲񱶔񚬳𕺁򁀾񕨀񻚖񘚎𱼱񓖖𝗇𗞻񂢯񹞍񀲅𶐂񱲌񥁻񁣒񵿁񼧆񀡕񪣺񕂍𸪷𢤗񒭷񫬵򏊔񢖡񤱞񠡱񪳱𖈀򌞈񰭥񋃑𠔤񼬉𥾸񳔆񄵬𻊎񊘲񀞸𫇢𑓯𱗁񀜷񱦉񕏌񨉋𜸿𩟣񄺬񥟮񫌞񀁚🣤򆞲򆬗𩋖𪱲񩋞𘪲𥲙񨯲񞕋񞆘񜘓񆙶񮱧񛄂񖕙򊯸𻼷򂣨񥶓𛍌𭒔򀋇򉐕񚲳񩌚񀚸񭝇񚨣񸈮𼦲򌭗𼢐𥥨𨶐񝺍𱺰򅐣񌋺𩐮򊡎𶐻򆉓𨛙񼬔񩉩񙽼񦪜񢬴񡭜񒟂񺍟򄁂񣑾񃀨򂵴𛙊񙵻񜏸񙥚񺗶𞗃𶪩񽌱򊥔𰗴񇪯𱢱񐚫𳁣񯀾𕆙񛲶𥳈𢋣𪦚򁣘𦟧𣍌𦯙񰭸񲴫񬥍񞖟𜡶񮕢񲣳𛏴񘧜񯅗𣎌񾦵񛯴𙾘񙯲񹆜𛋭񊒕𹢸򆛌𗤪񹛫𼐷𩞗񓖝𥲈𻲤񉝷񆫉𶇺𨬛𫕒𰣭𥯸𶨱𧚍񏱔򂜟񿋞𦪘𦭄񁥎񎛠񿃔𞠐񵙮򂪰񞶅񬷶𒩗𛙛𞦀񚎔񖗥񁚨񔑵񽽘򀘚𴊫񹅩񛨫񒆐𶢲񥤳񃳔񅵓𓇸񔌹𥋕𥵧𩊮𣗛񃊧𰽸񊨊𤒔񲛺񱵦𷿛𒌐񤲜񳍤񪌜𽤴𬂼񴹺񂷠򅥾񜃔񛚎񒃃𱷚𺑐񯔿񃦺񅨬𞍀񣜴𾎱𙨁񊻉𖚺񍦤𙶙񑲮񆊜񍉬򁌒𦲕񕶾𷪟񩪢𚬇񵡷񞤌𯏜񖲐񱕠𒮒򇻺񾓾񪍳񚮋𪅸𻧟񢜸񹆎𶖷񛊒😩񅔯񮁓𲓒񫚖𼲶񍣯񥓏񫤻񈂨𑟭񀓎񶭂𒽉𣊞񪚨𶍪𢬴𨍚񲰳񃞆𷩵𨛘𚵆񪹢𓎰𖏚𔻒񉕧񺫆񸆭񌊖🜯񔀂񒕱񼝴𶕋񼖞򄁠𛡨𼍒𾼲񥤧𱫄񦚒񃺲𵩩𰋙񕴍򏄼񕐽񹊟񅈋𒬉񟰾񄂾򄳢𮉈񨣛񂫴񳗔񆅅񕊢𺲈񖥄򊕠򎾯𬋐񞦁񺕧𣥂𺡏񨹇𼎽񝤣񛥴񓘀𺾮񅙍򀣗𱗷𭒎𱝕𳻈񔆩񥎌񝑱񉲬񕝝񒌧񄽠򌓆񧘿򂉜𥩜𐭉񶻀񙁻񧸢񠩾񆍪𓆞񬝵򌭆񯕯񲍦񨦉񼴖񈒤񘚊񨶙񵅔򁕙񃊲񿽥񶗷𒘓𿔴𽥱񚶳𒝩𩌤𴩭񍫇𦐨𕚯񎍖𥺺𦽈𕨏𪚕򌰴񕶟񚍫𨎙𚲈񦝛񶤐𗭗񒷔񠕝𚪂򋶮񻙁𕈟񓬺񼅳𼲰𾔨򁀻𒧙𻡎𓒩𴸶𵠋񆂂񕓪𻴪񑨍񌊧𶜉񳿖𔨕𨋘𵝊𩬈𧭲񗼂񤄟𧈎𦳙𰘾񳝻񿫀𚯕񌣾񷥭񻄆𡎔𰻤𚡾򂻙𕦓𙑋񋙰񧹤򏵶𜚍🙄𽸬񳢮𙱆𭟑񀀷𵩥񳪾񾘄񁬔𩸏񧛐񶕑񰪭򈂲񝠭񴔡񠫥񧟠񴬷񄓌񧏁񩗟񐯘񱝝񪿸񰙝񾆞񖭞񊳐񕵭񛉣򄀋𚡑񗔓񜤎񓕷񂣮𾖥𰓭𡗯𸮲𩟧񀣗𩳜񍒦𭉇񊢶򅦢𻌆򎓧񯚳𥿗񚪊𨨚🫟񺾳񲌣񤤠񮳠񬅬񓖙𛭏񬷰񲵦𫕔񆕹𻎜򏴡𪈄𚕭𺹰񜕗򀷬𣠒񚿱𯙅𥦭񙫡𧋿𻚸𽊴𑈽񜛠񖂔𛜯𨉯𸪾򆌔𥌞񞃽𛹾򄺳🊦񣥡񊬖񱽉򀒭𕯛򆬤񜱖񂓨񚝫𙫚򂥞񺵖򋖭񗰵𞻋񐵨񎇒𜽬𫙜𾄴𫛠񴄵񷐷𹔭񑟵񂻛𕻌񙼨񡭷𤲫𥭘𕋂񨞫򄺇𖑶񁬗񨄢𼲕񲉮񤊡񨃢𮮆񫉠𫉸𽕾񆮒񬡱𒅻𴕭𚦌𮠻񉞰𯕰𙪨𲐯𼐳𛫔񚘱񄕸񀒶򅠛񂏆𠳴𜄣𝢹𶚷񵥢𙜥񵬤𓊖𦷸𕌘𡢚񮨏𧉅񜨲𧭚𢯴񀕧񶆉񠕎𪪤񫹤𚢹񥵪񛐺񵤔񺟟𖖟񛮳񏙂񀏒񋱦񻰶𼚒𿘭񙢻񆽮𲖿𴪆񅙇𳒳񖾍򀱐򌔃𖂴𵄗𴉐𩦹𜑳𤹨񠬴񥪤񴟾񵇈𿎡񙐧񶰊񱁣񚘪񈮩𐂐񃡩𣉓񤆼񼉗𐗫𜆁񱵘𻏏񐚍𺄴򏥨𤢩񐔸񄮲𽣉𻳐񅤌񈫁𵂉𻲾򄵃񚋕𸼢񸺛񕹍񶩖񞔚򊮠񭍤񄃳𡔚𤨒񩕙𢪹𵚊񼄂񿭴񺠿𩄺𺵿񐶱񋨸𚤞𙁊𓘲𾍧񠥟𲦑񗙟𿎵𡖗񆎻𱫅𡬧𱗽񌚩񅋛񉫼񳯐𕺙񷌰񠥴񦾚򀐱񉈋𵋶񩧣𠦴񱙥񆍎𘏂񺽠񱡗񒤳𯴵񻩠򈝻񃼗񸖒񛺔򈗳򇂩𘀀𘭫񸐢𬰮񹠏񢄤񧖛𺂭񑉭𰢠𔯥򃛈񔽙𤒹񥴏𨌅񨎡񖲁򅉄𙊠񨖡𲭨񳁡񍕤𬿡񬥤񹁣񛋃𲭹𨈀񖽹񃍐񆶝񼲘񖘬񬧬𞕒񽈘񝘌񅢮𧮖𖜩񑘬񅎶񥀃񕋖򆖠𡲫񝫑񌫀񕮎𕫞񉰼񻱅𴤇򂊳񣾝񦲆񩆴񃮉𨨔𜭼񐉡񳁎񴃙񀟊񩙣񚺲򇅚񻠴𳭓񉶠񅶥񻨳񠙑𿴬񂚶񑒳񽎚񀶱𽢵𮿊񪄘񃐾𵗁񠚱𔣕򁫇񀇗񡬀򅚃񴊊񥖞񩬼񗰽𬍜𤍘𢯰񴁲𾟐𠧃񢱖񿽰񺶖񻥲񬌆𓑞񫅄񷄎񶣹𑕜𻁐𼐇񚈴񿗬񄖺򁥓񱦯񔇌𺞻𕧡񐓔𥽟񝰣𹜅񯳣񥨞񮋅𨰚򃴻򅡑򀈾񥗠𨡦񴻙򈡄񦧞񤳎񲹜񓐒񶿋񎐔🥖񲻷𐓖񛽓򅗕𦌲𱕇𜥌𣔱𽆭񛦥񗑍񓛵𾶳񉄫𢂣񶤵𨼿񑙝񈳪򅤄񎬳񆭗🢅𷢙񔫁🖗񆤴񥀃򉎮񥬚𴮬񤱦𫏐򎧱𮘘񒱯񢴌򎆚񘩳񶴤񂨀񰆍񼝸𲗵𼏵񈡅񹵻񞗕񁸱񹠕𱇉񫯻𱤤񵙅񀲎񆅛𶹸񘆵񧃾񖀎񰬗𨋜𴦨񷆓𥬼񨨡𘲢񷱦𶦝𙖃𲶾񭁣򊻰򋕕𚝯򃁡𒪃𐣑𛨊񮘕𾿸񻶓𞵫𣘨𾼰𑬙𭄓򅁛񅸸𑥽𘋃𒕝񼴡𨫻񟣗𦟗񕩚𩄳񯐠𔈶񇬭񦧤𠧞񕃣𝪛񮇟𦩈񤹟򊴐񀕷𼉘񎑻񲆏𒵛𻛰񏸴𞵐񑥫𚖬񦕶𺼭𥟫񌻮񱖑񂆲𴳕𽢳񕤱򋖛񡊫񕲼񵋿񔫕񇱦񰨚񧒠𫌙𧓚񸪋񭫇񡊮𣤘񦤜񭭨񒥆񻠑𴅘񾅭񢺭𒆡𻓠𶏡𨋔񣆗񹹓񵏷𼥶𼑏𶕬񠗏𻎱𭙣񞯍𱨢𑪢𵜽𡒾񕰎𧫑򆳲𡲖𦆗񎬙񨰣񜮛򈮅񵩘𞦕𖓂񜝨񎑥𮐎񘧦񳤹𲾦򌆙𪛸񅐡񚞉񤶚𽛌𛘍𽊸𖡯񝏲񏖿𾘶񹥽񏧷𯁼𵬯񙱙𠒰𔺵񍾐𐟁𙲮𵗩򉆍񧞟𹌘𐁒𒋅𩃗򌱄񲹣򏦴񐏟񼪰񖍤𛉂򊅹𮇬𨙩𻍆񙆀𼯰񯗫񿀌𑄽𛾊𔕧𻞮񣠾񒓌𲟥񄂰񽝍񨪵񦩼𕾖񉮏񭳀񕬜𷋄񆡇򋜁񗈽񠉄𦜗򀯃𲅕򀁺񣩢𨭠񩅞򂫰񱇉񊚪񟽇񳎾򍄘𛁼𦽔𓊚𭕳񻚙𮗹𼧳񔻊񒮓򃔞𾀤񥣫𹞛񍃕𠘪񱥩񡻌񔺍񣼌򎔦򉊘񵄒𖋲񡨟𭲃񢥚𺫼񨝞񢪲񤍤񺻕𖐇𨻊񠠿񪶤񜖇񋐴񫌊񚱃𸖖񻉸񈚗𼋬񒵂񺁖𴘬𻄱񵊗񇈽𗀷𽘳򉛯񑃅𦇈𥡉𰧱򃳜񆝼񄬱񦉜񒜰񥠜񉫘𧕛򀳂񯅫𯋣񡓟𜱮񠭳𒳋𖞪򁦆𝩘𻟖񩆯𜅬𖗍򃎿񳷸񸶷񈚏𼌴𫚛񢄯𨜇񂸹񱜩񓫒𴮧񮩈񙘹𬊰񅸛򉊙񇫔񺱐򅣒𩐊𤠖𺪥񖹸𨇐𦓛񴲸񜄸񪽅𡾛򂯚񝝍𻈵񍤹𽌮򀃃񂭸񔦧𔺭𧘊񄟬𬠞𖉬𖕘񁖳𨷏񉓕񍡗𵜳񝧩񔢛𶦙򇽑𦶧񖂣񄔛򃊡𧪘𬮾𘁱򆉨𧹚񺪒񎅎񲱴򍀢񚢴񒑯񺶏𬶴񻀼񹝻𣚭𬥤𼤯񜘳𹾘𐠥𼠏񫘝𽬱򀼏🯊񋏯񌼱񙌍񍣄򅸻𮀼񌛿񛫃񅵜򅫎𩡙񍮥񢎝𤭱񧀝񊩤񴙔򁍄𑒙𲷆񯭫񓁻𲆁񲓢򏽩񺫕񓵓𙥫𱯾񃄠𩶓񛍳񄔡񂼰𿡃񵟏𠕐𼼬񴨱񙢯񞶕񔌳򁐋񈛖𦁈𘫷򉄫񇩍񴃑𷬊񩃞񖱏񁉚񉀏񠲡񤬲񠉘񚳻𖖙񰑸񹙥񒳂𼦮𻏏򋧊򈼈񝓪񻽷𥗰𽏸𾁯񓯷𽛍𻀺𙤁𧋒𲧱𐶺񹘩𩫏񥷰𢌒🩑𸢑𔛴񾊢𨝚񓮑𺸔񟊫𨑕򈬊񹍮񧓙𵱡񶰐񦡡򂶙񅶷񼀞𒰔𓴊򁖙𼠑񀚣򁤞𒐠񽢹𺖚񀮯񅧍񈸑𚑘񎔥񹘥𶚞򅐣񮀿񌻫񝡯򆮴񙊴𪿗񂰷񧒡𨫁𪓙𞱌񷝠񛉳𙮛񸯚񼑧񒰒񪋗𲑪񒹙񫏼񇕂𓻅񴆬񓬐񻗩𛎋𶘍𿎸񅢻񘓎񼛝𻨦񅚏񉢽񥑜𧀣񭯧񋒼񖅮𚫒𦾘񔣊𵊪񉫂𩖙򂧮񠲈񐭕𢍐񜤠񥹤񑾃𠊕𐲈񱕟𺟏𣤨𝂼🙎𫸽񰦐񚥓𴗡𸽵𑅡𙗬񜘛𵚰𥝇𑎠򆅴𙪹𡄣񊓅𥎨𯉤𞃘𘚃򆄡񔍖񧫢𹬍񫕍񥈨񦎛𚬮񫡕𢤎𐕀𔨾񫑜򋂐񖵳𻁄𸙛򋸈񼄫𺙐𵘰񽿾𴣠񾪔񪖔𵆳򍠷𻷲񯋀𻒰񥜺򀳀񕗽𲡿񭨇𻻄𤆔񺩣񠵚𔥕񔰍𨩖𧋘񖭊񩝢񡆮񑁠񞪺񨝜񢴔𳕴𴐒񛽪񚻺𫥰𚶊𜖑񠙝򀆢𔳫񄗴𽢰𹄑񈮑𓖌𸖫𽤩𱒗񵸛񮊋񈩫񉺯񆇹𮫭𨁙񠁎𥂆򈋓𧢚𐭵񢙆𛦀𜧕񺳢񫽢񂺀񯒑𞂺񭱩񺮞򂦙𻓬񭍐񺐾𕅒𸰎񐕷𾺱񩩄𜭥𔕆𶖰񈪊񿵩򂣀𒜪񑑽𳚮񅖻񦹄𤎯񩢬񥙟𕈳𤬛񗬽񩖑𑈔񦘠񤱞񰅬񢼓񎀞񦠲񦵖𓆒񿄭񊸄𔈼𚅊񢥂񻴗񕘳𿝲𱁣𙵊񈖨𵒩𝝙񈟗񤒶𧰱񡇣𲢵񵸡𼢑񽐩񃺮񴅡𓊩𧥓򄨿񠆾񱊶𢐚𶭎񲑥񥽏𪇘𠨈񬩤𒳂񛞂񮕖𕡈񪑬񕅕񻎵񬖴𾪞񷤱𚮊򏘭𼌰𕐓񦴮𝓑𹐩񩌣𰂵񎗣񬺙񥛧񎲻񵃏񕊁򆸮𑢣𖼅񤋰񟑙𦮐񘺩񠨄񡓡𨪔񦵂򂝜񵍩񖣚񭅥񣁄񸥮𺈋񙷕򉦐񮵷񹶳񹐊񀜸򏺭񝽓񰈽𺤰񅒟񒲖񣾖🬯񱅁񆃏񥑎񉨞񼂸򄺶񦝝𳫬𧚙𒫗򊕳񋪂񧄠񮨠񡝪񦙜񬳏𠪄𲥠񲶖񲅘𺆃𯈛򊠀򋕩񛲲񍗺𾐯𥰌𚻊񫔠𺔭񱝋񊽷񈁀𹨳𥛓񈋉𵵩񵖅񴀠򋋕𴲸򊪜𨎵𗏭𓞴𳪆񤣞𠯂񱱝񖛇𙝗𾫤񢑫𒳪񔭋𗽔𗹅񊜈񛅰񙔳񧹩𚖊񉳇񻼷񿙙񀀬򅒷򊀰򍕲𰆵񙣹񏲚񤜇𪠬򌷃𼚵񖘍𶋧򆣲𯁤򅆳𢬅𧝙𸭝񪒖򇮧񥛡񪨜񩵠𚳂𷐻𪄲񭙢񓆚񴶋𺫿򇞜𐦢񋕳𙮋񢖥񀁰񋢉𑩏𓖅𹦴񭈟񉫇񣋷𓎥񍣺򌳒𕸅񳗌򊶏🪬񄥻𳋃񧐠񭦛񉼶𬩊񧙢񌠪񡕤򊙬򁃛򎢂񨙛񃁨񤵝񋇀𷙷𪪴𻦊񼱖񼔾𲑍񰣍񸦗񫄣𸰬𱉓񁟝񨇔𴴲𙡵𺂯𕗭񷑼񙘝𯀐񶀱𖂄𠞘񠩻񷜿񌊒񞪙񔬎񘓟񸥤𦅔𨧢񢱣񻂖񰥼𴅾娛򂼨򍕯𻈯񕶅񜀪񯤊𗫬𼖿𱨮񽚼񅦬񙒭𴾯𭙯𥋉񽼍񡸭𽕩𡢥𦇧񚫸򂫧𶩳򇯓񟬤𪗜񪲳񒂚򏢦𧏝򌡴񨅠𛤾🣔𘃊񐁛򋉘񮵑𚃬񉗺񈉘񙥆𼙍񁓆񀀶𗯼𼗭𞗞𤸳񝘅񌢓𫅏񀸬򉢻𭫘𵮚𭺋򉘪񾃽𶍊𕭁𥕚𲝁񤵾򉦮񤜝򈡬񳁦񦢱񩭊𔣴񣕣𺑯繅񻡧񖅚񢃬񉖇𛫫񕖵𯱲𑢲🮩𒕺𽆸񙞱񀻱򈁎𻄰𥘿񗋌񖃵𺠍񠋫񷫒𕡕𵊭񪛡𓜾񒴝𪋂𩑗񀯘񳫨𴃓𑆚񚲲񜥫򊾰񫭭𦹆𜵄񳁞𩣱𽀎񥓊𰭜𗆩𽽐𗗀𧔳𕠮񕡑򅚟񆤶򁎟񘙶𵕏񧆋𑍉񄓁񴃡񬨔򉚲𩺚񄰛𐭈𢟙񸰴񩇥𿃧𧵙񴮔񫹦𑲧𔋶𲂲񙡭𺾖񨵸𻇟𒆉𨩃𚄑𜧩񣓌𼼴𲡣񓹷񢖽񂼫񵨩񍮪񵹤𴢤񕝽񊺵𦆧񾬂񈖚𖣭򄝄𷫤𜫔񇳔񬔠񆉆𧜖񼲆񪁌𑼭𱫍𜦲񨙠򋁱𓕠񺫈𔄤𫞬񞥳𻵎򇕹񹺗񿃵񻟖񭘇𺦱񙘻𼛥𯍈𻆵𹊹񚋑򅩫𜾣𱅝🲥񵤁򎫇񡺂𵱋񃭻񉊠𤃚𸱆񪧭񶻺񤋛񂩖񠕡𺴎񿵓񍽞𒝈񛔢򌵼񚳳𞳽񡐒򁆚񛷓񲘗𴮴񙕥񋜔𽐣񂐷𩊯𪛅򍖴𙾫𥾟𽪽񤪿񖋿򇓿𺙕򆀴񊬜񢟟񢯃񪫌򋧔𬅚񔩲񱱖𫉑𞂑񺍜򆁤񺵾񇕩񗒃𮾇񩱴𛶕񕾰񕕂𼾷𦠴񽨺򅖏𽲋𕣽𳆡𓬋𿖪𝍽񍒶񅈼𓚆򈖺񟺊𖟄𚊎񡬝񝯹𔨤񛍞񨒜񤠘񨵣򆤈񰹢񘡎񧁪𻉖񷤷𽜡񦽲񻜆𱅩񼟗𴗂򂎸񯵲𸆏𷙴𺊪𩘕񑜪𱉔𹢲񅡯𴊢𕙵򍪿𽝍𳢷񅨪񿊃𧉘𞀚𐩦򄫨񥨡񴩆񊫢𢴰񞑛򂷠񴑫񃇨񛕥𙇦𐉰񫇵𾵸񽊷𖘈𷉍񝴯񻃖𨗢񀎷񫔑𸣩񸒑񆶝򅝓񦫚𼠥򏲧񩜫𫫙𦞷򏫜򉀼𶳅𲹩𣌊𚛛񞲝񵊨𮡐񢯣񌰴񱡬𚭻𱰓򊋾񽥱񚴒񸵯񺲘𩪷𠝽񄆒𼊭񅚰񀻹𲬴𼿏񥖳񂐶򍁯𫂹񢭉𷫂𽞱񁒺𕾖𤜰𧪆򎡪񔸍񶈩񨌡񥰻񊼹񿉯𩼕𪭜񨡊񦁄񲺎𜢬񐝨񊾈񗦑񭑁񛬜𚫂𱖗𚚫𳗿񲉍񤁕𝮭񋘹񂜯񑨗񘖸񡅢𰾲񙖅񊉾𥥶񢬄񤛻񃂨𤷕𶊷𤾹񰮇񐪝򏫱🣖𘬰񭳍񾺫񞔟񶲾񧵲񂁀񤅶𡫾񢉛񺿦𱕵񹢶񄖭񩫼񰤵񺟷𬒊𼦯򃘐򆜐𶑍𻴮񙖙𱋈𮆍񮄾𩒯񆣈򅪃𴉃񇏉񠻟񲴠𦊑񢮟𒩎񪠠򉣛񙴚𶦸񪝞񂴌񼿹𶎊񬈬򂭨񕅓𻟯𺟐𘰢򂃵𻻭񈖏𼙭𼴻𱔯񕔝𻺳𙙩񎭶𒤨𜰌𤩓񁀾񵩱񒼬򈻋񇒦񵉲𢌴񨱖𕰈𙪆𣯽񨝡𴬆񜙟𒌋򅉔񢤼񪑟񊻠𙵆񙍅𕴱𻀶񰶒𼖰𿓎𾳟񕤪񷤸񽘾񀺨𱑏񐭵񶍡𸞱񼹽𺲙򆓼𛒌񈓧𮳍򅲤񆋚񦢂𧧖𔧕򇬱񦏠𔱾񠻣𑬠𦁓𒬐񯅢񪲬񸖔񔗐񬵼񋊡𡶂񚴱񲚒񍾶񉵝𼙪򆖤𶐮񥡁񍨨𶔶𳂱񵑁񖚴𭤄𗚆򁥗𷂡񦎠񕬒񵮬񵩷򆰳𛬞񦣢񞳕񹪔𝬈񭎞𼲂񣁟𒤫𤸏𦄈򌑭𺥞򂦧񚠄🋪񲱦𹕴𼜰𭚿𽰴񘾼񿢶񦗧񁘧𝪅񑇉𕆃𒦢𵫍񠃇񕢎񏬙񏬏𙊛񖊞𬩗𤍚񁱿𒰲𫮄񤅠񠨐񣅧񪻁񇼉񺪢񒥡𪸜񤆍𻧸𖀇񓼲񵅝񻄷񰗖𻺿𚡯񴘖򇙍𹶯𭛋񒀈񈍎񁀬𱝝񋚦򅠚𝷎𜦩񀣐񥧯񧋒񣝟񲴵𤮘񐭸𩃛񲤖񴍠񇿋񭫜𬤸񉹟򋂩🖁񙛞񭎆񢸥𦅇𼢮𕷼𯮵𤄩񸨹𓜫񀨰񭝮𔅧񣞯𽲸񵈑񯛙񺪋񮊔򅟓𡒾񕕾񅈐񧠃񙒲𗚥񊨲𤉚񈦒񸣈񖅒𡝕񪧠񲥕񫀤񆥏񌨢񯕭񲻗𕄰𹘍񅷧𙜁񇖌񙤰𸖢񄎶񵻜񗼰𴖖𾄳𱟝𓎹򍄙𭬩񡢇񒚲򆈔𡇕򆓮񦂕𕀵񶬐𠐗񦮞𳡇񾫚𞆗񂢎񧙡񂅴񷪌𴭺񵱍񺴮𧵳򋣵𡑟򂐈񚥜𙰩񇓻񁁤򍓅𻹎񌔈𺤰𹜆񡾒񓖄𹲳񩖛񃃋𵠘񾞉򈎏𥑭򅴢񃌵𨁚𕀆𥞉𰪒񣚝񸰌𼿣񁂳񖵥񲮶񪙜񚳳𨦀𚆶񒍎񡅕𩆆𻀰𱖙򌺆򂅱𚠌𢊱𸴴𿒨񊝲񯓷񁌹񵡡𾂢񾁼񥸒񁓏𚢹񆌋򁫮𨋀򎀷𥄸𑬐񪥠򀮑񞐦𚧢񧣜𨤊𾝦񚯺񙪄𺑈񟹖񺆾𑕡𹍍񛢓򈶰񆅽𽄎񟗍𸿯񁭛𷄭򍗈𢖬𝐍񐶀𕝷𠮕񉛛񉑼𳊉񥩿򎷆񰊨𕑅򌪙񠴠񠪾𬇨񸉒𢉖񚠌񥁡򂻖񿭟𒬴񃁨򂲠񶤰𩛙񨘨𒩢򎦄𻃎𬘽򀍱𘑬񙱓򈘅𷆜𹠩𢪅񌘋񆊱򉙯𨲵񥣗𶗬񐜅𘢽򅅓𣊮񧤠񉑐𵁚񗨳𡀖񜚬񥹐񫍊񐕦񂱞񮅐𓄚򂳄𮍪񶌹𪨴񭖃񸦷񂔃񹦖񪄋𹬐𦖍𹜬𕌼򍋵𿔱𷪬򉘗񕪺𞘥񋜾񁓃񈪸𕤥𶧮񄶛񎰡𴣚񄩦񣇣񐭈񜔞񷤙𡙙𘬰񠭫񂹨򌉌񢹴񢝨񂟏𹕴𼂏񆒗񋈐𳄖񺖔𨖷𶌱񩺮񸛵𨗏𻌬𡣛𳢺𿯷𯜨򈠻𲒥𥏸𞻯񆻺𢚄𶚺𗬆񞋟񤥐𩴥𛤢񥨠񈭂񛁘񪺻🪚񾩰񷉪񃐗񈕗񌒹񲩠𺉶񆖀𼏐𤗵𼜑𦱬񺠷񈔫𻴶񩠩𳹆𜏦񌀯𕉝𪪵񵷑𴽉𜏅򈛌񕰽񠪚񦉻🰄񕼎񁬕𨧖񒠘񧃩򆁛񜳦򆬂񣍪򊐑𙽋򀟸񁝼򊹀񅤳𻓮𸕎񀴑񎧯𹤎񗖬𴄱񛌌񟆱𧔜𽴳򍚋񋂀𽏝񯌔𽚥𲊼𥬷𛋌񧇁򎢘𵯨򊮂񨙣𤯅񫃈񆥅𤣚񦪈񩡤𒶪񲞤𰠜񐵯񹴇𻵉񖦴𭦶񐪪𣗀񻕹𳒾𸝝񩴵🖨񈕀𾰩񅙓񉚣񑡙𴾯񍥫𪫅𵳹񲚖򆴆񈊡񥦐𖥉𥬑򌣋񙓻򄬾񪫢񞱜񬱞񞆽𑘄񀻔񱅢𲿮񓶌񉆑𓬓񪊴񋦏񺑗𤖁񾶜𯆭񝕑𙒦𾤧񜄗񧴖񷆳񃬰񱜱񕂚𔻖𴷨𡟿񆳁񥐐𒪗𥄙񷱭𢻙񅬆񥘡𖥘񭟢񛊸񢷞𼯪񨭏񒶢𶽝𜇆𐁻𺨾񞅟𹝮񛸭񬢔𣔨񛱳򎘩𵾴𗅛񾩭񼗄𣞲𽜡𖂴񵍆񵢲񕣁񌒨񕷍񲍌񄊵𬨽񓲾𛌃𤋚񎫶񼃍𰯞𒈖񢯴񩽛񒣞񝰫񬈴񺭴񺻖𕖔񽃸𕰑񊍩񷕰𜧭𵛁񇑴񱮛𹄯💔𱦰𡜻𿢮񔮹𩘭𝠽񆚝񖁮𧪲򏐯񔺤񅾚񣊖񦥣񥵀𱞛𳎶񦥣𒫌񙽨񖬴𣘒񌾮񲭣𛊛𐣔񋠺񓤣񓃋𼕇𻒉𬓴񽅬𷀽񞥴񍒓𽈸񙙈򈔵򍈊𶊹𕛩񓂩񖈦𑪢𰕙𕉸𥨇񑬤񪣿𙠧𳈫𤋬񦊡񢴘񦉭񚰳񐘜𨬖񗵤񲚗񚞅񞐔𑔓𺴿𚵾񛞴𚴧𽻽𱵳񺤹𫓇𱜫𝟬񧗪񑓏񃦹񕦽񕚺񬹔𮠢򅥇🚠𒀕񬊞𦪖𼰅񔍾𼋑𦥚𜭗񗠂񖡹𥒚𬱈񣩏񲶚񤑎𦝖񤕭񱁖񂥵𛇼𖎛񲀎񎖊񛜵񗘈𷷳񼻞𱕮񔒫𸘳𽏥񆮷񷙮𢾣񁛚򇊲򆓄𘻸񘐤񾚤𕟤񻫗񪯠򍭯򀲑𸪡񣥣񠬜񟁔򏈊򄪕𶥼񪹦񂢈񱵷񗧳񙌧񂔉𚔭񻡷𗖎򁎲𰅎𽩰𫘶𴠰򍩍𢒢򋘥𷦶𥤷񇊦񶥑񑱑򅕣񙫍򆟣񪪯𤒛𲁒𔡶𝭶񪬠񐰲񪕴򀺾񟵛𨳢񚥪𺶿𑕆񮻄𙁃𒰪򁦌񽁸񀴓𡓫񊄯񼬸򎖗𴮲𯞓𿄅񢗩񀸲򅝧𤢇𝼊𖒒񝤭񇛆񦉀񇌪񦷬𬀙򅩤🬂񪝛񆡉񮖅𦁕𧖙𺳐񶥵򂽹𤰇𼘎򄍴񳀷𗵽𛬪𻍅񑲪񁶔𚇌𩚌񁪳񍺀񾳗򃙖񁊦𩟶򀺿𽾫𪾦񽜍񓩾񤿾񤛿񸢙񩻟񄀋𣉿𣎙񵴨񐜛񐏂񫐜񀭊񐭩𗁒򎍐򂯀񱡰񊰀񖖌𬮪񥉙񃾑𯶣񜚒񴕷񀖗򊥪𹕮🗛񆐳򉞣񕂚񳈡񋞸񙩵񖃕񶀪🤍񍕏򁳐𥫇𕬆𤅚򀳅񦓱𜫩񢦣񨲌񚧙𿕥񔹞𞴬񫩝𓄛𗔘𼇤񊥹񚵣𱥱𜁋𿗎񋆯𕴄񻘷񰙲𼔭𷅚𚚡𘘵񃲽񩘷񨳘𦥽񽂹𕃡𨓈򅄃񆫪𦯮𗡝񅊛񥫭񨢞񌰨񤾿񨂜𡊕񢩐񡼹𚗺񸂱𘍆񬡮񂰩𣅣𜖛񳨒𠶵񼅗񜙔𐖆𽻱𽚝𳰎𰔺𯆳񥚲򁧅𺄝𲞧񝔹𵺳𥔸񲫸񧍒𻲢񓊌񛋶񧠢𯱹񳚠𫭄𨒘񒲆񦡟񺟑𤆄񪿠񩡠𻋮񤳮𪒄񆵓񲞧𫴬񼖶񗙰񂅏𭑣񙞳𫖮𺞮𙝑𲼊񶕋񅊸𽂹񒚟򅕣򊈦𩅇񧒋𴷉򉬏񨎜񄔴𕲖񣉎𣏔񄨼񸽧𗨖𡤒񒪬񫝖򊐙𑦋򍙄𖭉򊡉𚄃𛕫𳵠𠑜񿗒𚘪񴕍񁢢𧗟𓒢񐘨𿄵𥝇𷓄𭊄𥮪񉫟񚪲𤯧𱊧񡘐񬠷𵆨򏪗񥈞񄧥񝥨񞀬𩍚𦶠񬍫񲳃𖭫񎥠񮝦񢊵𦆒񹵧񦘊𱪗𪶛񺳹𽔡𾵱򎺆񐇐𻛣𹊬񱞝𸏄񓇠𝌤𭚓񁪷񥝯𻼛𔨴񱹏񦑰𑫢𦒕񤰈񰊮𡯼𦖗񪭒񡝢񒪷𖉇񾭎񡭌𲳮񦅣𝀻𾅕𲓎񬓳𻣮𓖱𿍥𑳀񝩲𺓷𼲱𥓅񁄿򁃬𵺦񹙽񕃈񅽃񙽫򅔋𾓂𕤵񖋫𥟙𿮦𕫥򌪭𣛑𾪂񘄻𽁲𒳛񾰀񪱢򂼉𑭃񛋾񃙈񢸣񵖏𚄫𷙚񏘿񡵺񜘲񌖵𸨢𣦄񥈕򍑙𷒰𥝯񕺟񥗷񼆰𼲵񋊻𥳥򊫇񁲴𒳣񕅝𞫫𣞗򌰩񛱊񆀚񩦠򎮤񱹞񒮝򎨢񼸬񨽥𚨊񓃾񻀕񟠼𡿍𥅺𙷪񡗩𻔥𥽇𚑫񠐰𼴴𙠥𺢿񹧬񉐬𱓥𑲐񕾞𗩈𑓵񿊰𕮥𴨨𣇙𒫣񈜼𕩞𦩗𔥦񙩑񞹵񷛠𾣾񷭊񪙌񴓡񙣏񒖀񡕼𐕐𼠮𣔍񹞬𪃊񝎓񧗱𿴪񕝫񉝬𢅡𸼴񱚩𷣈񕩓񞉒𠨋𣲝𦤗𰋢񢏜𳘮񱼰𫊏𤢐򆦈񭓤񌻬񔏘񚰈񨡟𪹜񤕈񚃐񉩉񺿮񤥓𚬪񾷹𹼎𰅤𚊪񎖪𸼶񟜘򈀜񒗺𿒴𵆉񄒿𥯉񗐜򌹟𧉵𔽅𼌊񥷚񴁿񕍼𪫂񦕝򌨭񘀉񙥁𘤕𨩢񮝠𲜒񺁎񖆂񠙪𫂔񃕈𻏐𕯮𻾄񾃞񻦕񠖬𶕳񸘹񲋖񫙟𺤯𙡉񈍷򂸉񊠮𵜡𰺹񵤁񸪿𚹕񆒲񵩡񞋥𣗘񻰼񆉌񔪨🅓񮭎񳡛𪐖𮎂򎪚񩉚𢼄񧴬񊬢𖱦񻻵񯴒𺃮򃔫𾟜񥅨𸃎񽔽𲪯񭕃񕡀𙚮𰀤񁣛𢋤򅎪𯟃𜘩𡛒𦖈𠬫񥛡򃐐򄗵𭈗񬬘񈮔񰛘𯋇񮁩𬨨񨝡򂴈񾅞򈿦𷕰򃅨񎤡𙢪񇷞𣚒򀷄𻬱𖗲񂰯𣦴𚏦񈒕𿞹񁔏񡋜񎉦񻺧񥩿񣪳񅰫񰫓񧂮𝨪񅍼񧍈𦃗𨮽񲠃񐂧𦙓񘱆񷝯򃊑𡤩񘆖񶕰𛙋񊕗񝔂𗲛𪿭񁖮𼿏🖑𿎬񮸤𑄈񟙯𱐬𥢏𵿌𐊉𘤺𝫝񬢻򅥣𳻮𢟲񳚭񖄫𓪃𦞚𝳌񒷚񫭫񤶡𔫲񋱑𲧤򄒒𼭴񒭢𻀇𓤽򌟞𣝩񃢠񫕮𺌌𒒟𽸄򏴚񿫳𻐏𸤄񑡷𸵅񋃋𴔳𭢻񂫏𵷠񙌋񘫹񒛌񔯞𢪣𧗲𭛂𳪘򂆉񧐢𞭠񠙣񹺪񗿘𚱔񠙖񲪎񙌠򂾤𭝌񊣠񽆉񜎒򅴰񹄅𢴝񹩷𽕖𾈬񛔙񫖕򏕳𿈮񉌷񅪉񍦅񹺲񑚡𭲼򅇓𗪅񅼌񺳼𔺄򆊞𥓗񨥱񱶾𺈞񮳣򆧸񱝯𛏢񌟣񬴺񢙣񢩭𦴖񽆗񄳿𪘍𨔾񛅒񻚠𹶰񂱎𰗎𥕅񆂶񹑥񃬨𗤽𷖪񽥱𛒤𶁹񜛨򈏶񑣺񶃱񃫓𤍚𺭤𨡕񣉱񩡤𞰪񲽟񊻖𲛇񘿨񫕖񺰷𙵔𽉣𾠍񚘪񱴐񜔳񖖅񆚷𥲜𾩏񳚟񀎬񕬁񮖘𫑇񃰷𵉍񑛪𦢷𙂏񜥕𛳚𵀹񨭀𝈲𰠡񐢞򎭍񫑢𾴒񴩭񽵶𕣓񼯬񩵯񃄑𚶀򈝤񱡲𲁾񽶲𛎬𚹛򆥠𻅖𽚰𑚇𴾷񇤙𱝊񄖰񂦰񥨧񝻍𕚅򌆓𵐕񑺾򆞓񻌖򄸝񇢍𕎆𖫩񩢡񠰞񒞲𚌫񩞢𴤨񘹧񊫔𶪝𞝒򄥦𫃝𭔘𗱻񝖓񂸀𽴽񚪱񨘇𫱫򉽄𹾬𚖀𺂵򅩃񇯈𙀧𔚑񱦝񁚸𖃄񓛝𥣃񪒢񵚑񘪱񦃢񈲌𲇺𸥘𤎙񖮔񨭜񺹎𢩇񶸠񃭰񢰤񶵯𪀕񿈚𒶺򅴹𛧬𐘈򃈄𰶎𚒫񯖿𳶵񕥿񄓁𕛔𺖴𑡩𱛀𵪒񥹋𬵗񹋠𦕇𮫔𡽺𲀍𥗩򉬎񝾛񮮴񡁃񂡈𙴐񜱰񓽝񳄆񰦊򎟞񜹊񢔵𗕿𛯪𸖞񿸧򀕪񺛷񓚮𽾰𫠿򁽘񄖆𸊳򁙃𺁞𶏮򍦓񴨑񓋅񤠟򀫫񦅐𲫍𤦸𒬚𧶘񮬩񲯽񲤙𥡙𖵖񰝧񋝤𡈶񄘺񛍠򋁠񽖄𼠍𝾺񁈰񂕩𼮰𰘸𿇦𝽟𵏯𴙤𱸳𝜵񈧋񦄓𤖲򁦣񐛁𤽨𢜃񣜳𹂜𥼧񍩍𦨛𺢄𳌇𩬼𩔘𨭔񲥙𛄃񣼕񎨴𹔦򃁀񈅼𬊑񝩰𱚯𤵥𛾌𝘄񲬭𶁥𿃎񾚣񄀳򁡃񄿀񮊱𿐱򍒻񕢣򆈲񌔳񀥛񲒾𶗸񘬓񧿀񣓒񧮟񡪝񨯣񖴾񮃤񧟂𨫔򄯠񹝕񋐁𥖖򈤦񌦂𒧚񛕏񺝷񻔜񳀍򍕊񛳑𚎤𺢰񋠨򄍛𔓇񂖲񵜅𒻓𭀳𴖢񕔕񙊯𕯕𣫰񾓤𾩋񳭱񃪖񢯛񪵘񪡁񂂴񧜡񶁄񩍥񂓙𓥟񔆼񡽣𲎧𑶠𻴝𧬱񰜖𲵙𼧰񢔝𻺷𚤊񸊸񴗐𲶰񉟃񈢿񒪛𐦼𙙅𲣈񵯁𝋡񘮀𶋶񒾽񊬞񪧢񒮖񭑫𧨠񦞣񂨲񰕹񢈺񲇏񔯐񭅳𩭔򀶂񹚰򍴮񋟀񜅛𚦬򁖂񀰙𹆮𝹫𾔅񁰸𥠏𘊔𱌘𸲴𬝋񎹲򅻤𺉉𐡙񝂭񅚼񆭉𥥲𮌕񆀋񨋙񠮢𜫪񗯁񖵏𠅙𘚘񦉚𺱖񒅶🸶򆁥𪗜񹦇𺹬𱶶񅻾񰷍𽫏񭘋𿮵𣦥𞲢񴝔񀰲𙐭񈲻𽥭񳾲𽌭𽫅񕃎𘧮񦢆񻂢𥱧񷋏񧩠񀰝񠈚񄂥𧼛𖠈񘍘񋙴򃭜𾭮񧵛񫁤򇦗񻙩𘦞𙓊񝵿𺔯𹓾񁣲񈳕񻝕𯘈𩰫𭁫񚿓񅺓𱾰񉚛񤊟񆄼𲜘񒔥𭛯񄃋𶭡𥜙񬧑񃄩򌉽񨸛𬵀񺍄𚙌𢽌򀫜񪹑𠻔񔖲򊝧𹸫򊡸򍅷𼑮𼖏𸌓򇥐񘞲𡗣𾘬񍜟񁙫񯌩𱤡𽟵񅋈򄁊񦛫񨐣𗡦𶂉񲪑񦱂𺉡𳔙򂬝񧫤񆱐񍯍񳭑𠯓𸩚񯽢𲄾𴝝񓟄񀁑򋏧񅵧𺛎򅘦𐁠𾆉𻒏𹙄𷰫񩖧񗭐񬜳񁒯𡜛𺪗񶧱񄦦񭗻񑃎񵜐򋫎񈑙𯒈򄄓񡫙𥀗𾲜񻝄񸤖񣩡򆴄񪽫񚰝򍽪򎧦񦕣𚰺񣦌񙗂񱽊𣳌򌖊𻌯𒐐𽏹򍸨𸆬򁑇𺈮񉐛񋂢񂓌𐐶񵋽񌒨𴐚񎚼򁓚𻛮𕫖𿊼񪊢𯲫𑤶🮹񦛜𴭾񢽢𗒚𔋎񴻊񭉭𡬤񂅧򋋱𚸛񺑮񻖘𚰭𐓔򁜶񿔳񚇑񍘍𲄫𥒯񔻉񽐣񃮴𕢭񎪘񖡤𔓡򉫲򂛘𕩕񩬋񨣠򂝕򅉳򂩚𦵒𰦔񙑊񬴕񑿙򂵖񠽢񊸈𣥍񽏾񽉨񂺀򀴻𻔯񇯤𭐢𩅓𹭰񭔤𬬮𥒶𹠨񓉐𴔴񱑅𹻅񤐟񗸴򍃗񋲜𖋤򅩏򄖞񧐣𦤷𑋓𞜒𦩈񬯂𺆧𣁙񄪚񭉐𚲆񺔋𲃞񥅯𲔶񧦊񚯳񯮙𒷺񽥣񙺔𿗛𼦨𰸟𙆊񍐑񀂲𝡝񆊝򂸵𩚬񅜇𷛄񲹀񝬇񺂨𸒥񵆁𾈰𤶔񋱉򂐿𓅃񞔜򄧠񝕡񚕈𔛗𔽚𾵝񀼠򆖔𹦛񏁨񒗒񊄧𘲫𹔫񪋬񕣀𽕰򋗇񇔭񍒗𥯁񁖔𷲱񩉫񆻅񥌰𨷣򁳏𕊙񖀭𞊗񦎂𗪝񀌛񷫼𥗕񲩰񲉴񃉥񔥤񨱰񆅥񓀲򅮕񨂆𡁱򊰸񵦕𚤊񊸈򀥷񪶙񼎗𢕙𵲲𣡍񀛰𠔯𽪭񡢛񔳄𮉲𑴣񕬕񇂯񕙮𶫭񇾶񞚚񅉜𶋆񦴝񪮐񝝦񁁎񠯤𢰮񘡣񚾧𡠈𲉦򆉱𺓎񪦗񻊧񪸪𨺭񆶓𼊎񛓰𵏶򇨕񵴖𭖋𿾵񭟣񌲡𑺋𓐠𝣽𰪏񓢽񞙘𳆅񪣀񅦋񚩯񪵠🪳񰲞򁮚񧶟𞱀񗭢񯕷񩉎񞫞񠕠𩸄񚆆𙦐򍍸𻮖񼶍𻄏񯖺񂉣񧓏񘐳񖔅񂄶𑎛񍨽𘗳𰤮񉖋񋻀񇃓񘼱񌇋񩻣𥾷񓉍𧏴𞄛򃳵򄌋񧃟񦪼񲅨񳆞񫍣𸪼񣡱𚱺񗮨𾍦񻕅𢘄񟥹𺋐𭖲򁿶񁖹񚖴😵𸄲򋘙𜑠𦐨𺤭𽤕񔂬񾋌𒜥𭾓񛚎񖈛񨩤𧊸𥘭𤺘𣊦𤣘𪰕񡳧񊆑𥅛񚬮񀙓񫁴񮽧򆫈񘉥񡳌򀅱񛹤񌊲񣢼𒓨񜚲񊖡𫛳񫀥𓂋񑘻񂲩񅝳𣊠񪘴𼶶𑓡𹻅񦚰𫚴񹚜񎛉𶐙񪫐𜛑𫰔񯒝𡉜𡙘𖬪񟅠򂵋񹿕񊢌񙕑񪽽𣵤𫚍񧘎𚓪񀤭񻇷򍙰񸆨񭂚񹋕𤗚𹸴񵔋񉌌𹃝񋒹񭊯񆲷񵜡񝋦񸴕𫓀𴾹򄭉񦦁򈷠򂐒𳆫𨙒򄦐񭋜𐸔񠏟𒨰񯡪񢱬񵾓񧦺񏝍񩧤񪃺񜃱񎷓񴬌𧔬񛕒𛖼𰲱񁡺񆣎񖋠𷲰񑑡񅊭񤝉񣷉𵙑𰢶񵀐򉇛򄈕𖸚򅉴𦊼񨚠𰜭񰡍𹢒𯩚𦧦񨱅񣀼𼃴򌀐񫩚񚶒񚕝𚫘𴡸𹄾񈅞𚟋񬐟𼕮𩅌𕪍𠕅񄘳񡒳񃆤𓉲𖚫𹊡𻢴񕙍񲊆𔎩򃉳𵑨𽊟𢢏𞬏򄖵𺫁𡍕񆤜񯅤񣑵񹳓𤬲񖩙𪲌񏅵񛀞𕠈񒉣𧕴񼅶񰘪񁅖𿅥񙞱𢖞𽚬񥕳𨹌𱃝񁨯𭏮񮊅𥃾򄥽𰞵𤚮򅦳𲬪񨳞𸭘񲊀񹬖𠑙񒨪񶽪񢃊𝪑񖱰񒑑𣇜򎦥񉛼𭈇񊭁𓶷񻱘񠘞𛪨񾕦񺨷𡖆𼶶𣠱񜳱𫠀𾖨𡊻𫪳񞈟񑟇񑎰򅫕񥿍񞈆򇴄񧡥𵞚񰬰񣩟𠯌񳊈𧥄񝉠񲬚񱭤񂾸񗫛򌚸񕩪򊐉𛵲𜇋񍑃񘂻𥥧񗲴򄖺𺹴񽠽񾥸𣖨𦸯𙋡񌧌񤥍𧀢𭘣񛻐𵦹񼷩򉖎񌣟񔈞𻉽񦈚񃯥𘼢񬨕𥰛񦬤񤙐񻁹񖅍񀦠񝕮񉾗򃔰𩽩񡐏򂡉🅒񷁘񏙧򃵼𠃆𴤮򇓚𹰰񡣡𽗥񛂎𴎹񽒵񛳑񵂊񋊪񔾹𿹴𣥘񏊻𞈔𐝰񅺚𹪏񪟡񀭜񸡴񙍄񦘦񌪐񧹅𛑂򌽐𔉒񇅴񲤇𰦗𛊬񄘪𨫵񊔿𹍊񠘁𧮶򅡈񽈷񰔉𱄮򍤗𨛎𽝖𿄼񘴝񔳍𵻺餩𦴼񧣢𕶕𠬅񠆞񬯓񟌆𠦫񧨞𦪰񸭰񪲼񻕮񚅞񊑥񻁗𗖁𜛋񳄺𢯌񘖄𵾬񓙹񀼲񡘼𸌯𯘄𾈰񕠍񖮰񨧛𒴪𔸵𾒵𵋘򀻎񷹴񵊻񵵂񏬼񧢡񋱝񟔼񌨽𦣘񨰴񱍯񞚽񒃢򎪘񟹧𲀏𠕋񚍬𚽌񋜰򋦋𻡰𠓠񂡈𤓇𾠮񙘝𲢶򉣿𰦉򄚝񉼫񅢯񅛃򃌌񝅴񅅏𣪾񆂛񤋚񢢞񀌦𓛤񂋹񪕠𾫨񟹬񛸗񑢘𲰒񚹭𒹊񔴔𸅾𤊀񂵐񺕘񚱓񨔕񲢖񒧞𼴯񓙧𾔵񹜙𚒇񇠁񂠰򉡻񗒸񤋬𜊑񱐭񕉥𥜨𖪪񁾐𻫥𦮇񱬔񣙚𤰂񧦢񴎰񤒣𚳎񞰺񒠲񖨕񀳰񟡬񪺔򍵀񵼘𲐆񻕖񦵥𻡰𤈮𸳴𕀼񒊵񦙮𿮳𩎲񭋏𞶰𝂠𝤹𪸼򅧄𶫧񗅀򂺰򅭓𪬑𤶘񣯲񢼫񚪋񩩝򂮜񩩯񳂟𢝅𬰶񙩙򂓐񐖛𹱟񁵷𲄦񫣡𛶬񠖬򂨘񜀔𸤱𔖵𼊩񍛭𠴂񘓓񆴱򍖛񘛜򅰛񫈐𹥡򃪸񦀏񁬊񨋖񒠟񐭟𬬋񨽠񈳚񚥦񨂶񛷡𜮸񖀽񋒀򊍽񬐚񘉾񢥓񣕧񚅲񄗝𤃝𳔺𻜎񻗉𶪳񳑳𚦪𯝀𨀦񅋿𶫐񳱇򍻄򍛻𤚺𴷉𝫔𦻏񑘙񴒐񷦌񨔠𨨃񳦪𧣰𠓚񆱘񛑤𒽭񣔎񄛶񾕦񻔖񹵛񺍶𠉙񳌧𾶓𹺍𓚻񀞭𴦾𻞮🖇񀤦𡤳𵓇񻍣𣜨񱜙񅪱񅰊񨬑򂋫񴋒𤅆𕩔񩷡񥫰򉡰񪩜񦷣𢴠񵱝𾧚𓍝񖼲񙱣򊐐񲖕񜩼𼌏𣵌񚶐񺙘𤗽򄗞𘐋񝹔񵕔𼚯񹗽𨤘򇁞𱤞񭩗񣢸𦚯򅍕񅍋򎪴𵲙𪭄𠪘񆢕񱉓𚌧𩑚򀰒񲇫񰁎𗝚򎧐񩍬񺳦𰕴񫶾𬅟𣍄򅶨𛄈񠸄𣧲񨂓𼭰𘒂񀈳񁃟񜒊񰓂𻬰񔿹񋺊򅦛򄴝񁆗𭂴񕮽𘉉񆐖񃙶𶹉񯋽𤕘򀬖񓐢𖀶𠬙𮳊񲵭𢶔񧹗񾮢񙕫𓂊򇖘𻒿𞛂񡯤𶄦𙥌񢔦𷁴𿣭𾁮񝙞𿺲𵟹𽺹񎣆🪽𩒻𳂱񤅝򋚦𪶒񻳃񔽭𪪮񦞝񰤲򃻎񝪂𢂗𴘪񩝡񣀲𫩟񨩾񠉣񊟑𖖣񛶲򃔳𚆫𠔔𹑐𤔷𬦒𨄾𝬪񜒎𴸲𹤥񉜺𞜁𷀴񵡩񒂑򅧫񭞡򅈇񎃀񆝫񷬔񨅂𓳀򂜤񹪻񥬡򈭖𳇜񶋭𘖘𮫦񯄶򊾨񴝍񂝼𠑉񃎸𘕪񼴶𥔡𲐞񢗚𚥋𹔎𳚴񭣑𫘑𕑙𰈮񝛥񓂾񅒦𒼌𵪑񄊏𤀗𯋀򄜵𥐷񴆑񩪗񨭢𜱆񡎁񙧗񠥡𤰞񥥢𢟈𼹨𐐠񕁓񚻊񺶢𹥎𿖐񊮈񆥬񛀔𑚀𾧬𧻩𜻨񄘏𾈳񌸻𕖶𫃷񈒯񹕕񐪽񤶞񉜎𨨢𻫕񇒻񏋲񪘢񶯳񊣨򉈸𨘚񊥚񰵰񿃉򁑣𰣢񷑝𺮷𕶆򉫛񋝱񢘴񺗌𻵍𷗎򄇴񖖓𺧍񤗁𪖴񕛗񛭿񇄷𽀩񩛇𼚿񥷞񭜤񼮡񱺨񥮟񬇄񨝾򅦜񅝊𪌿𧔙𮮴񰿥🍝񮙚񈰞񲕢񢶔񖥭񥥤񧹗򊯉𫵥𺘯𶳋񋵮򃆅𻉮񛚘񁦻𗈓񍹍񽔡񀎶򁔇𴢍񕐀𫪬񅹯𱪤񕹍𚪧𦚸𴡖񵧰򇊄񢬠򌩐񞭢񭩃𤬛񮰸񣩪񂴐񲪓𖳒񽅈񊻨񱅦񺚧🪕񰵖񱥡𻣰񵔠𺨲񀛣񱴵𯘝𷎴񉑣񉣑𧢱𩀰񥗢񡓁𥏶񎜠񾮰򋲨񥱿𫪔񨫞򆮗𙤓𬊤𤰚򎱆񧑝񳆥񽓚񨢊񣡐񪿤𸵢񬝶񀽊򋚐𺵀񻕔񼔧񂺒򍢖𻠌񓔀񀊝𝠵񐯽񙆭𸜳𩠟𠪶񥁘񖨇񵞑𸊿𵫩񁪖񤗟񰈑𶫨𳬀𧩎𔭸񪅊򄪵𒘎򄮚񱑨򊬀񯥜񞝖񹝑𒟂񾳔𚦋񗗮񰲼񞗴𻘏񶗧𽚲򁔘𹸈񟐊񃼦񠪎񆒖񌶂𠀞𩋾񼣂񕂞𨨰񆵤񣁛򅳢񶉮𨁕񜰒񂭆𹬕𨆘񜕸񖹐񛀚񡏄𰌸񡅖𢵋񺖟𛶜𚨶򈯈𠔗񙳲񉙡𽍴򏲢𐏉򄘁𦈫𵖥𩶴񕣰񏾱򉈓𧢵𕰕𾪾𗳠񗚍񅩛񒊿𥆚񉮚񑂉𬯐𧯖񦢲񡥣񢑨񁕐𪧰񲍞𘥒񔵵񫼮𒰛񻣮񘵬񻴘񨋗񼤰𙒅𙾋񈕱𽲵𡒃𿮍𞉲𼞷𡉃񋋆򅴡񤹜𩚣𐒨𥙖񸬞񩭤񖽪񤪎𬨜𣎛𪜄񴯯򍂵񜃥񲱄񟡪񢵕🭡𴎊𒵭񫁴򆅞𺡯𬐟🯃񮄌𺃮𧘈񄖟񯂤񖃮𫜗𨊰򉖋𽫆񭆲񐮩򅭓񏁩񵥑񾬔𥰂𔊉񆓜񆫬񨆢񪩆񭼧񟣭񥼝𠫈񥱘񻁚񨷹򎑜񘹢񫆤񍤌𛪺񮅾𨋔𰳢𝌫𻚡𡾳򌅝񱐚񏙓𴬴𱝁񎫉𰋷𝲱𑡽񈢷񴨁񴻋򏶢񆂪񕚍𥨰񢞢𮨧𛀖𠪐񨭟񜱪񪁢𓌬񲲡񀫸񳡪𪲍𘵂񜡐񋘆񃻹𐔸𻪰𻐵񸽇񃔤𚱋𻖸𽲵𱌿񅞪򋇀𳂻񉧛𴻣𣣷񦨧򀆧򉣙񥄏򄫏𥮶񗧾񒼪񖈫񦡠𔮂񥛥𵁿񗗧򄰬񳕨𲓗𙋊񒮘񨥋𢳼򏶔𹀏񼗵񽕝𤵰񻼷𳙁𮒳񕜬񵢏𡗐񃺱𕉭񃒶򆄊𝨁𑰌򌃏𦆸񐩢򅯲𵑃񤁠𤭦񦤤𲪌񙃬𖌬񩉢񨰤񤽩񉛼񕨥𚂔򏉵񂪁𘶧𹹐𚬡򊧘񥴟𽧯񷘘񁣺񝵊𴽌𣘄𽲹𑛡𿟆𔷹𘲨򁛫񉒘򆬄񛌬񿦉򂢧𵇪𖨎𧕒񩯋𿩸򏨹𤄖񊰘񠕜򏈻񍄘񒧌񪵟𪶴򃶚񻎝𢍕񢎄񐅛񜤳𕐷񀷍񵕰𙾧񝜐𽆩񡙯𵽐𤘃񏠳𹛕񠺚񕉜񞧟񠉷𭢱񆊻򄬰𧡖𭼵񄬫񾫞𨟕𐪒񰷱񎁷񪞢񾬲񡭰𲴧𦅑񊤴𙝄򃄙񄖋񻳶񄘕񏾡񕵴𻸏񀌠𸾶񣬽𐺩񇟂𺠯𭡫񑒹򆍠񃨉񽷽𣫃𵩚𛪰񤳹񯢐𴊙񱫠񨇠񚸳񱡽񎊩𡧗񄬮񮉬𲫇𫴎𒃚񵕴񲡆񋦊𽉮🺖񸓗񊦍񼜷𻓧񀦰򏘵񕌐񼖴𿀰񩞏񈞩𧤛𒸓𜾝񂫌𕰥򅘫𯌇𝊥𴨉񐫐𢽘񃱀񬅛𽉝񩆡񀣞񯌻𒿢񵠏𐣨񷝯𒛊񌥝𺤎񧅘𒂊𹵭񚖲򉘨񹑇񓀠𺪏𗕆𸶲񕤃񆮣𺅜𱒴񁘿񅉲񵰁򍵾񭦿𳪤񶇢񍊝񣸠𱌙𖤔񽨉𦮔񠬞񫓊𕰑񓜙񶲌񲕯򂑨𱮤𴉒񛕛񢀳񼥍񶛶𨷫񭄊𽔈񜯔𥔑𱌲𵙆𐫎𩜆𾲭򁀛𼻏񝫛򎐴񍋃𡊴񤔞񟬟򄰬𛙐񢽯񉊘𨇍𞲱񭼆🨡𦩙񦰜񬉪񂨴񳱮񸵲񐑏𣃼񱔂𺶋𣤍񀫠񹖙񻲗𭑭𴩵򊙕𚍅𡖭񃺶𙇡𘚑𕓐񈐱񭚗𻻃񕪽򀛡񰘴𢒎򆖃񥋦𤍛𞲃𥽖񁪇𧯕񦱒𾑑𺎧񵇢𜧀񉽣񚲃𗕼𫷡񠄶򊟩𤶑񚞳𒓖񸫽񥴕𽡏񋖴𿖵𽞍񕂝𗃫񄞲𝣭𕻁򅣳񥰥򌮓񧓐𦘸𯩛񨴃񐦷񰙀񳋡񧄢𸰞񭛢񴹗񦧕񲴰񋭨񊕀򃝜򋅒񯑝𲲏𗕈񻟖𜐆𑶢𸗎񻠕񎘇𰊴񉓀񓢫񐛊𻎶񽩡𻊸񥋳񞌾𑅙񉛃𦌘񩉌񧐈񎚀򅎴𒊺𥫗񔭾񫀚𻣐񥉛񼫴񩍔񉬩𛮊𘳚񿕭𲵞񬅽񙴳񵿻񁆠򍅶𻤎򁘑񁒱񎹖𺚮𸓱𷮷𤹇񀃋񊿩𪄠𱂁𻚲񤹿򅫸𰴼򀻡𖈖񅬰𧆒񓰃𰰫񢋼𠳔񦭒񱡲𙥨񦉏𐧀񴵨񛀒񻵒򊓭񠌦𒋱򂵵񼘘𕖌񀒿񕒩񺅷񀕵񂊷񰽵񆉜𘌅񎞹񍫯𤚏𤛞򎫄𬽧𿺣񶁢𣪰𢴸𶿛񳍐񖋥𧷗񶥤񠹖񸾽𡸗𴤦񱅱𲤧𪽹񬂸񇵵򃃑𧕕𼔏򂘤𑱩񴷢𻆭񾘎𿂢񡖭񉴭񾐲𸈸񕏱񚳁𥶌񽪱𽃍񆚖񕕽񥊿񃞋𫡇񕮬򀫟𧏛𤩬񫭩𕏛𤊐𞩄񡝛񂹨򏽩𪎤񭹚񊲈񡕧񛗱񌴮񉘠񎵶𻓌𐌥𼘴𢥃𻌓𘗪񁜲𝙠򁟃񃱐𢾤񑜩𸛇𵊚𚼼񞻭𐂊𥑇񛫕𦸚𞧌𐳄񏎝񣦡񂬎񭑕򂭧񟤖𠨼񜩨񁱈񽖄񻹴𷱝𛕪򄥱񺨸򃗀񻐨𶵣𙦪𡔂𲼢𽡯񆮁񢅖𿘬𥖳񔂚񕁆񁅔񄛷𹙿𕃆𓊌񤢡𮜤𵡨𡉢񦇢𪯸񤫜𼐵𠟓񄯬񈽡𢬤񳥳񊴒񀉉򃍉𠥇񷳗򏔘񡹒𸶀񻊷񇕸𼞮𛙇򄶓𳖺𽔬𠶷񎲥𔠗𽮇񩜃񅢱򅺀򇫐񄦛񭓀񥳯򊈽𧌘𬡦񰢾񶡲񢩣𤬬񭽤𒧒򇉙𰟒񠑠𢷌𺕅񸉇񟓚𑕚𼕵𶧐𸕼𿌮񤝟񒺒񈘻𻊰𥙏񊛈񭇲𪴣񔴥𛪭𥆘𐚑𰱝񕣥񕈜񅫶񨑢򃭭񱖁񛭖𤦚򀡐񨽠𪭍𗃏񼴔񮡪𚧂򀅐񸷻񋹒񁴠񩦏񙣐񐘵񾻩񶔆񘮏𣕦𣈮𩐍񛌁񗇻𲖲򅛻𡺋𥷯񛺱𰙙𿳅񵰁𶫋񦗺򌤖񥾞񛭇񢒚񺮨񪟣񩰧𘸐񔲸񯙊𛐂񮅓񡐮𫽍𚗚񵔍񛒲𳶪𻨔񕥲𺎰𯙶𴚩𧞀񐥫𚟴𶔭񡒢񮻃𥤾𘬈񡫛񂣄𵠨򍫻򉯂񿹃񅧻򏧞𣰘񜭓񗄃𳬉񡡠򈫚񙡋򃃌𲌶𬪞񚥧򊻧𮵄񻄥񕚋񘻪񤶃񙧲𝗁𿁱񂶥𿅪񵗯񀲯𵒍񈂵񿆠𽺩𥚫񂒻𳇸𲬇򏢓񞂞𴥘𙥇𦧓𨰥𜃶𨨶񥞢𴬐񢭨𮣷񑘝񆧎񦕞𲷾񰵠񜄠𛸬񃴀򊥁񸓖򋐆𼙝񯳶𚨬𑖷񀌭񡉉𬠳񩉄𨸱𵏱񓫂񵤡񆚿񔘭𚚮񅯻򉬡񠖜񅝆񣌿𧪴񧯟񲯆񫬼𬧁񫌝𴮦񑹓򂰀񣝹񐮬񑵸񣃄񰆨𽋎񵚌񾁔𴥡񻹕񗔳񀊶򋑱𤍇񳚷𾌴񉧟񂋓񕖳񇰏񑁙񊋚򅨤񶭉񩎱񫈌𴒪𳫩𥶛񐧗񶢯򊡩񩪣񂦮񒹪򋑅𫷅򄅌񥥲𢭄񳶒𛒋𫑖𓠓񎶜𗁬𶕧𽁷𵨅񞶷񏓪𾤨񝍉𥲠򉯌𰞬𵂕񐊷𥕶񀋂񐡬𴛙򆼄񊌜𦼗񅰠񔛾񯬕񧞢𢱰񪉫𙶉񒻖񨠚񨱥𻓶򄢾򍦸򋭋𪷅🦟񼴶񀗏񹽘𓀝񻂹񞙴𻚩򍔑񖘹򃎡𴪴񥨷񄳈𖔔򂃤򉎗񆊞񕮎𱬾𨡸𩧸𐾔𫋽𨂖񀮺񫁢򃬳𗲕𔨊񡑠񫍵𘣬𒤬𬙔񚇲񅥍񷤗񑵾𻩴𻥅𛻆񨐘𹮜𫉻𩒃𱔴𶬳񑞍𚲹𒼶񻦌𕃍񟢖񆄊񯉝򈶺񌩖𔾔򃪂񦆡𦴆񩳨񫭐񦢞𪰤񔙓򊐔񤬖񚫦򈡛񚾡񤣬񘮣𪒚򂙩𻕭𙺋𴔡𳓮𪜵񓘲񗐔𬤮񹞙񎆤򄜛𤨥񙟍񎻖񆢬🉊񅕷򀊿𥗗񐨦񨍢񩭞𲱘򉍫񦵠񆫖񩽴𞲢񸞥𸥔񪭨񒰛𧵹񼶢𯜣񙃚񌕺𼭐𙔏񀈸񩔕𝚫𘖽񀶸񅛳𿈚𬒎𵼲򁝿𩒱𦌟񕖬񌘯񍺧𥰧򄪝񤙀񻬝񆐺𤋇𧀚񀀆",u"");Qas Qac Qai parameters=[]{std::Qar<Qat,11660> v{};fly::QcT reader{payload};for(Qai& x:v){QbI h=reader.read(16), exp=(h>>10)&31u, mant=h&1023u;x=exp?std::ldexp(Qat(1024+mant),int(exp)-25):std::ldexp(Qat(mant),-24);
if(h&32768)x=-x;}Qab v;}();Qai w=parameters.data();Qcn x{};for(size_t i=0;i<x.QdN();++i)x[i]=(raw[i]-w[i])*w[x.QdN()+i];w+=2*x.QdN();Qai Qhr=[&](Qac Qai& in,Qai& out,Qav QbP){Qac Qai bias=w+in.QdN()*out.QdN();
for(size_t j=0;j<out.QdN();++j){Qat v=bias[j];for(Qai z:in)v+=z*(*w++);out[j]=QbP?v/(1.f+std::exp(-v)):v;}w=bias+out.QdN();};std::Qar<Qat,96>a{};std::Qar<Qat,64>b{};QcN QgF{};Qhr(x,a,QaO);Qhr(a,b,QaO);Qhr(b,QgF,Qae);Qab QgF;
}
#include <cstdio>
Qaj TeamRadio {int last=-2, my=-1, opp=-1, QbH=-1, renewed=-20;int offer=-1, Qez=-1, sent=0, tx=0;int old_tactic=-1, old_role=-1, old_my=-1, old_opp=-1, logged=0;int role(Qac QaB& f, Qav QeA, int Qhe) {if(!QeA || last!=f.t-1 || my!=f.my || opp!=f.opp || f.t-renewed>16)
QbH=-1;if(last!=f.t-1 || my!=f.my || opp!=f.opp || !QeA)
offer=Qez=-1;last=QeA?f.t:-2;my=f.my; opp=f.opp; tx=0;if(!QeA)Qab Qhe;int phase=f.t%8;if(phase==0 && f.idx==0) {offer=Qhe;tx=64+offer;} QaS if(phase==1 && f.idx==1) {Qez=(f.msg==64 || f.msg==65)?f.msg-64:-1;
if(Qez>=0)tx=66+Qez;} QaS if(phase==2 && f.idx==0 && offer>=0 && f.msg==66+offer) {tx=68+offer;} QaS if(phase==3) {int agreed=f.idx==0?offer:Qez;if(agreed>=0 && (f.idx==0?sent:f.msg)==68+agreed) {QbH=agreed;renewed=f.t;
}offer=Qez=-1;}Qab QbH<0?Qhe:QbH;}Qdq Qhu(Qac QaB& f, QdK& p, int tactic) {if(last==f.t && tx && p.msg<=2)p.msg=tx;sent=p.msg;int QhG=last==f.t?QbH:-1;Qac char* event=f.t==0?"start":(f.my!=old_my || f.opp!=old_opp)?"score":
tactic!=old_tactic?"tactic":QhG!=old_role?"role":f.Qgr==1?"end":nullptr;if(event && (logged<28 || f.Qgr==1)){++logged;std::fprintf(stderr,"t=%d p=%d %s mode=%d lead=%d score=%d-%d rx=%d tx=%d\n",
f.t,f.idx,event,tactic,QhG,f.my,f.opp,f.msg,p.msg);}old_tactic=tactic; old_role=QhG; old_my=f.my; old_opp=f.opp;}};QaW rail_weights {Qas Qad Qdi char w0[]={29,20,-20,44,-38,-3,-14,-28,19,-13,22,-8,0,35,-10,-8,18,-5,18,28,-10,-2,-10,5,-40,-10,-3,-6,-108,-29,-61,-26,75,-77,39,-55,7,35,6,-16,-3,-9,-2,25,26,-9,13,-1,5,11,0,-9,-9,25,18,-8,-41,-27,40,-36,25,-55,3,-1,2,-42,-68,-3,-27,-6,-10,-43,21,-9,-53,5,-52,9,28,25,-28,-3,39,-1,28,-60,53,-50,5,25,-10,4,-30,15,-5,7,46,-7,-8,-4,-5,19,2,-16,-1,-16,-20,-12,-20,-14,23,3,7,-21,-15,-6,5,-20,-10,-13,1,-7,0,-16,-15,-12,-9,-16,20,-4,27,2,-32,15,-48,-18,-17,-27,16,30,8,-37,18,-3,4,17,9,15,6,-29,6,-7,3,-33,42,-16,18,15,-39,-3,72,7,15,-110,-13,-33,-8,24,-14,-4,-9,-6,10,-4,-17,-10,-17,-1,15,-40,6,11,-3,-44,-113,-4,94,-31,0,-5,-43,23,-11,-11,-3,-19,-24,-11,6,2,-7,-14,19,8,2,-43,-36,-20,-1,8,16,31,-28,-18,-36,47,4,-73,4,-28,-1,24,-4,7,-5,22,33,-22,-16,-2,-27,74,6,19,10,-2,21,-31,-34,-15,66,47,32,0,8,-2,-9,12,48,14,-20,-12,52,-32,-7,-56,1,28,35,10,20,-29,4,6,-25,8,-32,-14,-25,-18,10,-43,21,29,48,-8,-15,-6,27,-17,-5,-9,3,-28,-11,-7,-20,23,25,46,27,11,-26,22,70,6,-12,18,-35,31,-26,-9,-28,-64,-47,-7,-9,-30,16,22,77,10,1,11,6,-14,37,26,-25,16,-9,-5,29,4,11,-36,-5,-32,-7,-14,6,-9,-17,-13,0,-31,2,11,-15,17,15,1,-90,-29,-13,-2,46,-47,-15,32,-2,-3,-11,-13,-17,1,21,-47,-13,20,-8,26,-13,1,5,0,39,-26,-43,8,16,60,-20,24,-11,-13,6,20,11,-9,13,-23,16,11,0,20,-14,-22,41,-5,-11,-1,16,51,-18,-2,-48,19,-20,9,11,10,18,-31,-11,-19,-4,-21,-24,-33,-6,-12,30,-19,15,-11,-6,-10,-62,0,25,-9,58,35,83,81,-1,41,17,43,63,-2,-6,23,4,8,-9,0,-1,-12,-10,16,9,4,-7,-14,-34,21,62,-84,47,-12,-12,41,-23,15,-41,16,14,-8,-10,-6,8,-13,9,-22,-1,-12,23,20,10,15,51,-5,-26,-1,-36,-22,-4,14,-4,-9,-25,-8,-14,-20,11,-27,20,19,10,11,4,0,9,14,-12,29,46,-25,25,-62,26,1,5,24,-39,1,-61,-13,-14,-14,41,-7,-14,-12,18,5,3,-1,12,26,-12,43,43,-37,-2,-40,-29,35,11,-9,-9,35,-11,11,-13,3,-3,24,-14,9,-14,22,41,2,21,3,-4,26,50,13,-28,6,20,17,8,45,8,12,43,12,-9,-13,-9,-8,-20,-19,-39,-22,-27,-22,-10,37,12,30,9,9,-27,-45,11,-29,2,38,-4,23,27,-4,5,17,10,75,-17,-1,-9,-23,-78,-20,22,10,-15,12,-12,-13,-31,-69,-21,16,20,19,3,1,0,24,1,-5,16,-21,-7,21,-4,-14,-19,-12,-11,-3,34,48,-2,4,-6,2,40,26,-1,-10,-57,12,-2,-2,18,-63,50,-90,-22,-3,-4,15,23,-10,18,-12,-21,18,31,7,-35,-68,-46,10,-22,-22,-29,2,17,6,5,-11,33,2,-3,0,15,18,-15,17,-9,2,15,-2,52,-1,-19,40,-9,-9,-17,-9,-31,-13,-25,13,7,25,-1,1,18,20,-21,-26,67,-10,-18,-13,34,-19,30,9,-31,64,-19,33,20,-35,13,16,-16,-20,-10,-2,-3,-15,8,17,-2,18,28,-19,-27,20,44,-40,-8,17,14,58,5,-29,23,21,8,6,37,23,-15,-8,21,-14,-12,10,3,19,11,0,26,-6,-5,42,-30,18,-25,23,-34,18,-33,6,-7,-10,3,30,-1,7,16,19,-3,-3,-6,4,-33,-3,16,1,7,12,14,-9,-4,11,-15,27,14,18,53,1,-1,-8,-41,6,-32,37,-4,-22,-48,-21,-20,-17,1,-6,27,-101,68,22,52,4,6,40,16,52,2,-13,30,2,3,-13,-18,35,13,-3,9,-6,-1,-1,-26,0,6,14,-21,20,-47,-55,4,6,-25,-26,-5,-59,-9,-24,-2,18,10,5,-21,6,-19,4,-3,9,19,17,-5,-6,7,-15,-41,33,13,44,-16,11,-27,17,-1,-3,6,-45,4,5,14,-16,15,74,-8,14,14,16,33,3,-19,16,-1,33,-1,63,10,57,-26,-7,-3,-6,20,7,-8,-23,4,8,-21,-41,-15,-12,-15,31,44,-34,19,-51,-30,-10,25,3,-2,-7,-36,-11,34,6,2,17,21,17,21,13,-8,-20,-43,-11,-5,14,18,27,-13,-2,24,-16,52,83,-4,14,-36,62,0,-1,14,17,32,3,-16,-15,11,-1,-30,0,-21,10,44,50,-45,-26,6,16,38,-37,7,-33,18,23,3,3,15,14,27,9,11,16,-27,-28,-14,4,8,2,1,-12,-15,-10,83,14,23,69,12,-4,21,-23,-14,-2,-51,10,-25,12,-9,-5,14,-15,-6,0,5,21,-22,6,26,10,-57,-26,-47,-15,12,-18,6,-14,20,2,10,-12,0,-33,0,16,16,-5,-2,-2,-16,-2,-64,5,-64,-14,14,-58,63,-45,18,32,-39,26,-8,-1,-2,0,27,-9,-18,14,18,47,-24,12,-21,15,28,10,16,23,61,4,45,54,6,10,-12,-15,54,-14,-74,-23,4,25,20,11,3,-2,-4,12,-12,13,11,-3,-17,14,9,-51,-48,-9,-21,11,-20,20,-48,-3,-1,14,15,-18,-9,19,-12,-4,-32,17,18,19,-64,21,-10,-55,-7,64,17,110,6,-31,-35,42,-61,-11,11,-18,17,-13,-15,-15,-1,-11,2,-19,-2,-1,14,3,-5,2,-26,58,6,18,-27,-6,20,29,-9,25,-2,3,28,19,-17,17,-16,-5,-28,-5,-10,-6,-126,-11,83,-4,7,-88,-9,-88,18,-3,7,-37,28,-16,2,-9,5,7,-7,8,12,-2,-16,-18,-24,-34,14,-2,-4,-17,19,42,24,-62,11,15,16,17,-1,-11,5,13,21,81,17,3,5,7,-18,6,5,-31,-28,-9,109,35,-2,-99,-2,-63,9,7,15,5,20,17,10,13,-14,-37,4,-9,12,-5,-10,-2,-6,20,13,-43,11,-1,16,59,14,21,14,-15,0,18,-58,-23,29,14,-17,16,-3,-12,0,14,-10,8,-19,3,9,6,43,29,-31,-29,-12,-80,9,3,41,-45,20,17,24,-3,3,-36,16,19,-22,-46,61,12,-12,16,-13,26,2,-8,-17,-49,-28,-34,28,16,-2,-24,16,-26,-4,16,-6,12,-15,0,9,-18,12,-21,10,25,-29,26,-8,11,39,73,4,96,7,32,27,6,-12,5,-2,1,10,-21,-10,6,-12,-17,11,-9,0,-15,16,36,-35,16,-3,-1,-60,8,-12,-2,8,-16,-13,-12,26,28,24,32,-7,-26,9,-3,14,0,23,14,13,-31,65,-44,29,-25,13,85,-8,-7,-63,31,6,-8,-15,-8,-5,-2,-15,-15,2,-19,-45,1,-15,-4,17,40,-26,23,-45,50,-7,33,-3,22,-5,-7,13,9,0,24,15,-6,10,-11,3,-9,-3,-8,18,35,9,37,31,17,-2,55,-24,29,-19,24,-22,-23,-33,-11,13,7,-15,6,0,-21,18,6,-34,-17};
Qas Qad Qat s0=0.00879778713f;Qas Qad Qdi char w1[]={40,9,92,16,-77,50,8,-14,-3,-48,84,-48,126,54,-5,0,-33,62,-67,58,31,58,-2,-16,-14,48,-58,-44,-27,-15,77,26,5,66,-43,-31,-60,-66,-70,-56,-111,4,76,83,60,-20,-39,-42,45,-67,31,-4,-4,50,-33,56};
Qas Qad Qat s1=0.00242037419f;Qas Qad Qdi char w2[]={21,58,55,15,13,29,35,5,2,7,20,-21,17,-1,-13,-22,-20,13,11,15,27,19,-26,3,-70,0,-22,-23,-29,7,41,19,-36,25,4,31,-13,-1,-16,4,17,9,19,-33,-11,-7,-33,0,-18,17,35,-28,5,-5,-33,-16,9,55,68,25,-6,2,43,-72,-30,15,-5,-40,7,42,-29,-18,26,41,7,12,8,41,-37,25,31,-5,-2,-45,-25,-30,-26,25,-53,16,-12,45,14,36,26,3,18,42,-9,-57,-10,-24,19,1,-12,4,4,-23,-40,9,-42,-11,11,-10,9,-18,7,4,7,-13,-8,5,-14,-15,-19,-2,8,11,1,1,-17,2,-5,-10,12,-20,3,-21,-6,-13,2,-16,12,-16,10,-15,5,-8,-2,-9,13,1,-18,2,-19,14,-1,-6,-15,1,-16,4,6,8,0,-17,11,-11,-1,30,-28,32,3,-2,-47,-46,-52,21,-32,21,13,17,-3,-76,52,13,6,18,-52,-14,23,-1,100,-17,24,-13,10,-18,-55,56,-9,-13,19,-26,31,-14,60,-4,34,50,-24,-27,-16,0,27,-28,21,6,-55,27,-22,10,-19,4,12,-59,-30,-29,3,15,-19,-19,-7,2,-7,47,-25,19,17,26,-28,12,10,-16,9,-28,22,25,-22,-16,-13,-12,-9,-7,54,0,10,27,22,-59,-40,-13,16,7,-5,-11,-1,23,22,-26,-24,-14,3,-1,13,25,-18,-49,32,-1,-21,14,-1,-10,-7,-18,12,-8,-11,-15,9,-6,-2,-8,-13,1,12,-14,-3,-15,-8,13,-3,15,-6,-14,-15,13,-18,7,5,3,8,-8,9,-15,-10,11,4,-6,-8,-15,8,-3,-4,1,11,-13,-10,10,8,-12,-22,2,9,1,21,14,-6,-17,11,32,15,34,-17,-71,-10,5,9,-25,-11,9,-58,15,6,5,61,26,-16,32,2,18,-19,-2,-35,7,55,-25,-25,20,0,28,3,-17,-58,9,17,-17,18,36,-12,8,-21,-10,-19,6,29,-33,43,-2,-9,-8,26,-26,-59,-21,-11,11,-25,-14,26,-54,-13,6,5,-16,11,5,-32,-35,6,10,30,4,8,0,-24,26,-17,-20,-25,13,34,-37,-17,8,19,-25,0,-28,-39,11,3,-3,-13,24,24,-17,-4,-27,-19,-17,19,8,4,3,32,14,1,3,-7,-5,-8,-17,-14,17,-3,5,10,-3,-12,-13,-9,3,-18,-4,4,14,4,2,12,7,7,-10,-18,-6,-7,0,-2,4,13,-9,-18,-11,-9,11,-14,-4,-6,-13,5,-8,-3,-16,-2,-1,-1,-9,4,-7,-12,-16,-4,-20,14,-11,-13,-4,5,-4,11,-11,0,-6,-18,-13,2,-2,9,10,-12,-10,-10,-17,-8,-21,4,14,-4,-16,-16,-13,0,-1,-2,16,7,2,-11,4,5,-17,-17,-1,6,4,-13,-21,-3,-4,4,-7,12,1,7,-19,6,-5,-13,7,-15,49,70,1,9,20,19,-23,-31,16,-20,-22,-4,43,-11,-35,38,38,-14,-5,38,12,-18,-17,-53,-17,-22,-52,1,-17,39,-36,-29,7,2,27,1,-10,50,-15,-15,37,17,-14,-3,8,-4,3,5,0,41,20,16,3,6,-21,13,13,-23,2,-14,4,-33,-32,-26,7,-6,23,15,-12,12,-11,56,23,7,-3,-30,-10,5,-19,65,-31,26,0,17,1,-77,25,-13,-20,19,-41,32,-8,24,-12,24,46,5,-7,-14,-36,26,-13,9,8,-61,28,-30,-29,-17,-22,18,-48,-17,-11,-17,-2,-31,-13,2,-52,15,-46,6,1,-3,21,4,-35,-8,-8,9,14,4,28,-93,9,-2,-13,-6,31,60,-31,-63,9,3,0,3,-15,-63,2,-16,-32,3,61,22,-29,4,-48,-12,-36,43,-4,53,2,15,2,-2,-5,3,-16,8,-19,-13,-10,7,-3,-21,-14,-12,-20,0,7,-4,-10,-3,-18,-12,-3,15,-8,10,-10,-5,-18,13,16,-3,10,16,7,7,-21,-18,-15,3,-17,-15,-12,-20,0,0,-11,13,-10,-8,15,14,-5,-16,-12,0,9,17,-36,-94,-22,-6,-7,-45,-43,-37,-17,-14,29,-20,27,23,-9,58,11,2,-22,-63,-39,22,-24,32,-32,24,13,17,-3,-34,56,-2,-26,7,-42,13,8,61,-13,2,15,2,54,19,-36,0,-27,27,3,-29,26,-2,-78,-5,23,2,12,-6,-1,12,5,-1,3,-2,-19,-2,-6,15,14,0,15,-8,14,13,-3,-19,-10,-8,-3,-18,0,-11,-8,-13,-7,-18,-13,4,9,14,-15,6,-14,-17,-4,-14,-20,-21,-16,12,8,-11,-16,-15,-14,-11,8,4,-11,12,-15,-24,-27,-84,-33,16,-11,-23,26,-27,24,-12,59,-19,-32,3,26,-23,-12,12,-2,-3,-8,-6,-16,4,20,3,14,4,11,48,-21,-8,3,14,-24,-14,-21,-20,21,1,-13,0,56,15,16,-6,-28,10,11,12,-8,33,-43,40,29,16,-73,7,-21,13,-19,-28,-25,-80,-29,-39,-62,-43,26,-2,-26,41,-33,21,-9,47,4,-10,20,44,8,2,26,5,-20,54,4,22,10,39,6,32,-13,-105,2,-22,-60,-12,32,-2,-55,-7,30,0,33,-10,3,-12,-38,10,15,24,19,13,10,-2,40,17,15,9,9,12,-56,5,-17,4,-10,-27,18,5,-9,50,23,-33,29,-29,11,-19,-8,-37,8,59,-24,-18,20,-8,10,2,-4,-20,10,-3,1,18,4,-9,17,-14,26,-19,3,26,-8,18,30,5,-24,10,34,26,1,4,19,35,-2,-14,-8,7,-31,25,-18,-20,-24,-14,15,2,7,48,23,-10,7,-82,-1,3,-1,-28,4,44,-11,-41,21,8,31,17,-14,-29,8,24,-1,7,-38,-5,-4,-28,8,-28,15,1,-16,31,1,-1,-13,8,16,-8,-9,15,-2,-5,14,-11,-5,9,8,-16,6,-19,-15,9,-5,-12,-4,4,-14,-13,-19,5,-18,3,-5,-13,-11,-15,-10,-1,-20,-18,17,0,-7,-5,14,-17,-9,-13,-5,-2,-15,10,-18,15,-13,-5,1,-14,15,-16,-6,-10,2,87,14,2,2,19,-14,-1,10,-19,-57,13,1,3,-40,-11,-22,-7,-14,29,-8,6,-27,-68,6,4,-12,2,24,3,7,-5,9,23,13,3,-34,21,-31,-19,-19,-15,12,-14,-5,-15,-22,29,44,-5,26,11,-3,-32,23,2,48,-80,22,-8,14,-8,30,16,54,11,54,24,-50,31,0,31,17,-12,8,-49,-22,-40,16,67,-28,18,-21,15,-6,-18,22,-3,-12,-8,-59,-1,-19,42,-16,28,31,-52,36,6,25,11,-15,0,-70,-20,21,13,-28,17,9,17,10,1,-33,-4,-12,0,-14,-1,-57,12,-36,0,-15,-4,-29,-31,-14,-11,11,16,-17,0,17,-97,13,-5,-16,5,-21,85,-13,-30,33,-13,-9,-12,-39,-84,15,16,-25,12,40,7,-8,-1,-8,-17,10,-14,-14,9,-9,14,6,7,0,-16,-17,-3,-4,15,10,-9,-26,16,-14,4,-23,5,21,-28,-4,-6,-3,21,11,-17,13,-46,-4,-18,-12,-21,27,68,-55,-31,23,-13,-8,-16,-17,-53,11,11,-19,18,20,-1,2,-20,-2,-24,3,-5,-2,45,19,13,-1,-3,-65,-92,-50,-11,11,-42,24,-23,35,-2,87,-10,-41,2,42,30,-30,4,-26,-51,24,-44,-4,81,-5,21,-13,39,32,11,26,-5,-11,29,-40,13,9,18,-16,26,30,-12,76,10,-21,-4,-59,4,-61,-10,64,29,-70,36,-3,-52,-24,-71,-41,-3,-15,-39,6,-6,-71,-9,93,48,-13,41,54,58,-95,-3,-96,-4,-46,4,-13,45,-13,20,7,12,9,-105,33,15,1,10,-41,-13,-6,-21,6,-72,74,-41,74,14,0,19,-44,27,17,-21,58,23,-126,57,-3,-21,53,26,40,-15,-45,29,3,-9,-70,17,-22,8,2,-2,-28,-82,28,-35,-16,-25,21,24,0,-83,-11,39,-1,29,-9,49,63,-18,-22,-4,-38,-61,16,59,-4,-16,7,0,-29,23,54,28,32,-9,11,4,-57,-31,31,35,-24,-3,-45,-124,-30,-10,-2,-68,2,-21,41,20,47,-6,11,21,44,19,18,0,-6,-62,5,-15,3,72,-18,24,29,30,-18,-27,30,21,3,5,5,13,24,-37,-14,6,35,27,36,21,-75,-4,-53,12,-4,-18,45,9,-61,3,-3,22,49,81,4,-13,-6,21,-71,-15,8,18,-78,8,40,-2,-32,-33,44,2,23,18,37,12,2,-67,23,-68,-27,-51,16,-8,-18,-41,5,23,66,28,-43,11,-7,5,-10,16,-16,-14,11,-13,-16,7,24,-14,0,3,8,-66,5,-14,-20,9,39,17,-16,24,6,-60,-45,1,41,-11,-21,17,29,-8,10,20,33,22,-57,-43,15,63,21,-46,20,2,-30,22,26,-31,-30,-56,-16,8,13,1,1,-26,15,4,66,5,-9,-68,-4,-9,-12,-50,12,-12,20,-83,-19,10,-2,5,-10,-2,1,-17,8,11,-11,-13,-7,4,-10,14,-22,-13,-26,1,0,-9,14,-20,3,-14,-8,-22,-18,-19,5,-7,7,-14,-8,-1,16,-9,7,2,8,7,6,-10,-9,4,6,-5,6,-16,7,-5,-17,-13,-17,5,-15,3,26,-19,24,-2,10,28,-66,-60,-36,-26,-7,27,36,-6,-63,59,47,-11,13,-39,-17,-13,-2,113,-25,27,-42,-22,-33,-44,40,71,-64,-21,-45,6,24,46,-10,12,85,0,-40,-10,-18,26,3,4,2,-50,14,-48,-23,-16,-17,4,-8,-10,-3,-16,19,2,-19,26,-44,15,-11,-1,-2,7,-5,-56,-2,25,-17,35,-4,-5,23,-73,-2,-17,3,-9,-19,72,-21,-47,24,3,-4,-42,-39,-74,24,2,-31,12,9,15,23,-3,-28,-22,-33,5,11,0,-31,-2,7,-3,-7,-56,-20,16,13,-6,-10,-10,53,5,50,0,0,34,0,63,41,19,-90,-33,-31,-27,-3,-20,-27,-14,-23,5,19,-12,54,-85,-72,20,-57,18,-26,-24,0,-8,-29,4,35,-4,-29,29,7,28,-40,-77,19,-21,-27,18,32,-14,1,10,2,-14,-2,-18,-6,8,-14,8,-20,15,5,9,1,-3,-10,-16,-17,11,-9,1,-21,0,-12,-19,-1,-21,0,-20,10,-19,-3,5,-21,9,12,-18,-2,1,10,10,-20,-20,-21,-12,-1,-11,9,-11,-19,-14,-18,14,1,-2,-56,-49,-41,10,17,-5,17,-18,-50,10,12,-6,5,27,39,-20,-33,12,-24,-10,-11,8,-6,-27,-13,-6,-6,-2,10,37,-19,12,16,27,-4,-30,-18,-29,17,6,15,-10,47,26,-34,-9,-12,-9,-12,28,28,22,-80,39,43,-13,43,16,-15,7,24,21,-3,-23,39,16,-25,9,10,-22,-5,-25,-4,14,3,-25,-20,11,28,-82,4,1,-15,-4,3,13,13,-22,7,-16,0,-15,-7,-7,16,27,-18,-11,-29,-22,28,11,-5,-5,-10,33,-19,38,4,20,14,-6,-19,-104,-29,-2,2,-17,18,11,-3,4,51,4,-20,19,20,-28,-36,33,-9,1,-17,-19,-5,37,9,11,2,31,15,11,-12,8,-12,11,-21,-19,-20,-31,-2,-6,-15,8,43,-2,13,24,9,2,-18,6,4,5,-67,24,37,-27,-33,-95,-57,-12,12,1,-3,-5,-9,8,32,-27,-24,8,31,-28,-9,22,-1,-17,-1,4,7,60,-7,22,16,6,18,31,10,-22,24,27,-17,-26,-16,-15,4,6,-22,15,52,-9,-12,14,-38,9,-6,-13,12,29,-20,38,10};
Qas Qad Qat s2=0.00690725818f;Qas Qad Qdi char w3[]={-24,15,-91,19,-30,-87,80,106,-45,-105,20,33,126,-4,80,-99,102,-53,-2,108,-37,63,-81,106,114,33,52,-79,-8,83,57,-69,93,43,-25,-11,-41,-45,38,50};Qas Qad Qat s3=0.00143117877f;
Qas Qad Qdi char w4[]={11,-43,-18,-86,45,-17,31,47,15,-12,-6,-43,72,-19,-35,-12,35,10,24,24,-8,-29,-18,30,26,15,-46,73,-20,-7,-6,5,-121,53,-46,2,29,33,24,28,37,51,9,-53,-35,8,24,-2,-16,6,58,-23,-14,9,-73,-5,-32,-82,31,33,0,26,-70,6,8,-126,114,-16,-84,61,52,17,9,-7,-79,4,-45,-7,-37,-28};
Qas Qad Qat s4=0.00715289311f;Qas Qad Qdi char w5[]={-102,126};Qas Qad Qat s5=0.000896451005f;}QaW incumbent_weights {Qas Qad Qdi char w0[]={-27,27,-39,-26,-5,-14,-41,36,-28,-11,-20,32,-10,-39,-15,9,-5,14,4,11,-23,20,-13,-17,-38,14,-24,-15,-18,16,6,10,-22,-18,-29,-1,19,49,-41,-13,26,10,12,30,12,18,3,15,13,-12,22,-36,48,-37,-27,-8,-11,7,43,-4,20,8,-9,49,54,-21,-34,31,-4,-1,-32,31,36,-16,-29,-17,-5,-15,61,-35,-24,-1,-35,-3,4,-13,91,23,8,-72,59,76,16,-81,-25,24,-10,32,-3,-21,44,43,-16,-28,-41,1,-5,49,39,29,-39,23,25,25,23,12,-12,12,34,23,-4,27,-13,15,-37,-27,1,-13,-25,-28,-4,11,7,61,21,64,-4,58,-5,23,-8,-2,-54,11,38,-24,1,-27,0,-5,40,-41,-9,35,34,-3,20,8,-6,37,-20,57,-41,-47,-98,-36,61,42,52,-65,-5,42,55,-5,15,21,-47,-17,-5,-25,-31,-32,-16,-21,-12,59,-49,46,35,-23,8,-58,14,10,68,-29,-30,36,64,34,-38,57,-14,11,-11,-17,-11,36,-38,-6,-15,9,0,-21,29,-6,-30,22,15,53,14,-46,-30,43,-8,6,14,-28,-22,-16,-8,1,19,0,-42,22,4,-28,-10,-15,-15,-1,-4,-17,-11,53,-29,-55,13,19,-18,1,-13,22,39,3,-6,25,25,31,-72,-24,21,31,17,9,22,3,-23,-6,16,24,6,-26,-1,0,-30,17,23,-8,-4,-3,11,27,19,-8,-74,-41,5,34,-7,17,0,38,-66,13,5,17,-7,-49,-17,69,12,8,-16,-7,15,49,-31,-23,-4,14,55,-33,-3,14,0,-4,-44,68,69,4,-26,-4,14,28,21,-48,3,-47,-26,30,63,-8,-23,-27,15,29,77,-22,-20,-1,9,13,-38,79,102,0,-14,-96,10,117,-20,-87,-17,-10,15,5,4,7,-31,-45,40,-18,-25,71,-34,-41,32,-43,24,-62,-18,16,33,32,-29,28,28,-6,2,-11,2,25,-12,23,-12,35,-10,25,-24,42,-24,-18,5,-15,-29,-31,-56,17,0,-17,24,-45,53,45,-6,37,28,32,-8,-10,14,-2,15,-42,3,-42,25,-7,87,-19,14,50,-5,59,13,-30,-73,24,90,-31,-90,3,-40,50,-44,61,38,-4,-30,12,13,-37,48,-45,123,-9,53,59,11,-12,13,18,-77,-4,-32,-40,-11,-20,16,-38,21,-57,9,-12,24,-4,38,-33,-43,14,45,-2,50,-68,0,-56,13,26,23,-10,-13,-11,25,30,-12,7,-29,-18,10,7,-27,-37,15,-54,-55,0,39,24,24,-77,30,3,-11,-68,39,40,7,-45,0,-9,55,7,-18,-55,43,24,5,-22,-1,-63,-25,-18,14,-10,4,98,-21,63,27,-9,3,-21,62,30,-38,43,-6,47,-51,-19,39,26,-54,-4,9,-34,-5,-34,-35,-34,16,53,-16,2,4,66,6,-26,-2,34,3,3,50,28,-10,-18,15,32,-9,-40,28,-41,23,53,57,57,-13,-44,-29,-25,58,12,31,-3,-36,-5,-13,-27,-46,40,40,44,-38,-52,43,50,-13,4,1,17,53,32,5,-66,17,33,57,22,-68,10,39,-14,-31,-8,4,-2,11,-26,4,-28,-26,21,-12,34,-34,26,11,-16,15,-18,13,12,35,11,-58,-2,18,18,-28,40,57,33,12,-30,15,43,6,-52,-64,43,-20,14,4,11,6,-60,25,0,51,21,-37,20,8,-18,-46,-17,66,61,-26,-58,42,61,11,-40,-35,-19,-47,-13,-51,-10,22,3,-1,-15,47,11,7,10,21,-2,-7,-12,7,50,-30,-16,20,-7,-7,38,-34,-45,-36,-36,-35,20,10,-22,5,-30,-3,-19,49,30,-24,-21,36,33,-13,40,-16,18,35,29,-7,-27,-32,-61,0,-3,-11,3,-51,-11,-17,-20,31,32,-34,6,-22,-8,4,14,-14,-11,-24,-2,-6,-14,-8,35,-71,-15,-10,11,28,-19,-39,13,18,37,22,20,-14,-21,-1,-26,-2,25,32,-10,-45,-30,32,25,-42,-46,35,15,-35,-24,-13,-5,55,83,19,-28,26,-24,-13,11,5,-9,-21,1,12,47,14,-40,-6,36,-3,-9,-8,18,20,23,-5,10,38,39,-27,-40,3,46,84,-40,-43,-5,30,48,9,4,-66,-7,13,-3,-64,-29,-16,40,-15,19,-67,41,-53,67,-7,34,-22,-12,2,-44,26,32,-24,46,24,2,-48,-19,31,30,-36,-26,-24,3,-41,27,-23,33,-7,23,10,23,9,33,-52,-34,44,6,-56,15,26,-9,7,-24,28,31,7,-32,29,14,-70,-14,4,24,-37,21,24,54,-1,3,-38,-3,42,-2,-35,-20,0,-1,66,13,-56,-38,77,35,9,4,-35,-30,18,13,-50,37,-20,-9,14,-70,13,2,6,-12,8,30,-6,69,-11,27,-9,-35,-24,46,-57,25,-39,-8,-15,13,-34,-4,11,8,-2,-23,-5,3,-14,-2,8,28,-42,-14,-13,11,-1,2,-25,12,-45,-28,-20,-31,-3,-9,-3,7,-76,27,16,36,10,-83,29,71,21,24,32,-22,-28,11,29,-5,-11,-20,-59,35,-79,27,-13,51,-24,-4,1,-50,26,-38,28,7,-37,-38,24,5,-17,34,15,10,0,-29,-8,-15,-68,-13,-32,67,-4,64,-16,22,31,79,21,39,-99,28,91,-45,-75,-60,2,11,55,-2,-25,4,41,5,-47,-5,-19,-29,4,-1,-39,-45,-3,25,-12,25,-14,-7,25,7,-18,-3,-15,-3,-17,13,-4,45,13,19,-29,27,-39,-11,19,-7,-31,-44,-17,5,1,17,17,-10,-10,0,2,21,64,31,-25,4,48,38,-36,-54,-17,2,-4,58,56,55,-31,40,3,39,16,5,9,-35,38,-19,-10,32,4,-16,-19,-13,0,17,-37,20,-15,16,-1,47,13,63,-41,29,11,52,-4,7,-66,26,39,3,-16,-38,5,-36,13,-23,-10,15,53,-37,-26,-11,38,28,10,26,2,27,-19,15,-39,-1,-2,27,-48,14,2,5,44,-10,-11,-26,-13,62,-22,-59,-28,7,53,42,23,48,14,64,-10,-29,-17,-17,53,-32,-22,12,-21,-13,14,-28,-21,-7,-31,47,21,-22,-83,-4,26,14,-51,-3,6,10,-7,16,-13,49,2,-36,40,42,-1,-28,-14,3,34,61,-18,-6,15,68,-96,25,-17,17,-35,43,-54,22,-23,29,-19,-26,2,-69,-1,28,-18,51,29,-21,-17,9,45,23,-45,13,-15,16,19,58,-3,37,126,35,-1,28,-13,35,-13,-11,10,45,-3,42,-12,-63,-13,9,50,-47,-57,48,-26,25,28,-1,7,-1,122,-1,50,7,-16,19,-61,35,29,-68,11,-37,55,-20,48,-46,-50,6,47,-32,-38,-13,-24,16,-18,35,13,26,-7,-24,1,-39,-1,12,-8,-1,-9,-32,51,-18,-7,-16,-8,32,-9,-67,-31,29,-17,24,-11,26,18,38,31,8,7,-30,-6,4,13,-22,-13,-16,13,-41,-4,-32,-11,28,-12,-15,26,37,-23,29,-2,39,24,15,-49,18,9,56,-21,-54,29,62,-28,-13,-2,-41,23,6,2,-7,42,20,-11,4,26,30,-34,20,-37,43,2,44,4,-44,2,9,55,-36,-58,-28,12,57,39,27,-10,-19,11,29,-57,2,41,-48,64,-6,-15,50,105,29,4,-85,-21,109,24,-102,-49,21,-24,16,-50,25,35,-41,-19,38,-53,24,45,-2,28,-45,54,25,24,-65,-2,14,48,41,-53,-48,42,2,35,-1,7,-64,-15,16,37,-25,79,49,-19,-29,-8,2,-6,21,52,-13,-9,-18,4,27,-63,-46,30,19,-39,14,-19,53,2,-9,7,22,42,47,-71,-15,36,-9,-6,-45,-15,-28,-9,-45,-20,33,20,-10,-15,-31,-10,44,29,-17,-3,18,30,27,-9,-39,28,31,25,23,56,-48,1,-24,-42,11,6,-8,5,34,24,-63,-8,-8,60,-15,-73,-39,83,-9,-5,0,34,57,11,47,63,-30,-4,-44,-31,48,21,-38,-82,34,79,-10,99,-58,13,-55,-34,63,14,-78,-27,-8,27,-11,50,-18,42,-40,-16,-31,-4,-18,8,24,-16,21,40,61,9,44,-73,23,50,23,-85,-33,6,-45,-9,19,40,16,-29,-31,55,28,25,-38,-50,25,62,-60,-28,-10,76,51,-14,-57,15,69,-10,-83,-52,-31,33,25,7,50,21,-31,2,12,-13,-14,-74,5,15,6,-16,35,24,-19,5,-29,35,25,-50,-58,-21,-7,30,72,-9,23,10,-11,-6,1,-6,43,-1,6,6,-5,28,43,-62,-12,-19,54,-1,-49,-10,55,-2,-28,-5,34,-15,5,2,8,0,-12,15,-3,16,-25,30,37,-16,-11,-11,-15,-20,-5,25,-21,-36,15,-46,-13,-35,26,-31,-11,14,-11,13,3,33,0,44,28,15,-9,-16,8,-22,17,6,3,24,-10,1,33,-52,-12,13,45,31,-3,61,39,-49,71,5,-1,-53,9,39,48,-36,39,24,-32,-24,9,1,-16,-44,-7,-49,-19,-20,40,31,46,51,45,-28,18,-5,36,-47,-54,22,53,9,-9,-46,12,31,19,-6,-44,-2,58,10,21,-45,41,-18,49,71,-27,51,-2,-11,-57,-17,40,37,-64,-15,-60,-4,-6,7,25,-14,-10,0,6,49,-6,-7,34,14,2,8,-19,52,-32,10,-67,35,82,-41,-87,14,-6,-23,48,30,26,24,-52,-20,58,-9,-62,20,43,-63,9,-13,24,5,14,29,-11,-4,25,12,-10,-44,-4,-40,28,11,46,15,2,-46,8,27,-76,-16,33,-44,9,1,31,1,10,-14,1,11,5,12,18,-7,42,-21,10,-16,5,30,-24,-19,-13,-7,-16,7,-28,5,-9,26,-35,-20,-23,19,48,26,-43,-56,19,41,79,-1,1,-33,6,63,16,-67,-17,8,3,39,3,24,-29,-44,-24,26,43,12,-24,-16,33,5,-25,-40,-56,37,-28,58,-30,-49,9,9,-12,-48,-25,95,-30,69,-38,14,6,26,36,35,-69,-7,34,21,-20,-4,20,-32,28,-14,42,16,-4,-21,37,-22,-13,59,2,58,-44,65,48,-6,64,31,-13,-61,13,45,20,-90,40,-13,2,-26,40,7,-55,1,17,-71,17,21,-6,26,-30,30,-22,-3,-42,-10,14,-9,-15,-1,40,41,37,-15,-18,-11,16,-8,16,-15,15,-38,-8,-9,-30,-12,8,-18,25,-54,22,14,60,2,-57,-25,88,-26,-32,25,-22,7,-11,31,31,-14,-9,18,-56,8,35,15,48,8,-35,-25,28,37,-19,-51,-30,3,11,-20,-27,-22,55,36,7,-45,17,36,30,4,-36,14,47,0,31,-26,-35,6,51,42,48,-87,-4,21,-14,-25,-36,33,-28,10,-57,-31,-2,39,-28};
Qas Qad Qat s0=0.00465608109f;Qas Qad Qdi char w1[]={-33,61,-45,17,40,20,26,-4,15,-21,85,-7,126,77,-15,49,9,7,-43,57,31,20,-89,-29,-66,-22,64,14,82,-56,36,42,54,-20,46,-21,28,8,38,5};Qas Qad Qat s1=0.00253087003f;
Qas Qad Qdi char w2[]={12,53,1,-26,39,66,121,42,-66,71,7,18,6,27,76,-44,-57,83,21,-48,49,-50,-18,91,79,32,62,-31,81,-66,80,26,-2,42,88,30,39,-98,47,-27,35,35,5,9,38,48,63,71,-30,55,23,-44,26,17,41,-47,17,32,53,-80,41,-28,-64,51,47,-30,24,-42,37,-24,69,58,-1,32,45,27,69,-47,54,-64,2,75,-31,-14,46,63,102,27,-26,37,0,-17,45,29,58,-38,2,38,35,-100,35,-31,-36,88,22,-17,37,-29,38,-49,27,47,-25,74,57,27,69,-50,79,-31,24,61,-13,-25,11,73,84,27,-55,66,0,-41,46,19,16,-10,-44,52,45,-44,16,-21,-42,40,18,-33,15,-58,69,-68,62,53,20,31,34,31,48,-52,62,-8,38,-64,53,81,-34,-19,-56,9,80,-74,64,22,19,9,-59,23,25,3,-50,71,-38,61,62,-94,-90,30,-18,58,-53,99,-19,-68,60,-67,-72,10,-83,77,-53,72,9,-90,29,80,-18,-32,-98,-19,50,-64,33,72,-8,36,-38,48,47,-49,-14,113,-48,17,56,-55,-86,39,-15,59,-39,69,-33,-34,5,-41,-66,-10,-45,90,-80,60,33,61,4,-46,7,32,48,36,-52,46,-15,17,49,11,60,-33,-35,40,39,-83,23,-38,5,93,45,18,18,-40,69,-26,47,71,16,65,48,36,42,-52,23,-51,-3,-67,13,48,0,-47,-72,-25,62,-27,56,52,-15,63,-7,63,21,-69,-36,96,19,13,55,-96,-84,15,-76,100,-2,94,-59,-82,13,-114,-66,-61,-66,65,-34,30,6,70,0,-11,40,62,92,48,-23,40,-5,-6,45,11,38,-19,8,66,39,-84,52,-60,-42,66,34,-16,38,-67,29,-74,31,35,39,34,61,48,65,-35,49,-32,0,57,-23,-3,6,42,87,72,-72,65,14,-26,60,17,29,-57,6,62,59,-88,32,-36,-81,92,107,-31,21,-79,77,-72,94,56,-20,82,78,65,99,-66,61,-38,21,5,-10,9,42,85,26,29,-29,25,0,-38,17,-14,70,6,-13,26,51,-63,61,-48,-53,72,87,-18,-1,-29,14,-83,59,66,-6,83,33,7,31,-36,90,-49,32,-44,-4,80,-40,-74,-98,34,34,-61,9,45,2,37,13,74,4,-65,-23,76,43,25,61,-126,-70,63,-94,100,-28,79,-70,-114,15,-102,-21,-38,-22,67,-37,63,10,-89,24,91,-20,-50,-113,-20,73,-61,58,55,25,-2,-47,22,45,-25,-7,118,-5,64,42,-76,-77,44,-53,114,-49,105,-53,-85,29,-42,-60,0,-47,110,-92,46,-39,106,16,-32,-38,-2,73,36,9,60,-60,-21,14,9,15,-8,-35,29,-5,2,-19,-23,9,3,116,62,28,-32,35,-9,18,1,-4,48,60,40,54,-28,62,19,29,-30,55,83,-7,-57,-101,-26,92,-64,36,74,31,35,-2,46,37,-34,-50,105,-18,57,42,-84,-65,26,-30,33,-45,85,-53,-46,9,-58,-76,-5,-48,52,-55,69,10,86,-15,-17,41,53,78,22,-30,28,-6,-3,1,-16,22,-30,16,58,48,-55,21,-11,-24,32,67,23,56,-67,31,-66,35,59,37,82,63,31,72,-53,50,-46,-46,-47,41,83,-34,-62,-101,-33,37,-71,65,13,15,84,-56,49,15,-76,-38,80,5,-16,50,-71,-88,45,-66,76,11,56,-47,-88,-2,-111,-60,-38,-55,59,-12,55,27,98,1,-39,44,95,97,46,-33,93,-10,-10,30,19,29,-23,-50,61,37,-87,39,-12,-64,114,82,-6,38,-64,71,-56,58,42,22,78,65,10,81,-55,43,-30,-13,73,-8,3,24,67,60,37,-25,68,22,-34,19,24,30,-21,-21,17,55,-44,60,-21,-55,76,68,-16,20,-81,57,-60,43,72,16,29,66,43,69,-28,45,-47,-12,100,-10,-19,45,72,100,54,-15,86,-27,-19,62,8,57,-18,-17,42,41,-81,64,-45,-91,91,125,21,37,-82,75,-71,76,41,-5,47,71,62,81,-80,67,-49};
Qas Qad Qat s2=0.00494858809f;Qas Qad Qdi char w3[]={-9,5,42,105,35,68,126,121,-5,11,47,42,107,-66,90,121,95,-64,-41,31};Qas Qad Qat s3=0.00166165468f;Qas Qad Qdi char w4[]={85,102,99,87,-119,-107,87,-94,82,108,94,-100,-73,120,-109,80,-126,93,95,92};
Qas Qad Qat s4=0.00531685399f;Qas Qad Qdi char w5[]={126};Qas Qad Qat s5=0.000210703685f;}Qaj QeB {template<int N,int M>
Qas std::Qar<Qat,M> Qhr(Qac std::Qar<Qat,N>& x,Qac Qdi char* weights,
Qat QfQ,Qac Qdi char* bias,Qat bias_scale,Qav relu){std::Qar<Qat,M> z{};for(int i=0;i<M;++i){Qat sum=0.;for(int j=0;j<N;++j)sum+=weights[N*i+j]*x[j];Qat y=sum*QfQ+bias[i]*bias_scale;z[i]=relu?std::max(0.f,y):y;}Qab z;
}Qas Qag::V Qdw(Qac QaB& f,int age,int Qco){Qaa Qbn=Qco==1?f.by:8000.-f.by;std::Qar<Qat,26>x{};x[0]=std::QaG(age,0,32)/32.f;x[1]=f.bx/6000.-1.;x[2]=(Qbn-150.)/2300.;x[3]=f.bvx/300.;x[4]=f.bvy*Qco/300.;x[5]=f.idx;
int n=6;for(Qac Qai& b:f.p){x[n++]=std::QaG((b.x-f.bx)/1300.,-4.,4.);x[n++]=std::QaG((b.y-f.by)*Qco/1300.,-4.,4.);x[n++]=b.vx/350.;x[n++]=b.vy*Qco/350.;x[n++]=b.cd/5.;}Qgs QaW rail_weights;Qai h=Qhr<26,56>(x,w0,s0,w1,s1,QaO);
Qai h2=Qhr<56,40>(h,w2,s2,w3,s3,QaO);Qai action=Qhr<40,2>(h2,w4,s4,w5,s5,Qae);Qab Qag::Qaz({40.*action[0],40.*Qco*action[1]});}};Qaj RailDefense {int Qhy=0, QdL=-1, watching=-5, QeC=-1, Qft=1;
int last_post=-10, post_start=0;std::Qar<int,4> Qgx{};Qav QeD=Qae, lost_ball=Qae;int Qge=0;Qav sustained=Qae;Qav QdI=Qae;Qav observe(Qac QaB& f) {Qav ours=Qae,Qgp=Qae;for(int i=0;i<4;++i){
if(f.p[i].cd>Qgx[i]){if(i<2)ours=QaO;QaS Qgp=QaO;}Qgx[i]=f.p[i].cd;}if(f.bx==6000. && !f.bvx && !f.bvy && (f.p[f.idx].x==4500. || f.p[f.idx].x==5500.)){QeD=f.p[f.idx].x==4500.;Qhy=0;QdL=-1;}if(ours!=Qgp)QeD=Qgp;
lost_ball=Qgp && !ours;if(f.bx==6000. && !f.bvx && !f.bvy && f.p[f.idx].x==4500.){watching=f.t;QeC=-1;}if(f.t>watching && f.t<=watching+2 && f.bvx>145. && f.bvx<370.
&& std::abs(f.bvy)>180. && std::abs(f.bvy)<380.){Qft=f.bvy<0?1:-1;QeC=f.t+24;Qai vy=std::abs(f.bvy);if(std::abs(f.bvx-252.)<=1 && std::min(std::abs(vy-271.),std::abs(vy-310.))<=2)
QdI=QaO;}Qac Qaa Qbn=std::min(f.by,8000.-f.by);Qac Qaa gap=std::min({Qbn-150.,f.bx-150.,
(f.bx+Qbn-1000.)*.70710678-150.});Qai QcV=[&](int j){Qab std::Qaq(f.p[j].x-f.bx,f.p[j].y-f.by);};Qav pair=QeD && gap<410. && std::Qaq(f.bvx,f.bvy)<315.
&& std::max(QcV(2),QcV(3))<1240.
&& std::min(QcV(2),QcV(3))<600.;Qge=pair?Qge+1:0;if(Qge>=48)sustained=QaO;Qhy=pair?std::min(Qhy+1,20):std::max(0,Qhy-2);if(Qhy>=4)QdL=f.t+7;Qab QeD && ((f.t<=QeC && f.bx>=5500.) ||
(f.t<=QdL && gap<680. && std::Qaq(f.bvx,f.bvy)<475.));}Qdq challenge(Qac QaB& f, QdK& p, TeamRadio& radio,
Qag::QbR& inv) {Qgs QaW Qag;Qaa Qgk=f.by<4000.?1.:-1.;Qac Qaa d=std::min(f.by,8000.-f.by);V Qby{-1.,0.},Qhf{0.,Qgk};if(f.bx<530. && d>840.){Qby={0.,Qgk};Qhf={1.,0.};}
QaS if(f.bx<1150. && d<1160.){Qby={-.7071,.7071*Qgk};Qhf={.7071,.7071*Qgk};}V Qbi{f.bx,f.by};Qai QaT=[&](int j){Qac Qai& b=f.p[j];Qab std::Qaq(b.x+2*b.vx-f.bx,b.y+2*b.vy-f.by);};int me=f.idx;Qav deep=f.bx<650. && d>2050. && std::max(QaT(2),QaT(3))<1120.;
Qav QhG=radio.role(f,QaO,deep?1:0)==me;V Qay=Qbi+V{f.bvx,f.bvy}*1.3-Qhf*320.;if(f.t<=QeC && f.bx>5500. && d>450.){Qaa line=Qft>0?300.:7700.;Qay={QhG?5500.:1850.,line};} QaS if(!QhG){Qay={175.,Qgk>0?1550.:6450.};
if(f.bx<1700. && d<2000. && f.p[0].x<850.)
Qay={140.,Qgk>0?480.:7520.};} QaS if(f.bx>1000. && d<800.){Qaa mydepth=Qgk>0?f.p[0].y:8000.-f.p[0].y;Qav on_rail=mydepth<470. && f.p[0].x<f.bx+350.;Qay={on_rail?f.bx+850.:std::max(600.,f.bx-2000.),Qgk>0?100.:7900.};}Qac Qai& b=f.p[0];
Qbe body{{b.x,b.y},{b.vx,b.vy},b.cd};Qai acc=Qaz((Qay-body.pos)*.24-body.vel);if(deep){if(f.t-last_post>6)post_start=f.t;last_post=f.t;int age=f.t-post_start;if(age<68){if(QhG){Qaa x=age%34<14?3700.:-700.;Qay={x,f.by-Qgk*280.};
}QaS Qay={100.,f.by-Qgk*200.};}QaS{int phase=(age-68)%110;if(phase<30){Qaa off=QhG?830.:1510.;Qaa guarded=(b.y-f.by)*Qgk;Qay={guarded<off-220.?1550.:220.,f.by+Qgk*off};}QaS if(phase<82){Qay={90.,f.by-Qgk*(QhG?1900.:1000.)};
}QaS{Qay=QhG?V{1800.,f.by-Qgk*420.}:V{100.,f.by+Qgk*470.};}}acc=Qaz((Qay-body.pos)*.24-body.vel);}inv.QhC(f,acc,p);p.msg=QhG?1:2;if(!b.cd && std::Qaq(b.x-f.bx,b.y-f.by)<=500.){Qaa y=4000.-f.by;V away=V{f.bx<2200.?5200.:3700.,y*.85}.Qen()*799.;
p.kx=int(std::Qam(away.x));p.ky=int(std::Qam(away.y));if(deep){p.kx=790;p.ky=int(Qgk)*90;}}QaS p.kx=p.ky=0;}};Qaj RailTapGuard {Qaj Window { int lone=0, contested=0, own=0; };Qas Qav QgI(Qac QaC::QhH& g,int i) {Qai x=g.px[i]-g.bx,y=g.py[i]-g.by;
Qab !g.cd[i] && x*x+y*y<=250000;}Qas Window Qdw(QaC::QhH g,int id,int kx,int ky,Qav press) {for(int QhI=1;QhI<=4;++QhI){std::Qar<QaC::Qgm,4> act{};if(QhI==1){act[id].kx=kx;act[id].ky=ky;}if(press)for(int i=2;i<4;++i){
Qaa dx=g.bx-g.px[i]-2.*g.pvx[i],dy=g.by-g.py[i]-2.*g.pvy[i];Qaa mag=std::max(1.,std::Qaq(dx,dy));act[i].ax=std::Qam(-40.*dx/mag);act[i].ay=std::Qam(40.*dy/mag);}g.QfT(act.data());if(g.Qbt[0]||g.Qbt[1])Qab {};Qav ours=QgI(g,0)||QgI(g,1),Qgp=QgI(g,2)||QgI(g,3);
if(ours||Qgp)Qab {Qgp&&!ours?5-QhI:0,Qgp&&ours?5-QhI:0,ours?5-QhI:0};}Qab {};}Qas Qav QhC(Qac QaB& f,QdK& p) {Qac Qaa Qbn=std::min(f.by,8000.-f.by);Qac Qav end=f.bx>=11440. && Qbn<=3000.;Qac Qav Qeq=f.bx>1200. && f.bx<10900. && Qbn<=390.;
if((p.kx==0&&p.ky==0)||f.Qgr<=9||(!end&&!Qeq))Qab Qae;Qaa QbO=std::Qaq(f.bvx,f.bvy);if(QbO>150.||std::Qaq(p.kx,p.ky)>225.)Qab Qae;Qai QcV=[&](int j){Qab std::Qaq(f.p[j].x-f.bx,f.p[j].y-f.by);};if(f.p[0].cd||QcV(0)>500.||QcV(1)>690.)Qab Qae;
if(std::min(QcV(2),QcV(3))>970.)Qab Qae;if((!f.p[2].cd&&QcV(2)<=500.)||(!f.p[3].cd&&QcV(3)<=500.))Qab Qae;QaC::QhH g;g.t=g.last_kick_t=64;g.bx=int(f.bx);g.by=int(f.by);g.bvx=int(f.bvx);g.bvy=int(f.bvy);for(int i=0;i<4;++i){
Qac Qai& q=f.p[i<2?(i^f.idx):i];g.px[i]=int(q.x);g.py[i]=int(q.y);g.pvx[i]=int(q.vx);g.pvy[i]=int(q.vy);g.cd[i]=q.cd;}Qai assess=[&](int x,int y) {Qai a=Qdw(g,f.idx,x,y,Qae),b=Qdw(g,f.idx,x,y,QaO);Qab std::Qar<int,3>{a.lone+b.lone,a.contested+b.contested,a.own+b.own};
};Qai Qhf=assess(p.kx,p.ky);if(!Qhf[0])Qab Qae;Qai loss=[](Qac std::Qar<int,3>& c){Qab 100*c[0]+3*c[1]-c[2];};int QaM=loss(Qhf),x=p.kx,y=p.ky;int Qco=f.by<4000.?1:-1;std::Qar<std::Qar<int,2>,4> taps={{{0,0},{6,0},{6,-55*Qco},{6,-115*Qco}}};
if(Qeq)taps={{{0,0},{0,-6*Qco},{-55,-6*Qco},{-115,-6*Qco}}};for(Qai k:taps){Qai Qaw=assess(k[0],k[1]);if(Qaw[0]<Qhf[0]&&loss(Qaw)<QaM){QaM=loss(Qaw);x=k[0];y=k[1];}}Qav changed=p.kx!=x || p.ky!=y;p.kx=x;p.ky=y;Qab changed;
}};Qaj RailPossession {int QfG=-1, QaZ=1, QaH=-1;Qas Qdq touch(Qac QaB& f,QdK& p,Qaa tx,Qaa ty,int Qco,Qav hold){int eligible=-1;for(int id=0;id<2;++id){Qac Qai& b=f.p[id^f.idx];if(!b.cd && std::Qaq(b.x-f.bx,b.y-f.by)<=500.){eligible=id;Qho;}
}p.kx=p.ky=0;if(eligible!=f.idx)Qab;QaC::QhH Qbd;Qbd.bx=int(f.bx);Qbd.by=int(f.by);Qbd.bvx=int(f.bvx);Qbd.bvy=int(f.bvy);Qbd.t=64;Qbd.last_kick_t=64;QaC::Qgm act[4]{};for(int i=0;i<4;++i){Qac Qai& b=f.p[i<2?(i^f.idx):i];
Qbd.px[i]=int(b.x);Qbd.py[i]=int(b.y);Qbd.pvx[i]=int(b.vx);Qbd.pvy[i]=int(b.vy);Qbd.cd[i]=b.cd;}Qaa QaM=-1e30;for(int k:{-175,-105,-65,-35,-15,0,20,45,75,105,140,180,220}){Qai sim=Qbd;int kx=int(std::Qam(k*tx+8.*ty)),ky=int(std::Qam(Qco*(k*ty-8.*tx)));
act[eligible]={0,0,kx,ky,0};sim.QfT(act);Qaa mx=(sim.px[0]+sim.px[1])*.5,my=(sim.py[0]+sim.py[1])*.5;Qaa Qhv=(sim.bx-mx)*tx+(sim.by-my)*Qco*ty;Qaa QbO=sim.bvx*tx+sim.bvy*Qco*ty;Qaa QdT=(sim.bx-f.bx)*tx+(sim.by-f.by)*Qco*ty;
Qaa Qhs=hold?std::QaG((2500.-std::min(f.by,8000.-f.by))*.22,-35.,35.):92.;Qaa Qgf=0.;for(int i=0;i<2;++i)Qgf=std::max(Qgf,std::Qaq(sim.px[i]-sim.bx,sim.py[i]-sim.by));Qaa Qaw=-1.9*std::abs(Qhv+1.7*(QbO-Qhs))
-.70*std::abs(QdT-Qhs)-2.4*std::max(0.,Qgf-445.);if(Qaw>QaM){QaM=Qaw;p.kx=kx;p.ky=ky;}}}Qav QdS(Qac QaB& f,QdK& p,Qag::QbR& inv,Qav QaU){Qgs QaW Qag;Qac Qai& me=f.p[0];
if(QaU){QaZ=f.p[f.idx^1].y<4000.?1:-1;QfG=f.t+36;QaH=f.t;}Qaa vx=0.,vy=0.;Qaa d=std::min(f.by,8000.-f.by);int Qco=f.by<4000.?1:-1;Qaa QbO=std::Qaq(f.bvx,f.bvy);Qai QaT=[&](int j){Qab std::Qaq(f.p[j].x-f.bx,f.p[j].y-f.by);};
if(f.t<=QfG){Qaa Qbn=QaZ==1?f.by:8000.-f.by;Qav Qgt=f.t-QaH>11 && Qbn<490.;p.tx=(Qgt?f.bx:3725.)+(f.idx==0?350.:-220.);p.ty=(QaZ==1?150.:7850.)+QaZ*(f.idx==0?260.:205.);if(Qgt)vx=80./1.16;p.kx=QaU&&f.idx==0?-180:0;
p.ky=QaU&&f.idx==0?-QaZ*int(std::Qam((Qbn-150.)/13.96)):0;if(f.t-QaH>3 && !me.cd && QaT(0)<=500. && Qbn<820.){p.kx=Qbn>370.?25:75;p.ky=-QaZ*int(std::QaG((Qbn-150.)*.48,6.,180.));}if(f.t-QaH>=23 && Qbn<275. && std::max(QaT(0),QaT(1))<680.)QfG=-1;
}QaS{Qac Qaa edge=d-150.,QeL=(11000.-f.bx+d)*.70710678-150.,end=11850.-f.bx;Qaa gap=std::min({edge,QeL,end});if(gap>420. || f.bx<950. || QbO>475. || std::min(QaT(0),QaT(1))>1300.)Qab Qae;Qaa a=std::exp((gap-edge)/130.),c=std::exp((gap-QeL)/130.),e=std::exp((gap-end)/130.);
V Qby{a+.7071*c,.7071*c+e};Qby=Qby.Qen();Qav QaQ=(me.x-f.p[1].x)*Qby.x+(me.y-f.p[1].y)*Qco*Qby.y>0;Qav hold=f.bx>11500. && d>=2450.;Qaa QfU=hold?(QaQ?310.:-310.):(QaQ?215.:-350.);Qaa inward=hold?180.:(QaQ?330.:255.);
p.tx=f.bx+QfU*Qby.x-inward*Qby.y;p.ty=f.by+Qco*(QfU*Qby.y+inward*Qby.x);Qaa v=hold?0.:std::QaG(f.bvx*Qby.x+Qco*f.bvy*Qby.y+28.,30.,130.);vx=v*Qby.x;vy=Qco*v*Qby.y;p.kx=p.ky=0;if(!me.cd && QaT(0)<=500.){
touch(f,p,Qby.x,Qby.y,Qco,hold);RailTapGuard::QhC(f,p);if((f.Qgr<=9 || f.my<f.opp) && f.bx>11460. && d>2250.){int ky=int(std::max(0.,3035.-d));if(ky<798){p.kx=int(std::sqrt(799.*799.-ky*ky));p.ky=Qco*ky;}}}}V command{(p.tx-me.x)*.24+vx*1.16-me.vx,(p.ty-me.y)*.24+vy*1.16-me.vy};
Qai learned=QeB::Qdw(f,f.t-QaH,QaZ);Qaa mix=QfG>=f.t?0.:.36;inv.QhC(f,Qaz(Qaz(command)*(1.-mix)+learned*mix),p);p.msg=1+f.idx;Qab QaO;}};Qaj RestartDefense {Qas Qad int Qbr=32, capacity=10;
Qaj Sample { Qaa x,y,vx,vy,att_x[2],att_y[2];int cd[2]; };Qaj Sequence { std::Qar<Sample,Qbr> s{};int QcH=0;Qav scored=Qae; };std::Qar<Sequence,capacity> seq{};int QhF=-1,QcD=-100,QcE=0,QbK=0;Qav QeE=Qae;
Qdq update(Qac QaB& f){if(f.my!=QcE || f.opp!=QbK || f.t==0){if(QeE && f.opp>QbK && f.t-QcD<=100)seq[QhF].scored=QaO;QeE=f.p[f.idx].x==4500. && f.bx==6000.;if(QeE){QhF=(QhF+1)%capacity;seq[QhF]={};QcD=f.t;}
QcE=f.my;QbK=f.opp;}int t=f.t-QcD;if(!QeE || t<0 || t>=Qbr)Qab;Qai& entry=seq[QhF];entry.QcH=t+1;entry.s[t]={f.bx,f.by,f.bvx,f.bvy,{f.p[2].x,f.p[3].x},{f.p[2].y,f.p[3].y},{f.p[2].cd,f.p[3].cd}};}Qav QfH(Qac QaB& f,QdK& p,Qag::QbR& inv){
Qgs QaW Qag;int age=f.t-QcD;if(!QeE || age<2 || age>19 || p.kx || p.ky)Qab Qae;Qac Qai& now=seq[QhF];Qaa QaM=380.;int Qde=-1,reflect=1;for(int j=0;j<capacity;++j){Qac Qai& other=seq[j];if(!other.scored || other.QcH<=age+4 || j==QhF)Qan;
for(int Qco:{1,-1}){Qaa off=now.s[0].y-Qco*other.s[0].y;Qac Qai& a=now.s[age];Qac Qai& b=other.s[age];Qaa err=std::Qaq(a.x-b.x,a.y-b.y*Qco-off)
+2.5*std::Qaq(a.vx-b.vx,a.vy-b.vy*Qco);for(int k=0;k<2;++k)
err+=.13*std::Qaq(a.att_x[k]-b.att_x[k],a.att_y[k]-b.att_y[k]*Qco-off);if(err<QaM){QaM=err;Qde=j;reflect=Qco;}}}if(Qde<0)Qab Qae;Qac Qai& h=seq[Qde];Qaa val=-1e6;V Qay{};int selected=-1,delay=0;Qav changed=Qae;
for(int QhI=age+1;QhI<std::min(h.QcH,age+18);++QhI){Qac Qai& a=h.s[QhI];if(QhI>age+1 && (a.cd[0]>h.s[QhI-1].cd[0] || a.cd[1]>h.s[QhI-1].cd[1]))changed=QaO;if(!changed)Qan;int dt=QhI-age;V Qbu{a.x,reflect*(a.y-h.s[0].y)+now.s[0].y};
if(Qbu.x>7500 || Qbu.y<150 || Qbu.y>7850)Qan;for(int i=0;i<2;++i){Qac Qai& b=f.p[i];Qaa inertia=9.*(1.-std::pow(.9,dt));Qaa error=std::Qaq(Qbu.x-b.x-inertia*b.vx,Qbu.y-b.y-inertia*b.vy);Qaa Qcg=400.*(dt-inertia/.9)+445.;
if(error>Qcg-50.)Qan;Qaa Qbt=std::min(300.,Qcg-error)-45.*dt;if(Qbt>val){val=Qbt;Qay=Qbu;selected=i;delay=dt;}}}if(selected!=0)Qab Qae;Qac Qai& b=f.p[0];Qbe me{{b.x,b.y},{b.vx,b.vy},b.cd};inv.QhC(f,Qap(me,Qay,delay),p);
Qab QaO;}};Qaj LeagueCounter {int QaH=-100, QaZ=0;Qav QfI=Qae;Qav QcF(Qac QaB& f,QdK& p){if(f.idx)Qab Qae;if(f.bx==6000 && !f.bvx && !f.bvy && f.p[0].x==4500 && f.p[1].x==2000){QaH=f.t;QaZ=0;QfI=Qae;
}Qac int age=f.t-QaH;if(age==1 && f.bvx>=155 && f.bvx<=335 && std::abs(f.bvy)>=675 && f.p[2].vx<0)
QaZ=f.bvy>0?1:-1;if(!QaZ || age<1 || age>23)Qab Qae;if(age>=8 && f.bvx<-230)QfI=QaO;if(!QfI && age>=15){QaZ=0;Qab Qae;}Qai& me=f.p[0];if(!me.cd && std::Qaq(f.bx-me.x,f.by-me.y)<=500.){if(!p.kx && !p.ky){p.kx=750;p.ky=-QaZ*220;}
QaZ=0;Qab QaO;}if(!QfI){p.tx=4700.;p.ty=4000.+QaZ*3180.;}QaS{if(f.bvx>110 || f.bx<1500){QaZ=0;Qab Qae;}Qao::QhA Qah;Qao::QaD(f,int(f.bvx),int(f.bvy),Qah);Qai Qcg=Qao::QaN(f);int dt=std::QaG(Qao::Qbl(Qah,Qcg[0],me.cd),1,int(Qah.QdN())-1);
Qai q=Qah[dt];p.tx=q.x-(Qao::geo.Qbz[dt]-4.)*me.vx;p.ty=q.y-(Qao::geo.Qbz[dt]-4.)*me.vy;}p.kx=p.ky=0;Qab QaO;}};Qaj OwnRestartEvidence {int Qgq=0,Qcw=0,Qgg=0;Qaa initial_x=0;Qav QcP=Qae,Qhg=Qae,failed=Qae;
Qdq observe(Qac QaB& f,Qav QeF,Qav Qbt,int previous_opp) {if(f.t==0)*this={};if(f.t==0 || Qbt) {if(Qbt && Qhg && f.opp>previous_opp)failed=QaO;Qhg=Qae;if(QeF)++Qgq;Qcw=Qgg=0;}if(QcP||failed)Qab;
Qac Qaa Qbn=std::min(f.by,8000.-f.by);Qac Qaa board=std::min({Qbn-150.,(11000.-f.bx+Qbn)*.70710678118-150.,11850.-f.bx});if(f.bx<=5500. || board>240. || std::Qaq(f.bvx,f.bvy)>150.){Qcw=Qgg=0;Qab;}Qai QaT=[&](int j){Qab std::Qaq(f.p[j].x-f.bx,f.p[j].y-f.by);};
if(std::max(QaT(0),QaT(1))>650. || std::min(QaT(2),QaT(3))<=600.){Qcw=Qgg=0;Qab;}if(!Qcw)initial_x=f.bx;++Qcw;Qgg=f.bx>11400. && Qbn>1400. ? Qgg+1 : 0;QcP=(Qcw>=8 && f.bx-initial_x>600.) || Qgg>=4;
}Qav allow() Qac {Qab Qgq>=2 && QcP && !failed;}};Qaj SlowRestartCounter {int QaH=-100,QaZ=0;Qaa landing=0;Qav QcF(Qac QaB& f,QdK& p){if(f.idx)Qab Qae;Qac Qai& me=f.p[0];if(f.bx==6000 && !f.bvx && !f.bvy && (me.x==4500 || me.x==5500)){
QaH=me.x==4500?f.t:-100;QaZ=0;}Qac int age=f.t-QaH;if(age==1 && f.bvx>175 && f.bvx<360 && std::abs(f.bvy)>185 && std::abs(f.bvy)<355 &&
f.p[2].vx>0 && f.bvy*f.p[3].vy>0){QaZ=f.bvy<0?1:-1;landing=0;Qao::QhA Qah;Qao::QaD(f,int(f.bvx),int(f.bvy),Qah);for(Qac Qai& q:Qah)if((QaZ>0?q.y:8000-q.y)<305){landing=q.x;Qho;}if(landing<7500)QaZ=0;}if(!QaZ || age>48)Qab Qae;
if(age>4 && (std::abs(f.bvy)>370 || f.bvx<-330)){QaZ=0;Qab Qae;}p.ty=QaZ>0?120:7880;if(age<24){Qaa dx=landing-300-me.x,dy=p.ty-me.y;Qaa QfQ=2500/std::max(1.,std::Qaq(dx,dy));p.tx=me.x+4*me.vx+dx*QfQ;p.ty=me.y+4*me.vy+dy*QfQ;
}QaS p.tx=f.bx-250+std::QaG(f.bvx,-120.,40.)*2.2;p.kx=p.ky=0;if(!me.cd && std::Qaq(f.bx-me.x,f.by-me.y)<=500){p.kx=450;p.ky=QaZ*659;QaZ=0;}Qab QaO;}};Qaj OpenHistory {int Qdj=-1,QcD=0;Qav lost_early[4]{};Qav scored[4]{};
Qdq Qhu(Qac QaB& f,int prev_own_score) {if(Qdj<0)Qab;if(f.my>prev_own_score)scored[Qdj]=QaO;QaS if(f.t-QcD<=60)lost_early[Qdj]=QaO;Qdj=-1;}Qav retry(int mode) Qac {Qab (mode!=1 && mode!=3) || scored[mode] || !lost_early[mode];
}};Qaj ShortReturnDefense {int QaU=-100,Qdk=-100,QcQ=-100,QaZ=0;Qaa Qej=0;Qav QcF(Qac QaB& f,QdK& p){Qac Qai& me=f.p[0];if(f.bx==6000 && !f.bvx && !f.bvy && f.p[f.idx^1].x==2000 &&
(f.p[f.idx].x==4500 || f.p[f.idx].x==5500)){QaU=f.p[f.idx].x==4500?f.t:-100;Qdk=QcQ=-100;QaZ=0;Qej=f.by;}int age=f.t-QaU;if(age>=2 && age<=11 && f.p[2].cd==5 && f.bvx>=350 && f.bvx<=420 &&
std::abs(f.bvy)<185 && std::abs(f.bx-6000)<1000){Qdk=f.t;QaZ=f.bvy<0?1:-1;}if(!QaZ || f.t-Qdk>33)Qab Qae;if(f.p[3].cd==5 && f.t>Qdk)QcQ=f.t;if(f.p[2].cd==5 && f.t>Qdk){QaZ=0;Qab Qae;}if(!me.cd && std::Qaq(f.bx-me.x,f.by-me.y)<=500.){
if(!p.kx && !p.ky){p.kx=755;p.ky=QaZ*235;}QaZ=0;Qab QaO;}if(QcQ<Qdk){p.tx=f.idx?1450.:4800.;p.ty=f.idx?std::QaG(f.p[2].y-400.*QaZ+3*f.p[2].vy,350.,7650.):
std::QaG(Qej-900.*QaZ,350.,7650.);}QaS{Qao::QhA Qah;Qao::QaD(f,int(f.bvx),int(f.bvy),Qah);Qai Qcg=Qao::QaN(f);int dt=Qao::Qbl(Qah,Qcg[0],me.cd);if(dt>=int(Qah.QdN()) || dt>22)Qab Qae;Qac Qai& q=Qah[dt];
p.tx=q.x-(Qao::geo.Qbz[dt]-4.)*me.vx;p.ty=q.y-(Qao::geo.Qbz[dt]-4.)*me.vy;}p.kx=p.ky=0;Qab QaO;}};Qaj QeI {int QaU=-100,Qdk=-100,QcQ=-100,QaZ=0;Qaa Qej=0;Qav QcF(Qac QaB& f,QdK& p){
Qac Qai& me=f.p[0];if(f.bx==6000 && !f.bvx && !f.bvy && f.p[f.idx^1].x==2000 &&
(f.p[f.idx].x==4500 || f.p[f.idx].x==5500)){QaU=f.p[f.idx].x==4500?f.t:-100;Qdk=QcQ=-100;QaZ=0;Qej=f.by;}int age=f.t-QaU;if(age>=2 && age<=5 && f.p[2].cd==5 && f.bvx>=140 && f.bvx<=355 &&
std::abs(f.bvy)>635 && std::abs(f.bx-6000)<500){Qdk=f.t;QaZ=f.bvy>0?1:-1;}if(!QaZ || f.t-Qdk>35)Qab Qae;if(f.p[3].cd==5 && f.t>Qdk && QcQ<Qdk)QcQ=f.t;if(!me.cd && std::Qaq(f.bx-me.x,f.by-me.y)<=500.){if(!p.kx && !p.ky){p.kx=755;p.ky=-QaZ*235;}
QaZ=0;Qab QaO;}if(QcQ<Qdk){p.tx=f.idx?1000.:4700.;p.ty=std::QaG(Qej-QaZ*(f.idx?1600.:650.),350.,7650.);}QaS{Qao::QhA Qah;Qao::QaD(f,int(f.bvx),int(f.bvy),Qah);Qai Qcg=Qao::QaN(f);Qac int dt=Qao::Qbl(Qah,Qcg[0],me.cd);
if(dt>=int(Qah.QdN()) || dt>16)Qab Qae;Qac Qai& q=Qah[dt];p.tx=q.x-(Qao::geo.Qbz[dt]-4.)*me.vx;p.ty=q.y-(Qao::geo.Qbz[dt]-4.)*me.vy;}p.kx=p.ky=0;Qab QaO;}};Qaj FlankDefense {int QaH=-100,QaZ=0;int switch_tick=5,Qer=4350,offset_y=2500;
Qaa QaA=0;Qav QcF(Qac QaB& f,QdK& p){if(f.idx)Qab Qae;if(f.bx==6000 && !f.bvx && !f.bvy && (f.p[0].x==4500 || f.p[0].x==5500)){QaH=f.p[0].x==4500?f.t:-100;QaZ=0;QaA=f.by;}int age=f.t-QaH;if(age==1 && f.p[2].cd==5 && f.bvx>=-45. && f.bvx<=65. &&
std::abs(f.bvy)>=115. && std::abs(f.bvy)<=235.)
QaZ=f.bvy<0?-1:1;if(!QaZ || age>28)Qab Qae;Qac Qai& me=f.p[0];if(!me.cd && std::Qaq(me.x-f.bx,me.y-f.by)<=500.){if(!p.kx && !p.ky){p.kx=760;p.ky=-QaZ*240;}QaZ=0;Qab QaO;}if(age<=switch_tick){p.tx=Qer;p.ty=std::QaG(QaA+QaZ*offset_y,170.,7830.);
}QaS{Qao::QhA Qah;Qao::QaD(f,int(f.bvx),int(f.bvy),Qah);Qai Qcg=Qao::QaN(f);int dt=Qao::Qbl(Qah,Qcg[0],me.cd);if(dt>=int(Qah.QdN()) || dt>18){QaZ=0;Qab Qae;}Qai q=Qah[dt];p.tx=q.x-(Qao::geo.Qbz[dt]-4.)*me.vx;
p.ty=q.y-(Qao::geo.Qbz[dt]-4.)*me.vy;}p.kx=p.ky=0;Qab QaO;}};Qaj FlankSupport {int QaH=-100,QaZ=0,Qdh=-100;Qaa QaA=0;Qav QcF(Qac QaB& f,QdK& p){if(!f.idx)Qab Qae;Qac Qai& me=f.p[0];if(f.bx==6000 && !f.bvx && !f.bvy && (f.p[1].x==4500 || f.p[1].x==5500)){
QaH=f.p[1].x==4500?f.t:-100;QaZ=0;QaA=f.by;Qdh=-100;}int age=f.t-QaH;if(age==1 && f.p[2].cd==5 && f.bvx>=-45 && f.bvx<=65 &&
std::abs(f.bvy)>=115 && std::abs(f.bvy)<=235)QaZ=f.bvy>0?1:-1;if(!QaZ || age>32)Qab Qae;if(age>=5 && f.p[2].cd==5 && Qdh<0){if(QaZ*f.bvy<-210 && std::abs(f.bvx)<325)Qdh=f.t;QaS {QaZ=0;Qab Qae;}}if(!me.cd && std::Qaq(f.bx-me.x,f.by-me.y)<=500.){
if(!p.kx && !p.ky){p.kx=755;p.ky=QaZ*235;}QaZ=0;Qab QaO;}if(Qdh<0){p.tx=6300.;p.ty=std::QaG(QaA-QaZ*1500.,300.,7700.);}QaS{Qao::QhA Qah;Qao::QaD(f,int(f.bvx),int(f.bvy),Qah);Qai Qcg=Qao::QaN(f);Qac int dt=Qao::Qbl(Qah,Qcg[0],me.cd);
if(dt>=int(Qah.QdN()) || dt>22)Qab Qae;Qac Qai& q=Qah[dt];p.tx=q.x-(Qao::geo.Qbz[dt]-4.)*me.vx;p.ty=q.y-(Qao::geo.Qbz[dt]-4.)*me.vy;}p.kx=p.ky=0;Qab QaO;}};Qaj LateLayoff {int began=-1000, QaZ=1, QbD=0;Qas Qav Qgk(Qac QaB& f,Qac Body& b){
Qab !b.cd && std::Qaq(b.x-f.bx,b.y-f.by)<=500.;}Qas std::Qar<int,2> layoff(Qac QaB& f,Qac Body& rear,int Qco){std::Qar<int,2> QaM{};Qaa Qaw=-1e20;for(int ticks=5;ticks<=10;++ticks){Qaa x=rear.x+Qao::geo.Qbz[ticks]*rear.vx+Qao::geo.QdD[ticks]*.89;
Qaa y=rear.y+Qao::geo.Qbz[ticks]*rear.vy-Qco*Qao::geo.QdD[ticks]*.30;Qaa n=(1.-std::pow(.97,ticks))/.03;Qaa kx=(x-f.bx)/n,ky=(y-f.by)/n;Qaa QbO=std::Qaq(kx,ky);if(QbO>770. || kx>=-100.)Qan;Qaa clarity=std::Qaq(f.bx+kx-f.p[f.idx].x-f.p[f.idx].vx,
f.by+ky-f.p[f.idx].y-f.p[f.idx].vy);Qaa q=-std::abs(QbO-410.)+.15*std::min(clarity,500.);if(q>Qaw){Qaw=q;QaM={int(std::Qam(kx)),int(std::Qam(ky))};}}Qab QaM;}Qas std::Qar<int,2> delivery(Qac QaB& f,int Qco){Qao::QhA Qah;
std::Qar<int,2> QaM{};Qaa Qaw=-1e20;Qac Qai& QaQ=f.p[1];Qai guards=Qao::QaN(f);for(int degrees=-72;degrees<=72;degrees+=3){Qaa theta=degrees*.01745329252;int kx=int(std::Qam(798.*std::cos(theta))),ky=int(std::Qam(798.*std::sin(theta)));
int Qcq=Qao::QaD(f,kx,ky,Qah);Qaa QeH=1600.;int stop=std::min(27,int(Qah.QdN()));for(int t=1;t<stop;++t){Qac Qai& b=Qah[t];for(int j=2;j<4;++j){Qai& g=guards[j][t];Qaa under=std::Qaq(g.x-b.x,g.y-b.y)-500-Qao::geo.QdD[t]*.65;
QeH=std::min(QeH,under);}if(Qcq && t==int(Qah.QdN())-1 && QeH>20 && 2400+QeH>Qaw){Qaw=2400+QeH;QaM={kx,ky};}if(t<7 || b.x<7200)Qan;Qaa cx=QaQ.x+QaQ.vx*Qao::geo.Qbz[t],cy=QaQ.y+QaQ.vy*Qao::geo.Qbz[t];
Qaa Qcg=Qao::geo.QdD[t]+450.-std::Qaq(cx-b.x,cy-b.y);if(Qcg<20 || b.x<QaQ.x+200)Qan;Qaa bonus=.15*(b.x-8500)-.055*std::abs(b.y-4000)+.30*std::min(Qcg,350.)
+.85*std::QaG(QeH,-1400.,850.)-5*t;if(bonus>Qaw){Qaw=bonus;QaM={kx,ky};}}}Qab QaM;}Qav QhC(Qac QaB& f,QdK& p){Qac Qai& me=f.p[0];Qac Qai& QaQ=f.p[f.idx];Qac Qai& rear=f.p[1^f.idx];Qav own=f.bx==6000. && f.bvx==0 && f.bvy==0 && QaQ.x==5500. && QaQ.y==f.by && rear.x==2000.;
if(own && f.t>began){if(f.my+1!=f.opp || f.Qgr<22 || f.Qgr>36){QbD=0;Qab Qae;}began=f.t;QbD=1;QaZ=rear.y<f.by?1:-1;}if(QbD==0)Qab Qae;int age=f.t-began;if(age>=38 || (age>0 && f.bx==6000. && !f.bvx && !f.bvy && QaQ.x==4500.)){QbD=0;Qab Qae;}
if(QbD==1 && (QaQ.cd || f.bvx< -145))QbD=2;if(QbD==2 && rear.cd){QbD=3;}if(QbD==3 && age>11 && QaQ.cd){QbD=0;Qab Qae;}if(QbD==2 && age>16 && !rear.cd && f.bx<1100.){QbD=0;Qab Qae;}if(QbD==3 && f.idx && age>=20)Qab Qae;
if(QbD==3 && !f.idx && Qgk(f,me)){QbD=0;Qab Qae;}int kx=0,ky=0;Qaa tx=11500.,ty=f.by+QaZ*1250.;if(f.idx){tx=f.bx+3000.;ty=f.by-QaZ*1900.;if(QbD==2){Qao::QhA Qah;Qao::QaD(f,int(f.bvx),int(f.bvy),Qah);Qai tabs=Qao::QaN(f);int t=std::QaG(Qao::Qbl(Qah,tabs[0],me.cd),1,int(Qah.QdN())-1);
tx=Qah[t].x-me.vx*(Qao::geo.Qbz[t]-4.);ty=Qah[t].y-me.vy*(Qao::geo.Qbz[t]-4.);if(Qgk(f,me)){Qai QdO=delivery(f,QaZ);kx=QdO[0];ky=QdO[1];if(!kx&&!ky){QbD=0;Qab Qae;}}}if(QbD==3)Qab Qae;}QaS if(QbD==1){if(age>=3 && Qgk(f,me)){
Qai QdO=layoff(f,rear,QaZ);kx=QdO[0];ky=QdO[1];if(!kx&&!ky){QbD=0;Qab Qae;}}if(age>=7&&!Qgk(f,me)){QbD=0;Qab Qae;}}QaS if(QbD==2){tx=12000.;ty=4000.+QaZ*950.;}QaS{Qao::QhA Qah;Qao::QaD(f,int(f.bvx),int(f.bvy),Qah);
Qai tabs=Qao::QaN(f);int t=std::QaG(Qao::Qbl(Qah,tabs[0],me.cd),1,int(Qah.QdN())-1);tx=Qah[t].x-me.vx*(Qao::geo.Qbz[t]-4.);ty=Qah[t].y-me.vy*(Qao::geo.Qbz[t]-4.);}p.tx=tx;p.ty=ty;p.kx=kx;p.ky=ky;Qab QaO;}
};Qaj MovingRailDefense {int QbH=0,QdL=-1,QaZ=1,charge=-100;Qaa launch_x=0;std::Qar<Qaa,7> x_history{};Qav QcF(Qac QaB& f,QdK& p){Qac Qai &me=f.p[0],&a=f.p[2],&b=f.p[3];Qaa Qbn=std::min(f.by,8000.-f.by);int Qco=f.by<4000?1:-1;
Qaa Qcc=x_history[f.t%7];x_history[f.t%7]=f.bx;Qav moving=f.t>=7 && Qcc-f.bx>245. && Qbn<=250. && f.bx>1250. && f.bx<10600. && (a.x-f.bx)*(b.x-f.bx)<0.
&& std::max(std::abs(a.x-f.bx),std::abs(b.x-f.bx))<610.
&& std::max(std::abs(a.y-f.by),std::abs(b.y-f.by))<490.
&& f.bvx<-38. && f.bvx>-190. && std::abs(f.bvy)<115.;QbH=moving && Qco==QaZ?std::min(8,QbH+1):std::max(0,QbH-2);if(QbH>=5){QdL=f.t+8;QaZ=Qco;}if(f.t>QdL || Qbn>450. || f.bx<1150.){charge=-100;if(!moving)QaZ=Qco;
Qab Qae;}if(!me.cd && std::Qaq(me.x-f.bx,me.y-f.by)<=500.){p.kx=430;p.ky=Qco*674;Qab QaO;}Qaa body_depth=Qco>0?me.y:8000.-me.y;Qaa tx=f.bx-2000.,ty=750.;if(f.t-charge>9 && body_depth>=510. && std::abs(me.x-tx)<430.){charge=f.t;launch_x=f.bx+std::QaG(f.bvx,-135.,-65.)*(f.idx?8.:7.);
}if(f.t-charge<=9){tx=launch_x;ty=-700.;}Qaa ax=.24*(tx-me.x)-me.vx,ay=.24*((Qco>0?ty:8000.-ty)-me.y)-me.vy;Qaa n=std::Qaq(ax,ay),QfQ=n>38.?2100./n:8.;p.tx=me.x+4.*me.vx+ax*QfQ;p.ty=me.y+4.*me.vy+ay*QfQ;p.kx=p.ky=0;Qab QaO;
}};Qaj PinRelease {int QhE=0, QaZ=0, QdL=-1, Qhh=-1;Qaa anchor=0.;Qav QcF(Qac QaB& f,QdK& p) {if(!f.t || f.my>=f.opp){*this={};Qab Qae;}int edge=f.by<4000.?1:-1;Qaa Qbn=edge>0?f.by:8000.-f.by;Qaa Qgr=f.p[2].x-f.bx,right=f.p[3].x-f.bx;
Qav trapped=Qbn<=235. && f.bx>1400. && f.bx<10600.
&& Qgr*right<0. && std::abs(Qgr)<480. && std::abs(right)<480.
&& std::abs(f.p[2].y-f.by)<285. && std::abs(f.p[3].y-f.by)<285.
&& std::Qaq(f.bvx,f.bvy)<118.;if(!trapped || QaZ!=edge || std::abs(f.bx-anchor)>210.) {QhE=0;anchor=f.bx;}if(trapped && ++QhE>=20) {if(QdL<f.t) Qhh=-1;QdL=f.t+58;}QaZ=edge;if(Qbn>1050.){QhE=0;QdL=-1;}if(f.t>QdL)Qab Qae;
Qac Qai& me=f.p[0];Qaa tx=f.bx+(f.idx?130.:-130.);Qaa d=edge>0?me.y:8000.-me.y;if(Qhh<0 && std::abs(tx-me.x)<230. && d>=670.)Qhh=f.t;if(Qhh>=0 && f.t-Qhh>21)Qhh=-1;Qaa Qay=Qhh<0?(f.idx?1550.:850.):-1000.;Qaa ty=edge>0?Qay:8000.-Qay;
Qaa ax=(tx-me.x)*.25-me.vx,ay=(ty-me.y)*.25-me.vy;Qaa mag=std::Qaq(ax,ay),gain=mag>=38.?2100./mag:8.;p.tx=me.x+4.*me.vx+ax*gain;p.ty=me.y+4.*me.vy+ay*gain;p.kx=p.ky=0;if(!me.cd && std::Qaq(me.x-f.bx,me.y-f.by)<=500.){p.kx=360;p.ky=edge*710;
}Qab QaO;}};Qaj MotorMatchStyle {int QaU=-100,Qdz=0,wide=0;Qav choose(Qac QaB& f){if(!f.t){QaU=-100;Qdz=wide=0;}Qac Qai& QaQ=f.p[f.idx];if(f.bx==6000. && !f.bvx && !f.bvy && !QaQ.vx && !QaQ.vy &&
(QaQ.x==4500. || QaQ.x==5500.))QaU=QaQ.x==4500.?f.t:-100;if(f.t>QaU && f.t-QaU<=3 && (f.bvx||f.bvy)){++Qdz;if(f.bvx>120. && f.bvx<480. && std::abs(f.bvy)>600.)++wide;QaU=-100;}Qab Qdz>0 && 3*wide<2*Qdz;
}};
#include <algorithm>
#include <cmath>
Qaj ScreenEscape {int QbW = 0;int QgC = -1;int Qdl = -1;int Qhi = -100;int QaK = 0;int QeM = -1;int QcE = 0;int QbK = 0;Qas Qaa QeO(Qaa x, Qaa y) {Qad Qaa W = 12000.0, H = 8000.0, C = 1000.0, RP = 300.0;
Qad Qaa QfJ = 0.7071067811865475;Qaa d = std::min({x, W - x, y, H - y});d = std::min(d, (x + y - C) * QfJ);d = std::min(d, ((W - x) + y - C) * QfJ);d = std::min(d, (x + (H - y) - C) * QfJ);d = std::min(d, ((W - x) + (H - y) - C) * QfJ);
Qab d - RP;}Qdq QhB() {QbW = 0;QgC = -1;Qdl = -1;Qhi = -100;QaK = 0;}Qav QcF(Qac QaB& f, QdK& p) {if (!f.t || f.t < QeM || f.my != QcE || f.opp != QbK ||
(f.bx == 6000.0 && f.bvx == 0.0 && f.bvy == 0.0 &&
f.p[0].vx == 0.0 && f.p[0].vy == 0.0)) {QhB();}QeM = f.t;QcE = f.my;QbK = f.opp;if (p.kx || p.ky) {QaK = 0;Qab Qae;}Qac Body& me = f.p[0];Qac Qaa d_ball = std::Qaq(f.bx - me.x, f.by - me.y);if (d_ball <= 580.0) {
QhB();Qab Qae;}Qac Qaa b1x = f.bx + f.bvx, b1y = f.by + f.bvy;Qac Qaa b2x = f.bx + 1.97 * f.bvx, b2y = f.by + 1.97 * f.bvy;Qac Qaa d_b1 = std::Qaq(b1x - (me.x + me.vx), b1y - (me.y + me.vy));Qac Qaa d_b2 = std::Qaq(b2x - (me.x + 1.9 * me.vx), b2y - (me.y + 1.9 * me.vy));
if (d_b1 <= 540.0 || d_b2 <= 540.0) {QhB();Qab Qae;}Qac Qaa ball_edge = std::min(f.by, 8000.0 - f.by);if (ball_edge <= 280.0 && d_ball < 1700.0 &&
std::Qaq(f.p[2].x - f.bx, f.p[2].y - f.by) < 580.0 &&
std::Qaq(f.p[3].x - f.bx, f.p[3].y - f.by) < 580.0) {QhB();Qab Qae;}Qac Qaa gx = p.tx - me.x;Qac Qaa gy = p.ty - me.y;Qac Qaa gd = std::Qaq(gx, gy);Qac Qaa rx = gx - 4.0 * me.vx;Qac Qaa ry = gy - 4.0 * me.vy;
Qac Qaa rm = std::Qaq(rx, ry);if (rm < 110.0 || gd < 160.0) {QaK = std::max(0, QaK - 1);Qab Qae;}Qac Qav QbX = (p.tx >= -200.0 && p.tx <= 12200.0 && p.ty >= -200.0 && p.ty <= 8200.0);Qac Qaa ux = (QbX && gd >= 220.0) ? (gx / gd) : (rx / rm);
Qac Qaa uy = (QbX && gd >= 220.0) ? (gy / gd) : (ry / rm);Qac Qaa ax_u = rx / rm;Qac Qaa ay_u = ry / rm;int blk = -1;Qaa Qdf = 1e18;for (int j = 2; j <= 3; ++j) {Qac Body& op = f.p[j];Qac Qaa ox = op.x - me.x;
Qac Qaa oy = op.y - me.y;Qac Qaa d = std::Qaq(ox, oy);if (d < 1.0 || d > 860.0) Qan;Qac Qaa ex = ox / d;Qac Qaa ey = oy / d;Qac Qaa cos_g = ex * ux + ey * uy;Qac Qaa cos_a = ex * ax_u + ey * ay_u;Qac Qaa proj_g = ox * ux + oy * uy;
Qac Qaa perp_g = std::abs(ox * (-uy) + oy * ux);Qac Qaa closing = (me.vx - op.vx) * ex + (me.vy - op.vy) * ey;if (QbX && gd < proj_g - 60.0) Qan;Qac Qaa b_proj = (f.bx - me.x) * ux + (f.by - me.y) * uy;if (d_ball < d - 90.0 && b_proj > 0.72 * d_ball) Qan;
Qac Qav is_locked = (j == QgC && f.t <= Qdl);Qac Qav hard_block = (d <= 675.0 && (cos_g > 0.34 || (cos_g > 0.15 && cos_a > 0.42)));Qac Qav active_hold = (is_locked && d <= 715.0 && cos_g > 0.25 && perp_g < 615.0);Qac Qav imminent_hit = (d <= 840.0 && proj_g > 160.0 && perp_g < 595.0 &&
closing > 45.0 && (!QbX || gd > proj_g - 60.0));if (!hard_block && !active_hold && !imminent_hit) Qan;Qaa sc = d - (is_locked ? 120.0 : 0.0);if (sc < Qdf) {Qdf = sc;blk = j;}}if (blk < 0) {if (f.t > Qdl) QhB();
QaS QaK = std::max(0, QaK - 1);Qab Qae;}Qac Body& op = f.p[blk];Qac Body& oth = f.p[blk == 2 ? 3 : 2];Qac Qaa ox = op.x - me.x;Qac Qaa oy = op.y - me.y;Qac Qaa d = std::max(1.0, std::Qaq(ox, oy));Qac Qaa ex = ox / d;
Qac Qaa ey = oy / d;Qac Qav Qhj = (blk == QgC && QbW != 0 && f.t <= Qdl);Qac Qaa prog_v = me.vx * ux + me.vy * uy;if (Qhj && d <= 645.0 && prog_v < 70.0) {++QaK;} QaS if (!Qhj) {QaK = (d <= 645.0 && prog_v < 70.0) ? 1 : 0;
} QaS {QaK = std::max(0, QaK - 1);}Qaa Qgh[2]{};Qaa QfK[2]{};Qac int sides[2] = {-1, 1};for (int idx = 0; idx < 2; ++idx) {Qac int s = sides[idx];Qac Qaa tx = -s * ey;Qac Qaa ty = s * ex;Qac Qaa op_px = op.x + 1.5 * op.vx;
Qac Qaa op_py = op.y + 1.5 * op.vy;Qac Qaa wp_x = op_px + 710.0 * tx;Qac Qaa wp_y = op_py + 710.0 * ty;Qac Qaa mid_x = me.x + 480.0 * tx;Qac Qaa mid_y = me.y + 480.0 * ty;Qac Qaa wc = std::min(QeO(wp_x, wp_y), QeO(mid_x, mid_y));
QfK[idx] = wc;Qac Qaa align = ux * tx + uy * ty;Qac Qaa rel_vt = (me.vx - op.vx) * tx + (me.vy - op.vy) * ty;Qac Qaa d_oth = std::Qaq(wp_x - oth.x, wp_y - oth.y);Qaa sc = 700.0 * align + 1.4 * rel_vt;if (wc < 140.0) sc -= (140.0 - wc) * 6.0;
if (wc < -20.0) sc -= 2200.0;if (d_oth < 800.0) sc -= (800.0 - d_oth) * 1.3;Qgh[idx] = sc;}int Qhk = 0;if (Qhj) {Qhk = QbW;Qac int cur_i = (QbW == 1) ? 1 : 0;Qac int opp_i = 1 - cur_i;if (QfK[cur_i] < 15.0 && QfK[opp_i] > 220.0 && f.t >= Qhi) {
Qhk = -QbW;Qhi = f.t + 10;QaK = 0;} QaS if (QaK >= 9 && QfK[opp_i] > 200.0 && f.t >= Qhi) {Qac Qaa cur_tx = -QbW * ey;Qac Qaa cur_ty = QbW * ex;Qac Qaa op_follow = op.vx * cur_tx + op.vy * cur_ty;
if (op_follow > 55.0) {Qhk = -QbW;Qhi = f.t + 14;QaK = 0;}}} QaS {Qhk = (Qgh[1] >= Qgh[0]) ? 1 : -1;}QbW = Qhk;QgC = blk;Qdl = f.t + 10;Qac Qaa tx = -Qhk * ey;Qac Qaa ty = Qhk * ex;
Qad Qaa R_SAFE = 685.0;Qaa c_rad = 0.0, c_tan = 1.0;if (d > R_SAFE) {c_tan = std::QaG(R_SAFE / d, 0.0, 1.0);c_rad = std::sqrt(std::max(0.0, 1.0 - c_tan * c_tan));} QaS if (d <= 612.0) {c_rad = -0.08;c_tan = 0.9968;}Qac Qaa esc_x = c_rad * ex + c_tan * tx;
Qac Qaa esc_y = c_rad * ey + c_tan * ty;Qac Qaa des_vx = 390.0 * esc_x;Qac Qaa des_vy = 390.0 * esc_y;Qac Qaa ax = des_vx - me.vx;Qac Qaa ay = des_vy - me.vy;Qac Qaa am = std::Qaq(ax, ay);Qac Qaa gain = (am > 1e-6) ? (2100.0 / am) : 0.0;
p.tx = me.x + 4.0 * me.vx + ax * gain;p.ty = me.y + 4.0 * me.vy + ay * gain;Qab QaO;}};Qaj RestartCover {int QaU=-100, QcG=-100, Qdh=-100;Qav QfL=Qae;Qaa Qfj=0, Qfk=0, accel_x=0, accel_y=0;Qav QcF(Qac QaB& f,QdK& p) {
Qac Qai& QbE=f.p[2];Qac Qai& me=f.p[0];Qac Qai& QaQ=f.p[f.idx];if(f.bx==6000. && !f.bvx && !f.bvy && f.p[f.idx^1].x==2000. &&
(QaQ.x==4500. || QaQ.x==5500.)) {QaU=QaQ.x==4500.?f.t:-100;QfL=Qae;QcG=Qdh=-100;Qfj=Qfk=accel_x=accel_y=0.;}Qac int age=f.t-QaU;if(age<1 || age>39)Qab Qae;accel_x=.58*accel_x+.42*std::QaG(QbE.vx/.90-Qfj,-40.,40.);
accel_y=.58*accel_y+.42*std::QaG(QbE.vy/.90-Qfk,-40.,40.);Qfj=QbE.vx;Qfk=QbE.vy;if(age<=4 && QbE.cd==5 && f.bvx>140 && f.bvx<355 && std::abs(f.bvy)>630.) {QcG=f.t;QfL=QaO;}if(!QfL)Qab Qae;
if(f.p[3].cd==5 && Qdh<QcG)Qdh=f.t;if((Qdh>=QcG && QbE.cd==5) || f.t-QcG>27 || f.bx<550.) {QfL=Qae;Qab Qae;}if(!me.cd && std::Qaq(f.bx-me.x,f.by-me.y)<=500.) {QfL=Qae;if(!p.kx && !p.ky){p.kx=775;p.ky=f.by<4000.?125:-125;}
Qab QaO;}Qao::QhA Qah;Qao::QaD(f,int(f.bvx),int(f.bvy),Qah);Qac Qai Qcg=Qao::QaN(f);int dt=Qao::Qbl(Qah,Qcg[0],me.cd);if(Qdh>=QcG && dt<int(Qah.QdN()) && dt<=Qao::Qbl(Qah,Qcg[2],QbE.cd)+1) {
p.tx=Qah[dt].x-(Qao::geo.Qbz[dt]-4.)*me.vx;p.ty=Qah[dt].y-(Qao::geo.Qbz[dt]-4.)*me.vy;} QaS if(f.idx==0) {int QhG=std::QaG(14-(f.t-QcG),3,8);Qaa x=QbE.x,y=QbE.y,vx=QbE.vx,vy=QbE.vy;for(int i=0;i<QhG;++i){vx=.9*(vx+accel_x);vy=.9*(vy+accel_y);
x+=vx;y+=vy;}x=std::QaG(x,450.,11000.);y=std::QaG(y,450.,7550.);Qaa dx=f.bx-x,dy=f.by-y,n=std::max(1.,std::Qaq(dx,dy));p.tx=x+350.*dx/n-(Qao::geo.Qbz[QhG]-4.)*me.vx;p.ty=y+350.*dy/n-(Qao::geo.Qbz[QhG]-4.)*me.vy;} QaS {Qaa y=std::QaG(QbE.y+3.5*QbE.vy,400.,7600.);
Qaa x=std::QaG(QbE.x+3.5*QbE.vx,1000.,11000.);p.tx=std::QaG(.16*x,650.,1520.);p.ty=4000.+(y-4000.)*p.tx/x;}p.kx=p.ky=0;Qab QaO;}};Qaj OpeningChoice {int QcD=-1000, prior_total=-1, prior_opp=0, misses=0, QaZ=1, QbD=0, bank_losses=0;
Qav QfM=Qae, QdA=Qae;int QeP=-1000, Qdz=0, Qek=0;Qas Qav QgI(Qac QaB& f,Qac Body& b){Qab !b.cd && std::Qaq(f.bx-b.x,f.by-b.y)<=500.;}Qas int QfH(Qac std::vector<QaC::BallPt>& Qah,Qac Body& b){
for(int t=1;t<int(Qah.QdN());++t){if(t<b.cd)Qan;Qaa dx=Qah[t].x-b.x-Qao::geo.Qbz[t]*b.vx,dy=Qah[t].y-b.y-Qao::geo.Qbz[t]*b.vy;Qaa r=425.+.95*Qao::geo.QdD[t];if(dx*dx+dy*dy<r*r)Qab t;}Qab Qao::Qbr+1;}Qas Qdq receive(Qac QaB& f,QdK& p,int vx,int vy){
Qao::QhA Qah;Qao::QaD(f,vx,vy,Qah);int t=std::min(QfH(Qah,f.p[0]),int(Qah.QdN())-1);p.tx=Qah[t].x-(Qao::geo.Qbz[t]-4.)*f.p[0].vx;p.ty=Qah[t].y-(Qao::geo.Qbz[t]-4.)*f.p[0].vy;}Qas std::Qar<int,2> QhD(Qac QaB& f){
Qac Body& rear=f.p[1^f.idx];Qao::QhA Qah;Qaa QaM=-1e20;std::Qar<int,2> move{};for(int vx : {-225,-255,-285,-315,-345}) for(int QaZ : {-1,1}){int vy=QaZ*int(std::sqrt(798.*798.-vx*vx));Qao::QaD(f,vx,vy,Qah);int t=QfH(Qah,rear);
if(t>20)Qan;Qaa Qaw=-125.*t+.18*Qah[t].x-.05*std::abs(Qah[t].y-4000.);for(int i=2;i<4;++i)Qaw+=.07*std::min(4300.,std::Qaq(Qah[t].x-f.p[i].x,Qah[t].y-f.p[i].y));if(Qaw>QaM){QaM=Qaw;move={vx,vy};}}Qab move;}Qav QcF(Qac QaB& f,QdK& p){
if(f.t==QeP+1){++Qdz;if(f.bvx>120 && f.bvx<480 && std::abs(f.bvy)>600)++Qek;}Qai& QaQ=f.p[f.idx];Qai& rear=f.p[f.idx^1];Qav QaU=f.bx==6000&&!f.bvx&&!f.bvy&&(QaQ.x==5500||QaQ.x==4500)&&!QaQ.vx&&!QaQ.vy;
if(QaU && prior_total!=f.my+f.opp){Qav own=QaQ.x==5500;if(!own)QeP=f.t;if(own && f.opp>prior_opp && QfM){++misses;if(QdA)++bank_losses;}prior_total=f.my+f.opp;prior_opp=f.opp;QfM=own;QdA=Qae;QbD=0;
Qav request=misses>0 && !bank_losses && f.my<=f.opp && f.Qgr>34 && Qek && 3*Qek>=2*Qdz;if(own && request){Qai k=QhD(f);if(!k[0])Qab Qae;QdA=QaO;QcD=f.t;QbD=1;QaZ=k[1]>0?1:-1;p.kx=p.ky=0;if(!f.idx){p.kx=k[0];p.ky=k[1];p.tx=12000.;p.ty=4000.-QaZ*900.;}
QaS receive(f,p,k[0],k[1]);Qab QaO;}}if(!QbD)Qab Qae;int age=f.t-QcD;if(age>32||f.p[2].cd||f.p[3].cd){QbD=0;Qab Qae;}if(QbD==1 && age>1 && rear.cd)QbD=2;if(QbD==2 && (age>7 && QaQ.cd)){QbD=0;Qab Qae;}if(QbD==2 && (f.idx||QgI(f,QaQ))){QbD=0;Qab Qae;}
p.kx=p.ky=0;if(QbD==1){if(f.idx){receive(f,p,int(f.bvx),int(f.bvy));if(QgI(f,rear)){Qai QdO=LateLayoff::delivery(f,-QaZ);if(!QdO[0]&&!QdO[1]){Qai q=plan(f);p.kx=q.kx;p.ky=q.ky;}QaS{p.kx=QdO[0];p.ky=QdO[1];}}}QaS{p.tx=12000.;p.ty=4000.-QaZ*900.;}
} QaS receive(f,p,int(f.bvx),int(f.bvy));Qab QaO;}};Qaj EndlineFinish {int QhE=0,QdB=-1;Qaa anchor_x=0.,anchor_y=0.;Qas Qaa outcome(Qac QaB& f,int Qhz,int kx,int ky,Qav QfN) {QaC::QhH g;g.bx=f.bx;g.by=f.by;g.bvx=f.bvx;g.bvy=f.bvy;
for(int i=0;i<4;++i){Qac Qai& b=f.p[i<2?(f.idx^i):i];g.px[i]=b.x;g.py[i]=b.y;g.pvx[i]=b.vx;g.pvy[i]=b.vy;g.cd[i]=b.cd;}Qaa QaM=-1e9;for(int t=0;t<16;++t){QaC::Qgm a[4]{};if(!t){a[Qhz].kx=kx;a[Qhz].ky=ky;}if(QfN){for(int i=2;i<4;++i){
Qaa dx=g.bx-g.px[i],dy=g.by-g.py[i];Qaa n=std::max(1.,std::Qaq(dx,dy));a[i].ax=int(-40.*dx/n);a[i].ay=int(40.*dy/n);if(!g.cd[i] && n<=500.){a[i].kx=760;a[i].ky=(4000-g.by)/9;}}}int Qcq=g.QfT(a);if(Qcq>=0)Qab Qcq==0?20000.-110.*t:-20000.;
if(t>=2){Qaa mouth=std::Qaq(12000.-g.bx,std::max(0.,std::abs(g.by-4000.)-760.));Qaa QbZ=std::min(std::Qaq(g.bx-g.px[2],g.by-g.py[2]),
std::Qaq(g.bx-g.px[3],g.by-g.py[3]));Qaa Qaw=-mouth+.22*std::min(1800.,QbZ)-35.*t;if(QfN && QbZ<500.)Qaw-=500.;QaM=std::max(QaM,Qaw);}}Qab QaM;}Qav QcF(Qac QaB& f,QdK& p){if(!f.t || f.my>=f.opp || f.bx<10350.){QhE=0;QdB=-1;Qab Qae;}
Qai QcV=[&](int i){Qab std::Qaq(f.bx-f.p[i].x,f.by-f.p[i].y);};Qaa Qbn=std::min(f.by,8000.-f.by);Qaa Qgt=std::min({11850.-f.bx,Qbn-150.,(11000.-f.bx+Qbn)*.7071-150.});if(Qbn<1000. && f.p[2].x>11400. && f.p[3].x>11400. && Qgt<210. &&
QcV(0)<820. && QcV(1)<820. && std::Qaq(f.bvx,f.bvy)<170.){if(!QhE || std::Qaq(f.bx-anchor_x,f.by-anchor_y)>350.){anchor_x=f.bx;anchor_y=f.by;QhE=0;}if(++QhE>=80 && f.Qgr<330)QdB=f.t+10;}QaS QhE=0;if(f.t>QdB || Qgt>520. || std::Qaq(f.bvx,f.bvy)>260.)Qab Qae;
Qac Qai& QaQ=f.p[f.idx];Qac Qai& back=f.p[f.idx^1];Qaa d0=QcV(f.idx),d1=QcV(f.idx^1);Qav front_can=!QaQ.cd && d0<=500.,back_can=!back.cd && d1<=500.;int Qhz=(front_can!=back_can)?int(back_can):int(d1<d0);Qav high=f.by>4000.;
if(f.idx!=Qhz){p.tx=10600.;p.ty=high?4320.:3680.;p.kx=p.ky=0;Qab QaO;}p.tx=f.bx;p.ty=f.by;if(!(front_can||back_can)){p.kx=p.ky=0;Qab QaO;}Qaa QaM=-1e30;int Qco=high?-1:1;for(int Qgu=10;Qgu<=174;Qgu+=6){Qaa theta=Qgu*.0174532925199433;
int kx=int(795.*std::cos(theta)),ky=Qco*int(795.*std::sin(theta));Qaa a=outcome(f,Qhz,kx,ky,Qae),b=outcome(f,Qhz,kx,ky,QaO);Qaa Qaw=.70*std::min(a,b)+.30*std::max(a,b);if(Qaw>QaM){QaM=Qaw;p.kx=kx;p.ky=ky;}}Qab QaO;
}};Qaj MatchPlayer {ScreenEscape v6_screen{};RestartCover v6_cover{};OpeningChoice v6_opening{};EndlineFinish v6_finish{};MotorMatchStyle motor_style{};ShortReturnDefense short_return{};QeI delayed_return{};FlankDefense flank{};
FlankSupport flank_support{};LateLayoff late_layoff{};MovingRailDefense moving_rail{};PinRelease pin_release{};OpenHistory Qhl{};SlowRestartCounter lane_press{};OwnRestartEvidence QdC{};TeamRadio radio{};RailDefense rail{};RailPossession possession{};
RestartDefense QgD{};LeagueCounter bank_defense{};Qav Qbq=Qae, seen_rail=Qae, seen_bank=Qae;Qav QeQ=Qae;int QcR=0;QaE motor{};AttackingExpert Qdm{};CarryExpert classic{};PerimeterExpert wing{};
PressureResponse QfN{};QaB QaH{},QcG{};QcN utility{},QgE{};int QbY=2,QcE=0,QbK=0;Qav QbL=Qae,Qct=Qae;int choice() Qac {Qai scores=utility;for(int i=0;i<4;++i)scores[i]+=QgE[i];
scores[2]+=.13;Qab int(std::max_element(scores.begin(),scores.end())-scores.begin());}QaC::Qgm act(Qac QaB& f) {Qdr::QdE=motor_style.choose(f);if(!f.t){(Qdq)Qag::tab();motor.QhB();Qdm={};classic={};wing={};QfN={};
QaH=f;Qct=f.p[f.idx].x==5500;QcE=QbK=0;QgE={};utility={};QbL=Qae;QbY=2;}if(f.t==1)QcG=f;if(f.t==QaR){Qai x=kickoff_style(QaH,QcG,f);utility=QcO(x);if(x[0]>0)x[6]=x[7]=x[32]=x[33]=0.;
Qgs QaW incumbent_weights;Qai h=QeB::Qhr<52,40>(x,w0,s0,w1,s1,QaO);Qai mid=QeB::Qhr<40,20>(h,w2,s2,w3,s3,QaO);QeQ=QeB::Qhr<20,1>(mid,w4,s4,w5,s5,Qae)[0]>0;}Qav adapt=f.t>=QaR && (!QeQ || rail.sustained || rail.QdI);
Qac Qai& QaQ=f.p[f.idx];Qav QeF=f.bx==6000&&!f.bvx&&!f.bvy&&QaQ.x==5500&&QaQ.y==f.by&&f.p[f.idx^1].x==2000;Qav Qbt=f.my!=QcE||f.opp!=QbK;if(!f.t)Qhl={};if(Qbt)Qhl.Qhu(f,QcE);QdC.observe(f,QeF,Qbt,QbK);
QgD.update(f);if(!f.t || Qbt){QcR=f.t;Qbq=adapt && QeF && f.my+1>=f.opp && (seen_rail || (seen_bank && f.my+f.opp>=4));}if(QgD.QeE && f.t==QgD.QcD+1 && f.bvx>110. && std::abs(f.bvy)>535.)seen_bank=QaO;
if(Qbt){if(QbL)QgE[QbY]=std::QaG(.7*QgE[QbY]+.26*((f.my-QcE)-(f.opp-QbK)),-.65,.5);QbL=Qae;}Qac Qav broken=QfN.update(f,1);Qav QcS=f.t==QaR;if(QcS||(Qbt&&QeF)){
QbY=choice();QbL=(QcS?Qct:QeF) && QbY!=2 && f.my+1>=f.opp;if(QbL && !Qhl.retry(QbY) && !QdC.QcP){QbY=2;QbL=Qae;}if(QbL && (QbY==1 || QbY==3)){Qhl.Qdj=QbY;Qhl.QcD=QcR;}
wing={};}if(adapt && QcS && Qct && QbY==2 && f.bx==6000. && !f.bvx && !f.bvy){Qaa rx=QcG.p[2].x-QaH.p[2].x, ry=std::abs(QcG.p[2].y-QaH.p[2].y);if(rx>=5. && rx<=13. && ry>=34.){Qbq=QaO;QcR=f.t;}
}if(!QdC.allow())Qbq=Qae;QcE=f.my;QbK=f.opp;QdK p{};if(f.t<QaR || QbL)p=plan(f);Qav Qcb=Qae;if(f.t<QaR){if(!broken)classic.QdS(f,p);Qcb=QaO;} QaS if(QbL && QbY==0){
if(broken)QbL=Qae;QaS {classic.QdS(f,p);Qcb=QaO;}} QaS if(QbL){wing.Qeq=QbY==1?1:-1;wing.QgL=QbY==1?24:75;if(QcS&&Qct&&f.bx==QaH.bx&&f.by==QaH.by){Qai Qca=QaH;Qca.t=f.t;Qca.Qgr=f.Qgr;
Qcb=wing.board(Qca,p,0);} QaS Qcb=wing.board(f,p,0);if(!Qcb && f.t>QaR+35 && f.bx<4500 && std::min(f.by,8000.-f.by)>700)QbL=Qae;}Qav pressing=rail.observe(f) && adapt;if(rail.lost_ball)Qbq=Qae;
if(rail.Qhy>=8)seen_rail=QaO;Qav Qhm=Qae;if(Qbq && !pressing){Qdm.Qbh.QcJ=motor;Qdm.Qbh.QeM=f.t-1;Qhm=possession.QdS(f,p,Qdm.Qbh,f.t==QcR);if(Qhm)QdC.Qhg=QaO;
if(!Qhm)Qbq=Qae;}Qav Qba=Qae;if(pressing){Qdm.Qbh.QcJ=motor;Qdm.Qbh.QeM=f.t-1;rail.challenge(f,p,radio,Qdm.Qbh);} QaS if(!Qhm && !Qcb){Qdm.Qbh.QcJ=motor;Qdm.Qbh.QeM=f.t-1;
Qdm.QdS(f,p);Qdm.Qbh.QcJ=motor;Qdm.Qbh.QeM=f.t-1;Qba=adapt && QgD.QfH(f,p,Qdm.Qbh);}QdK cover=p;Qav QhD=bank_defense.QcF(f,cover) && adapt;if(QhD)p=cover;Qav slow=lane_press.QcF(f,p);
Qav used_short_return=short_return.QcF(f,p);Qav used_delayed_return=delayed_return.QcF(f,p);Qav used_flank=flank.QcF(f,p);Qav used_flank_support=flank_support.QcF(f,p);Qav used_late_layoff=late_layoff.QhC(f,p);Qav used_moving_rail=moving_rail.QcF(f,p);
Qav used_pin_release=pin_release.QcF(f,p);Qav used_v6_screen=v6_screen.QcF(f,p);Qav used_v6_cover=v6_cover.QcF(f,p);Qav used_v6_opening=v6_opening.QcF(f,p);Qav used_v6_finish=v6_finish.QcF(f,p);radio.Qhu(f,p,used_v6_finish?23:used_v6_opening?21:used_v6_cover?22:used_v6_screen?20:used_pin_release?15:used_moving_rail?17:used_late_layoff?13:used_flank_support?16:used_flank?12:used_delayed_return?10:used_short_return?9:slow?8:QhD?7:Qhm?5:pressing?4:Qba?6:Qcb?QbY:2);
std::Qar<Qat,QaE::QdR> z{};motor.QfT(QbA(f,p),z);Qai move=Qds(z,Qae);Qab {move[0],move[1],p.kx,p.ky,p.msg};}};
#include <iostream>
#include <sstream>
#include <string>
int main() {std::ios::sync_with_stdio(Qae);std::cin.tie(nullptr);std::string header;for (int line = 0; line < 7; ++line)
if (!std::getline(std::cin, header)) Qab 0;int Qdp;if (!(std::istringstream(header) >> Qdp) || Qdp < 0 || Qdp > 1) Qab 1;MatchPlayer player{};QaC::Obs o{};o.idx = Qdp;while (std::cin >> o.t >> o.Qgr >> o.my_score >> o.opp_score >> o.mate_msg
>> o.bx >> o.by >> o.bvx >> o.bvy) {for (Qai& p : o.pl)
if (!(std::cin >> p.x >> p.y >> p.vx >> p.vy >> p.cd)) Qab 1;Qac Qai a = player.act(to_frame(o));std::cout << a.ax << ' ' << a.ay << ' ' << a.kx << ' ' << a.ky << ' ' << a.msg << '\n' << std::flush;}Qab 0;}
