// FlyWire Consortium, Dorkenwald et al. & Schlegel et al., FAFB v783 connectome (https://flywire.ai/guidelines; https://doi.org/10.1038/s41586-024-07558-y; https://doi.org/10.1038/s41586-024-07686-5), CC BY-NC 4.0 (https://creativecommons.org/licenses/by-nc/4.0/); Eon Systems snapshot https://github.com/eonsystemspbc/fly-brain/tree/72b04ce1436cd2a6d864bfac7d278e3a168a6d4a; adapted into a weighted 512-neuron, 12,824-edge subgraph and football motor controller.
/* MIT License Copyright (c) 2026 meow-ai-arena contributors Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions: The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software. THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE. */
#define Qaa double
#define Qab return
#define Qac const
#define Qad constexpr
#define Qae shooter
#define Qaf false
#define Qag attacking_expert_ns
#define Qah clampd
#define Qai vector_kick
#define Qaj path
#define Qak lround
#define Qal auto
#define Qam struct
#define Qan steer_intercept
#define Qao array
#define Qap float
#define Qaq pass_receiver
#define Qar continue
#define Qas field
#define Qat static
#define Qau inline
#define Qav target
#define Qaw value
#define Qax hypot
#define Qay clamp_acc
#define Qaz origin
#define QaA bool
#define QaB MotorCircuit
#define QaC last_accel
#define QaD soccer
#define QaE start
#define QaF HORIZON
#define QaG Frame
#define QaH read_player
#define QaI smooth_chance
#define QaJ trajectory
#define QaK best
#define QaL steer_arrive
#define QaM clamp
#define QaN reach_table
#define QaO FLY_SCOUT_TICKS
#define QaP distance
#define QaQ best_save_margin
#define QaR namespace
#define QaS reach_center
#define QaT threat_pt
#define QaU true
#define QaV anticipated
#define QaW rollout_frames
#define QaX saved_assigned
#define QaY state
#define QaZ PState
#define Qba pass_until
#define Qbb opp_min_t
#define Qbc motor_inv
#define Qbd else
#define Qbe side
#define Qbf ball
#define Qbg kCells
#define Qbh can_kick_now
#define Qbi receiver
#define Qbj ball_walls_and_friction
#define Qbk fallback_guard
#define Qbl use_possession
#define Qbm team_acc
#define Qbn horizon
#define Qbo arrival
#define Qbp score
#define Qbq depth
#define Qbr point
#define Qbs release_core
#define Qbt intercept_route
#define Qbu t_until_shot
#define Qbv tangent
#define Qbw motor_sensors
#define Qbx uint32_t
#define Qby contain_pt
#define Qbz remaining
#define QbA chaser
#define QbB confirmed
#define QbC unsigned
#define QbD has_support_hint
#define QbE carrying
#define QbF acc_des
#define QbG opp_kicker
#define QbH speed
#define QbI MAX_SIM
#define QbJ FlyMotorInverse
#define QbK kick_run
#define QbL strict_unstoppable
#define QbM first_kick_time
#define QbN real_incoming_goal
#define QbO active
#define QbP front
#define QbQ kickoff
#define QbR planned
#define QbS previous
#define QbT clamp_body_pos
#define QbU receiving_time
#define QbV outgoing_route
#define QbW coast
#define QbX margin
#define QbY gather_until
#define QbZ advance_ball
#define Qca us_kicker
#define Qcb cross_threat
#define Qcc secondary
#define Qcd KickoffStyle
#define Qce out_acc
#define Qcf sign
#define Qcg last_tap
#define Qch restart_score
#define Qci last_opp
#define Qcj initial_owner
#define Qck kProjected
#define Qcl opp_travel
#define Qcm along_wall
#define Qcn reach
#define Qco goal
#define Qcp restart
#define Qcq BallI
#define Qcr capped_kick
#define Qcs llround
#define Qct initial
#define Qcu compute_diving_save
#define Qcv find_support_pocket
#define Qcw count
#define Qcx stage
#define Qcy hidden
#define Qcz full_run
#define QcA shadow
#define QcB score_keeper_state
#define QcC recv_immediate_run
#define QcD has_recv_immediate
#define QcE ExpertValues
#define QcF competition_values
#define QcG demonstrated
#define QcH returned
#define QcI restart_time
#define QcJ first_choice
#define QcK Packed14Reader
#define QcL nearest
#define QcM contact
#define QcN solve_opp_kickoff_defense
#define QcO nominal
#define QcP kSynapses
#define QcQ open_play
#define QcR save_tick
#define QcS solve_minimax_goalkeeper
#define QcT add_threat
#define QcU source
#define QcV clear_friendly_shot_lane
#define QcW signed
#define QcX carry_mode
#define QcY kicked
#define QcZ attack
#define Qda cell
#define Qdb static_assert
#define Qdc width
#define Qdd index
#define Qde motor_readout
#define Qdf progress
#define Qdg ball_corner
#define Qdh R_fly
#define Qdi predict
#define Qdj handover
#define Qdk defend_imminent_release
#define Qdl own_restart
#define Qdm DefensePerimeter
#define Qdn dist
#define Qdo rate_finish_path
#define Qdp conservative_def
#define Qdq diagonal_restart
#define Qdr long
#define Qds void
#define Qdt until
#define Qdu shot
#define Qdv radius
#define Qdw kPackedSynapses
#define Qdx synapse
#define Qdy WIDTH
#define Qdz adjust
#define QdA advance
#define QdB StaticTables
#define QdC Intercept
#define QdD Choice
#define QdE receiving_point
#define QdF owner
#define QdG min_clear
#define QdH finish_value
#define QdI continuation
#define QdJ out_rec
#define QdK carrier
#define QdL last_primary
#define QdM worst_danger
#define QdN best_loss
#define QdO cand_accs
#define QdP rel_blend
#define QdQ started
#define QdR last_my
#define QdS restart_y
#define QdT char16_t
#define QdU try_kick
#define QdV unit
#define QdW prediction
#define QdX rebuilding
#define QdY sideline
#define QdZ target_x
#define Qea check_at
#define Qeb Recovery
#define Qec try_shot
#define Qed alt_rating
#define Qee opp_mate
#define Qef is_kickoff
#define Qeg support_pt
#define Qeh accepted
#define Qei specialist
#define Qej WallMotion
#define Qek lane_until
#define Qel enemy_owns
#define Qem tracking
#define Qen own_kick
#define Qeo compute_player_drift
#define Qep worst
#define Qeq DelayedReturnDefense
#define Qer Plan
#define Qes size
#define Qet offset
#define Qeu unsigned_drive
#define Qev corner
#define Qew exposure_ratio
#define Qex keep_incumbent
#define Qey current
#define Qez drive
#define QeA close_steps
#define QeB striker
#define QeC Kick
#define QeD delta
#define QeE moved
#define QeF Offer
#define QeG protect
#define QeH field_value
#define QeI rate_finish
#define QeJ min_raw
#define QeK mate_id
#define QeL ratings
#define QeM last_save_t
#define QeN last_in
#define QeO best_pt
#define QeP shooter_run
#define QeQ route
#define QeR kick
#define QeS params
#define QeT first
#define QeU available
#define QeV instance
#define QeW motor_weights
#define QeX post_pass
#define QeY power
#define QeZ breakups
#define Qfa gather_y
#define Qfb glide
#define Qfc lane
#define Qfd deadline
#define Qfe rebuild_reach
#define Qff enemy_gap
#define Qfg time_cost
#define Qfh forecast_step
#define Qfi add_offer
#define Qfj best_acc
#define Qfk try_pt
#define Qfl best_dir_loss
#define Qfm opp_lead
#define Qfn save_prim
#define Qfo observed_move
#define Qfp gathering
#define Qfq returning
#define Qfr base
#define Qfs ReachTable
#define Qft scale
#define Qfu projection
#define Qfv order
#define Qfw along
#define Qfx targets
#define Qfy own_travel
#define Qfz kick_value
#define QfA flowing
#define QfB obs_acc
#define QfC best_worst
#define QfD at_shot
#define QfE centers
#define QfF min_pass_m
#define QfG wall_ticks
#define QfH separation
#define QfI at_post
#define QfJ step
#define QfK pinned
#define QfL our_distance
#define QfM near
#define QfN support_hint
#define QfO Threat
#define QfP best_v
#define QfQ theirs
#define QfR own_restarts
#define QfS using
#define QfT uint16_t
#define QfU full_acc
#define QfV cooldown
#define QfW opponent
#define QfX expected
#define QfY save_sec
#define QfZ lurk_fut
#define Qga restarts
#define Qgb evidence
#define Qgc left
#define Qgd result
#define Qge graph
#define Qgf projected
#define Qgg enemy
#define Qgh atan2
#define Qgi rail_push
#define Qgj wall_side
#define Qgk toucher
#define Qgl flight_sq
#define Qgm last_t
#define Qgn Route
#define Qgo best_lane
#define Qgp rem_after
#define Qgq Action
#define Qgr options
#define Qgs offers
#define Qgt g_ball
#define Qgu shortlist
#define Qgv pass_dest
#define Qgw shot_lane
#define Qgx base_risk
#define Qgy test_a
#define Qgz t_arr
#define QgA opp_gk
#define QgB team_kick
#define QgC my_acc
#define QgD second
#define QgE nominated
#define QgF normal
#define QgG attempted
#define QgH launch
#define QgI opening
#define QgJ holding
#define QgK wall
#define QgL mate
#define QgM break
#define QgN moves
#define QgO drift
#define QgP layer
#define QgQ wanted
#define QgR before
#define QgS finish
#define QgT center
#define QgU us_who
#define QgV pick
#define QgW paired
#define QgX apply
#define QgY slot
#define QgZ tick
#define Qha feat
#define Qhb Game
#define Qhc bank
template<QbC N> Qam FwTable{
QdT cells[N+1]{};
Qad operator Qac QdT*()Qac{Qab cells;}
};
template<QbC N,QbC K> Qad FwTable<N> fwDecode(Qac char32_t* p,Qac QdT* dict){
FwTable<N> out{};QbC Qdr Qdr buf=0;QbC bits=0;
Qal read=[&](QbC n){if(bits<n){QbC c=*p++-65536;buf=(buf<<19)|((c>>16)*65534+(c&65535));bits+=19;}
bits-=n;Qab QbC(buf>>bits)&((1u<<n)-1);};
for(QbC i=0;i<N;++i){if(K && read(1))out.cells[i]=dict[read(K)];Qbd out.cells[i]=QdT(19968+read(14));}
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
Qam Body { Qaa x,y,vx,vy; int cd; };Qam QaG { int idx,t,Qgc,my,opp,msg; Qaa bx,by,bvx,bvy; std::Qao<Body,4> p; };Qam Qer { Qaa tx,ty; int kx,ky,msg; };QaR Qas {Qad int Qbn=48;Qam Parameters {Qaa keeper_fraction=0.21, keeper_offset=-100, shooting_bias=-0.98, possession_value=4000, Qcn=430;
};
#ifndef FLY_FIELD_PARAMETERS
#define FLY_FIELD_PARAMETERS {}
#endif
Qau Qac Parameters QeS FLY_FIELD_PARAMETERS;Qam Geometry {QaD::Config cfg{};std::Qao<Qaa,Qbn+1> QbW{},Qdv{};Geometry() {Qaa residual=1, QbH=0;for (int t=1;t<=Qbn;++t) {QbW[t]=QbW[t-1]+residual;residual*=0.9;
QbH=0.9*QbH+39.3;Qdv[t]=Qdv[t-1]+QbH;}}};Qau Qac Geometry geo{};Qam Reach { Qaa x,y,r2; };QfS Qfs=std::Qao<std::Qao<Reach,Qbn+1>,4>;Qau Qfs QaN(Qac QaG& f) {Qfs tab{};for (int i=0;i<4;++i) for (int t=0;t<=Qbn;++t) {
Qac Qal& p=f.p[i];Qaa r=QeS.Qcn+geo.Qdv[t];tab[i][t]={p.x+p.vx*geo.QbW[t],p.y+p.vy*geo.QbW[t],r*r};}Qab tab;}QfS Path=std::vector<QaD::BallPt>;Qau int Qbo(Qac Path& Qaj, Qac std::Qao<Reach,Qbn+1>& Qcn, int earliest) {
for (int t=earliest;t<int(Qaj.Qes());++t) {Qac Qaa dx=Qcn[t].x-Qaj[t].x, dy=Qcn[t].y-Qaj[t].y;if (dx*dx+dy*dy<=Qcn[t].r2) Qab t;}Qab Qbn+1;}Qau int QaJ(Qac QaG& f,int vx,int vy,Path& Qaj) {Qac int Qco=QaD::predict_ball(geo.cfg, int(f.bx), int(f.by),vx,vy,Qbn,Qaj);
if (!Qco && Qaj.Qes()<Qbn) Qaj.resize(Qbn, Qaj.back());Qaj.insert(Qaj.begin(),{int(f.bx),int(f.by),vx,vy});Qab Qco;}Qam Option { Qaa Qaw=-1e10; int kx=0,ky=0; };Qau Option QeR(Qac QaG& f,Qac Qfs& tab) {
Option QaK;Qac Qal& me=f.p[0];if (me.cd || std::Qax(f.bx-me.x,f.by-me.y)>500) Qab QaK;Path Qaj;Qaj.reserve(Qbn+1);Qal QdU=[&](Qaa dx,Qaa dy,Qaa QbH) {Qac Qaa norm=std::Qax(dx,dy);if(norm<1.e-8) Qab;
Qac int kx=int(std::Qak(QbH*dx/norm)), ky=int(std::Qak(QbH*dy/norm));Qac int Qco=QaJ(f,kx,ky,Qaj);Qac int end=int(Qaj.Qes())-1;Qac int a=Qbo(Qaj,tab[0],6), b=Qbo(Qaj,tab[1],std::max(1,f.p[1].cd));Qac int us=std::min(a,b);
Qac int them=std::min(Qbo(Qaj,tab[2],1),Qbo(Qaj,tab[3],1));Qac int QeT=std::min({us,them,end});Qac Qal& q=Qaj[QeT];Qac Qaa QbX=std::QaM(Qaa(them-us),-12.,12.);Qaa Qaw=q.x*0.85-0.16*std::abs(q.y-4000)+QbX*280.-QeT*8.;
if (us<them) Qaw+=QeS.possession_value; Qbd if (them<us) Qaw-=6200;if (Qco>0) {Qac Qaa tmargin=std::QaM(Qaa(them-end),-20.,10.);Qac Qaa chance=1./(1.+std::exp(-(tmargin+QeS.shooting_bias)*0.83));Qaw=chance*(56000-end*85)+(1.-chance)*Qaw;
} Qbd if (Qco<0 && us>=end-1) {Qaw-=65000;}for (Qac Qal& p:f.p) {Qaa d=std::Qax(f.bx+kx-p.x-p.vx,f.by+ky-p.y-p.vy);if(d<447) Qaw-=(447-d)*34.;}if(Qaw>QaK.Qaw) QaK={Qaw,kx,ky};};for(int y=3020;y<=4980;y+=140) {Qac Qaa dx=12075.-f.bx;
QdU(dx,y-f.by,800);QdU(dx,150-f.by-(y-150)/0.8,800);QdU(dx,7850-f.by+(7850-y)/0.8,800);}for(int j=0;j<60;++j) {Qad Qaa tau=6.283185307179586;Qac Qaa dx=std::cos(tau*j/60),dy=std::sin(tau*j/60);QdU(dx,dy,800);
QdU(dx,dy,480);QdU(dx,dy,285);}Qab QaK;}}Qau std::Qao<int,2> teacher_move(Qac QaG& f,Qac Qer& p) {Qac Qal& me=f.p[0];Qaa dx=p.tx-me.x-4*me.vx,dy=p.ty-me.y-4*me.vy;Qaa Qft=40./std::max(150.,std::Qax(dx,dy));
Qab {int(std::Qak(dx*Qft)),int(std::Qak(dy*Qft))};}Qau Qer plan(Qac QaG& f) {QfS QaR Qas;Qac Qal tab=QaN(f);Qac Qal Qdu=QeR(f,tab);Path Qaj;QaJ(f, (Qdu.kx||Qdu.ky)?Qdu.kx:int(f.bvx), (Qdu.kx||Qdu.ky)?Qdu.ky:int(f.bvy),Qaj);
Qac Qal& me=f.p[0];Qac int t0=Qbo(Qaj,tab[0],(Qdu.kx||Qdu.ky)?6:me.cd);Qac int t1=Qbo(Qaj,tab[1],f.p[1].cd);int k=std::QaM(t0,1,int(Qaj.Qes())-1);QaA chase=t0<t1 || (t0==t1 && (std::Qax(me.x-f.bx,me.y-f.by)
+ (f.idx==1 ? .01:0) < std::Qax(f.p[1].x-f.bx,f.p[1].y-f.by) + (f.idx==0 ? .01:0)));Qaa x,y;if (chase) {Qac Qal& q=Qaj[k];x=q.x-(geo.QbW[k]-4)*me.vx;y=q.y-(geo.QbW[k]-4)*me.vy;} Qbd {Qac int their=std::min(Qbo(Qaj,tab[2],f.p[2].cd),Qbo(Qaj,tab[3],f.p[3].cd));
Qac Qal& threat=Qaj[std::min(their,int(Qaj.Qes())-1)];Qac Qaa bx=std::max(350.,Qaa(threat.x));x=std::QaM(QeS.keeper_fraction*bx+QeS.keeper_offset,480.,6800.);y=std::QaM(4000.+(threat.y-4000.)*x/bx,1600.,6400.);}Qab {x,y,Qdu.kx,Qdu.ky,chase?1:0};
}Qau std::Qao<Qap, 16> Qbw(Qac QaG& f, Qac Qer& Qav) {Qac Qal& me = f.p[0];Qaa dx = Qav.tx - me.x, dy = Qav.ty - me.y;Qaa d = std::max(1.0, std::Qax(dx, dy));Qaa rx = dx - 4 * me.vx, ry = dy - 4 * me.vy;
Qaa rd = std::max(50.0, std::Qax(rx, ry));Qal QdV = [](Qaa a) { Qab Qap(std::QaM(a, -1.0, 1.0)); };Qab {QdV(dx/d), QdV(dy/d), QdV(dx/600), QdV(dy/600),
QdV(dx/3500), QdV(dy/3500), QdV(me.vx/360), QdV(me.vy/360),
QdV(rx/rd), QdV(ry/rd), QdV(rx/700), QdV(ry/700),
QdV(d/1300), QdV(d/5500), QdV((dx/d*me.vx + dy/d*me.vy)/360),
QdV((dx/d*me.vy - dy/d*me.vx)/360)};}
#ifndef FLY_INC_
#define FLY_INC_
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
QaR fly {Qau Qad int Qbg = 512;Qau Qad int QcP = 12824;Qau Qad Qap kMvPerSynapse = 0.275f;Qau Qad std::QfT kOutDegree[] = {10, 16, 70, 70, 86, 52, 88, 37, 32, 22, 115, 92, 119, 62, 14, 12,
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
};Qau Qad Qal Qdw=fwDecode<19236,7>(U"𰨴𘜓񐃵𠔆𕰖񇇠𚠨𗳎򆍦𔎀𔋄𘉠𒆋񈋪񣖦𠄆𜁉񯔋𒸁𠀰𒀨𳽔𢮉𞐠񞈨񓜾𰢈񱧌񐸨񑇈񂂬񐀋𕭙񖀈𚲟𱽔𲔅񔸨𘇺𙴙񐉙𒠂𤈈𕨁𱊠𙭘񄈶𘴁񐎴𖁴񊠎𨀂񀕙񽜍𐘁񩰟𐠌񐛚𶀔𧆗򂧎񒧯񁾆𰂸𢸵񰡼𘅗𰈊񇊦𖂑񠆔𗐑򂶶񰐔𓑕𔵘𠩨񸧤𠨊򊨶𐈀񤔖񀀇񈁴񛜋𑒩񈤲𓀯𡖣򄂜𰔷񖁈񌀝񤒊𐚡𹢹𐐫𨑃𑆠𩋕񐰏𷡔򌀦𝠊𸄗𰐊𘤰𠋅񡄔򀈕񫜞𜈄𝉂𛍌𖃔񬌮𜄶𑍋񄃇񊚭񱢒𜓹𿤅񐵠򃁿𐀝𬸊𰆴𱡟𘢠𐙰𙬅𰈉񣓎񝐌𿑢𠆚񄠋񈲶𤡑񏗚񐙢𲀈𝙸񂞮𣙜𜱘𐄜𖮽𐂱򉤓𘈄򀕟񐄉񑟳񗜉𒀨񬄺𔌶񇁜𜒸򀣄𒁟𑇒񎁮𺎄𴙅𞜴񁘇𮐃񣠋𕀪𡼃𑐨񃑆𰗨򋍷𴃖򍁏𚋲𠴄𰛅񙐜𔡇񞐬𽀄𤃋𭒢𐅉񛢱𠑌𒈛򀀒񹰶𲰊𔘄𾄴𤁐񡿎񸄘𑵼񒁸𓢬񀄤񐧯𠃂򀃟񈙇𚚌𙬀񐽋񿁌𔡒񑱿𤁠𢁣񂁐𤤻𧀢𭠦𓀀񀩌𠸞񰡯𮩒𐠐𢩉񰮢񅼡𰡴𛴎𐲗𴘙񐘕񕘸𖢀🃘𺌔𐅀𠨅𠀉𠠇񒔚𑐀򋆀𔝗񡌍𑺀񮖶𕊛𛄄𨰗񦄋𒶠񠦾𔞀񠦴𐁟𡧢𨠢𸙲򁮏𑓺񐣌𰨧𴰣𒠜𘱜񮠊𦰇𔓰񨆍𒰎񠄍񈃍𷸈𓜁񖇈𒄶𥇬񠅆𗱪񜂊𬗆𛮂񀅤񽴎򂯈񳼎񒉆񑈈𕵄𱴋𐀠𓦫񴁙񐞣񽁘𑍻񹀜𥁀򃙮񐠯𻱄𰄴𨵣񐘐𐍌񜠌𧡈𤘢𘂰𖙟𨄄𠈖𯘄𑮂𴎲𑀎𯲕񠂬𡼏𝼂𗯰𔸂񌯐𔎁𥎢𓀥𓕗𒀀񍁌𵤄񐢌𶀊񠰭𖑁𶠥񖍭𼀄𓀇𝒰𶰋񌁶𶰋񥓊𱒩񭂊𘊨񍈇𰌈򈸶𑱹򁲯𱠈𒜉򉖦𔂆񞙍𬀃𬛬𸸆𚁐𘜂𞙲񙸈񚝒񱖪𒅋򅵷𐠅𚋳񨀍𯀚𱾄𰑤𚹪񐢘񝀎𐘈񐩨񬠎񘉬𞪀𡉙𠴢𣠄񆌆𣡔𚹨𠩷𘡐𜀝𑪍򀀐𘁚𣬆𤁠🐀𑖦񅅞𑉤𓁡𰁄񓀞𤮃𖛅񠓔𰔤𭹵񑃓񵹉𑃅񬣋𐰍𑔴򋀱񰭴𪠥񰋽񖠘𧌫𢀪񕾥񆀞𛀛𨔲𘂐񌈎𠲢𖄒񀄈񡛷񀠈𓄨񥝖𐁎𨾂񨩊񲔡񟂉𐪋򋅽𑠖񜼂񈀦𫨎񉭦𒯤򀔷񐘟񰄢𑠄𕡡񚬀𘄄񦵤𸀅𵦽񖼈𓞋񜀶𸀮𸛔𮙢񆀟𡫂񰡵񶐙񘐗񹣰񥠒𝗞񀄨񰕬񑸇񗺒񶶆񧺴񯑃𿰆񴋊򏬋𳿨񆧽򍝤򂛱򅾾񦻷񇹅񂪅𻾁񇖜𱷵򍿺𭟂𐿄𥧝񁿅񺪊񐕧𿴩񝶆򏐈򇷰𠟭򋊷򆲅񷽭񁶣🵾񥷾򁄍񍽆𢛾񕾠񟰄𙻘𑿘򎳝񜐄񙼈񙬄𒐙򇸠񜗇򎳼𢆉񿽲񎶽񿽲񊲥򀣯𶈣񳽇񜩷񿽑񁙤𗵾񐢴𗧻򎝊񹍍򊿇񎋝񻽫񧟷򌐭񞏒񃆄𯟬񖻒񏄕񷁔򎐄𚷝񫟪񗴔񶿛򅅩𡬑񳄽𵍓񧵕򍆱񟬃򃻂𡧳򌕐񐎷򅾜񿡴🺿𤦴񚈄򏷡񱕨򍟳𮹌򉾝񹋉򃢍񑯭𫬡𯰆𳝂񯠄񷿦𾯳򈢺򊵥򁂬𒫯񳾑𞆑𷹙𮰗񧽳򌵏񿴊𵽨𐋺򎨵񃊫򌉡𨇺򎏍𲈙򈿐񎮼񧾜񎭊򇾍񥑆򃱌嬾𷪚񏌯򍒻򎠁𺕉񊿕񹵱𙾟񲺸񳟫򁄻򉋽񯷕񑛀򏤋񒫽񅏽򌅈񉌅򁾄򍘑񻼋𸧝𚟼񎫗𹄁򎌭񣔀򍟱񤘬񺿿񠑳񶾻񱪯񳇋𿼻񪁓𯇼񥏘񱀀򆰷񀪊񉁈򏐆񲲐𴿶񧴵񫠃񷺮𨟶񦠡񛧟񻐥򏥟񚀢񯐄𧞹𒤵𰱩򏨅򄰪񏤭𜇜񏶈𧘠򏐄𵉖񬿭򊌋񈙅񷷥񪑐񷶊񕿵񨨆𑺦񒈃򏠶񖋫򊿢𲹜𑿓񍸃񡿂𣋔𡿁񏦙񻽊򉟰𾢈𶸩𕼟񆚫񐄇񶟧񲹊񏑬񳹢򏉜𼠬򎟰񟡝𿟧𘉴򅟥򁘇򌸭񾥭𩴱񯺽񿜑񏤃񊧸񀯽򏉥𦜩򎦈𷝻򉌸񖉇򇺼򋆵𓸿𪛖𵞀񏓎򈢊򌿱񮨣񡾩񧏴𺳃񕢏򈯍𿬋񪜛񯈁𒡚𲿧򊌈𪥑񳹽𪊕񧶈񅐮񦄄򎰸񔭃򌑌񛅁򉿣񎚋𥾔񎼛𣽁񗘀񞪌񎭸񡾈򇟠𢼁𓝨񡍉𓕯񶰊񏣕򈊘򏁖񌙽򎰁𾅃񿊻񘩨򎯹🪐򈿕򍣮񐭇񶨀񈓥🸐𵶊🫿𙠬𣯾𑈥𠇳򍎆񰄯񷾚򍡯񿼶򏎛𿼨񃨋𷺃𪤵񙀄񏒥񇱳򎊢񧦄򎃤𿐼򉿲񮸺񦿐𭳉𰿦𮗲񤿋񯻚񲾻񭐄򉐭🲔񬠖񮈂𕐖񶐈򇼠򆯵򇈰񬌉񿼩򍄝𯱾񨭗𙓹򍾷񫌙򌔩𦅡򌧍𠫅򌬴񫊅򈾝𣅴𝼿񎟌񡹈񏋵򃑅񎟹񙽙𻟫𿨤񜿟񮧺񘏷񧻃򋢧񿱒񘯧񗴋򀺞񟤃򋽄𙿵򅰜𞅧򈊊𯇙򃿼񝣱򏻌񌿭𘵼񎺗𻴅򍿌𗂐򀾝𿉔򊔭🥇𡤑񏇿򅒸񳿻򉒭𠪡񻿥񮐡񏲄񵗉񫬂򎭇񅤃򊿧𱾤񙴣񇑦򄈌𯟍𦫴񎯻񻏙򆿕򅴹񍋥񟻓򋵅𯯿񊭹񆟽򌭦񛝟򅾾񦼋񫲉𸩽񜎇񢩳񜖄񍵐𴒑򍟳񭩪𹺓񮂵𘳟񏶙𗰨񯘅𦯼񘯷򊺿񮻉񷼵񟉖񗲆񭚂𱇿񍙍񯤅򎲺򌯙򊿂𼊫𱾃񟖂񧂈𯞬𦒴񎰁𐣃𚿵𸶩𔟠𞣩򃟥򄗨񴲻񹘄𕐟񧺝񺹅񯬉񋼽𥧺𣿟𢷾𓳦񆯷򏂍񱕣򉶋򄵁򎎈񦞑򉂉񯓭򇿶򏛎񣹉򀼪񵈊𖶀񵊊𦽱򄄔򌮘񓼈򏹴򋾂򏕮񷽀򌷺𛼲򌭸񇼅񘲾𿂀򎽭𷯥񏬣񛗽򍟽񯎈𢊜𜓜򌟽񯬳𡾱򆉾𣮡񤫎𩧁𯱹񖑴𣴞𲥑𯗺񗕎񄯩򈳯𐝟񻿩򏃠񧽏򏐨򇹷򀅣񷸴򋚠񇹮򉞥񗼉򏰢򇹳𡶏񿶉򁰭𫟽򎞽񮭟򍣍񐫃򌄽񓈱򌫁񨊿򏳉񪡅򉿫񏒆𕽟񫟖񶥊񯹙񚣈򎐁🴑𕟠񟫵񥿬񿻝𭿼񼆨򈟕򆶟򅋝񺖗𹗃񟽣𚢮񯲥񝅇派𥖰񟬅񃇑𦿵򍎀񺎫򈑵𿌇򈍪𮙑򇿂񒩯򇼖򍦵񫻉񘥙𛕼򎟞񓓮򎃣𿆑򎈹񙊄񏪀񼈉򏳭𵁅򏹨񠤓򏦬񙆽򌠇񯌔񥿌𯎨񞈦񱕥򎕿𚿾򅀊񰠊𺹶𹤀񏳤򀢱򎈩𐵦򎑭񼢰򎖭񐕉򍠄𯫤񠿗𮾛񮿧𯵚𩿍𯬃񳿍𮩥񅾕򉏬𛩿񘏠𚬿񙯇񒜧񞯣񂰅񖏸𪙁񑣸𰡤񗥐񊦦񓃽񚬈񒡧񓺨񓂈𛫀𐅀𧰳𰐪𶔘𴐞񐄌򇀎𙠱𖶐𢡮𦭺𜇬𲩕񰈨𒴐𐊈𸂗񰄌񨈭񩸋𐪯𽎴𔎠񯅖𓀸𓢲򄃫𕀐񀂋𨱕𖀠𡁎񠝊񐣌񶫞񑃬񯣜𐰌𷹰񀀞𜒄𥭂𠁄񊄠𐀅򀇸𻘈𐼛񋆲𖂂𒙀񼁍𪁐𲠅𐋁𜔮𑠬񐥛𹁇𐗉񐀨𕠉򀄮񓋦𲛤񓠓񸁬񀆈񘤨񐀕𔶒𤰆𒨾𘈈𠓷񒪷򂄂𒫏򆔃񎬅򀣰𖤿򂚅𨈚𠩣𴩬𐁠𓖇񘈤𖭟𸈘𤌂񈄈𐂺񤰎𨋿𯀄𐦀񕃌𑁖𒩀𤂇񍽺𨁂𜁽񕯈񰢌𥊜𑃨񔚖𑆠𸁹񑆪񠒨𐠃𴄠𚠐𕠏𬀒𱑾񭚚𸐊𵞔𐊫񓬜񰌎𡄍𧐊񈂇𻨏񘄎𲠊𔸎񀙚𚑟𗍘𝴔򀚢𐂀𚴣񌁆񆆮𓀀𐉀򋖏𒅇𡄌𐀷𧆣񙀈𮀐񢢪񐧍񹥬񟀐񃼦𠓄񫤻񐡛𿔮񰐏𐄦񉰙񐅦񀀎𗰎񌁎𜃐𓍃񐉙񲍎񈩂񺈔𠀅𜁤񙤌򀅘𑄁𑾀񘈞𔮭񹫛򌥂񻏍򉿯񎧵񒿌񏋝񻽫񴝩򌐭񑕤񣝉񏟺񓪆񯳘񀓴񏁵񽪒񎟺񝻕񘿏򊗙񀪅򋆘񄣵񧷅򉨟񟤄񱟌𭟷򌮍񓒳򇾾򈨧񑾦򏫹𷼰򋤹񷼋𤿾𚝾𴰡񖼇𺿳񗺅򏢦񋓽򍠄𯭗𐟨𯸫񓾷򃪛񁬅𯽉򀝖񏩜񠁰񯘂񇲮𕿵𧶊񺿿𧽪񞿷򊛗񞞏񳼥𐽒񷹙򌲨񗸆񝐳𤗻򏚹񾯿򈿸񏅉𝾄񀏪񭾉񑟭񧕉𓝤񡏉𐊭𳨂𯜑񦁇񏀀𝖑𷿥🻠񘟗򌧷򍎍񴖉򅄽񧻴򆴔񯬆𓨼񁯾𫬢𴧵򌉺񷷴𒰄𱟷򏑡񒉗򇿨򁔓𣼆򍒂𘍾񬕍򈎈񇊹򎞈񿘗򉦍񫏭򉚉𙅫򃿗񻉿򉶍񡚑򏪈񢆑򋆉𛲱򋲉𑍿򇿤򊈹񇻅񬼛𵸂񄺉𒙾𠿡񝠆𴺼񷠊𠿕񳤊񴽽񎼚򎘒񛽭񽇻򈩽񌄉򉖌𼃫򃾘򏊆񱻖򏆙񓼐򋘰𧺀񌹯򏝀򎐑񃼳񯗅򈊌񰄯򉶍񓃷򉾋𬚱򁿾򏨓𷼍񪒉򁿶򇯱񇽨򊞯񳻋񼿱𸸂𤿈𲔂񂧋񍴌򎭑򇹍񼿖𕽾𤾬񹂊𑕡񃺅񢿌𺾂𘿑𗧾񂾬񔪆𶺒𕣾𘿪񴲊𐺶𑗽񏫥񽥉򎀬񈒌򎐪񕢀򌟴񯠢񹿒㒹🿁񯣤񡿋񮪲𳿏𯱽񖿐񯶢񮿏񮚒򄿒𧕛񨿥𩢚񊿇𮜒񩿖񬄂򅿎𯈻񡿋񯃪񭿕𯄻񌿆𯈃𛿀𯹒𸿌𯲔񊿣𯃢񌾕򉏊񠲩񘏽𘵟𯽙򀱚򏦱𙰈𭬩򁸷񏣍񽰑򏣕򀄟񏠍򀡳񯠯񺋴𿽛񓩀񏬝𿑲򏦥񿈗򏡅򁴱򏶵򀴹񯡑򍭧񏽭򂉘񏤨񵠛񏢹񭔚񯏉񧮜񊏹򇷈🿰𗰔𯯷𧱦񀯱򌔈𪘩񻹙򎙛𷴁񕽈񮔆𜾹񐸄𑽽񽹍򆐢񗸉򏓚𯸋񉀚񟲇񓀝񗶇񙻴𢫺򏙋񙨓򍦁𞿼𝿳𣻾𡿪񍲅𱳈𙋼𺐵񠥗񔠯򌼮蓳򀕵񯠈𧽠𢏲𾤢񯠎𓄜򏤵򋭸򏈉񗞨񯐇񗽐񮟻𗶈𞏫񗅖𥏲񞭄叫򉡋備񺑔𢆃񈋦񒏉񈴥񙏚𹭃񐐂񱘋𯮙񲅛񏠽񡭷񯠑񽐮񏠍񚘜𯪙򂽎񏭭򋹋򏵥񀆶񒏚񘞧񒐂𲔣𯽉𷱿񯤙񃻅𿽛񆍠䩶񞡾񏬜񯼔񯬱񯡧񯘈񧳚򂯱񶄈𕦓񧤄򄠈񧓒񹯿򇫲񾏷򍼅񾵻򂬁򌸽򅃻񨾱򄯸񢏻𷫿񔣑򋜍񭔄񢿌𹧳򎃗񔰑򊶬񲒖򎃭񵭺𦾫񺐊𖿔񓄅񏰣񲼹򏴬𽁫򎲬񸁓򎖭񶣇򎲭𷴚򍀅񭱪񜿾񯬴񎿎𯩢򁿏𯸑񮑩񹇧򎕭񷢱򌠆񮲋񃿋徚򃿗𯁤򀿘񯦒񕿈𮥁񾋪񸁸򎑭񦶊򏖭񔠩򎄭𓅱򎃫򉒁򎺭򄈐񃺱򇺍񰿒񵬊𖿏𱲂𘿑񯤊򎞰𷼱𷻬𡦗𸗽𛿚𦇹򎓂𿠂񳼺🯳򋚊𻒇򁿾򉲏񛼷𻅛򃿮򏄶񳼔򏎵򋼤򎍒񣼒򍰵𗽾򎖒񳼤򊷏𿼘򅧺𧿶򍐴񧽄򏋑񳼔򅓮񃼺񱻬𿼪񤣎񏼨򌙯񯹉񲾚𚉾𔾇𵞂񂾓񒠅񏶥񓦐򎀪񕢄򎀭񷔩򎗬񀳗򌿾𯔬񵿍񮸻𮿋𯵼𑿅񯕳𛿔񕡰𸿈𯹲򀿔𮴢񌿇𯹓𚾯򈯏𰱃𿼋񸯗񘐃𰴃񟯲𔄟򈯎񳌋񘲰򁿏𯑂򋾭񳯾񚺇񕏻񪸩򆰉𘢿񑯅񫅉񖋈񲹋𿸫𞖀񐋭򎵢𬕱򂀭🖋򍟷񬊋񀿅񴰉򁜭񕏪񫈩񙯁𱵣񑻙񱾻񾰋𳞃񏺍𰩥񏠂񇼲𭯴𗸄񖠅񧩐𝿷𷁴𻯧򎣜񎚕򀔖𧟭򎻲񞖯򂄀񔆯򂚕𤅉򄬇𳢔񇽌񓯹񗾩񜯿𐁰񯡁򍑵򏠴𣰴񏡍򄉳備񢀝񯣁򍝅񏡐񁜅񑮬𰔃񔐃񳇋񖔃񬿓񯶥𡾑񻵆𤿃𯙛񷿎𯺚𶿏𯂵𭿎񭥅𱿖򉧒򎐭𻤚򌠂񯲥𧿄𯽜𕾟򃐂𿱈𯹼𧿆𮩫𢿂𫗢񐿾񯥪񉾥򇯇𮌑񞏐񱏋񏹬𪔢爨򈤭񏷂񈺅񜦵𒏿񤬇򈷍񑫛񺎋񑰁𸲃񔕀񤿗𮗴񺿔񯶄𰿅񯁪𼾣򃏆񛌧񺯫񀰅񏬭񔐢𯈀𗽊񆟹𵕜𻿫򏄍񀐵񷽁򏏛񧲇񅾑񗤄񙿉񖼂򍗄񺢉򍣷𛷼𙛎񝤃򏛍񙡽򌁀񞪇򌣍𳅁򌳇񧨍򌈽𙉑򌃴񥌎𔂷𢔇𠂓񓼊𐒀񥈘𔒔𐠚𝂀񢂲𒀓𑣱񔂬𐮷𜂅񷅰𔰁񰆆𔎇񹃴𔊀񠢨𔂁𲀌𔂂𞬰𔌔𷥶𓁍𝥰򆂬𔏋𼍯񔰌𷅔𘆀񸂁𤀆𔁖񏙩𒍨𡾍񱡦򋗮𠆢𝹅𰼅𲅧𐐁𰅾񅐆𑕆񋰎𔘃𮻪𧰆񀜦𣠓𛕐򇺨𥏲𗱸𞟰񗨘🯼򇺄𧯲𗻐𿟴𗹎𱏵񗥒񢟺𷼆񇿷𝽠𯐀򇰠𾿺񷸨𵏳򎣺񈉭򁔁𐿗򂓫𰖓򀔋񎍵򁔊񒧷򀜊񼋳򀄉𚚯򀔄񌧽򀤍𜊷򀜊𜍷򀣧񃢗𗽨񠿱򎬊𚀏򁃭𸙓򆴌򌘕񷿡򌂖𧸋񽥍򏸗򏍜񯹎񙪐🅩񩿓񜀄𝿜񒌄𙾩𗧼𙿫񝸄񂦗𧸏򎼦񿸝򍠒𯸴񎙵򀔄𜽿򂄊򂲭򀠹𶑔𘂨𚔆𘍴𒋍𨆂񸊘񘌊𐠂𝋚𑀉𓣁񲀌𭃺𬎦𑪓𞆤𒤑񨂑𐶶𢀨𓮰񶂧𐹓򎂢𖷷򊄮𜎅񡥋򀟘𐃂𐝀񅱜񒀢𰎕𜀠𱃤񜀰𱟔𥠥𰏌𽠥񲊀𕢈𙥂𨖂𳠤񄸆𼰊񕃘𵀊񴢼𱜍𤠦񿹈𱟽񿼱񰟭𞥴񝾧򋗝򌐍񵪈񱟣򅕦񴁫񧯓𥐃񯰝򎶈񰷧񀋥񗽃򈅴𱉅񙟧𫧾񹳋񰨇񉷵񰈇𽟳񧽥򌏌𯰗񠜉񧘅򍷄𯰥򋐚🯾񳸑񈯾񓾃񁷾𳾏񄷾񈂨𦀆𑔁𤗮𖀒𒆧𐄨𘈪𠄌𔲁񈄘𑢋񈄐𒏤𜂀𠆈񚼊𒀸񯴗񌗊𘆯񂰎򈅈🸈𘂌񸑄𔢜𠓢񅄽񀐴𙥰𘈰𕚎񰄍𨂛𶘎𰄖񮱂𰍥񲇐𴐓񱇭񀎥񵧰񏆦񿺼񯟰񟾨񊟰𿢋򇍝񪗟𠟘򁚍𒟵𵤃𚙃񠦉𓟳񔗇񽲀񅾸񏋨𹿰񈄷񷾥񏋺𓽟򆞽񵁊񏴕򅡢򏎽񵛊񏀕򃚾򎠋񿂐𾟤񟙹𯟣🴘񁿧🼕𤟦񿓌񇟝򍨂𸀓񲈉񼛋񰐕𴕴𱠰𐔠𰞬񳠤𒌈򀀮𰙉𲀤𰜔񹠜𒰊񼙼𱐔򌚮𰐐𰝴𰐎񽥬񌌾򀠦𒰛񉟖𱜌𥠥񑶜񪠱𐉙𳀥񑲤񂠦𰙷𗃏򌐯򏁜񧎰񯺹񮨻񏁕񸹒񏄕򈾧𒞗򊂎񏱆񋾆񏺖𕾐񏆷񑾥񣊁򌙈𓂡򌇤𒘂𐬤񛊜𕲁񈪘𔨚񲀔𜜀񫢘𓁕𺋨𼃵𓤾򊁄𕉮𴰆򁪊𕦀񬨸𔚓񔆊𔎸񢇬𕲆𘁲𔂶𙤺𔎀񰜟𑬁񗃮𔌁񅊆𔨀񝫺𕲂𗈶𒀏𕡢񐂍𓢰񚂗𐽢򂁮𤫵񶀬𤅷񕡉𑀔𮆉񂈗򀀐򍀞񁮇𗉭񠣖񐦡񯾏𑇒𘂹𒭡𮂈𲸅񺀬𫀪򄚏𝵱񘂎𔠁𴂊𑗂򀂔𐬟𴜆𖢊𐀱𑴖𰂉𐦰񬃧𐶲𖁀𴀗𵞅𑀖񟺎𒃁񾂍𗗃񤂑񷂘𓀑𐨢񀂇𔗶򆂓𒃐񦂋𷟶񺀬🀳𡉃𖀐𴄅🄀񼎒񏘦񝿇򅥇򌕋򄊡򌁋񲈹򌥍񙯽򌑋𣉿򉀃񉮙𓾃񎉇𑾄񎋆򃽍򅠅񀱅𸟈򏰈򇨭򋿫񏃬񧾜񍔇񫾌񳩃򌭊񚽽𱾈򈈍񓒙𯸯񸚗🹕򎫤🳿񥿱񕴄𝿐񝘄𙾏𐳼𑵍𖻼𱯮񓼄𝽙񘔄򍿗񕨄𑽣񤀆𝿎𡫾𹽤𓳸򏣍񵄡򌕍񤠑򌭣񧰆𡿈񤔆𱿙񖈄񕿍񕈄𡿎񘐄𑿱𠷾𑿚𣗾𝺲񙼁򏩍񖂕򊀃񍮍𵾔񏻫򋾚򌥹򌁍򀪃򌉍񛃵򊀅񎦗񳾐񷨕򌕍񳛰𡶑𚗼񁺆񆹇򍞥𗹁򎍜𗸍򌫔🵿񩿏񕈄𡿎񗴄𢮗򇸏򏢞񿸽򄌤𿸕򈟗򇴍𵺊𞇼񵽢񙤅񕿂𫯽򏍍𕉓򌊊񬤆𱽫𕯼𹿽𙿽𱿐񣐆񭾘𐯼𙽠񡨆𾧏񏸙񢾹򀤇񅢘𧢿񰣃񚕩򏠒𒘎񯤴񮽏岍񒿉𯷔򇿒𬣺𬿂񀃈򎶭򀑴򏧩񰗰򌿮񯠥񽾻򈮸𠴁񑮑񠹉🷧򄇪񯰄񞍍񮳤񾿫񪱎𒓽𷬀񏢣𛂸򍀆񯥢񥿌𬓫񱿋񾯼񡰩񑯘򀾭𯯹񓐟񏻍񢵔񏠭򌩟򏐃𥸲𛯧򋪬𨦡򂬊񌮥򂹳񔿷񧼈񪑑򂄅񔲏񳼱񎦢񗸹򎧖򏹛񷃢𿸃񙾙𪇿񙷘𩟼򏚻򎟯򏓉񙋿򌯍񟫅򌻌񇌑򉿺񍱫𝽟񦞼񕮇𠞕򇜍𛞋񓈆񏺯񒊢򏂛񁢾򎰋񿎠򅠇񞑠𕿤񞹡𲟦🲭򎟥񽧱𭎱񰨉𭒱񵸊𠒁񗿋񴧋𿨂񣿏򌓁򎠉򎨋𠼡񰈀񟆟򉜎񞿭𿼐𭿉򈸄񐉧񰦇𫠣🩜񄟰𿢘񧿪🽠񒿨񟱤񓟶񜐔𡿢񿩨񒟪񿻤𷿛򌌫񔟪񟬥𤟣񰐰𽀥񰍠𡠒𓬷񛌟񒄉𫀓񒗉𙀘񔂉񉃸𴿅𑃵񰻍𖵼񦰎񷼰𔁢񓠍񜂏򆘢𒹪񠃳񟻹𷹤񌟸𶼤𞟧򎌌򆍵򂼂𠍱򁂶𺕳򀔍𠊱򀄈򀬝򀔈𾏋򀙩𺄣񳿡򈡕񷻕򋏛🹅򌜙𷸕񦒜񗹱򌘙񯸘𨠱򆔍𨒙񿾑򍜞𧸃񼮄𢛴񨓑񷿭򏏖񇺃򎧎񷿱򌣑񏺃񰓕𿽝񶧦🸁򏅈񣫼𲢻򀨀򌯽򎣨򆓽򃼊񚎧򀤍񥾚𷼸񾿳򍬍񒹗򀕤𶯫򉔉𚻟򁓼𲦳򀠒𬯩񡄈򊇕򁃀𜊧򀄌𢻙񿽭򌗛񟸉򌡓񯸫򎛗񟶆𓒔𷶃𡿕񛴄𧎞𰈘𒁍򈈢𒪄񈈺𒓉񠈎𭅕򀈦𓅏𘍠𒻉񸈠𗠇𨈆𖪸򇱮񁕙𐄪𜠐𡝞𧰙񰆕񅈆򀙺𼐝𠉘񨐚𠅅񱡜𡜣񐢘𛔞𐡰𙬈񰤆򈺎񐠑񂱦񒯀򈭭򃽨񚿈𯨩𺐣񛡔򎈱𘫾𘼎񹾈񏶥񞓉򎈭𹃵򎋬𴀽򎊭񾲾򎀬𹿲𡯤𳼃񮿍񝘆𐿳񛺆𾿪񻴊𦿅񘸆𼿉񍄜򉋋񹊋𸒇򈢍𜂗򈩸𾆃򉞍𼋃򉞌񨈥򈪌񅇁򉙻񥄅򉾍𣃭򈒂񨇡򈎊𬒥򅾸𛈉𧺁𺻦񚰄񎌤񒐤򎂭񼣎򎌥򀑄򎂤񼐑򎃬𬰏򎏎𹀪𒇂𵮚𞁅񵐎𒁇񌓆𢁇񵶍񐊉򁂁𒍂𔼪𒈐𕢁񐈉񚾎𒀰𸪆𒃭𹼆𛦨񬂊񪀫񙬉񍒥𢄯򎌬𥆻򌟬𞇒򇾝򄐇𙆿񏦮𱕣񤫚񚘇🸧򋊆񯡑򌄛񯈄񷽶񶟿𷈆񹿼𱯶𓞑򀅖񤐚񻬸񰠜񢘙񐡸𩣧񔠖񑞨𐄋񱋬񒸰񟁋𐖸񊁈񐑠򅁐񒢛𨁅𐙻񪁊񔅸񯀺𕠐򂋎񞀓񵫎񐲣𻁇𐥟𞇀𹦳𐠄𐛳𜁐񐷰񈁉𗸲񎁗𐐘񦁐񐗒𧁄񐙝𺁄𼄺𒐙񔀦򎀆񮀘𠟾𯃚𺿄𯷒𐿁𯸛𷿅𯘺𘿀𹠅򎂭񭢰򎝭𲱺򎖭񰜺𾾾𳠂񂼬𐯼񏶥񕅼򎐭񺢆򎑹񙊆𐤉񑼄򎖦񢐳򎕘𥐦򏬭𱴋򍟾𨑪𕾟򉏖𮧿񀁲򎀭񹌒𴿵񸞊𖼺򉤮򎅱񫼎򊠂𘁾񔚟򈲌𫆅򉖴𸯵򏖹𚿸񐤨񎰎񁃚񈀎񈃨𡨈𑔞🞜𒀖𥼯񸀌𰀾񵔌𐕅񭆽𒆃𢷃𑀊𓯃𖁎𚯥񲃨񸭺񠽐𑝾𘿈𛛾𐼣𓣿𼿴񋤟񽊣򈒋񁆹򈂍𘗇򊘇񐓃񛾞񯨉񋸟𮯺𓾒𸗼𣸮𐟸񫾸🯹𫾭񂇾񣼞𚯸𓾸𣇺񓫼񇠄񻼖񀯿򋼤𛇹𓲍𸧼񫽬𪏼񓿡𛯹񃾭𡟺𣼌𤯺񫲶񽰏򋐖񯰝򎌠񯲥򈐔񏰉򎲻񯰐񚂪🢜𨿢🻠񪟫𯋻񏂕񂷿𔟹񔚇𔁌𲒅𑁬򅖏𗁒𱍄𰈤𧙩𑃠𥹮𐀅񱪵񁠆𓐇𐝐𘁱𖎗𠙊𖈞񀑮𜴎񀐎𖀖𠑊𕕾񳠚𣀊𒐞񍫶𘄠𖂉񀑾𵂞񠀋𙆏񼰴𝳕𰷜𵧣񴨉𭨡񰾥𴿤񟸍𛟡💸𶟤򁢐򏄜򉿽𪺔𵾛񍯇𑾄񎋆򃾎񏮶񱾜񏩘𑾄𿰴򇾒񏚫𑾄񏑹񽾎񍣪񇾫񏅤񒀀񏯨񑾢񏢤𓿮񍅸񳾐񏊻񓾒񏈚򋾐񎅸𝾖񏆶񗽧񻟍򁐍𐝲񱶋𚟸򅀍𛟑򄩌񯸹񢠺򏋝򁙏򏁽򃔓𣟳񔴆񏺵𣢄񏁔񡁜򏈝򆈰򎐊🹭񈿻𾮛񄠃񾛃򉅝򇩦񏈕񰃉򏀝񳹢򏍝񲠶򏟽𷁐񏊵񝰝򏁝񮓌򏎽򂰓򏂜񤘶񏂔񱪮񏁵򅘫񏁕񃹮򏀝񄪸򏽝񴹦񏁕򁨡񏈵񂳔򏅽񤾡𛟲񇻅𔟽񏢜񏳺𿾄򄢏򌙋񦁽򌧊񙸹򏛊񣿦𚮄񗹉򈎢𗺥򅟔񿹡򁇉񠔈𺭛򀜄񮕹򃌆𦄱򂼌񬢩򀄈񼬛򀄋𮁩򀄌񄪕򀜍𺄣񻿝򌳓򇸏򊯖𷹙򌓑񧸷񾟓𿸑򊜞🸱򎒗𯸋򎏔𷺈𒤏񘄈񠍎񥘎𨁘񉙲𒯿򁨖񊆖𤖌񐠈𑨄񤬢𐀼𒋇𸀄𼲍𣼆񌄁𗈄񊯖򈈪񍅗𨈖𒚉𰈈𖶊񘆈񼗡񡼏񜍷򈐏𜜋򉄎񬆚񗀌񄷍򆘒𘚆𨈖𒹒񐄈񠅜𦨄𐮂𗨀𔎁񹅆𐀌𒧐񴂍𒑀򄂏𑧞𥦂򃁘𔒌񳥾𓁥𘅰򆀎𥅕𶫅𲀞𞎁𐳶񮀪𥀝񾑌𤅆𦌂񐋋𗨜𑂣򃲭𑃀𤦵𕇗𪪏𑲬𬂂񯁖𕂀񺢠𑀏𑎳𬂉𑣃񀂇𑑄𔂘𑪦𐂞𐤞𡀍𑑴򎀮𚃅񴓍𞀗񛖖񻭢𔂕𥟯񜌷񡼎𔅬𘔁𐸅񷾠𨞷򉈒𝅈񀂆𰁞񓠌𤂑𣸂𐢉񗻔𴌑𺨙򌙿𦵀񵏼𷽲񄯸𗽴񓯻𷴄񧏺񇲙񇠭񤔪񏡐񃐅񙄼񩥉񖐅񁜅񖐃񙿇񔀌𰓾𿱻򈡵𠔜𛱧𰧤񈠕񐠘񋬵񐐉𠐰𜠑񰉖𞠌𒰍𮇚𠨈񅥖񰋡񿠜𚳽񔠕򇉎񐘱𖁇񒗰򀁔񐐠񌁈񐷕𺂭񹞊𐿴񽂊𗚞򋆇򅗹򈊌񜃟򉚋𨒅򈪈𾉗򉾈񱉳򈢋𢃭򉂇𤋵򋿭񨑲𦸕񐐐𕖅񰐴𖌦񠗺𘿨𰐏򍡞𶰌񤽚𱐉񷃭񰈸񑠩񰉴𨠥񔾟𖐃𐊧򍍮𬭟𙃵񡥋𕀕񔘉𖯃򌀮𘀧𐫁𕀞𻶅𔑠񾂿𐴑򈂗𐶛𵃫𔘄𭽩𔏼𛦔񿹕򍸕񟲆񝼹񪄉𭾀񫼆𙿩񜘄𽚝򀙗򍷘🸑򎡞񷹩򍤩𗸑򌩡𷹍񮣚𗹗񎥝񷿆񜳿񷼡򍞢򇸛򌾝񷸝򎳨񧸫򌁣񿸵񉐳򀣦񰃻񻾥򌀣𧸋𽄞񯸻򏎧򏸗򉪥𿲂񢫖񇸏򉝪񏸗򋚧𯹗򍓜𯸒򋍝񇸓񙄞񧴉񡾐񨸆񕼘🣹򏃄񒈛򏪎񢂆𔎁𜄸𔏗񛴌𦬈񰈠𚁇򈈨񖢰𠸅𮜢𠈊񰨜𔃌𮩙񨈞𒮗𐈘𔍽𔀰𒑆񰈠𓢑񐈬𓃉𸆄񀆌𗜄𴄲𽂄𮯉򈄎񴂾񞨊𐔂񣢖𔼇𡎦𔌃񇁮𔜀򂶂񠣠񬠎𔁰񣨎𨂍𬤆𬁪񖔉𐠥𙗬𔇣𦀆𨂓񛌌񄃙񙴌𤁂񚠌𨁲򆘣򏊖񧹏񺔒🵿񅿋򂺋򎙖𯻇򌚤񿹍򆟑🸳򂾥򆓹𨎑򍤋𒻟򁤌񲈻񷾍򏍥🺕򋥮𡔀񂉕򀤋񔯧򃌌񬊙򍤍𜫷򂴊򄜝򅌌񜺟򂫵񬅩򂔇񴰻񿿉򀖕񇹇򌂟񟹑򂸢𷸥򎫕񷹵򎴗𿼁򏙭񷽡򌧒񇸏򄭖񯸒𔍈񠉃𚙆񠂊𰂒𠐆񄒊𚔄񌃳򏩈񰯴𡈄򊖎𠨾񭺚𠄬񖀚񐅸𚰑񡕈񄐖𢰰񚐌𒈂񀅶𫀄𨏚𩈅񈂮𔂴𗢫񔀠𔭈񐆉񌁷𤈆𴁎𙠆򆼗򈉾񀍖񸈐𔥖𸉴𨢓𘈘𛥆𸂅򌅗𧬇𔁺𫬆𴸴񒠊𐴁񸢰𔂇񽤊𓀜𐽣𞂤𑤔񺂚𐣅񲁌𿙠񠃊񐈈𧸯񐰊񐸑𲀥񰊹񔀩𽈃𱇤𢈜𐠂𰌼򌠮𰎠񩠒𘰅񼧌𳰉񜯨𱰈񀛦𱠈񕇘𳠊񍃶𳠤򃊮𰊵𬠥񐌤񒠈𒪽񍀧񊾹𑁃𺪅𒏠񜂏𙵐񖂉𒃢񂂧񶣐𔨁񮀆񄁚𛴄𦼞𰈸𒡔񘂈񐄪𠈇񜏝𦌆񄁋񖸌񆽍𸂄񄁩񭨎𔃗𕼄𨃙𓬄𨁠𽛼𸜶񠰍񒖐𠰪񧱺򌘀񐠔𹃄񒠨򆳔񘲅𺆅񁓇𑠃񐒲򃁑𑶈񇁊񐕡񰁌񐢒񔁏񐑡񣁸񐛧򊞽𛢂񔃇򊃎񌁁񑖊𢁔񥴔𙹃񨅒𑌢𴄗񧯢񓒑𛗵򏋴򅑩򍔖򏬍𫛇𧟺񫶝񏗿𛾦񅿹򍦌񕌏򈎌𴏋򉉣𠃩򉞌񋋑򉪋𷿃񣷊𗟸𓾛𿏼𫼿𗇸𓾾𜗸𣶪𕧸񫹰𔯸𪓸𛿸𓾶𦏺𳐯𼏼񣽙𠷳򏚌𮀵򇾖򊄏򋼞򆋱񣹉𼼌𲠂𰳚𓫼򏪭򁴨򎄫𔭮𾻊𑝾𘿦𴈂𠽨񛜆𘾧񱤊𺾗𓣾𦿒񋤞񽻏񃽖򏄏񟼴򃲳񧿘򎌵񧼞򏉫𘑿񲋏򈲋𐋣򈪌𻅋򈎋񧎑򉦃𶛳򈒍𚘗򉖌𦀱򋪍񡇽򈂌񄖝򋆍𷂧򈗜𲈌񈂬񅸎𘅅𭸊񈑕𢐊񀂲𣨊𸃤𥈊񀅍𗀈𸈙񃀌𑤂𧭚񞊞𠑺𴤒񐐸𔦳񠄌񀃮𹐆𐤁񔎄𘔁𺋰𘔁𣻺񀅱򂄕񐕍񁠎򀋉𷰌𸄌𨈆𔼁𴄄𒁥񞉤𙢽򁐾𞆇񀗶🔨𐞍𐛐𘁀𮼠񰀍𕇕𱰴񰨌𱱰񁦆𲐈𵄴𱤙򂵖𒐉񫽪𰕧񵇬񔉲񑃟񏼆𠯄𘀠𚂲񵣍𕺡񺀬񍀮򄿎𐆚򀼏𯞂𬒊񍻂񴇊𤡡򌙈𩴆𑽢𑷼𹾸񗀄񑶊񕄄𡿘񚰄𙿦𘋼񸁔𚔄𫃇𠋽𕺐񠑺𡐒񠅀񫠚񠉈𰰔򀉂񓐘𠅫򎥘򋋎񔡀񳝬񚀺񻤌񐠖𛹀񔠙񘤨񗚀𶿌񮂽𭿋񯭌񚾧򇯳𦗸𯵔𦿎񬢥򊿢𮈌𥿃𮌜񎾥򇯩𑉟񛮃񰠫񛯸򆍍򇰀𹀣񘭼𓀟񑏹𠞁򅯯񲠫񟯄񊾥񛰁񪽉񤯲򀪭񤐅򀙭񑏨񨓉񚯼𱺃񕯡񡙉񚰂񪱉𯻉򊅝񏠽򂄬𯵩򀌩񯩡򍔴񏤝񸽽񯘂򍈽񏤭񚄛򏘌𷘠񨿱򏃈񊨅򀜇𜠏򂔌𮌩򀄉񠸱򀄉𘠯񷽱򏅜򏸏򂰿񠟈𫟲񗺔𨯲𗼒򆯿𷹠𼟵𗹬𓏱񗴘𶟴񇼤񃯶񍈣湮򅡝򏡾𚐾𰐆𰄖񷐜𡂪񥠚򏏳񝠛𩙂񓠡񉟆񐹹񍁈񗳰񂁒񁑟𒅂𺠰𐀅񖢚񏀦𗚸񯁑𐘚𦀲𔀌𲀤񀋖򂭕񰣝񵿭𐐺򊼮𠄢񤄫񐡸𛴵𰨨񑳡򈹶񳁎񐗐񷁏𻀵𒆀񉔹𐀊񐱉𵁇񐛢񅁉𐱣𦁌𐕨񙁋𐫱񈁆񐒨򇁑񒗙񱁎񐔽򆉏򁡅𒅀񄒴𒅴񲺍𐈳񒌊𬐪񚪄򏮭򂖅򍿻񯤾𢌝𳰭򎃔񮥡򎺭񲐨򎶬򀑄򎂥𼐉򍟽𯵅񞾦򊰆𫞡񗠒𡒢񓀘𐩀񜄊򀛮񖠛񐗈񔠤𱁤𐂠񤜈񔠥񛋈񐠛񑅨񓠗𳝤񐠧򋹎񼀝񝻈򅴒𐀔񮡍𭿃𫘄񚾧򇝄𽟵񬸲񜿑񮨔𥿇񯬤񎿋񯗓񑾷򋐈𰠣񤐅񪸩𯳩򊠉񔜃𐿠𪁴񐿈𮕔𯿊񡇲񈿊𭐹񊥥𖀲򎀪𲞆𘹅񸨊𐿍񕠆𤾘𔋾𶺷񴎊𐱍𳲀񎣥񰱺򎥡򅐱򎚬𹡂򎑫񜱦򎂭񷓤򎄦񴱆򎨭񵥯򎈬𙱰򎁓񿠲𒔁𥅘𒔀𾷊𒇀𼳂𒁀񙳅𑀇𐱡񨁌񒥘𼀄𗞚𭀲𙠴򈹎񓖂𪀲𠀎𵫆񚤷򆁔𣤡𒢶򌈎򇗻񌁆𸑴𴌆𚆧𑸀𐻀񐱫𒛀𱡨𒇞񃜴񠲭🥾𔿰񋣅񼻉𲌂񂿬񻞈򏥭𲄓򎄭𿽮𐾫񍄆򌕵𻼈򏓜񛼐򏷏𿼜򎁏񯼼򏨺𳹃񢾱񴾊񴽴񜞆𴽺񝈆񄽃񮪿𪾤񐂄򏷬񲷖򎀬񑖚򎑬񾷗򎩲𒯿𼿍񳄈򏳫𡈍񼿟𫤬򏏙񟽴򎘷񧽄򈠉𸉾𲏛򈢉𖅓򏛂𥯺񫳮𚏸𣶨񉏽򍇝𸧼񓴳🧸𓾴𣷺񫼷𡟺𣺏𼇼𸂙𘀋򅶤񀐎𥌉񰔬𡶙񰑴𝑿񸠔򄡎𳰈񀁆𱐠񙏸𳠔񬎺𷀊𠜲𱐈񟊮񰨇񓃈򂑆𑂠𳲣𑇀񃂑񑀨𧠕𑮠񂀅𑀝𒄁𕀐𤂃𝀢𲻅𞨴񄂌𑑁񶂍𑍮򌂎񦟶𦠘𘈄񅁗𸉀𖡍𸈺񖇨𠰆񀘎𡣺𱻴𗻻񣘇򆃸𫏶񧿆𱿵񇾔񗯸𗰊񱿼񇹘𛿲񷡇𰠋򍁤񯠑򈝷񏥝񰕾񏡐񈍅񐎓񘨧񖐁𹋣񨯴𑌿񕀡𓎠񐠕𰑤񓀚񰥌𠄢𣬱񐢘𪜘𰷔🙄񰡬𩳌񔠜𒏠񜔉𕁌𻶳𒆀𾱀𒅀򂪸𒁌𒤂𜀴𶎅񐈸񓂊𞀦񔪊񘄛𻚆𣗼𘘂𚜠𔀒𑾂񼄖𓠫𐄌𑑬𼄊򎄺򇼎򇩭𞵾񋑅򉖅񺗳򅿮򅞯񳼜򎆪𙝾𱇧򁿶򎁱񋼎򌄜𫼒򎙱񣼘𑋊𴆴𑭼񘴐񳔄𘜁𴃨𘤁𡐊𘔍񰸴򅇃񀐮𚡱񰐒򈽮𠂪𜍚񰐙񰬜𰐉𔶠𱐘񬵚𳰐񼏬𱰋񗿩񐵄𾠄𗐐񍼦𠁪𖶦񠐲𕘄񠐒𝬆򀑆򀬒񀐓𜦐𳰈񱱬𱰉񜯘𱛵𴠭𐼐񿠯񰔌񤀢𓰆񰉜𘃈𚎻𰑹񍅦𱪐򉠖𔜕񥠯𐊳򋃎񸿒𰃄𩹯𑀠񈩽񑆨𠚍񐠌𰰜񰠯🩗񇋴𓀗񏅕񈠹򏎽񔀽񏉵񻜑𪟣񖘇𘥔񷽋򈜑񔅇𒞱𗛿𣟷𥴁𚟲𡭁𦕝񄶅𚞡𕱿񁟲񨂊񍫥񴵋񙌟򌅉񦌁򌅍񧄅򌕊𥨳򌑋񭇍򌅌񣎯򍭊񇁝򌗋񉌑򍭍񛅇򌻍𑂱򌉍񖧉򈿾񏴘񭾜񍇹𳾄񎉛񛾊񎿷񋽥򅟒򁇍𒟵񠵉𒟱𲋃𜟲񭮝񏦆񭾖񏧼𿽣񡟹񝲈񍪛񷾔񏖺񻾌񏷋򋾘񍿸𡾂񏏘񱾖񎥋񍾉񏮭𵾈񏢧񇾒񷡻򍓍񬆭򌗉񏥃򌅯𔀃𐨃𔟼𬅫𓈄𔁢𐐄񎪐񐊀𙘄񈋭񶄴𔀠𓇋񘆈񌁝𡘇򈂬𪬆񼂋𤀆𔁖𚤃𐮓񥼦𔖐򈐎񔃓񧤋𐤌𰤐𐀊𖸳񼂭𐳰򈀎𘀰񁣇𬀪񪨪𗀖𑮁𒩰񻾐񏼣򄇍𱉇򌁍񤄧򌗉򄷊𙸢񞰄𑾃򎋔񸗃򀜋񻦜𿤸𢆟򈴲񏡀򂆭񫏫𵁏񻑍򎉎𺒴𒏀񵅓𒎰񮤤𑨥񈄈𑌁񈄕𳇴𘤂𵖸𘜆𷎈𘴂𽐀𚄇򄛺𘸁𚒤𙸇񵘠𘼁񞈨𘘁𦜦𘜂𭔚𘛎񮠊񫼒񽰟򍏂𯲝򈰓񿰏򎈚򏰌񃾗𝗷򏂅𯛁򅾨񬾑񏼌򌧷񟼌򏝉񘓵🟳򎹱𞄷򉂀񬱲񳸽𘯳򍽺𷆷򃿪񖦩𗼑򉊵򁽂񫯯񧼊򏯒𳼸򍍋𘉼𥊹򈊅񴅓򉃠𭗻񋴾𣇺𳿲񉇹򏊌񱅻򉎍򂊍򉐄𑟸𓿆𡿺𳴌񈷻򏂊𧃡򈮍񈔙򍚆𱅃򈎌𞑷򉞍񄉝򋆋𬖙򅿼򍓳񣼪򎑗𷼮򃉗𳼺𼨉𤃂𸁛񛠊𢉌񲊎𞀪񳂎𒀥𛜀񐆈񵔤𒉀񹐿𒞃񗑥𑀍񐜱񺁏𐣹򎁛򃠿𒇆𔗒𒁲𑨂𬂄񥴌𗖮𰄒𑧎𴄺𒨤򌁎񈝪񧯬𒬄񌄆򃇸񣼛𠙁򈒄򅒥򈊫񏇿𕤼񯲕񷜑𯱣񿘐񟰛򌏆𯲕򍤺񟬅񢀺𰿹򎊍𝍓򈍫񱀣򃿨򏁻򃾀𑊪𘄌𒀄򀄜𑕣𔄊𑍢񔄰𑦬񨄙񞎌𘄃񱟔𘞼𮨊񀂈񱶤𔪪𠌂񸖸𙐈𘔻𣠊񈂵񄈎𞜗񠐲𜺢𠐿𝘰𸐋񩆪𱡖𣊢𰢵𬠥񄃑񑃩񫰦𑎂񗚕񐠋𲁘򂀴񰈤񂀧񿽁񯟶񈃻򏁝򆹴򏁝򍢨񏅕񠁸򏂜񝫼񏁵򊳯񏁵񼰗򏁖񗡬򏒽򂛗򎽘𝘤𡟥🹁𴟤񟭣𷒼𓢿𓳶𳾆񿨙򌇋񵙰𑿭𭣾񁿋񗜄𱿄򂸷򍩔򏹤񜃧񳿞񦭡򀔁𢈑򃘐񔔰𣘄𸘼𜁼𘍎𐈴𓑍𨈞𡛓񐂈񶻢𸈠𓥄񀈊𒸝𠈚𓥋𸊈𓼇񀈍𿞸𰎆񖐈𔥶𴠔𠑺🠓񊼮𐢐𢜎񐡸𤃤񀄆𬼙񰘍𺎹񐡓񇇆񐤗񘠎𐨉񥁖𐐚񎁈򃓲𒅀򂣏𒁀񉴆𒁀񄤗𒎀𻤚𐠃𑘊𥁬𒙹𢁔𐧚𒀀𔁶𗅃񅵆𒢨𑰂񒀩񗲊񒁾񦬜𯖈񤄘𒇿򏃥𰈌񀲪𗠈𫸋񃯿𣼩񄏿񏍫񴨈𔑿񴗚𤓑񰈆𗸗򍨌񏷕򌘇񐼧񺘄񐎧񟾃򍶡񯲵𥊢𿰗𜤇񏰩򌹃񏤅񃿖𿧽𓳇𝯱򏓕𚷸𫺈򇐡򎐔𿨃𳨍𛿻𣿆𮟺𣲧𦏻𓠫𷯵򏖊𧀵򅿠򎍸񫼢򂄏򋼔򏙰򋼲򏐴񳽆򎉷򏼔򎎖𗼄򈇷𳼈򂃘񓼇񲿍𝻾𖿀𚥾𲽡𼆂𘿎𙷾𙵪񋽘񲻌񓾴򏕳🼤򏥇𘉰񷁳򈋨񨐭򅓻񱈂񔘧񵨄𿋩񅰞򏅽򁁋򏏽񛣀񏀕򂈞򏆝򁢕򏍝𫤃𐽟񴁋񮪏򌗌񦅻򌁆񟥣򌇻𙣼񁾋𬣾𹸴񕰄𹿽𐯼񑾎񞄄𽽬񚼄𙸏񝈄𹺏񙼆񩾠񤜆𡿊𛟽𥾕𬋾𑿵񃈓򏂦񿸍򏗟񷹼𜕍򈉆𒴆񈉀񨭲𠸅򈦶𦘄񠞢𠈄򀰶𤍺񖐔𒶄񹰜񨐟򏵨񪤉񕏼𱂃𿵻񡨖񏵟𸹃񑏨񑓇񙭓񩤉񐏹𘶟𯮩񀡓񏤥񜁓񢼈񺊫𻟶𐿤񭆊򏯑򇺌򊶘񼢊𔺑񗖆𰾿񞒆𲾋𾼁򏓬񰡃򎋬򄒼򌠄𯃼𝿀菌񭾹򈰈񊕅񑯤򁶍񜨝𳟃񑯽𱴃񘯯𻁣񕍺𰈣񕯲񩹩񫐄񑁧񻐈񛎧򆆂𨍁🹦򅬷𯟿񷎜𙏺񧳰򋟾𶿢񛟾񷶢򀀄񷸪𺯳򎒫񢁹򀄍񤚑򀕜𙿰񞧉𿽋򄊾񐛚𬿬𖚁𵀴𖠽򀢮񓠐񩩪񐠑𺌄񓠩񢯊񐠴𩊢𠂢𝮴𠃅𡝧񐠘񘳘񔠓񑚈𰂴񏒴𐉠𧉹𰩄𡈞𰲔򈋑񑏸𙍟񐔸𷿅񯵺񑾗򆯶񀢅񏸝񂵋𯈁𗢀񊿶𼀋񏘃񶎽򈡅𰀱񯪑񗵁򏢵񸔻򏤵򃀬񯣁򍝐񯈅𧻌񮟺񆺎򁀀񆌠񛐀𗺭񑐆񇲨񷏽񇦌򎠀񅕬𤏵򊬼񯠈𧽾񺯷򎫼𓘇򎗤񸟷򎋭𴩓򁓗𘢷򍣸𶢳򁜋񖧿򇔈򃮟𾥀񏠍񀻌𯱙򊜮咢򊈍񘙀򃿐𩍔񐿇򉰂񊽅񑯵򁻭🵬񈲅񘮐񇝇񯫚񲿗𯕺񂿏񯱕𨾡򄯰򀰍񏻽񔐢慌򋙦񏐄񗹊񟟸𷘲𱯧򎲪񌁭򀛺񆪽򍌀𠓑򂌌𮙹񻿛𴛋񻾥񾎑񟸱򏇡򏸯򊜕𗸋񎩕򀄍𘈿򀤆򇻾𷼕񔹿򂜮備򍹬񯵤񏝇񭓌𰿈𯀙𐟼𯔭𗿋񯴓𖿀𮻪񚿊𩭪񊿇𩣺򂿔𮂣񌿚񇱶򎅏򀆯𒔀񁎘𬁰񷈎񔁌𑲂𛹣񜄊𓧜񈄉񮗲𙐁񎖮𖀐𑰥񔄊𒐻𨤃񤕢𔀕򃍮𚆣🠈𘄝𧠊񘃈𦠊𸎓𵀑𰑔𤨊񈜚𿘌񀃢🨈򀆛𘨈񈈠𳀆𑐄񫭗񐪟񂰊𑻎𘰉𰆼𡘋񨃾񂸎𙉿񉀎񍸙򀐖𨲽񠑒񠥨񱐒𕆐𷠥🃠񟼹򃟮񿷠򄿵񿳌񶟬򍞑𜫓𑾐񎹭𫾆񥶎𡳖򂈒𖼅񠈎𓧄𐈘𖈉񘊌𘏆𠈆𔻚𘀀񆼎𐈄𕄙񐈬񆉙򈈒𒮅򈈦𔎑𨈚𒼭񀨊𶠌𠰅񥹚𠢌񟠘񰊘񕰘𠡔𤠒񰇈𾀐𑈄𪲂𠈈񀍦𡸇񆌾𠰆񐚐𠈆񛿘񠜈𧐒򀇙𾠕𲵶𐨐🰝񐢘𡥎񰩛𭻂񐘾𞃟񲑦򍀊񊶧򏧭񄬴𔾀𵒂𖿑𵸂𦼆񿶊𲾭񘌆𔽘񹾊𦲐𶄂񚾑𗣼񏲤𔀹򎊭񞲥򎟭񹒌򎥪񠆊򎐬𳡷򎂩𤄡򍀈񮃤򌿚򁴩򎈩𑮺񂿋𳆂𔿪𕽾񚿫𑙾𶾦񌄎򇋶񟽼򍍔񷼺򍖓񏺅񪾲𴎂򎿻𰚃򄿴񺤊𠿷𱈂𼇧񲾊𦾊𲠃𺹇񛈆𤼉𺀂𖿇𘃾𦿅񹒊𞀢𲴆𚅴񔸈𐬀񌕏𐠓𢈢𔁃𐒉񋁍񐹘񜁋𐝟𢅂񈵑𑠄񕇢񎁈񐧖𝀏𐩩𢁆񐧨񐁗𐵠񉁆񫂩𤀘𑁡񂀖𧠼񉋦񓀢򏅑𸶯𒁃𺤽𓉀񁾒񐗈񶲜𒇀񟑀𖇀𵑧𑀋񐐹򉁪񐲱񎀦𩃒񳭌񼁖򀯮񀄶𜒵񔠣񃃦𠂓񺴉񐠕񑂨𠉂񴿾𰟄𚄞𐦀𠌝񐡸񖵜𰘅𛬦𰵓𨟂񓠡񉂆񀄖𡌐񐈌񀌲𭐊𕈃𜗠𠰄򌉦𐁓𾇤𠫿𤈁򅄌𤌹񷿉𢁌𧴁񈋇񕐌񎯌񰈰𒔝񠈢𚟓򀈪𒕏𸉤𔹪񘁈𒉙񸈣𬠂𤐋񲕌𠰈𲉤𠈓𒝸𠸅𮜢𔅬𖰓񀂆񀘍𔴄𴆡񛈍𚬐򈉈񖎠𡨅𰧌𠮄𞀙𠒏𺡴򉠽񐡺񰰗𐢐񈥼񐈉񐍤𧰓񠄾𵀖񐑡򍡞𨌜𰡴𙭕񐘈򋬝񐵈𛏿񡂜𙬀񀂇𑌎񐲘򅠭𐥀𱵋𰘄򀊬𬠕񀚒𢰓񭝔𐀁𠐴𤠒񰦮𨐊𑨂𦢊𠰖񐍘𣷖񵰧𑆊򌠟񠆍񓣺𔵜񰈍𐄢𫀓򀗄񲐝𠺝򎡮𠱧񐠚𽼦𐨠𸸝𰢔񫴜𰧤𞈀񰢜𺬘𰩄𙕆𐡫񱿌񼀷񁰦񓀚񩌊񀂶𶸎񰘍𰈰򂐞񰄐𦀎𑝷򏘏񀘠񡀒𑱦𬏢𢠳𖚈𠈅񃚎𑈃𜈰𔀘𙊓񠉶񉐐𸆄񬂹𗴄򈃔򍂎𬁊񚸌𮣇𸊌𓆍𘈄𦥅𨆂񄂔񽄌񘅺񕴏񐁥🸂𐐃𣢎𔊀񦮮𔊁𖡖𖰑񦮚𔨀򀯲𔎄𸢖𓀲𑠥񐂗𙈣񎂋𐪢񴂓𐰃񼂓𒡡񔂉𐢑񎂚񲥮𔂀񼃨𔍝񙤌𥿒񢼆🀎񟸙򉀏𯹷򏦪񿸍򎱝񧸌񪫹򀓫񣤙򉴆񜅗񷿙񞁈񿸵򏯦𧹧򈄘񷴋񖧗񷸕򌾶𢔀񢑱򁓷񮂑򀔌񶔫򇽜񎏺񧬍񫺁񹠗񯠄𦀴𰿴񇸺𜟫򍺹򈦭򃌉𓮐𷦼񂀅𷾺񲟿𳪞𘟰񗼡񪐃񇵡򌡅򍀎򏡕񥸸備𒭤𢆃򋩆񏇿򇽚򄯾񗻤򂏾񗼴𭯲񗽖𒿧򍬇𜆿򂜍񂑥򂔌𪚹򁤌񤎉򃬊𛩰𷻽񜡏񠛁񒐁𑛿🸆򄂃慌񰝤񯈈𗿆񢿼𧸂񠿺𙀅򏦥񬿖񚯺򉠭🼧񝝭王񣝝򏐌򇷊񍯱򎃿𘸟񻿉񷚏𿽝򊼗🻽񺷡񯹣򆂝𧸋𿷘𿸳񦿙񷽥𰳉𗸍򈮝񯶉𽹹𸄃񱽎𘻼򍴠𓻼𝾌񁨩𴴓򀔍񲊋򂖰񕯷򎦜𬿲𗽬񐟸񗻜񠏺𗽘𻿵񏕞񏠍񼕁񏪢񹉌񓠐񛎨𰄄񝗭񓠧𙞠񜀙񹬌򈡠񢱪񯀻𚎠񯁆򉜮񀄠򉝮񗀼𵫎񁒷𒆃𚴟𒍁񇾌񈁀񻴎𮅊񋍂𑌕𷿦򃤘񟼌򀵯𣼮򎹽񇽖򍥼񏾆򏥺𻼈򌈲񇼰򍷯򏼎򃀻𯺀񾿌񶮊𤿼𳠂𦼨𐯽򏴭񰔪򎀷񕎆𨾤񽦊𘿶񻦊񏖳򇼔򋰔򋼲򎂓🼬򌁮񷼒򏙢𘜅𤆆𘄂񔆤𙲬𝐉𰂐񎐎񁇒𰠌񸒔𾘍𰇦򏌎񨂖𾈌򈅳𯸏񖃟𰐕񄢆𰐈񴒜𷁃𙐠𐁀𕘯񀐮𹜓񠐲𗈊𠄂񀂛𻰌񀚣𣀆𐨁򄜮𘘂𦜦𙸄𷯝񰂯𛀈񀆓𸠈𐤃𞘠𛌃𯐶𘤁񄅺𘼉𷄜𐀦𒆩𴄐𓊪𬄄𓌁񈅂𑏅𤄎𔮋񐄢𓍤𰄬𑌣򄄠𘜎񘄤𒷁𼁄𞁘𾒆𝧄񌆃񒃰𙣪𱨌𘂥񪐒𖔬𐐛𬒍𿱗񻐵𿱟򏢣🫿𳝉𧟽񣾝񏗾񓾮𰯷򏂍񕑧򉟷𶷼𣎒𗏸𓬻𦗺𓼧𰗻򏎌𞔃򈎌񍃩򈒍𨺃򏎉𛙣򈪌𙸇򌇠𲟽𫾸𦏵򎾍񨈡򈂋񟅻򁿴򏏎񃼖򏍸񫼈񤿬𔳽񏷥񓱼򌠅𮔊񟿊𮋂򅾭򊐊񊍥񑐁񰲫񓀑򁅎񔠒񚹨𐄰𝰟𰘌𐌛򄀏𐴶𤐓𠆊񫠛񡕈𪠒񠆖񲐜𠉫򎡮𨱞𰡴𶔣񰷜𛿐񞇃򋝮񚀭򊔮񞀖𻤄񬠤𣤢񗠩񺣌񚀓񽻝𾲖𐠃񐖰񐁋𑡀񎁆񐧣𱁑񐑩񯁑񐘈𼁄񑓷𚉀𲕱𒾁񳡩𒎵򉔜𑿈򌄙𰖈𘄁񑏠𘔐𓃰𔁒𑃃񈄌򆄰𓼈򏖏񷼒򏉏򋼎򏴒𣼚򏒸𷼋񯃵򃿬򏄷򏼔򏎓񿼷񗑗򈊉𵄷򈃽񏗿𣹒𦐁񃺱𳿼𓽘𠯺𫾸𷯵򏎋𧓽򈊌𓒣򈎵𨏻񐃤򏰖𚊑𰑴𖢅񰐼𘲭񠐒𜘲򀐾𞘏񀐎𕒈񠐲𘶧𠐪𕄒񐑐𩰼𰐴🜹𠐿򂽮𰒜𫠣𰋤񧀶񰚈𪀢𰌭𭀾𐊈𹀤𰉥𘠣񒑬񅀫𓝭񛠘𬠥򁁎𳐜𱶴𰐕𵜴𰐴񕛨𰐋𙍐𹋰𩠣񰞡񎠎𼽐񂠦𰙍񍠬𓊻񹂬𬢎𑃆򃪃𑃠𾠙񑂨񞐵񑇿񛶉𛑠񾂑𒎅𘀠𘀨񋒇𑥽𓀺𑈤򄂙񏭑񌉅񘇗򌅍񵭉򌇊񑃽򌉣񙈄𙿥񜨄𽿦񜐅𥾵񗬄𝿗🯼𰂍񘨌𔮔񓜌񄁢𚸄𬃇񦸎򀄚񘌌𬁏𡠃𐻝񓌎񠂼񔘌񠁦𭈆𨁹𓐄𴁩𩜇𔁾𗘄𔄌񠐊𐽝񨬎𬅆񠀎𬁫𪄈񰃵𡄆𤂗𑴄𨂊񡘎񄃏񙨎𴂹򉂎𼓦񨰏򈄫񣸊𐬀񬸦𔈘𙈄񠆨𔀄𖣋𨊒𖓹񀨖𨓪𡰌񚠘𠨆𴡼𣠆𬎚𜁈𕪔𐈄𒪓񘈠𗇆񸂌򈡽😀𐑑񡬎񈋒𺨘𖕏񘉄𕚆𠈞𒌂񰈰𔉙񐆈𮯓𨋦𤚴񠰓񒖐𠰆񦬒𫀈񓰼𰈲𱠕𠉬𮀘񀐌𫠕񀦰𢠒򀐬򁠨񚼥𐣐𪄕񰼖𨬢񞀭񒎨񓻂𪁂񐘈񛁊񐣩𣁎𯑿񮄩񴃷򎃭𦌴𐿣𴤂𗧨񃽲򊊢𙞭𘏹񨂮𮈊򀆺򂱆𭠁񲐓𰡄𱠉񭀪𳐋𓢠𰊼𿠶𰩷𥍢񯱢񑃈𵙮񑪈𩸠𑆠񇍛𗀑𦝃𙀚񑀉𑀢񃎆𰃄𭁐񑂨𩁄𑂵񒗉𑀚𴑅𕀞𠺃𕁂𰥅񉂊񡳋𙁸𖇁𙀕񔹉𕨅񒂍𒥵򄂔򉤚𔒀񪧨𔊀񑣚𕲁𵕘𭿨񪈃򎩍񲿈𑿞𛏼񭿧򎸼񬇩򀄍𬞹򁄈𺌣򀔌𺌛򀦲𪏲𗭘񅟶𷈊𢯲񇽬𧯷𧼼𣿲񗦸🏱񀒚񎐖𠇐𘰙𠡚𢠓𠌩񵡼𛍨𰢔𚼠𐥀𙙏񰶘𺀤񓀚񪜪񓀬񏇆񐓣𿁄񐘐򀀾𛀓񪍪񒯨𩍡񑐆𩹡񑐄񉦥񑏤򋏭񒐃򅁎𻔏򎍎񕐫𒇳񌬤𔋤򄄚𒒡񸄎𑄨򄄜𒻂򌅐𑣈񜄱񕋌𘄄񨸢𽞹򀐖𖊝򀐹񤐴񟰫򏇈򏱡򎓍🱃򊙃񟰛񳨑𯫿򃾭񆟷򊲋𙌣򈌼򈐭򅿄񸆬𧼊򇾎񇼪򊃓񯹉񼿽𶰀򏪧򂂇򎙭򈰐򎱭𛗵򍀆𯽒𧿃񯮸񂃤񩳊򎊭𼔎򎶬񊤬򍀀񩸄򉿏𯻳񠾩򁏾񹸫򍏩񚖧񘯘𣇁𯻩񪊈񏈄񪭈򏥴򈆾񑏼񺆋𿺅򊌝𰡕򅔞񐈉𰆖񊀖񰓆񥰠񂘘𗀔𲅨𝠈𒨂񂚦𔁸𮁠𰂅𰁅񮴎𙿆𪓿𵻇𠃾𞴋񇸈񜘇򀄊𔒇񻿙򏚾񀔅𢶹򃫾𹐖񊴪򏡾𝀖𐈂򀅠񮰚񠋒𫀒򀄤񫠚񰕌񖀘򀆼񝐌𒽶񩐛𠤰񵠜𠈚𡠒𠡲򄠞񶀡𾼔🈝񐡨񌰘𰘅𠄆񑀌𑠃𝡰񠎴񳰘𘘃񊽦𠸉񬵪𐀵񘵦𰈠𙳞񸉬𓯞񘈠𛬞𠍶𕡓𠈶𘱟𨈞𕽒𠈺𱵖𸀆𬃟𬀆񈆅񓼌񰄋𮜇𘁺𥜇𠅺𦐃𒐊𐠚𤁁񲉏򌇍񦢧򌕍𠍿򌉌񒸬𙿢𤿾𱿨񧤆𝼜񒠄𽿩񥰄򏟍񔇽򌇊򅉷򌇊𡫧򌣍񫨛򌅌񥹎𞲖񇹟򎁧𿸵򎪔𗸱򈆂򂔍񪃩򀄌򂢵򂄈񰂫򂼍񮀡񻿩򎭜񏸧򋵛𗹝򊤠񷲋𥾄񀘔񬷁򀔋񞡯񷿑񞆞񷸞񦟑򊴌񣢚𾽓喳򍛏񐏰𲜃񑠙𩼢񜀑𻎤񾠙𸠄񓠒񳐬񔠢񉞦񒡤񐙈񓠰򇄾𕄤򈹎񗂑񏺖𓠜򂏮񒠵򏃟𑂿𡀆𐔈򀀎𠠚𨴢񓵂񝿊𬞊𣿃𯭐𢀡򌴾򎊩񞬪𲿂𼸂𙕶𘉿񝐯򁿶񴃑񯹉񀿷𶈂񼾺񐼆𤿴𓳼񏯥򈰐򍟴񯵴񢿗𯽕򅿍򄰉񛟧𯾉򀕵񯈈𾤢񯢑򌉸򏦭񙈧񑬬񙿇𯻉򍹋񯐈񇀠񛏸񗺵񑠿񶵳慌𺊂񏈂𗴩񮰑񣺪𯾌񸡋𿽴𚌩𰡴𙑞񰘍񼉰𐥀𡡝񐡘𴙇𰩄𜷾񐠥񵩶𐜮񒁈𳂜𑠊񐭸𻁄񐙝񊁆𻗌𓝀񃥌𒆟񈫤𦿲񷐊𘿂񈌌򏞔𫼈򎗗𣼆򏲐񗼌򍣘򋼖򏏯񗼎򎓹򇼕𥿊񨄒𺠌򁥱𾸏𨃽񇐏񐃳🰀𔜁򉝆𘄃򋞲𛸁񼝠𘼄򈘦𘜁񜌘𘸄򌟦𘜃񘝤𒀘񏤭𰄎𒸚𫸆🟠𙸁򉞢𘴂򄜒𐀘𑙋𠄐񄘛񒆪򋁰񻼡񻉿򈮍𑊣򈲋𾟯򁿨򋜵񗼌򏈐񇼚򏓺𓼖򉉏񿼔򏎘𓼀򎕑񇼎򏣐񫼚򍃫񸊋𥂙򈊌񶸓򏇠𦏻񋿞𠷺񓮣𗷸𳾗𛏹񣾧𥟺𣰚𒿹񻼍𳷼𓴅𓟸𫻮𬯺𥎈񯰥򊖵񟱣򋕁񿰯򈩂񟰐𫎬񰐴𤠋񠐒𕶓񠑂𔘰𐑈𞎧򀒮𕜗񀌆񐇌𮘈𐧗񵐕𥚀񳐮򍇾𰐢񰡜𘅐񶠅𱠓𽞔𘁰𖂯𰑬𗆇𐐸𲟰񳐜񌚖𱠾𦪪񞹬𽟓򊧹𭨡񧿁𩒡񰈊𣪮񜃤񭿬𚄔𶟛򋈾񝟗򋇤𕅟񳇑񽏻񟻛򅠴񿺶񅈤派񛼘𦟵򌍋𞱣򏝝𷾵򎱱𰐏򉊊񰄯򇾠򆇑񟼞򏨓𷼪򏧖򏺍𬰨񸸊𖿅񍂅񴿛񕾇񨻔𑥼򏒭񲗦򍀈𯅲񯿒𬸢񸿑񯄳񁾥򉯻񑃇񕍄򉃭񤏅𸼣🳧񠌥񯤡񭔒򏠕򊘠񯘃򃐬𧯷𤜼𱏳򉃾𶋓򀣝񀎵񷾥񟇛򏹧򏆗򇸗򎯞🸑򀒕𗽙򌏔𷸇񦄩򂴌冒񍉦喳񤼘򏡕򋰪򏠽𺃃񙰄𿑄𯽭񜿉񮐲🿔񮠴񩿏𽦣򎊭񝷤򎓭򆤅򎋭򂑜򎃭񽋪𑗘𩦁񦝽򈎋񚖯򈒍𹄿򈢈񬁙򈊊𻲌𫾴񠑂𔬢񠐒𙠈𐐸𬰖𐒦𥘒𰐕𨍲𰘁񌁅񴚹񉿩🰵𲟨񿾕𪿢񿹐񪟪񿿝񭿮𿯷򉂎𠐫𐐁񰕹񛠩񰏼񈠆𖐈𰑔𶏐𩠣񪸼񑅆񃾇񎀣񴙍𬰧𘂅򅆰𑀎񧤠𕄾񗯕򌇮𜳼𡿺񪤆񂭜񇸑񢹹򀅨񝿺𞘣񯣁𦧊񕭥𰊃񔐃񊧥񭎊𶑈若򊀹𱎂𖿅񜼇񨿳񸂊𲹘񩟢򌀶񫼊򏴮𛼖򏄐𓹿򀿑񨴊򏓶𛼲򏨏񴀀򌋋𚥿𥻪𫽜𴇽𫶖򀒡򅊾򏰑򉘞񯲥򎰝🣺򃺑𝷸񓼗𩷺񓴟𠧺񓴖𧧺𣸑𪷽𣼬𝿹򋸓񹱏򎏴𳇼𼳃񳇼𩬱񱈊񼆋񰈉񘱧񰸊𘨟񴸋𜴏񲸊𜤟񵗩񸞻񲈅񔮷񳐞񥈪𱠏𝺐𘁸𪒰򀌎񮛉𐐸𣜑񰙔𖪸𠀃𨂴񊨎񈎶𰸄𐤕񅫎񀖂񌠈𑁿𓱉𗒂🰣򏢨򏳹򀉁񏲡򏦠񿰯򎚶񏬅𫼅𚿻𝖌𯰝򀗳񵕼񴚻򎩣𩿤񟹻񉂕񾱞򏅛𷙧򏅝񢉀񏁵𫚜򎠃񿨭񛟭񼞋񅀕񵰅𐟲𶌃𓞚𕻾񏲓򅛖񏁵񾣩򏂝񱓰񏨿򄚍𔟴񁙅񂞗񥅉𛛬𱽃𪟺񃒅𚟴񡞈񯶸񴹑򏽝񹶥𓳱򅾖񍬘򅾎񦩓򌇍񦽞𙿆𤳾𡾵񭤆🏛񇸊𗧉񰈐𓨐𐀀𴁼񤤎𔂢𝼄𨄊񖨉𐎄񲯰𓀬𖎴򌂦𐮔𾂉𑢃𒁀𛀙񢒋򁀠𒳁񨨻𪂃𓩲𾂓𐶾𤂂򁉸𔒁𔁶𔌃𞉲𑀈𑦰򀂔𑑡𼃴𑡦𦂃𒏡𸁄𙀡񐥈񐄈񎱢񑃨𧑻񑂨𣖖𰆤𵧿𨆤򂆏𕀐񁮆񰎐񁀫𑃠𲀃𕂳񡏊񐚼񁙇𖅋𑼁𑯄񊂌𓳴񄂏񥉜𔋦񢠎񵾹񍕷񙽍𮏿񕾶񐄁򏱍𕠑򌕋𒮣򌉍񝍹򌅌𚽴𝿄񛐄񻇐񿸙򎏥𯸏򎘚򇹫򎧠𗸭򎢌򀔌񼅳򁔈𣰒񗶎𞿱񇽐𣏲𗮀񯏺𗾰𬏲񗲔𓏰𗸵򇠵򄨮񏠍򃌓򏣅򎩤򏠾񆜪񐐉𑈟򏡮𢔕񰡜𘄪𐬰𞁦𐡠𺸒񰬼𙨓𐠐񣙙񐐊򊟅񕯔𩣡񕯭񉝥񕰄񘧧񑐂񒲇񐐀񚁇񒐆񠦉񖐄𽯑𯺜񌿆卑𮿃𐝣񫁌񐻯񢍊񄑲𒉀𵍆𞁧𲬆𑵢🼖򎓻𗺿񟳖𣿑񶳇𣾹𥇷򎎌񕋷򈊈𣟭򈎈𶑛򉶌񋔁򋪊񉷉򏞊񀓡򉎌񌃭򉞍񋃉򃿈򎔍񎱿𰐏򈋟𙇸񳩏𗟸𳾠𸇽𫯐𿧽񣾥𿏼𣶐𳟹򍂌𖻩𣾗𽗽𣾪𧷺𣷬𔯸𫋸򀓹򈮰񏰙򀴠񟳃񹬼򏰑򅘣򏳡񺰜񯱝򂞙񟴳񁂕🲓򌆛𯲍򌶸𯱅񲪐񏬄񻴛𛷹𣾸𙿵򏗕𼟼𳿓𞗹񛚷𰏼񣼎𙟸𳾨𗧸𣿌𜧹𭜵򏵝񅚅񰽉𽟤񮷇𒞦򅪍𚫔񙾌񋮫𱾶񦫏򊀀񍻹񟾐񎽜𕾀񎉊񩼩񨫦𜆾񮅑򌅍𴹈𿫌񏹏񡃋񟲇񡾷򇩲𘩙񸂍𔂴𬐆񠄬𚠄򀁖񡘎񌂅𩜆𨃷񞼌𬅩񜄌𬄔𔀄𔟉򉘦𘥇𨈖𗐊񘆈𬈥򈹺𒆆𠍢𒉙񐆈񈇨𙐁𐏢񨜎𔂖񏘪𓘸𸀰𞶼񡸌񓬸𠈶񥠝񻬞񐣸𠽳񐣸𛏿񒠒𙬀񐠑񂱦񜀒򊀮񓞠򀁔񑒂𸁌񯴽𮿂񃳖򎄭𲐣򌠂𭚢𣾡򅰌򈁭񔚒񺾛򁏞𱖣񏼭򊡟񏤭򄧖񑋔𨍁񜰅񭁊𯺃𴿅𯶢𷿓񯖍𮿔񯸛𞿁𐘹𚀰𡀏񲣬񀄒𡊢񒠟򎡑񐒑񄁕𜷻񋁆񸁀𒍂񌢎𒛁򄜄𬀿񒮊񶁗𛦀𐎀򇏟񐩋񳑸𐠅𐒢𡁅񸵺𒍃𷱮𒉀񨤗𒆃񗕹𒛀𿲸𑠬𐭲򍁐򀣃𒉄񈒎𓘀򌥔𒔀񟛾𚀲񜖊𐾺𚓾𐿱𘭾񴾺򎼒򏄐񇼚򅝲򇼥񡔍򈂋𺗷򋆍񮃭򋆵򇐩򎴚𿽧򆑾񋈃𤶡񵗷𔡟񰸉𔵟񰇸񸛻񰷺񤒹񰸋񔗷񧼕𸜒𿰧񜨟񟵎򍪽񱈈񘜗񲰘񵧜𱠞񕨘𸠊𐷰𷀈񗯪𰌈𶠦𰋰𭠣񄂁𑃀𸵙𨁗𔠁𙃑𦇂𰄄𵧇𗯍񜎉񝢜𔎄𥡶𔂂𛃸𔊁𞄦𔋦񓤌𮯆򈈦𒷆򀉆𒮭񀨊𷥗񀌃򂈑𐆊񅐖򀎬񉀗򊞋񏣀񊶅񝀸𳅤񓀛🨰𗠠񺌌񔡆𧽅񐜶񒞈𸤭𒁀𻗶𒆀񕡭𒆀񐬖𝝤򄄜𓇂𬄎𒇖񨘒𬲪񀂱򉓓𜜀𱐈𜘰𱸂񆷨񡡫򏀢񼆘񦦋򌁶񚠄񩾋񓸄񕯆񢋾𡾳񭠇𱻻𔋸򊓍𭎃򋽔񎷝񩿳񎣽򁾡񏞚񵾔񏛬񩾜𼝅򍾎񎼋񙽧񘟞𑦿𓚬𠆀񏴔񀘏򎠇񞇗𡽘𵭃𓙋𦜀񯹹񦕋𝀐񵍍𖁖򄕏𕀝𐂁𑀱񢠋𗀠𠑃𛟠񳄋𡭈񙾈񍺫򃾑񊏖񻾔񷤟򌿍𚔇𭾄𘻼𾧌🸉򌼨񗸕򋧞񧸋򈞨𷲃񥻍𔏼𙼩𛟼𽆦񠄉𩸟𠻾𿀙񗹍񧙈𢍪񶰂𧅜񤯺𕣺񉿽򆨘𿿶𧐾񧏭򍣫񚒏򀜂򊢥񿾹򍰤񧸋񶤞񷸮𬞙񷿭򏑠𷻉񏭟񷲋𱾎𜛽񚫓񧹣򊁺𡓼𰕃򀄋𔒟񻾐𔴊𸈘𘬗𨆂񣂔򀈢𒛘񐉘𔖅𸉀𓛈𨊆𰿸𡰆򎯶𜁐𓮃𰉔𓊘𸍸𓑉򈊁𯛲𷶊񦏺񇽨񇏶𗮴񙏸񀄬񐀘𠞊𪠆𑠇𒒐𠈄򆓶𦝂񮠊𕰊𭕒򀄦𾐕񰇏񱡜🉕񐡨񘠚񐡸🄎񐐉񽜻𐡐𠽚𐡗򉥙񯡁򎯏񑀕򁅎𠂢𞜪𐷐𹩧𐣰񴼨𰣛񔅁𐦀𠠾𰢔𢤒𐠐𸸗𰩄𣬎𐷔𧔝𐡐𾄂񓀛򊾮񝠱𹺤𠄒𣸮𐐂𰔴𿠖񐅞񖀙𠕲񨐝񐌝򂡞𩹹𰡴񥔒񰣜𺄒񐠘𙙘񰣜𡼟𰣔𜨙𐡐𬁔񐠘𩠍񐶈𠳱񔠤𙉀𰂴𜁢𰢔𧼯𰠔𥸤𐧠𜙐񐠘񑐶𰡔𚛡񓡂𘻀𐃐𘌣񰡸𢆢񚀥񙅨񗠘񘭈񒠚񋐦񖠐𚋀񡀣𫋢񝠟񰁌񔡚𑎠񞀪𿅇𐳣𻁇𐘸񵁌򌶦𒆀񡋠𮃟𝶂𒀸𾒆𒁆񘲊𞀼𸺆𮂓񓠊𞁔𱸅񐋈𵑖𒅃𬕋𒇀𹦳𒔀񁗡𒉀򃕿𑠃񐡻𦁎𐚁򆀎𕀘򀱮𰂔𘘕𐡭񘙈񔠘񘯨񗠳񧺚𔠚𘭠񀃶񸈧񐡙𙘦𰨔𱈓񐤂򉗎񓀮񞡔񀡇𒇟򃫬𔿰񰰊𖿰񾪊𖽯𚱾𕻆𫼈򏗛𻼌򎔷𣼄𽞅𜄃𳎀𘞣𞨈򀂟򁒮𖎧򀑃𝆠𱡄򃊶𰏼񨠫񐒵🠠𰝃񵃌𭟋𤀚񠼊񐍨񀱦񑃷򃙶񏁕򈙯򏀝񰫛񏄕򃲓񏀆𠡐𑀡𶁝񑀩𴿋𕨱񖂍𐥒򂁎𜁂򁴏𗨵񖂉𐱰򈂕𐩅𼂍𖣠񖂗񶼸񄙚񏸊𒉉񸈨𕒃𠈚𒓍򈈒𰖎񐌬𓘄񈈚𙦑񸈰𒮋񨉂𬎓𨆂𰁢𽙴𢜜񨆊񸃡񡼊𐳠񘔉𐴆𷾘𬃕𧤃𐢀񰢢𒀓𓨖𨁂𝀷񡸊𐇀񐘦𑇠𩻰񑌈𧊍񑸉񐱨񑆷򃊇򏅽򅫌񏁵񦷁𜟱񡆉𒟳򂖍𐞫񁞅𓞾񟲈򉢲𓀈𒣑񨂢𐱤𪀢𚀩񯺓𐶕񪂑𐮭𔨁𬈀𖨀򎃰𔆿񛍃򌅍񘁏򌿍𦁿򌧌񭦇򌇷𚃼𑲴𘃼𳟆񷹩򌉡򏿅𞉧򀄊񼵫򂬌񦧙򀗸񆯻𗾞𧏲𷴼񋿶񇦤񖿸񇰰񚏿𠌬𙠄𑘃𸈄𠱴𠖚𫯨🠗𬸵񐡸𚱨𰠔񊜣𐀁񊰙񰈍𐆈񐠈𑸄𧱕񀢒𬰆𐾊𿀖񐑡򍈎򀆪𱐔񪁯񰠜񖄖𐣡𻬙񐬸𣥇񰡜򄪸🹧񻧟񑯇𸶣񐐂𶑅񮸘񂌥򈐽򎌭𖱠򎝷񘖆񊼦񾔊𘴁񒢆𘿮𔅾𘿲񝄆𗳊𷼄򈢫𹆃񕄻򈂍񑾍򏞈񟌏򈂉񌄉򈃕񳒧򉐋񳈄񈛥񾬫񡁙򂩞񏁵𡠔򏁜񬰹򏊽򈡂񏁕񴩸򎠌🲰񧿪🴼𾟨𿺈񌟦񿽠𡿤🰼񊟭𿩐𼿥🬼񈟦񟬰񻟯𤶩𔀖𱚄񰥃񁢇𤀙񁵆𰇤𨺡񑃨𮱟񑃈𨥬𰄥񆷥𬁎𯶦𔳿𤂂񰻚򄁑𜄄񌃏𖈁𐎀򄅈𔎀񖄈𔂂𔤨𔼂𞅸𕈂𰌒𔨀񦉼𔊂𿤎𔚅𛫴𔂀񰢢𔎀񠠎𔜃𭡺𔚀񑣚𕄅񵕠𑼑𜏼🫰񂴅𔏏򂝨񹏼񰇒򅰢𰹸񭰚񠬁񡧶񻼌񓀗񛲨񒠧𱤄񀇆𤄷𐈃𠄄򌰞񠫽񈘉𰖬򊐠񐉎🰌𠈟񣜍򍜈𜈟񳼩򁀜񯶈򉹯񭔆𑩃򎈜񸳣򀛈񪪡򆴊򃢕򎜆𚗿񳿝򏗧𯽛򄻨񯲉𕿛񦨂򏭌񢋽򋀂𺱉񥾉򃞚򃞍𘚀𳳃𩽧𛿺񏛜񉼥򃟀񓇇𜞲񓸆񯻹񠍫𚚲𒓿𛗘򃓍񷜽򅕍𠔜񖺇𵟖𓨿𭚍񠪉򆟈񠝉񼝂𱧂𯻑񆨈򎐊񳏰𖿠🺉𧟢🳈񱿬񿼕𠿢🹺񱀛򌚉񏌵򍊽򏂜񠈕񎰃񰈝񞠈𒬹񠠫񐉌𶀥񰊥񖀠𢀫񁜆𱤭𤠂𱐴񙜘𳪑񥠢𒀥򍎞𰐊򈽮𨄒𚌊񰒄𔌟𠀃񐜝𦀊񈆵𖐈񅸤񀌈𠋰񀨎񘋜𧨆𑈂𞋰𘤂񐔠𘕽🊗򉊌𼶼𳷠𾇼񳾙𥷺񣾢𕷸𕖌򏰩򈴨𯲅򌘺񯱝򂹀񿰒񘧷񲧸񀑵񰈉񰭛񱈉𘦏񲇫񢀮🾹񎿨񿱀𥿣𯋦񏋵򌈻򏁽𪏻𐟳񔅇𔟌𰱃𔟼񒛇𐫛񌇅񹮽򌇍񾂭򌿍𒌷򌉄񚙌𙿚𽸓𐢧򀤊򄴅򀛶𔏗򁄌񭘚񇽠𣯪𑈙򊲆𡰓𸺼𐀤񗻐񸈨𙢃򈆎񜆄񫨌𑄌𥎞𑀔񏠼򍾎񏴹𣾍񏳼񡾎񏭡𔈄񸌪𐀈𐻶𤂋𓨴񴁬𙂟񗗈񰌍񑻻񐐉񰯰񥀊𓐯񡰚𐂉𮳞𰨂򄆭񲷰𠅁񰈋񜥷񰧿𷈤🶵񒟫🽝𺿦񿿘𛟢񰘠񺀔𚀄𕽠𠁣𮑞𼰉񸲌𳠎򄏾𳐣򈟮񌀋񑯈𨂊𖂊𰐓𻴳񐨼𲠧𰭈񆀩񰍸񅀧𰔝𪠧𐥬𾠥񰎣𱀤𷁉񑆨𤵟𴄙񧈋𗀟񑥉𑼻񼋋𔇍򌙍񔻼𑾘񼈕򍞨𷸠𒚹񁨈񆭶𠏨񊠗񰈦񡀛񷽑񾢳򃰜񏥭򈿔񑯲񱟫񐐆񒐧񻕾𒿀𯳪𵿊𯩺񰀇񁶱򎄭񡶆򎗭򃱪򎃭񿓻򎐭򁡊򎀭񖤰򌠊𹲻򎪉񾪊񊿓𰼂𖿶𙃾񄳭񯇶򎩎𛿚򎨝񧼎򌨇񑿤򍘛𿼚񿲶񏼖񱤷񷾶򏞶񛻇񾹂񑬄񏰥🃴򎒨񊥡򎃭𐥅򎗧򏣛򌟭𮢨򊌪𿦮򎑫𰛆𨽌𸘂𲽌񴨊𔿱񽬊񂿾𾚂𐿳𐟾񣓊񛼒𑊣𠄐𑪥񜄚𙟂𸄆𑝤򀄜𗙭𔄋񌃎𛌂𰅨𛸂񟇔𒀒𚛜񈖵𙘈򉆯𭸊񈃕𚰈񀋌𵀌񈃓𤨊𸃠🨆𒏂𞠈𸃨񁀎񈃡𜸈𿔔񀈇񆜌𠑊𕰖񐐾񁮶𰚅𤠣𰟌񔀩񰟽𳀤𰑎򋀮񈶍𔚻𠔁𓟼񼒌񣇣򎫍񫭉򌇊񹮽򌳋𒅙򌇌𑙁򏩡򇨟򍊺𠕐񣟻񍽞񯣁򎍠򏬩𶙆𯽔񟿍𯋳򇀁񯱵𸿖򃳛򎂫񕎂񠾋𕏾𨿫𑍽񏴥񵦩򎖭񤧎򎈩𡒽򏖬𔷺򎑫񹤡򎂬񲃍򎃭񣑊򍀃𯑳񂿌𯔬𒾿򈮦򂠭񐐂񢎉񔏘񀖥񕏸񛌧񏪳𢊁񕏳񁘅񛯽񐮧񔏲𘼟񐉅𰒃𿹻򀼥񯤰𩴣敬񹌩񏦭񼝒񯡚񱕝𐠐𘥶񐠘𚺵񐸱𕁆񸽲𒁉񒔊𞀫񱤎𛖁񸄎𘣹𸘆𻼬񀃱򂔮𚊐񰓼𝷬񱝀񁠖𗀅𠾒𸐊񸈼񌌺𨀂𓐆𑒠𱑤򄌮𰐊񘶈𱰔񋢩𰎜𢠧𐬜񬠢𭠞񬎺𐃘𔴵񀄇𘃞򂐾񜤘񰀌񘟫𮰊𙄵𗀄𑜅񟉔𘔁𓃰𘄁𪎒𝐆𖰸񫕿𺈁𝚠񿱏񻪼𿱇𖦂🰓񩗮𱈁𕃏񿸄𨿑񷐑𴞴𱲱𘩐𨁂𖽺𱠌񄑖𱰉𽤄𱺑񔀫񍑇񑇨𪺈񑄮񄫑𑇠𷑉񑪈𮣍񐐕񪙤񐀊񰏕񒠩𰊍򉀱񰍐񂠦𱉎򊰐񳊛𗇏򌕽𹟝򆩍𛪴񿾎𐺕𔂆𐥟𴂄񘣠𔎁񝅲𔞀񷢞𔅓񥤆𙿫񐨄𡾌𛫼𙾱񡌆𨁽𗬇񔕞𧌆𤞰𓜄񌁳񕔌𔃡񧄎𔂋񟸌񼅟񟼋𒀁񇌴𔊁񉄖𔒁񉂘𓀈𐠧񆂌𐧥򆂜𑃕𘂇𐪱񨂑񡤂𔒁𽥬𕂀򊁤𔒀򀤞𔒁񉃲𔝧𺠄𱿈𠳾𙿆𤷾𝿥𙫼𑿈𘋼𜆳𙈆𴄚𓤄𦼊𰈠𒌉񈉶𒓐𠉰񖅨𮈋񑱘𠎐𬠕񐤥񅣳񈦆񓀖񧟌񐚏𞁀񖲍𒉁򀔣𓝀񘓾𒔀𽑼𓔀񃽭񲁏򅔜𑒁𨃂񁝧򈄜𗋡񘄔𑉨񔄒𑀨𘄚𒕋𜄌𕈼𸤆񗋬𘼋񕋴𘼁񖑔𘸁񌇒𙸃񺼄񘒴򎠑𕀍񠄊񀗕򉔮𪽴𸐩𕣀𠁂𕺇𐞈𠆎񀓞𜌘𠐭򌐔񯰝򍹈񟰣񴼟𿰧򍔊𱊝񘿨񿺥𾿋򎊫𧟽𭸃񏋕񼲭򏅝񏫥񏄞𔼿񏟖񤑈򏴻𭑽񎰃𾍬𪿉򉸃򇁰𝫹񊿦𞖑񫿱𽞄𸟋򌇝񃞻𾸊񱀛򊺒򏀄𾪕𸟱񟨙񮿫🛠񿟯🤹񼟓򍇾𠫑񰽈񡿪񟤯𠟹🰛񍀕򁪆񏅕񶚪񏁕񽒧򏈝򅋠񏁕򄘗򏆃񪂫𒕑𤂃𐮳𬂃𕚄򎂏񲦄𔌀򀪀𕳐𔬄𔔢񞼌𤁃񢠎𭿨񪀆𝹡񜜄𐃂𮰆񄃎񓼌𤂁𭀆𬃿𒐄𨃧񻆌𬄀𪜃𐘁𑫮𔎂🯈𔎖򉣚𙀈𐲓񠁪𮀜񣂊𰋯񠍻𭟝򍎳񣀩򌙌񴠱򌂎񯁖𓀲𑂁𤂖𔮿򌂎򄊠𑀇𐱴𮃚񲾈񈁛򈸲𗏼񢠓𓬱򂄚񥀛񰇆𗀓𐇲򃠞𠋸񁀎𲨆񂔖𔁄𓉎񐈜񒲳𔇅򄃻򇗌񚯸𷳋񮢑񸆼񒌺𳛃񏻵𺜣񐉭𻦣񒏏𶧍񯙪𦿁񾇄𩮁񻎼𻱃𿽋񸓃񐏸𲞣񢽣񐿉񯵿񒙱񸚊𐽩𚱾𠿎𵶂𐿶񕐆𔾲𲞂𕓤񻼡𽗧򈊍񈟹򈊍𽷌񫿫񹰏񾘎񿳁񇋫񟹰񈿩𝧙񉿧𫑆񏁐𨳟򏀝񎐋򏈝򁩥񏀦𬺭𐰂񇘫𑪀𱿏𗀞𢲃𫫴񐂉𑺂𘂛𑣂𐂁𑔡𮀢𞀘񐄉𖀶򄂎𐅃𕒱񑐨񃛆𑌞񀥆𰅤򈹪񑏉𵰡񑂩𓐹񐐋񨯨𰃆񕧏𙀔𮆏𒅾𴨇𲤐𔂀񪡺𔌂𳁼𔊞𬵓𐑴񩼆𝿗𤿾񕿛𼉝򎏔𧸃򄧑񯸛򎼔񗸑򌓛񟹔𓅍𰈠񓡳𘀤𕈟𨈞񔨶𤐌򄙎𣰉񋨶񰨪𠔜񠠆񀠒𒸃𒼨𠸆𸆼𠸄𦭲𠈄𺍔𡈇𖦨𠍸𧐔񐅸򄠞񰄠񵰜򀦪򌠟𠇰𬐒𠆎𳰔𵾉񘘃񕷺񂯶𷨍𰤛𽱷񏘃򇹼𻐂񣤒񶿽񗻖򆐌𠈆𚠑򀄜񾀪𐡶𪰒𷰐񐏸񗺺񚯹𛓄񙴻𣿈𯭓򆿒𯻓񭿜򃷅򎌭𵊄򏸬񑂛򎀭򊁚򎕬𾿣𼿦𔥾𐽮񴼊𕨪𓼖򌯹񻼒򅟋𘁾񎆑򈮉񘸒񛸭񀿾𓾡𠷺񫾍𝷸𓰦𙗵򎇕🧵򎊍𬷯񃰵𰏼𳶔񌷾𓺺𰟼𮞄񏰄򃿴񨐝񏓪𴷳񌄕񵺨񢟪񿚗񇅕򃁁򏆜񴁂񏂕򁡇򎠊🺴񔟮񟹬򊿮񿵌񬟪𥙷񏋵񷁘񏂕򍰣򏀝򌈻򏊽񡪬񏀕򋊾񏀦𹫡񑃊𑨺𑆔񽎐𑬢񶂤񮖶񈂽𨔆𨆽𕜅񜂞𧌂𐤍񾁺𔊁񝢪𔂀񲏰𔎀񽤄𔝖𡠆𔃱𠴇򈂔𽈈𔗇򈉊𒿃𘊐𢸑򈆏𜅷𓐄񠈯𬠆񰄝𤘃𐌀񮢜𖒰񁀭򊿃񏍺𡾍񃡈񩽩񯖪񇧅𧞲񵧊򏳓𜱥񎰃񿰑񽿰🹹𱟦񿲿񇝕򋢱򏋽򅙥񏉵񣁀񏀕򂩘򏀝񩨣򏀝񛡗񏁕򅩚񏈕򍳐򏅽򄒱񏅕񓈍򏀝򊙹򏛝񠦓𘟖򆩍𓜠𼢇񍾙𥾕񏴼񿾏𗠣񬃃𑀠񌂓𓵔񔂉𜾤񚂕𑎭𛀇񶭲𔸀񺡄𐀐𕬤𞀀𢄸񪲢𘾛񔇯񡄆𢫕𷸥򎉓񧸋򍧒𯸃񷨠񧼉񝥸𷰆񇿷񇽚𗟱񖼪񕯹񗵤𣏸𨰠񏢍񲙑񏤝𴿻񭏊񑡇񙐁𑙿񙯰򀧍񑍠񱏋񟯢𺁣񑍻𐝿񘐁񲠫񕏂񢾩񕐁񪜉񘋬񇑒񯲹񊀥񳒬򎋭򂁀򎄁񱌈򏥬𻡣򎌭񟁰򎋭񹓥򎌭򈒽򎚬񸓦򎒭𕲆򌠂𮳲𜿪񯣤񦿘񯱋𩿊񮂂񮿊𯵻𔿉𮦲񟿐򁵱򎂭񷱜򎊭񷔩򎄭񃱸򎌭񕃄򎩅񵐊𘻤񔺆𐽮񵦊𗠟񈊴𥏺𓿎𮷻񃺛𚧸𫼚𴇽𣾧񀿾𓿘𺏼𫽗𙗹񃸝𧧺𳺖𜧲𐘁𹋤𖀣񒆌𘜁𛖸𘔶𯿪𸈃񸐔𕰑񀑾𗨷񀐶𔔹𐐰𔬎񰓌𚂣𠀂򅶿񀌃񹲕𛗳򏢆񷉿򈂈񸔷򁽸򇸸𷼘򍢫𾵸񇊩򉾌𡑝򉔓𾄷򍖇򎛍򈁷񑑟򈊌񳏋򈢊񟾁񻻑񾕓𴤳񧸽򆚬派񣚚𗏹񣆝񳐧񽚉񰨅𑀯񰨇𑃿񯹋𤜐񏲱𿔬🳓򍔵𯱥񺎙񯱍򎼬񿰟񜜫񏱆𔫴𗾳񌫽𰷸񰨛񰨊𰌳񗾋񄖊񯌅񷛼𳇘񭅉񵗹򀥝񳄫𔬟򋖷𽘣🽻񙂯񯲕𱬏񟬇𻸥🇹񛺋𝏹𛾛𺏽𘯕𔟸񡴰𗷹񃻷𩷿𾤛񯷝򅂩🯿𛸓𗗸𓾖𼟷򎦅𭑹򉘤𬑭򉦊𿐋򋚍𢃵򁿾򎥑𣼎𑏅񐃈𮀹𓺁񐋸񮤜𒊤񤄗񌗊𘜊񏴎񈃺𯸈𐰁񾒰𘄁𽘘𙬋񞈨𘘂񜯠򀂱񥐷񽢼𐁀񸄑𰔏򈎸񯰝񿧵񧿅񼊍򏳡򊬐𿺯񼬿񯰝򅏂𯲽򎊵񿤊񃸿𮏺񶎻񟲛򈞂𰈁򈘽񰸄񃠪𪑚򏔝񛁋񏀕񦩁񏁵񺨫񏂕񲙆򏋝򃢎򏁝񡹲񏁚򂒍𜟵񤭉𒟨񣄉𓟠𒶿𛟚񐔇𹟤񒭇𔟥𐙿񁟶𥉁𓟠𲛃𯛜򄹌򏶝𾦫𚜩񐐆𯺑񐫸򏪮𠢥񑄨𣁫񑇊𓈿񑃈𬮉𖀞񱻌񰆌𥢻񐀌𰍴𲠄𕰉𐛀𱱂񽜜𨃲𕾧𠑪𩄥񀑎𜲞񠀌񠄶𐘂𐼂𤅖𘜁񏲮𛦸񇘎񀂐𛘈񀆈𖸈񘄷𥰌𘖎🠈𘅃𪈊𘄗񸐼𝄨񰓌𖔷𰔕𽫚𱠮񥈪𱐏𽼴𲐋񑵸𘄘𬆟𐔐𡤰򀐶𗶈񐓸𳾓񰈌񘄸񇠎񀗿𰸍𫫩𣧺𳺕񅿾𳾿𷷼𣾻𨏺𓬓񳐧򁘡񯺿񈒕񱇾𜎿񰇽𹟓񳇮𨕱񴷹򈕝񰷹񍈕񰇘񠥙񰧠𜚟񰸊񤉉򎧺񙱷񧽵򍦩🱣񼦣񟰋򂀗񏰙񸞱🣿𙤙𝐈񈆂񋘎𘅍𱸆𐴇򏈮𐀥𳽄𑈃򂜲𘞼񮺱񜟈𰛀񕡄𿽤𼟦񟲬񨟫𞸃񇂕򋳆񏂕򁩤򏈽񱘴򏂣񰢋𜞡񕲇𐟂򆗍𘟤򀲍𒟴񷓋𭟙򆼍𠾔񻾴񏸛𝾄񎊅񳀖𓝒𪂐񶥠𔌁񵮎𑀙𡹭񔁅𤥣򌭣񧰆𑽏񓠄𙿜𚻼𑾌𓏼񝽶𩛾𝽓񔜄򅼭񫰆񝾷񒰄񑷺񨘆񹿘񟘄𡾃𽸑򎖗񷶋񍾯𤧾𹼦񊨏񠪛񇸳򌓭񧸻򏫞𿸵򈻡򇲍񥺦򇌍񢒡򀄆򈈕򂞝񖪟򈰺񯐇򇭝򋈌񧹊񐯷򎤊𬎡򁜇𰯫򁔌񆇍򂄋𜊷񻽡򌆓𷸅򊾘𗹙򊌐𿴂񩽡𕿼𡿤𖣼𽿖񨠆񁾛񦈆񝿘񣸆𽺏񘜄𑑚񗤄񵰍񖼄𙿌񥈉񅿊𙧺򏡍𗮍򍣍𛤉򉀂񎭧𯾳񳫓򌁍𳪃򌭍𞅹򌵽񝌄𡾊𪣾🏐񧸋򎞠񇸈񪡩򅈟񢁊𠸎𤃲𠰛񠍢𠸅𨷒𔂐𪁔𠈚񝼶𧈆򄙎𠨅񰯄𡰇򎈆𮅰񀠖򀳾񑰌𓈂񢯢𠰄񲈴𠨄񆚞𐀴𗆆񠈦𭗕𸂄񢻑񈄆񘂺񕴌𔁆𔘄𨃓𙠂𐖀򊁤𔂀񵌺𑁐񿎜𔊀񕃴𔨅𙗩𐞂񳈔𔞀񓌞𔈿񔦛򌇍򅶓񴃍𑸃𐤀񝌄𔦿񹧇򌣍𑊱򌆉𼈅򏞭𿸵򏰻򀔋𖒏򀟤𗟱𗼼񁯸𧽟񀠽򏁃񯠑򎤓򏡕򈄙򏡕𳋟񯰃񐗧񏸽𡤢򏡅𡨎񏘄𦻺񜿫򎄇𓮝񧹬񫯻𷿈񝟯򉔌𠆡򀄉񉭍򉻸񫾚𗼤񮿻񇵢𻟷𧯊񊯩򎌊񜺟򀤋񬅩򀣴񞣗򂔀𼇃򃌊񎬵򂔖𧟱򎜌񔆯򀘑𲗄𜁫𕺐𠣓򎡹񶡌񐑮𺁄𾂏𓉀񋧎𒉁𨗴𒁀𶑍𒅃񀜔𢄛񸢎𚀤򌥐𤧦񘄖򀯏񰄎𦄸񢀩񕈠𘚻񈰎򉀥𞠈񍆩񠐲𜞽񐈉𨃤𘠈𘂣𗸋𨈀񇐎񸃷𥐊򀻙񬐝򎇉🰣򈒷񯰭򋈻𯰝򊸯🴫򎲧򏰱򍴯񿱏򈼦񿲗򆰥𿴌񜬼𠑊𢈗𐑰🖝򀑶𴐜𠀂񠂚𦘊𙊓򂰖𝎒򀑆𖀡򀑃𜜰𰐍𹎔𨁒𢏳񱠒𩈂𰑌𵄴𳐝𧊩񐖌񨠫񐊵񀠦𰢋񓃨񦷯𑀖񡩋񭀤񠣋𗳗𜂇𐬲𘂉𒅤𒂆򉢆𐀔𑲡񘂊񣦑򌇍񰿓񺴗񇸈񜏟򀇂񝿸𗾼𝟰𗵉񮡑򋺮񐕳񨿋񯮳񖿊𮗪񞿥𹵀򎅅򋴣𽗛򈄏񎙺𙸂𘋌𙬅🃜𘔂񘇘𘖬𳐎𰄺򇱖𚜷񀑄𥥲𱛁𚠡𰰒񤐌񒛈𥀢𱇴🀮𰨌𔀦񰘩񵀾𲯌񅠴񝠡𧠀𿻙𠿱񿲅𵿩𾅅񯟮񿠠񰠁񞤘񳀉񟞱𷿛򌗄𵞣񧽥񱺻🧾񛴕𬷽񣙇񁯾񢲬𚇻񅗖𵶬𡍑򋘈𘣯񳇐񓷫𞸇𘏽𿹰𐟢񿼩𓟥򄲵񏂕򌈥򏁽򀊮򏀝򈠜򏂝򃘙򏂝񶐙򎐊񅙛򏂝񧁋񏂛񃹅𚂂𐈀񐅈񡐙𑄣񹚝񑃈򍹔񑤨򁹣𑃁񮘜𑃠𥛩𐐈𿨒񿒻򉛱򏀉🻔𞿤񾺇򁻝񪐋񏺵򊄈򏄝򍸙򏍢񳁋𐟶𤋀򏶛𽒫򏁼𙊼򎰊񾼁񅟕򇷖񄼕񗽫򅻮򉸉𝝟񺈉񝮇񗷣񼩻𴗯𺰦񾍁𕿤🺐𣿣𭎿񁟾𴧃𐟻񲂋𔩤𑾃񏀪񿾐񏊚𵾌񈥫𥾌񏔲񬄻𐨭򌉌𧏷򌧍𲧣򌇍񷭕򉀄񏎣񲀃񎌇𑾊񏥂񄄹񖅃򌣽񔤄񃇗򏲍񓵟񧸫񚖂𡔀򌭥򅌌񠅱򀓡񝰙񗸶񌿷񇸺𵏶𗻂𻿵𷮴𱟴𗾞𧏳𖱂𮏲𷴊𫯴񧼚𶟴񇠪🯱𝈡湮񁌔񯠑񹵛򏤥񹱒񯰇򍡐𯴤𸿇񐝹񤁍𛽥񂏇񯔬𒎀񏂰𒉉񌋨񔁖񖐊𚁜𛮂𚁶񊌢𘇣򈄾𝿆𘄌𒼯𘃀𺂴𰐆񘁊񰼎𔿁񟎆񏖲񿼌򏔛𓼄򉤇𘜂𴏨𘜄𦕚𘄄𣹚򈃿𢸊𸎺𥀈𐠁񨘊𙸉𡑶𒀴𑗂򌅒𑍄񠄦𒎙𸄅𺒀𚊠򀻎𖂉񀐾񒟴񳝀񄠧񰈤񂀩񿽂񿍛򊞑𒟺񵪋𐃀񓮉񉀶𰞅𓟦񡰉𔩭𬁕𞗼񰢦񻉸𱽖𠈚𕼜𘂁񈂇񞠌𔄅𜠄򈂼񮰎񈄅񓼊𐒁񟯸𖨊񨈘𔎾𖣟򌉡񃈗򎲪񷹍򌁎򏸿򈶏𷸅򏖬🸎񪻑򀔋𼘻򀔌򆗥򂌊񜞯򀄍𶫋򀤊𸭓򀅨񭠈𡐆𚠐񠚾𗠐򀈄񔐘𠌖𗀓𐭤񑰌𒠐𓜑򀆦񅀊𕐒𒤐𠨅񦸒𣡏񻜟𐕴񂀙񰇆񩀣𠤀僧𑐂񰽄𜁜𙁞𸈵򎙔񧸋򄜤򇸷񺈬𡗬񍟩򎌌񨗑򁔄񦊹񷾹򊸐񯹓򊸕񷼉򄴓񿲊񁼜񢨆񁿮񖈂򏯌񕡫򎁉񟋯򌁍񁅱򌗍𡌙򌕇𚎑򍥌񣤩򌀀񎣚𫾙񏉛񛾈񏚒񬉇񠌹򋀄񍟕񱿲񂄫򇿵񎇽𵽃񚠄𧊀񯻙򊈹򎰈񾱝񽿮񽵼𲿨񿵀𩿻񾭽񛟨񻋴򏟵𿡜𕿗򉸇𽢓񰤷򌧽񴘈񔍗񴗺񉘕񱰖񁮦𱐍񥡪𘄘񌂪𰐴𗸸𠄃񰊏𭀊𘆊𩀊񸋼𾸌򀔍🰏𐮰𰸌𣶆𓏸񫿙𲇽𣽫𢟺񀊕𥐊񁳯񬑳𑫖𠂂𖐵񐐱𘓜𐁀𩴛𐓠𚺬񐐰𗷨򌀪򌰮𨂪𞂚񐐹񃙜𠁲𚐾񀐶𗪺𐄁򈂑𭀊񸔾𾸌񀤕🰄𐤁񀛶𙰖򉐪𘡿𽂣򉞉񂂑򈊋񷐿򈏎𮗺𣿘🗸𣽙𧗺𓿑񈗾𳾭򇓁򌓁񯲵򁘕񿰏򍶡񟰣򍦲🳍񉒥񲨈񨪙񿸈𵐃񷼨򉿮񟺜񮟪🔀񧿪🴹񎟫񿥈𾟤🼗򁉝򃢅򏛝򈰹񏁦񣘎𐠆𰰬🀡񰨉򇀱񐏽񿀲񰒝񞠘𒠆񤘪𱰉񜯨𰜼񮠫𰊈񼀭𰺭񁠵񐙍𞠈𒠙񈗶𱠚𢵥񪹔𑄠𶱜񑟈񨿑𙀙򏊢𐰑𦀂𘀐񁣇🟐񻞖񦫽򌆏𮥌𔊟𧁰𔒀񘡤𔊁񳖰𯎍𰈜𲢡𠈚𓮙񈈢𕼝񸉇𮩁򀄈񁁙񧽆𫏴񭨷񏐄򇾈𢟲𷭜𯟵𷑚𤟵𷼮񾿾𗽎𴀃𷽚𞯰𷽂𵟴𗞲𷯷𧽜񨏶𑘈񄁆𣠅񠻒𡸐𞁀𣘈𞴘𡸥񴍤𠧬񥠀𷰊񆿹𷲰𔯰񗤑񘠿򍦮𠂮񺪌𰂔𙤵𐈁򀈐񥰛񠜜𗀐򀑢򉀬𐈠񙐌𓘂𖝀𣀄񴯄𤎆𳐌𓰣񷜐𒸇򆚮𠹱񓖐𑀃𠱺𔂬𖃎񐉨𒲜𐆀𬁰񦐎񄃃򄚆𚏇򀄎𸁜𫰆񌔂𠜆𔁼񓘊𐘄𭠒𔎁𓫬𔆿𡛞𡼪񖈅𥷇񖠅񚮋🸑𩥡𧿛򏌫񯸋򊩥𯸁񡺢񦼃򏟉񔁯򌈊򆤍񉼜񘤄𑿉𨯾𙿖𧯺򍡍񧄅򌯈𥬣򌁈𚨱򌑍𻧇򉀆񎩬򇾣񏂬𛾲񍥨񏾊񍀪񃾊񍈶񿾏񏊹𳾄񎉛񛾊񏟸񍾗񍤖񹾎񎸚򁾞񍀖𯾔񣆥򌅍𐪱򌁋񸥁򍄥񪵮񌃪𮐃𐔏򇗕񔄥𜠅򈁼񓼊𐕮𜈃𐜅񰡸𔜂𼪴𔚀򁧖𒀔𑀢𞂏𓈴񈂍𒭄򈀮𛀐񤦋𖀞𓼁𖁌򃉏𑀛񧹋𱀪𣀂𰇤񀑇𑑀񉋔𑃀𸓎𑂠񆹺񐱅𰠡𖀡𰌸򅠯񰦹񄠩񐣔񱠬𰮨񇠎𒠉𑎰𶰍𤦢𠁚𘦗򀒆𘼜񀑎񍾊𰐌𔼶𐑰𝒑񐐰𚀳񰑴𖮯𠓂𛬗𰐼𳌐𐐈𳀥𰐬𹨎𐓰𖚞񰑄𞈆񠌋򀄗𮐊򃷮𚘒𐤇𠄎𘤄񣎒𘤁𴝴𘼄񑕀𜤁𛏜𐁠𑃊񸄘𔚠򄄪𒵊񼄎𑑋񠄖𒭇𬄎𕲋𸄠񅥆񔄔𑒆񠁊񲅬𹄆𪀼񵔌񐖈񐳰𒍀𼧄𒎀񇗲𒎂񯲈𒅁򏣐𒅄񋴍𓖟𱡇򌟷񧘌񷿐𯈜񪿕𯙙񲈫𐆚򍠉񯪰񀟺񯷥𻾓򉐉񉈥𯽹񽹉񯘆񆎺񸀁𗱯񑈆😠񯣁񴥹񯈈񊬷񯡐𩐿򏢕񈆶񐌉𑉿񔀛𱷄񀃆𱨆𐠐𨬉񐠿񨤙񯡁򉣔񑏸񱧫񑯹񋑅񐐂񏶕򊶀𒿁𯱚񘿈𭱊񋿆𯶴𑿀𯩴򌿓𯩺񬿌𯇜𫿄𮘬𸿈𐓘񨁐񐥪򃁐񔋨񇁘𐒈򌁎񐛢򁁸𐤹򏀾𥡀򁄎񐠟𢙢񑏸񀔅񑰄񣊉񑐃񫖉񑎳񊵅񐕱𣿊񮑒񐿒񯑊𓿁񫒈𪃡񻂬򎒂񜢆򄾖񏚅񿳏񃹄񴿬𵒂𔹄񑌆𐾢𛋾񎿱񘮆񊿍𔽾𦻦񿶊𐿫𔗾𐾦񴌊𐿆𹨂񠿱𔟾𠾣񓞆𜂦񐐉𐓁񒠦𒔀񌗴𒏀񞰐𒡀񲠪𒌟𰰘򎓏𥣖𒎀񋆌𐠓񐠓򆀮𗠌񓇨񒤿𵱕𐗑񘀸𓠍񺲌񗀯򈟮𰂴𹼴񐘉񀆈򉐖𒀒򆁎𠼀𞇯񷹙򏮒𧴁񝹬񞤅񩹸񜤄𝹆񝔅𱡄񐸄𬆨𝐄𨁸𨘃𑚀񐯴𒀊𑒇񶂓𑊧𾀤𽁄񃨇𑁱𵷅𝀻𭇋𔣱򌂯𐬆򈁮𣀚𠶃𡟝񐔇𒟸𳪂񯻹񰚿񏒦񆑰𐐊񑀍𡀣񐎕𦠣񰒴񡀫𵯖򁸮𷑨𑇀񋪸𑃙񧸊񐄉𣹣𑂡񭺍񐐍𐒀񻠔𑠤𙓰𷀐𭐲𸢥񦭁𳤦򁙮𧑦𑃀񛮫🁳򃂎񰊌񘈣𑇤𣍛񤉿𛠠🁡𲛅𞁏򀟏𑀠𲎅𴂧񱎍𝊆񪳺𐲇񶂙𠽍񐀐𐮠񢂢𐬥񾂒𗃱򌁎𙀖𗧀񰄬񈈤񑆨񺨿𑌁𶭝񙀢񠤊𐅀𠹗𑆠𿈥𑊃񹍽𝀧𳈅𑂄񀈆񐍉𑐏𑊀𮋽񑂨񽰛񐐉񒰐𣠣𐠔𔀐𕀜𸇤񅀍񭨪𱰍𙄐𱫡񈀧𰑱񇀎𓠆񇾫𐊴򊠮𰓥񹀭񐈑𜠧𐐵𲀥񍒟𑂤񦭢񐅨𩃘𐐈𱈐򄀴𐓉񰀳𐥵񂀧𰗳𳇄񡹉𑂡𯱣𑂡򍺑񑄩𿈹񑙨𰐓𑁏񰰭򏒽𠺨򏩋𬮓񏦫񕾹񏼌񛾋񅠌񙾚񷫣򌑌񊩿򋀄񋹷򅽍񿭌𣾓񏐪񝾒񄯺񿼫򅟏񰫊𯭑𖣬񏂐򁉖򎐉񿎷𒏻񿨌🿇򋘌𵝣񗾳򂆦񿸑𼮳񺈄𠐡񰆊񬪉񰨊񄣵񘅨𴂨𰑭𷗠𾐉񸊜𶀑񙝸𱐏񼏼񌍶񱀭𰏁򁀦𔀊𕹐񌑪𘊠𠁲𔎻񰑔𛢽񰒄𖘶񀄈򈄏񎰊𐤁񘚸𙰁񳝨𘔕򄮝𘄺𩀋񰃩񍠏񰌋🰏𐂰񌸌𑙾񑄗򈒌𕙻򈢍𮓡򈐢𹉌𘜆񥹢񀌓𞠈񀂙򁓮𘮭񠐺񀝠񰜡𐠢𰕀񺠭񰧽𯀪𰈜񅠲񲈔𥀷🸟񇀕򃀥񏈕񶠿򏪽񿡄򏅽񱁞򏂝񫣁񏀕񼐥򏂍𨂂񏦖𗾄񏷧𳾆񏑧񿾏񏏼򇾞񎂭𡾆񏥦𧾄񏮈񭾊񋍈񍾊񏨦񹾌🲡𴂍𐦁񞂖𖈀񲂚𑓁񲃽𐰓𞀀𙁃񅮆𰧅񁃑𐐄񳃀񂠧񰍌񬀒𕠅𽤄𳰉񸸜𳐉𩴢𷠐𹲄𱠐𙆐𱠱𜍰𱐊񕃘񆀔񶴭񐊑𤠣𱐬𔀣񰈩񿀲񱣸񅠧񺸁𡀩񐎕񻠭𰳭񋠩񐪠剷𰗽򃠯𰏔𤠨񰏵𻠧𰓍񂀧񻞒񨐚񐐕񮀊",u"淿币巿緿跿丁縁渁緾市淾巾跾丂縂渂跽緽巽淽布跼緼淼七巼添渃縃跻縄跺仟渄丄于帄緻超趆淺巻兀趔亠趄趠亗倿緺跹丅趀嬀跸償侠丆巺予亝你縅淹践佟亍刀裟亶殿趎俟縆椠瀿傿亏产趂懀跠趗仿渆緸巹亜帅侀趿塟刟清塿跀政疠圀綀溠殠跒淶兟趰亟跧巷跶洿赀渇万妀互掠跟跷檟羟跥緹惿媿揠删姀");Qdb(sizeof(Qdw)/sizeof(QdT)-1 == (21*QcP+13)/14);Qam Synapse {std::QfT Qav;std::int16_t Qcw;};Qam QcK {Qac QdT* next;std::uint64_t buffer = 0;QbC QeU = 0;
std::Qbx read(QbC Qdc) {while (QeU < Qdc) {buffer |= std::uint64_t(*next++ - 0x4e00u) << QeU;QeU += 14;}Qal Qgd = std::Qbx(buffer & ((std::uint64_t(1) << Qdc)-1));buffer >>= Qdc;QeU -= Qdc;
Qab Qgd;}};Qau std::Qbx mix32(std::Qbx Qaw) {Qaw ^= Qaw >> 16;Qaw *= 0x7FEB352Du;Qaw ^= Qaw >> 15;Qaw *= 0x846CA68Bu;Qaw ^= Qaw >> 16;Qab Qaw;}Qam Graph {Qdb(QcP <= 0xFFFF, "offset table is 16-bit");
Synapse Qdx[QcP]{};std::QfT Qet[Qbg + 1]{};Graph() {std::Qbx total = 0;Qet[0] = 0;for (int Qda = 0; Qda < Qbg; ++Qda) {total += kOutDegree[Qda];Qet[Qda + 1] = std::QfT(total);}QcK reader{Qdw};
for (int Qdd = 0; Qdd < QcP; ++Qdd) {Qac Qal packed = reader.read(21);Qdx[Qdd].Qav = std::QfT((packed >> 12) & 0x1FFu);std::Qbx Qcw = packed & 0xFFFu;if (Qcw & 0x800u) Qcw -= 0x1000u;Qdx[Qdd].Qcw = std::int16_t(std::int32_t(Qcw));
}
#ifdef FLY_SHUFFLE
shuffleTargets();
#endif
}
#ifdef FLY_SHUFFLE
Qds shuffleTargets() {std::Qbx QaY = 0x9E3779B9u;for (int Qdd = QcP - 1; Qdd > 0; --Qdd) {QaY = mix32(QaY + 0x6D2B79F5u);Qac int other = int(QaY % std::Qbx(Qdd + 1));std::swap(Qdx[Qdd].Qav, Qdx[other].Qav);
}}
#endif
};Qau Qac Graph& Qge() {Qat Qac Graph QeV;Qab QeV;}Qau Qad Qap kLeak = 0.5f;Qau Qad Qap kSynapticGain = 2.0f;Qau Qad Qap kSenseGain = 2.0f;Qau Qad Qap kProjectGain = 1.5f;
Qau Qad Qap kBiasScale = 0.15f;Qau Qad int Qck = 32;Qam Params {Qap gain[Qbg]{};Qap bias[Qbg]{};int Qgf[Qck]{};Qap Qfu[Qck][16]{};Params() {Qac Graph& g = Qge();std::int32_t Qeu[Qbg]{};
for (int Qdd = 0; Qdd < QcP; ++Qdd) {Qac std::int32_t Qcw = g.Qdx[Qdd].Qcw;Qeu[g.Qdx[Qdd].Qav] += Qcw < 0 ? -Qcw : Qcw;}for (int Qda = 0; Qda < Qbg; ++Qda) {Qac std::int32_t total = Qeu[Qda];
gain[Qda] = total > 0 ? kSynapticGain / Qap(total) : 0.0f;bias[Qda] = kBiasScale * (2.0f * Qap(mix32(std::Qbx(Qda) * 747796405u + 2891336453u) >> 8 &
0xFFFFu) /
65535.0f -
1.0f);}std::Qbx key[Qbg - 16]{};int Qfv[Qbg - 16]{};for (int i = 0; i < Qbg - 16; ++i) {Qac int Qda = 16 + i;key[i] = mix32(std::Qbx(Qda) * 2654435761u + 0x5BF03635u);Qfv[i] = i;}std::partial_sort(Qfv, Qfv + Qck, Qfv + (Qbg - 16),
[&key](int a, int b) { Qab key[a] == key[b] ? a < b : key[a] < key[b]; });for (int QgY = 0; QgY < Qck; ++QgY) {Qac int Qda = 16 + Qfv[QgY];Qgf[QgY] = Qda;Qac Qap norm = 1.0f / std::sqrt(16.0f);for (int channel = 0; channel < 16; ++channel) {
Qac std::Qbx raw = mix32(std::Qbx(Qda) * 0x9E3779B1u + std::Qbx(channel) * 0x85EBCA6Bu);Qfu[QgY][channel] = norm * (2.0f * Qap((raw >> 8) & 0xFFFFu) / 65535.0f - 1.0f);}}}};Qau Qac Params& QeS() {Qat Qac Params QeV;
Qab QeV;}}
#endif
Qam QaB {Qat Qad int Qdy = 80;std::Qao<Qap,fly::Qbg> rate{}, Qey{};Qds reset() {rate.fill(0);Qey.fill(0);}Qds QfJ(Qac std::Qao<Qap,16>& x, std::Qao<Qap,Qdy>& out) {Qac Qal& Qge = fly::Qge();
Qac Qal& p = fly::QeS();std::Qao<Qap,fly::Qbg> Qez{};for (int Qda=0; Qda<fly::Qbg; ++Qda)
Qez[Qda] = p.bias[Qda] + 0.56f * Qey[Qda];for (int j=0; j<8; ++j) Qez[j] += 1.25f*x[j];for (int j=0; j<fly::Qck; ++j) {Qap stimulation=0;for (int c=0; c<16; ++c) stimulation += p.Qfu[j][c]*x[c];Qez[p.Qgf[j]] += 1.5f*stimulation;
}Qey.fill(0);for (int Qda=0; Qda<fly::Qbg; ++Qda) {rate[Qda] += 0.9f*(std::tanh(Qez[Qda])-rate[Qda]);for (int e=Qge.Qet[Qda]; e<Qge.Qet[Qda+1]; ++e) {Qac Qal& edge=Qge.Qdx[e];Qey[edge.Qav] += rate[Qda]*edge.Qcw;
}}out.fill(0);for (int Qda=0; Qda<fly::Qbg; ++Qda) {Qac Qap v=Qey[Qda]*p.gain[Qda];Qey[Qda]=v;if (Qda<16) out[Qda]=v;Qbd out[16+(Qda-16)/8] += 0.125f*v;out[78] += v/Qap(fly::Qbg);out[79] += std::abs(v)/Qap(fly::Qbg);
}}};
#include <cmath>
#include <cstdint>
#include <cstring>
QaR QeW {Qad int Qdc = 80, Qcy = 96;Qdb(Qdc == QaB::Qdy && sizeof(Qap) == 4);Qad Qal encoded=fwDecode<18583,0>(U"򄛣񪒷𨐯𬽿򁾈𙣳񽢇𺗓𸖀𫛽񹾖𿙓񝾕񏙙񘹤񟫍񀟃񘖄񒨙񗡢𕟯񀯂񥲳򂭇񋲪񩁈򂛛򇳵񷤜񙿛񒧐񔔙񧼦񝏘𦟠񟈿񉨺񡯗𓊞񀊈򈄊񛱫񗳏򋿠򉉔񻴵񎷯𭌍𿚧񋋗𵇮񕅷𚢒򋅒𻗙𦀰𕂜񌩋򉺮𤟴񯵜񅾡񝹤񆋺񼵋񠇫򅢲𸣰񩦡񢲼񭎿񑭆񃙜񪰹񮹯𦽚𝃹񃎬񘝠񎼏񇭿񤗅񸫻񛓀񥝰񯔵񽾽𿒤񄾚𶙯𪛈񞔘𺞆񮿇񸗫񻲥𫙕񍓃񴗡򅝥񧫷񍔑𲅱򃄀𷠍񢯔񋃼𴎜𧦆񤯔񅝣𼼎򉑬𿂳񧏨𗐆򊢛񫲺𛟩𧏔񶴑򃶚񓗰򊮍𕻟񀢴𺷪񎛕𭀕񌞛򁺖𭪯񦝏񌬘񉽫񨈉񾃾𑸳򊆋𠤃𵹬𑕧񀺎򁴏񈦎𭲮𰑏򀀵񼵛𚬾𮠄񐿰񝲆񨫲򌣒񌰷񟒈񀎊𕀦񀂏񂲆񫖎𖵔񠆣𴠛񝯨񓶃񡁁𚠃񫁊񔠲𕣄𤧰񘝋򊈈𔅭𸄟𚜎񅸠𩽻񸄐񡐝𥔢𠻓񚍑񧐱𕤠𦔷𒄨񐄞𷂩𸘅𐊼񤁾𲠏񷧙𫏵񴆉񼈕񶦜𨾊񰡎񩩀򏜞𐬸񐿋𪁊𦰖񒎦񓍠𚀽񦴍𯌆𚊽񺑊𯔅񅬎𘤬񰔙񹔳𹙬𽒞𰑀񱀾𺁅򊄂𵐙񉀉񋂆򇂒𔷓񹃁񲺍𺓨𗫖𠐘򄀩񌼺񘰗񠁺򎠲𜬀񰁤𠮯𺢁𤥂𶇾𓄵񔇓𪭅𥁬𓀼𸃿򆐞𔇪𶹺񘙍𦐋񏲦𱜭𑔏𸑔񷢬񃑇𑏑𸁦𸜭񺿡𑤝𤄆񜗲𱼗񃖊񓬾񵗶𒘯𵦖񍥽񜰫񴚻񗾖񍱷񝻠𽓺񗶀񎰾𙺿񩜀񤈩񩄋񝀹𝳺񊨝񫽂񮤰𲝷𵈪𿩮𮱫񸽐񡶆𚼛𭴛񌹫񷦇񙜛񿗸𻢦񹵯񏁹򁰀񟡂񩞏񎄏񏚬𾾍𡞷𻕁񑅰񀳻񰝉𕬽񚣑򈉙񧤱񝺗񐸝򂔺𗭸𪯘񡿉🟠񖛶𿎵𢄠𴃐򋇽񮦽񨧨򌓄򊢽𫴥𠝱𱃚񰮵𳹂𫷴񬘹񊉆񁀦񼗳򂳽𱿞񍯙񆹨𚋏񹷘񌌌񉺳񘻼𒠖𩺫񭹥񳤂񩦁񛉣񾙢𭋢𒺷񡚐𮌌񘽲򌜂𝶷𮸅𬾇񷎅𚠽񼟾񊵜𷉾񢾅񸥰񿗨񞐼򃏹񼭮񟝊񕞪𚠜򇺏񽔟𱞶򊃋񫕵򃼑񯍓񈳃񝵝򄀗񗬭򅇓𣜳񱔺񗱐𥯒񬪨񔕳𰷜񾯩𘠞񩻎򋤰𼸍𿢠𻥎򊜸𳰢񹯵񒐌񳆀񳩁𒗮򄪝񂪢𝵙𬗮򀅽𴆯񍛫򉼤񊤋𜋥񌂭򅸫񒓾𚎻񚷊𙺿𱳴񒵏𤎼񎦃𵸌񾭓򂲗񮻑񄼭񾞣𡝨񬚧𦽸񻚇񊴕񻒺񚔕񶂄񛣻񾈤񞴊񝞟񛲳񭬁🕕񨞽񌻁񩑵𴿵񳞧񉇃𮁳񾗋򇭠񷇈𠇿򁪱𧬉𴯤𕹜񰝍𗷮򇯤𦊠񼃇񩕴𴬽񀌤񻉐򋡷񃷕񵆘񒝔򊥶򋵑𚷤𢆡𰺇񓑄򍇹𘪏𩜓򍕗񱰗𽇳𫇱񍋄񉸉𴯽𿔄񌦪񽺇񮴀񃄅񩢸𙀗𲜂🵇񥺺𯒃񜍡𳹛𖍬𮏀򂽺񱒆򎏿𛹁𬽃񻎇񀻹񿃌𞳛򀽮񣨽򄠶񿖢🞱𢜄𑳾𿂟𰞩𒤽𤍐򁂬𮘜񜩆𚊁񾚆򇧝򀨡𞱡򃯒򇯎򆯶񚤎񍚷񧽓񨏩𡬟𳧤򊠔񌨦𷕢𜎜򊋂𫴛𼙩񒚔򏳭񋶪񼷹𭟑𢸟𹍑򈷱򄚽񙤔񍰬𡛓𦑮򇐠񌝛񑼳򁤁񡤺🾹𱼙𯛹𮻩񡸦񆾹񄓋񈆝񸚀𯄍𗽷𜃲𬽍񮦙񈽵񱾇񭴦򀾥񲴹𱵾𕎛򀋩񿒲𦱀񤤝򄦷񟙈𿞯򊄪񫭤񜲟񦟝𫚽񆡧򃱆񇎜񳻈񣫫򃙯򇯪𭪼𥇿񙆄𷩄𣏕𴏂񜡬򃊈񝯔𭥠񿐼򇨈𕺏񹰩񋑎򊇥𛶹񕿹򍂬🠂𓺻𹷨񠱙𴙊𮁪񶧤𓗏𻟽񍞩񕻜𜅇𕎔񏚝񝻽𰃹񻱧񜚦𵴡𣻹񸤣񆢾񮬼򋒀񚶏񬮊𮯈𲽬𲤞𯩅𩣇񄽆񼶃𣍥񺫑򊚸𗁼񽺇񷷧𿞦𭎨𲯯𡖸񟗅񹞴🭾𝚱񶘺񹞞򌡌𝷱򄢻񣭱򂜾񧐳򋿢𷨎𗾽񮅞򃉴𗧗񸯪𗫞𗃵񫐬򈎰񋞤𨝐򈌩򇺄𯂍񏋠򊍪򋵔񣗲񹒟񄯿񫾳񼧳񍠵𷉗񍖢𞤃񑮗򃙑񍾘񥻾𡦶𹭷񋕕򁻸𔋴𯘑񩍑񀸂𨃿񙏏񨈎𭓯񤞀񢽡𫃜𮸤𖽫򍊇񳂸𠷾𼽨򎶊𓊃񾼳񳟓𹩿񺜷񾰞񿕊񀾢񟅩񗶖񟝚𖞲𪾽񆕅񆵶𲘛񒇄𘾍񾡻𯭶򌨛񉞛򇊗𷯜񢏥𸸋𒛷񇛋񅏞񝂦񳁀򆳎񪄗񐺧񩇔򉂡𫷎񛯵𙩆񹮏򋵝񽗶񗡇񎨵𑶍񾘈񵰛𽇘񍷠𑸸𔶍񆍍񍵱𑻥򄨅𣪎𢛍񅼕򁌃񭕁񬡯񿆯񥻳񖻟񢦊񮩦򁾅򏝏񜩫𮡪𴾂򎮉𱢩񺕋񜴣񇶁𩒕򂕩򏞶񉐶򏷉񸯲񟈲񍞱𘸍񛯙𝀺򆟗񦧇򎜋򄋦𢕘𾍀򃁳򆁡𷰞𕋎𫞇񤉋𧴂򉏬񩾩𡗂򄘌񥏪𣭠򅹦򊆹𩸝𗰘𨙸򌁚񻴨񖏮񟇀񂺄𫺹𑇳𠼑񞞺񝟨𴖚򁔝񮑪񍤜𣺌񎎬𖝬񏬑𙺤񞃺񬁁񪈊񅢶񵬁򆼅񙞌񎭯񬒍񶌣򃉑񮴆򊾒񖜂񯛱񫬮񴼒񈪂𔠫񿊰𬼿񝉹񁜉򁣿񿦑񱿇񊏱𫌡񟖏񂞾🤾񙛰񵌀񵞧򅗋񊀃򉎡򍪝񹯄𫝣򈀠񇤸𶿍𙍀𑔃򇼄𜯚񎄤񈐳񩚳𭮲񙚦񺐀򊯬𯷧򋟚񕉈򍦆񓶱𛗬񝱻񅊯𓚨𶗰𦹑𛎹򌱬򁠏򇅝񆕲񍛻񱺩񮟾񾞨񈯊𙺴񣓼񾩻񱋫񨲵𑛲񸵃񢩼񯒟񀽖𧮉񀷧𮬤񪽎񍌁񵀮🨫񺼸𱑻򏈁񾯏🋩𹕽򇋙񚸦񿅾񍞪𝭘񯺜🡁񄞳񘥃񾫺񀂐񐘟𭓀񨿿򇫪𷮟򃸟񯓟򏀆𷤪񟏡򍼜񬺯񖇸𕯈񆯤񂲿򊴭𑧻𸚢𢳂򈊫񛸵򇝽򆬂򂝎𣷔񩗴𢜡𪠸񁅨򎗼񧴙񐅇񌾵𥸽񎏒񂆭񍸵񍻍𑷴񉷷🚺򉽝񗛷𥑙񎞅񾜅𙓩𼳻񠾰񭰒񦽱𺄖񧣻𯴾񂽷𴙼𩟻񭯊𔷇򁂉񤨍񿆪񏍍񼽂񊼩򍣉𿖜񪞸񹬉🳛񝰔񳟋𔾽𫌕򃗖𔏖𻭃򍇟򆯼񗯡𶟘򆠳򈸽𷬎𛏛𨄠񳄇𒴅𖯡񫲩𞟬򊫍񐸡𳏠񏃼򊽂񣱃񲿸𴌬𵘄񃱱񷇹񓔗𝚘𾆚񶗵𶀳𛞁񌰯񯻲񈞪񵊑񌡫򉻎񙣾𛀣񞐏񂀁񟣿񑁟񖋺񎸚񼉭񇹝򊇒𮯫񘽰򊈩񏭒񨇗𖽯񪺄񬪅񪢢񆺰𝽱񧁍򁬌񿄄𺾤񣎅𷢾𿋑򏞼𚲽𸸌񑠄𥟼񕗄񎰟򆙑𡢍򂭂𼈭򅒁𗩹𺿟𱉈񽽊񷥌񖯘񺞩򏍳򋃴𶮻𚘞𠙰򋲭񓶎񒛎򊱄򌼍𻴭򊗶񂏅񄂭𫔱򂧸򏩽񃗏񍛽򎱾򏍽𘲼񍚠򍻳񎢸𚓿񅝁򁹤񏃽𣈉񧎊𹶮𖫠񕑯񲇚񮥿񆭨񇸽񞌼񮺅񾽯񊆁𤆿𕡲򈾍򁺈񮢽񺿫񇡫񚽽𤦽񻜜񿀷񅟀𗃀񪅌񟑉𯞼򎫋񇲼򅦊񲜭🨽񰯽򃸛񿩴񚠒񺻽򏭷񷠱򆏄򅈤򌔦򇎧𜏜𴌢񥢂򊃺񎇪񂉤񗘀򉑁񃷜񭅸񜻚񲁎𛺥񾷼񎓕𾋗񩵌񓨅񺦛𖔙񎍙񐛸񽠘񋩟񎖙򉺮򊯼񔌏𯩮򍻴𢓷򍌵񪃩𦬩񽋦𑱧񚼞񮦳𘾀񌯉𕳦񮫘񪽰𨁼񻇾򀲏𾾢𱝿񮹭񿄪񟚣𸴩񞤫񺠉𿎆񽞶𭳯񝄊𞬪񎞬񳡉񤡝򇑱򈝭𰘿𸤡򄭤𷧍򀏩𻟡񬔾񗭌𥯛𧨠򉦱񲂥񬏖𚱞񝀂򊄷񎲰񩑨𘗐򋯢񻡺򏇺𸒄𸮲𻶙򂗵񗗷𨶭𝵓񲖛񋂕񮰜񍏎񱻕񈇮񌸛񏇠𽺌񀻾񒺁񭞘򅵲𩋴𧡉񭇳򎳔𳹴򎫕򆕂𮽦𨾀񎰡𴯣𭮓𰽚𞱹񼅣񹒱񮃆򃂊𙿳񳂓😚񏾓򆬙𢫝񿭌𐞣𿗿񇉗𶖆򌟟򊁋񧞏򅆤𡱡򃩊𚸽򄏎񧵏񖯩𿘤𹳸𸀁𙯚򉶬񅠅񪛠񣭟򀥬񔛠򌀫񏴽񒛑񚗆򏶲񛴝𜇌񹀷𲘝𻱣鄑񸉻𵝫񍁫񑃫𴸳񽬉񌥏񑻛񲪅񿛲񆥏𝹦񫋲񝖿񰉛񌑞񪄀񨵡񨢰񭀟𖭮񥚡񁓨𮣋񼽶򎨈𔌙🣊򆽅𪉿𢺽񿟧񓚍񡒄𠅅񾩎񾸽񱾎񟥡𤊸񿋒񣞸𴭀񬗏򂞽𠝜񰱉񘫝򆻯񇤤񧐪𒧁򎏲񇦤𼯤񬢐񻏡𧜁񹯪𡇡𖋠򋓐񃈍񖴦񙫴򈆼񓴻񎷳񙏠򃔳𛴒񨇭񍎥񏟙񊅌򀧲𸐳񇘶񌁆񖻄𓲬𨠯񍍏𱸹𾷲򀧭𵦩񭼇𯛷񕿟񣒅𾻡񦣷򉖵񥻕𮻮𷾒񾳌񃏕𯫫𚾟񑎃񹍛񹅭𬸨񘦂򊒩򀊐𿓫𦅙񯢥񱍸񾳻񔟂񁂃𼖪𞆄񭟉𡤾񒤷򈀏𷎃񽟊𒵝򆚵񇯈񨣠񝵍򉳥񧫠񀯝𵳢񾪺𱲦񵏵𣥡𗐌򊬛𡴂񑘠𼵔򊧥𣷒񜗶񔰤𚫴񃻹񿇴񝖗񖈃񽨩񈶎𛥯񇘝񍪯񛺟񚫮񾸊񎁫񑺱𠻷񪅙񦼓𭢻𬋹񥾑񤂝𯃑𣙥񗺟񹖀𮴐񈾐񈷡𡺆𬇇𴽎𱁼񯢁񹶚𚙍񄲀񄷩񺰔𞱴񵖎񰣧𴀓񟖙񻞳񎃃𶆪𚍺𬟙𾵀񆗻򆗗񻨚񳷇𒯁򆣺񗣘𑿗𓐐𬽠񇮅򋯡𷠡񶾨򉙺򋍙𝜞𔹖򉎥𧴭񷗘񴗮򈙃򃲒𘷥񗞗𿸝򃧿񱇶𣍱𲱅񍠃𞳹𢽱񰝶񍉗𥹵񎹽𧞜񉾔񝺺񡋽񓸇񪟰񌱼񵫿򅘕񨳱񮣘𼋒񫴐񩺯񮵣񂼿𩋼񭰃𙜇񈾱𠝽𥼽򁰹񆾺𷉵𧊅񽢰񿜳񨿎񍷿񧒘񿡋񱞰𢔾񤅭򆴌񁘥񠹇񑡕򆫿𿱼򈒛𦆷򎏋𧮑𚯙񋕜𚼕񇂲񧎫񻨪񠑼򌍽񣄮򆥬𶁚򉑈𛷿񯁹𠅴򇘄񃴆񞇰򌒍𠴇񩱯𥧢񨥹񋽂񎎻𥻢𓞬𦩇񎔘𵸺𘧳𓶍𫫆򍻑񰜀񃄝񣷽򎻿𣣴𧐹񤡾𮨆𾽉𝤀򄍚񮖽񔾍𗙸񆪮񸯂񼱃񷚆𰘧񽪧🕠𻀦񗷳񻵳😻𓞪𘧾𐹐񿅀񯞵𮺿񚟫򆄓𜅦𳿁񸠕򇡝񗩿𗿛🎉񾚚𗩲񒯜񃓄񭼂񔄰񩯌񀪤𓩌򅺢񙶚򋠪𾾬򊨱𫴍𳇬𨲐񏏷𫰤𝷭𨏑𨈌񽰳񩗨򁀜򃃧񍨜񭻠񃫬񄶆񌞚񁻩򅤄𙭇񌜊񑦟񏛻񄕭񤠻򎾫񅢋𦚹񲒺𮞪񜽶񸳦񥯅񭸐𘼻𗙸򁰹񻭑񰃪𵚁񿡏񽄜🔛񮞏񢋍𙌫𿔘𩟈񶲉𺖂񲁷񑟤񥍇򊤫򆓃𹭵𓚴񹉅򄵢񧧻񓯢񢛦🷩񇪚񉏏񎢤𡙞򌟍𿮎𹽢򂎲򇲐񇵪𲢢񾮨򆊮񓭺񸧱𒕿񑕓񛁝𖷲񒥗񂎨񋍢򄲬񉌵񼹈񍖲𝹄𤛶񬹿񉶤𭺎򆴄񢾉񝓨𨹻𗓹𨓩񥇖񮶺񌽅񸘒𤦞𯃡𐽠𺇾񟒑񜵲񲼔𖑻񛶣񾵸񇎭𗅻𬁝񬭠𿠅𡟃𨩪񹝢𿔤𲞷𧣀𵱦񅇓񡜶𡚾𔵹򅩒𗬭𗆊𺄍򅄊𗪟񑎵񘬆񀽃򇭈𮮻򈭬𫶟򈣉񣇿񯍨𹓈򉝲򃶩𼕱𒴒򉼯񓴴񗗵񪄩񇠎񈷽񶈁񬺹𠞙񌸄򉼴񌹔񜫙񍵯𵻻񏷼𿡒𐻉򉻹𕳸񘐿񨬎񾐪񣻦򀼥񔛘𮳔𵾊𧢕𒡆𯨟񦾅𰭼򉒈񷕇񞵭񘪄򃂁򁶳񟟡񟍅񭤭񺲑😽𞞏𠵝񷆯񼏧򇞽񋟂񩉧򆢇򏑭񴹈𦶯򀙪񇝼򋓗񍆧񗮽񷪜񁏣𗢞𔳘񠣸񰯌񅠤񺳮򋳻𫱵򃒩񜬐򊵛񻺕񕟹񈟰񍔖𳴾񗧯񭬙񡟌𽔍񌷡𬴑񆦳񍁇񿷙🁡𫝪񍑻񭺝񌓸񜚗񥘤𙼇񎫻񚠯񘺬򎩲򉒔񔉟񘴙𮟲򎻎𽡟񂲙񮂜𸻍򈮉𶐋򀭴񌒮𗝿𢷍񺏭񟒼򌟕𔻛𿖦񿣪򃟆𭰿𧖲𶟻𧟗񵝊񀩓񽤉񍨿񃗁򁗫򅲸񷴈񩿜򋧦򄤕񧤿񚯚񞸦𶦠𦣆𓬍𣂡񊏎򇝷񻸑񲂒񎕬򎛌񃯫񒷯򌱉𝭅𛣥𦇯񯿙񍌤񍮑񾷕񂻔𰭒񌧵񕺢𒞰𗴈񀁚񽺈񘫿񅁅񟶺񌣯𠜁𐮧񩆸𮾥񭜫񵅒񆤷񮒙񊽇񢚅񓖍𘤋𤿵񃚁𷈗򀍜񃄻𘝳𓛋񻛰񟒵񛞟񂜿򌲤🹎𮝵𩮾񽇴򃡖򆟧򋏊𰍱򄻭񏩐񾦞򊳟򄀦𗰢򇯠񵜺񺈽񗠔񓎸񐑦񋢟򊅕𷧘𸨣񫭚򊠨𓷳򇋷񙖆򋀀𓴃𲗡𾱓񔁑𡊥񓗴𙓯𥞆񌗯񘘤򌄜񤱉񍉲򁻯񉯸򉱘񌿊򁶻𓣲𵆋񢞄𖏮𦫋𤯹񢪁񯂐񬻠򅁎򈻈𮐠𦽚𚽺𩷿񽰉𒴻񤒇򋆁񵍝🉌񧽏񺢷򈙷🧋񰟌򍗚𥺖𿜑𥞡񎋂񴨳򄖨𭆴򁽌𘘡򇃷񇠼𽓔𚀵񑱕򇫊񬯔񨝈񗥢񶐪𦮧𜯞񨣐򊔋񭳢񀾟򈘆򌗤𛷈𷯰񤲲𸉁񻱸񱷼񺝻񔨯𽨇񪇼񫡹𳃛񍚈񳹬񠤎񶪔񌚂𽵑񀛷𳍫񨆗򉵕𽋹򇖅񪟅񎡆񉡿𣷹񭏾񮱧𔽕񕛁񵥾𪉪񴽠񾾇񛿷񿿲񶝠𻕽񃾙񹓳񟚍񷖷񅢡𢃫𿨔񺞊򌄊񯸨𓜫𙟉𯕀񝞉򇚚񹬰񴵉𪲇򀬷񧥽񲟢𐧬񠧆𧰚𹏣𻧢񳲿𫛻񉍁𽽢񵠴򋈝򇳞񗣏񩜞򎅯񳬍𬗮𽕫𾬥񓫦񝇯񦉙𳽟򍕋𥁷񉐕𯌠񍘻񉻙񥧿񞊂񅪳𩻒򍼅򉻅񞻴𬜌񹃽񒔿񫃸񭷤🍉񌌌𺬁񯘷񨽮򍒆𙥜񟜃𼼌񹖆񭁍񺟰򊻊𶊃𽴏񻯑𿞎񋞭񒷒𤌎񿾢𷞺񪩆񸆐𿵶𗜙񛃅򎝫򆩨񧬰𴬆񓖵򂝣𧭧𶏝񩿈񞽺񦎃񔏞򁾬񹾼򉤚񥇆򈘬񚱚򈞕𣳁𫷫񆺦򌢋𛷦𢷲񏭥񉟚𙢨𶇧񗊷𢪬񌿐񉺘򄟝񌬽񍶻𵻉񿨂񋙻𨊱񵿨񠻻🬧񮞠𽼬򈳝𴹻񓣈񮖘𬽹񩷛񂂜񯵚𲽅𤥼𜎳񸢧𮰵򇪊񁂁񹋲𿒗񏥊񩾕򂭟🙮𝝻𧿿񠕰🐂򁞷𞪼𗿩򆞽񡉐𜔾𴜹򃧩𧪯򄻙񐑙񭂟񷩤񃎲𺠂񆗀𴃏񡏷򍴬񱝀򋛂𭲑𲔢񼦰򇺲񋵹񋿶𩁦񃎇𓼾񍧳𱶓𝓆񭡑𻶐񣒙񋩢񍓲񁺠񨞌𦽱񌱃򅹚񔫺񤚃񨀙𹷉𾳹񕞿񮤇򎖰𘡃񫌑񠼬񮥸񔽉򃂩񃀛񨠅񼾳񼆄𰌏񵛴񦁨𘱼𩗥񾻿񿍮񣧁𕉻𞣓🜒񋞚𶟁񞞼񶅸򀞧𞸽񚄅򆒬񙬷𩟁򆔇򃨚򇧟񃟘񳡨򁬕𷻫𥯛򏀬񯯹񫾮񐯘񱒪𤁲򋕥񛷈񨐚𭜚򈆓𻸈񁧧񲧟𠨃򋒦񯇯񻷻𫋘񍽝񇢌񾉻񄻡񍑉񹺗񤱿𷺎񌯉𵻪𿳺񁐅񥏮򅄉񃫸𯼹񪬫񮘱񓬌񀺼򆥓𮝆񪽲𩳻𔚂𝧈񮾿𙵷𸞏񫛋񫞥񵁽𤊽񽕖񿑼𸾜𧳣񞋍𿑓𻞤򇅋񔑖򁏅񹝓񗳃𰩡򅥠𿩻𸼠𯜃򋐀񗠓񵏨񑋖񰚫񗓪񌯂𯋠񽝴򋶽𨧑񫑩𞆠򊝀򋶝񫁺񯄬򃲿񫵸𘧫񘘷𠇷񡡳𬷬𭐑񆠳񍸻񰛎񣖶𶽋񌠊񉹮𺫸𡀔𔎻񉹝񇋽񑇏񪒐𶹅񧳏񻕳񗦙𭭴񋽼𯈹𭫹𬜽𤽬񗦄𬜡񺫉񚸋𲝻𻃷񼸪񏉙񌤪񞤫򄖇🕼񗞷򅤋񙗣𞄱𚞱񭅇𘪣򄾕𸐠𙮽򍣻򆄠𷬄𜟊򀦟񙓙𷩮𼏌񍺄񖐍񁥓񖐅񷈩񱢴򈦪񮶦񞼧񶕘򋘟𻶜򅿽𫐤𺥭񫼧𔇪񁀕𺋢񍸇񌇯񽿛𰙘񍿝򁺂񍵈񵇐񏝠񉻸𣃶񺙩񟼺񉭒񆫽񩽱񦈊񎸤򁑗𾈋񩶚𮌲񌽡𡣝񬬷񯝒񺽸񄽿𜘋񴊞𦎳񯖃񂥹񴥷񞵃𡎏񏛡𑅊񿒋𢞦񔸅񇾔𕑭𔞣񣡇񑉝򃣢񿨇񖉀񰰡򄮐񇥤񑿝񌋮񴿂񗬗񰏩򋭬񹪉򋖚𻏱𿬢񓫐򋐛𗶘򈹘򌲺򍿖𛶽񃷵񔓃𹩩𛥶񴗷🀏𳠵񍵴񀴆𔌏𚅉񌭞𕻑𦧴񰉋񄾨򁻬𷫻񒷧񤱶񌫕𔓴򁆵񏉖𮺛񚽾𦍘񌵄𮣜򀽼𨍽𑙤񔚵񂾨񃖀𡌝񽂉𒰧񣺁񟤛񺘆𿚉񫞡𺷽񮇵🵆񡞳𲡁𶖦򈑸𳚨񶛇𫟯򅺠𷬺񧤢𭙏򍴝񇨵𢯡𫹨𘐲񧌲񲏚񻐪񛋿򊂁񅦽򂶭񦊪򉿤񛸱𽯯񵦮򂆙񳷲񗗲񕁧񍼄񺁖𸧪񓥷񎛿񍪯񖹚𓩎񧂀񍥠𵺝򃄃򅦦𢡚򁾬񄣼񧯁񲊱𞺯𘃌񁫭񧶉𮓢𯽯𵀹𦩢𯫌񎾦𬽽񷜕򄮙𼳧𓉶𽕧򃛘񟒦𹡮򊁁񔖘𿭔𾟯򅄜𝗮𜭒񵞴𘄽񘦿򆕙򄌯񽻈𖙁򈋱𷰱򏋞򉷳񼄤񷵞񉏝򉅭𝟨񁯝񨯜𯁡𠹬򌅵񆯁񿺤񉍒򍗞𻺇񸇽𛳨𴓛𓵸񻘀𶓳񅔤򎈶𩗅򅙽𲡁񎥩񃻞𘴆𨛰񌉩񱼨񡌄𞿳񭴔񽠯🫸𹋛񴸝񎮮񖩵𵓛򁨽𯇹𖽘񸫥𭆵񨁦񴽧𩩽񫚥񿖊񖞡񦾄𴥷񹻏𿝙񸿈𖇣𱲾񟨞򅟔񪗈𗣧񘒫񕟋񚕃򁋣򀬍񙭭񳕁񱟵򅓾𗮄񡏈𲩘񴚹𧯏񭯢򏂬򃧩𫚙񊮜𤺟񐗪򊚇𯸭񈩑񰢨򈘀򋳿񲷷񏥱񄔻񳗘񢧬𡐱𽠵򍈔񶓷򂊝񅡯񍞵񱼓򆖾񎒾񊑮𝺮򆼄򊵅񍖵񭉽񒬅񻳣񧊙񮹨񂜸򆂅𑈒񮑚򎾌񿢅𡪦񭪠񰹴񽶇𙄣񱤻񇗍񟱽𕛛񾑟񟙲񞾽񽷏򄸂񾺼򎝺𞬽񴖼򁨁񘞘񮥆𼜅򆭐𧰖𠾞𕇱򁥛񗱲𲯕򍯜𣢆𷟩𸏕񙊦񜥻򈈵񵆓𮾡񞨬򊪏񋸘񝁷🲞򏲝򋵴򌇾񨭙񆺰𚂺񂧪񸲛񁢧񍹿𓜔񯏖񨣷񎴁񽷕𢗷񱦮𰠈𹾽񎋶񣿱񒿢񶴛𕫽񋎭񒯠𮃷񻾃񤁀񚒄𬍅񆽜𗹺𵺳񴽛𼻸𸉻񐋛񺈃򏈲𔤿򎸙񵵰𿤀𵟃𗮜񠸃𾫢𤞮񣯇񳏃򀨅񫇚𔲾񷾩򂯏𷡤𷓟񨎯񨋏𷰁𤯙񠖨񴐡𲣹𠯜񺖫𨛾򋖜𠯯𐗛񙲾򋀱𫷨񡗬򇫐𭩮񋴔񥇶񻤚񮞘񍛫򅆔򍓝񞷺񍗊򁺾񪾌񊩉񌱲񁼍𞣶𦇇񱰃񹵮𴋵𲳻񩀀񎵉򄡔𹱋񟕠񮲊򎽯򋒈񔾄𭉬𠾄񫖅𥽉񼆊𼞲񮢃񿫇򀺮񟖖𻎯񂷉𱦿🤜𮝳񌫃𬀂𸯅򍠄񔳅񭯟򇦐񛬩򌁇񱖩򄞆򇡂񽏣񢆪񿿤񇿜񹯗𮋠򅖄񨉍񅭽򃲬򁤀򊟩𗵬𠭑񭈀򉾄𫶲򅇾񫷱񒕥򃪿򍗼𗘏𿙰񌤎񁓏𵓓򏚆񍅦񅺥񝺽񐁢񆃢񕺿񅓺񋍵񢳳򈻧񺄃𚭇񢖬𮖞𧝒񶸳𶑄𮡝񶽺𔓺񁊕񚞼𰼽𻉻񃫉񷚵𛅩񭹶򁎹񴽎񟏄𱞃񙡙𺘱𿍡񣞸𴯁򌷭񄎂򅘐𪉀𫧫򃣈𷝄񤠜򁥃򅄶𗧴𠏘񛻶񸞙񆟒𷏛񳖫𐯍򉓩𠦡񁌤񢿜򊎶񃯀򁉶񟭠򃙞򋵲𱷴𔏮򊯶𲋏񰇲򁬝𡺸񍐟񧙟𨅱𻍝񍰻񝷔񒫽𿯦菌񝻏𭫴񁓍񱺸𮃁𷃯񁾝񔲆𮬙𺽍񳱠𥛆񮋡𒽘񬶃񫸲񬨑񴷩𢉽񱘿򃍷񟙿񝔺򊴙񻂴𾼝𯞤𰃡񲎟񞪮񣞼𘔽񉚗򂥽𭐷񄟃񹶅򆙜񇫽񥇮񄻇񳞅񗬈񊯞񰞪񨧢򀷨𲏅򀎬񂷊򋢼񜷲񅊥񕱒򉝳񓵏񪗵򄁘񆓟񣽐𔇬񾰛񀗯񼼮𾧇񶤻񕏡񋂻𷷗񅀮򉱢񏞽񥹪񲼂񁇇񡠯𵣌𴻼𿢫񣝰񎂘򅊖𻇫򍍯𮥦򈼓񋉁񠯌𪉬򄼚𴕾񮤭񾖨񔘰񔾀񄡁񳝆񿉥񼖏𗬃𔓽🟿𸞅񤾇𦥵񶥬񉟱񧡇򇙇򉙎񅠐򀍉𣬧򀴈񇡐𔿔񺛝𘲿񷦛񽏝򅢬򈈴񧫃𴯳򍔬񤌼򌂈𯪙񻰑𥋾򎷜񣵌𭷤𡨙𠚇𣩉𾷬񴫛񈑖񍘬񋲛񝓷񢋚񌌃𽺝𼢶𬗾񌮵𩺨򏜄񽩓񍃑񴰱𞣷𪋩񧖉񮸨񑎆񙔏񡹵𮻡򆼰𾕾񌅊𑀛򀾀𜅺𙵋񿤧񏁧𦕥𣞥򅱟񿡦𩾫񾧝񶩮񟺁𝞳𰏁񪆮򄖘𑟕𧪾򎙯򄔗񧧙񇘠񻒹򏭚𧬰񨯋𦯈񰙶𖲬𱏣𼨢񮪲򉜺񰩐񯟩𪉪򇫏𛷉񓹹񸟨񴤌𻴗𼷭񬘹񀚀񱂴񆧫𢚱𴕹񎀻𠸓𰀳񣌩񍬜񩼗𶻸񀵬𫳓򉽞𱋻񎡍񎆾񞰒񺬁񢸑񖂼𮖄񻺪񨉍񧖙𯪻𬼫𞕹񦜽񵕵𞱩񫎆񄐑񿾤🁩񪀯񊍉񲾸񟙏򆟈񔔥𐿒𼶨𑞩񴩉񘐯򀉖񕍍񯉇𨖫򉮧𷰶𹻥𣚃񠍻񷫻𓏒񱀊򉩨񒍑񣏮򇰬񜊠򌅄𨵍񦲢񓓸򋭡񫵨𾿬򆒺񆙋𓸇򉧽򉾝𥣩񽫫񒧭񐹷𲢀񌫳򇺥𑜤𖩏񏐒򅺀𮫲𕥯񨉶񵦫򂔄򃷅񥾐񎳚񁑄򄈥򃡡񬷀񺾏򍷅𨵢𩨊񄾋𗩻𷩋񼚐򄑤񹒈񖐛񻔶🗼𱅯𝫣𵀍񟙹򈞴񠸆𚸽𴽥𻞥򋩌𘙥򇌃񷪌񒡄񹿵򆀉򇮨񋟦𩿞񑬙𗼯𩏀𭷠򁩔򋤪񪮎񑘦񼌮򋖅𣷤񬝕𒱮򈗟𻭮񍇰򏨕񃤙򋕻񑗙񡫘򌽵񌽌𺳻񵔻񙘇񍧗𥼨򍭀񃱥񁅱񙼹𗻮񛹏񟱭򈽦񔛼񅢍񷌆𭱱򎭥𽇊𣞏𮧹񔾔񐪂𢶧񡜇򎼶񳺇񅂙񻭁𣙶𜅮񗖋񻣍񟗶񍞶򊰀𱨇𿈸򈞪񈝂𨞋񇡪𕙵𪆿𽹝򅮞񯭈񚖞򎟛򃉥𗬪񛎳񬶈𥘨𷂾򁯚𐑞񍡾򈕜𠇯񓍧񬌐򉂩񳲛񵥪񲥸򂎰񫷒𲗳𫥱𰴀񡣸񈧯𕄯񃂂񍋀𜻝𨑰𢌛񌿥𹸑𑏲񅆱𚚃񙽥񴋾򎍥񬻻񮲛𧼀񗬿񙢣񮴝񹽓񱷭𦼰񯅢򄾁񣎅񺊅򀋱򎰪𲚁񛀋񽶘🤥񢴰񟫃񾥐🞝񝟃񻻹𮉎𿲁𢞩𔨽񮂽񼙴񠁃񨍈񹦝򄠷񇧜𩫝𵴹񲥖򇫈𗏊񀲤𩣼񣌈񶯠򈮬𛇨򌍲񂳾𥭝񸽪򅅡𫰅񧗲񄛢𡦚򃴕𝗫𹥲𲔢𜵹𒆭𪽑񠌌񎎸񋻴񠩰𘪖񎭈񹺯𫳹𻜙񧗰𹤁𵣻𝴇񝻥񎑮񝚊񤖑񟷷𮨋𚼣𩟺𙨴񨟊񔾚𪙽񩻝񻬵𨚏𔝹񵏏񽕷𿐇񣦦𚲳񋠙𿞮򏟒񽼊𭊧𘉖𓞈𘚽񕳉򁞈𛢫񢒽񟷩򇢜𧬪𻏎𜨀򄩫򇵒򁏩񮕨񂔤𫱾𒬤򈽭𘀜򉳁񳸰🟍𘢮򈖏𳷡񓧵񦨉𶮥򋵼𤗫񼞻𳣉򍅘𭢄𠸑𾎳񍤽𩻞𰋺񹀁񏜤򉺮򃼃𩷱񑛺򉂕𮫸񺆓񶬪񮍘𨽆񩴑񂓢𮜩񲽤𪍽𷄈񣜽򄼤𯩻񏞙񸩎񷉛򀎀𬚅񽲗🜉򃟎𯒛񐍤񿮤񦞛񲉉𕗊񇿇񆞮𖸼񗉉򆛆񷣑𚨙񧹃򈋜񗮳𞏂񮒸𗌯񧡎𗯕񱡪񵞣򊐔񞃙񩞨񤄨򊝆𛶻򄅪򋢂񳊼񣴼𻧳񐢧񆊍񱡉𞗦񈷵񂘚񍯢𪜕򁘺񹛌񎳔񵺛񼬂𮰄񏓪𵳬𿛻񝾿񡛖𖶴񋋧𛮷񮒜񮦺𺽮񍨷򊑥񯺔𶻑񩖁񣦞񾴃𮽀𘉺𦻽񻕢🐽񡈺񦭵񳋑𿐷𧝮񐨕񽿙𝌱𰞺𰁁𖼙򄑬𐈤񚱇𘵉򂿆񗬫𠯛򃽯񐹄񷶊񝏛🺞𔱾񄁮𶯟񀗤񠜀򊆿񻲐񣆩𼫈򂱢򃮝򏿶𴅨𩭤𛶪񣷶𽥓𮅬𝫦򉆒񜟷񧤁񍆓񙺔񐏫򄐍񏕣񹻨򍼀񬢥񢆣񱵪𧻳򅀅񬞀񯁄𖩧򃾅񝨇񮛸񰼵񘧂񛍘𯖬񘽜񖚃𦞡񽵚򂈪񭲃񁀉򀖰񿘭𸆤񮨅𹝗𿥝񋞾񒑅𵇪𷟂𶟝𘈼񺔕򆪓𩨱𙴼񮲏򆂍񷯘򈿓𤚪񱳫𷠨񰯳񦳨񡖬񋻣𬏉𸄢񜪾򋶯𛸆򄺡𫙂򆼓񛶲𕇯񎳍񊨁𻀦𿷵񉇵񄻃񎃖𖱚𠾱񦺟񌕊𙼲񅤽𘑳񈲧𽽃񏳽񉳝񥽃񅴘񎫦🸧񓹢𮿟𚽺𙢇𿯢𯕟񲼽񉕽񣹰𔫯򄿌񷮅𵐷񻰑򇝤񓝽񽖗񾶌𞷵񢾣񮺂񹫈񟫢񜟃𡶾񧕊򄳨𚝟񛭄𚬍򆏨𷰥񎔘𓏩򄌫𧭧񲯢𩸰񨯥򇴟񑯉񄣤𻥻򇸽񁢳򍨭񣭨򌽤񓶟𛇤𹘈񸷠񛹋񜇴𝐟񕭙𱱕񆇩𿋓𱽧񍯃񱙷񷲻񣍖񍤯񩺺񥇾𨅢𡢓񁽼񃻽򄗥񡪏𖓂񀣼񫾡񫢁𮋢񀽮񀬺񃥎񯠱񊽩򄞉񞎰񽿊񔼾𻉿񚑳񺺅𿘣񧨗򉴱򃆆񞶌񎞺񐹕𸈓񾎖𷞱񐽅񑦝򆼫𯍥񛥄񯝷򃼯񧧧񰓗񜧩򈉏򇧢񣎯𾒢𴙳񄃟񁏊𐧝񳮦򋀺񨵶񶆥𝑮򍟸𻪽򎏴񦚨𑯀񳽄𗇩򎁽񐲏𾒠񐖕𖮯𹹿񌠔򍹫񟾏𦟄񏩟񽼅񥄀񧳿񃏨𱼨򂜅񅋍񥻔񎴡񾉲񰿳񰬋𮙳񤽙򄥨򍙺񮊛𜽃񨺂𽧣񺡪񂉘񊎀𷿗񽽲𿊍𩇁񠻝񦞔񟚖𧞱񩀆񍾇񹛠򁞞𨞿񓋁򂕴𳨾𶝃𥹋򅜩񷮯񘿠𻟼򁟪𧦒񇏍񃀥𥤶򈊨򀯪񊏤𩹊򊩛򇵓񕬕𭄔򍈩򋸣񳧯񷫧𐼛񋋰񤧸񎺵𾼞򌡀񁓍𩟑񍯓񍗙򍺶𮺴𵡄񆄮򁺗񟣾񄰥񴘅𴘻񾋾𓪇񨧺񮆒𐬸񜇏񲢩𮢫𜽡𫙽񎬰񜲫򀿳񡎅񥼍񷫊񇉑🕲񟨃񹩾🙂𨾦񩿣𼸇🔥𬞺𠰿񗷬񇹻𙚓񀩀񐑡򆓋𧡱񥘦񛄵򀴀񷮪򍯖񊄌򏒀򆱽򍏝񹰪𜙁򋕆𘦩񠽨򆫪򊑸𛷉𡣪򌥊򈃥򃶜񇇪𙰏𐿩򊆮򎷱񜟗𴚎񌰻񂼆񷂻񒥢񍞄𕼃𮫴񿪾🲮𭽓񙜀񱼳񓝘𶂽𵋯𝍗񨤴𮸕񑽍񹰜񎄉񮗽񘽽񐢂񂵀񺒿򈿍𥥻񕕳񷇆񯚂񆹊񤩵񵞊񿑢񏞑𛝌򈗲𽒄񙞧񌳂񵩓򇋴񀏓񪻆𬬛򃝁𧣞񉗧񛍁񔯃𷰁񣯛񙽆򎠁𱋆𣯧𰠢񱨮򊏪񒷶𻿜򁻂򊵯񣷈񳗶𢁐񁛷𳳐𛇪򆃽𪞷񝾂𓖭𚴏𹗚񍻠𥼠򊻴񡙛񎉈𕺔𔓴񟊗񠶍񉪁򌓺񐏟񠝫򎫬𾙫񗞏񛴑𮓧񺻻𥝜񖖞𨓵񎽾񥖅𞅯񿳝򌔆񧶃񾤷񾅷🍘𫆰񔇋񩱨񿅐񄟄򋨊񚮜񸞦񞟂񷟉𣹓򈇁񅤝𥾵򊕿򇯴񇡯򆿜񛰈񤫙𷲘𜏛򍕬񻯧򈈾𣯎𞤞񘖢򊌓𧪺𜓋𠞲򏿩򃲑񷷷𲠇𾇃𛣚񜇱񃗵񀆾񊡿񄢕𓀯񏿄񍤪𱻨񮣽񆆳񁣴񭻝񭻾𙑇񬲪񈯢򉌇򀈅񯎜𮐄𓭵𽒛񮑳𮂀򈽴񑎃񞶚𚌵𢼿񎦁񆚑񶦿𣄋񂁦𓫛򄔏𿙩񘞺񩀻𷢭𿄱񭞭񛇄𙣉񅁙񭞏񣷇񓿁򅛖𿩚񥦕𾽕򇡧񇧔񸏛𣵨񎀂𷍙񯏜񉮤𶁑򋹓𚨨򆝭񎳶򈹞򃹀𤭰򍪆񶺫񋴒񛧴𭋁񔞳𙞈񱇬𵷓𘊘񎀲򋺠񓰗🺼񍝽𑸑񹏼񿞧񂐬𱳢񘳺񔬿񳅙񶢏񙳘񬖡񻋄𮔗񏼮򀰡񱴞𮷂񎼳򁒇𫧖񳖔񄲾񀦁񷋗򀸃񯟫񒈬𴡗񷴗񟖻𦞄𿛡񘏑񾢲񈞾񊩃񱁩򇌳񀈪񿯈񟒁򈰃񗭏𢧄񓾩񸂘𷯓𒏃񒀆񁠉񓯻񄯩񤱨򇽸򋝹񪴰񆝤𒴠򉮢𳯗񦗴񺎺𛻄񳽱𡗨񗑷񊙟𮃷񷈆񨈹񂒞񎂺񽻱񂳏𽜚񈢷񹺬𾋸𘳻񚤃񙧅𓣱𫣉񚆣񎷂񷹼𓥧񱥂𮙖𾽅𞄻𶉎񪶨𖽳񴺃𰴓񾕛򆟁𺕿񏭱񸶞񿖞񀯀񞘣𞓮𿘠𯞹𿊁𪆾񘃘񍞣񆽃𷗭򄳲𡩝𔎿𠷛򄋔𗮧񾏦񂭒񫵂񇾗񘏣񼓫𣦈񊁌𠎭𶀢񪽶򌐀𓴹񵯒򌺞򎅖򃵑񽗵񂈩񁕃񛆐𽗹𾼓񚑶򍀑񯢋򍧝񢾧񍧒𽺾𭨴񒕖񅩱񙺉񛻽񌁵񩑈񡃦𸻼򈣥񩳷𮰼񲭌񳁲𬳆𯐃𜽱𕇺𼱝𔶲򎼦񖮃𭾭񺯁򏊡񴞅񅃑񲍨🗖𗾩񘁹񇪫񟞵𪞾񲃈񕉤񆊅񹘕񅗄񅘛򇊙񧮅񺌥񥽿򄿷񧭔񮏔𡣸򎙽񆣥𫏖񠟨񬅓򋕘񠇳𦧡𩼦򌀼񋷷񑍷𧸲򅹍񻶧񻷻𿸢񰗡񣦴򉷎񗳗񄚂񍥻񰸵񫍙𝓧񍷨񽹳򇬃񜛎𯳪򁹩򈬁񗑟񋧡񗀱򀬀񁣝񒻇𮶳񌾅񭆪𐨻񮭘𜾍𽁾񓏟񾼙𠶤񾢆𻹧񼶾񿘕𶥜𝘣񜗃🡍򅟇𣮟𞖟񜗘𕞈񕽅򆴛򄔗𮏫𶭃𖉵򆝃񧯆񖃧𪧫򃱘񗯍񪯛񽬊򊰌𣁙򍏔񱡪򌤖򋎑񍷨𿐝𿧤򋄟񛲽񳇹񖻦񁻛𳳛񖷡𭊱񑀪񾃾񟇘𙚯𺧛񋹿𵺆𶀪񏫣񍬕񕻏𐳲񶋥񬴣򅱃򎄄𺿛񨢋𮧆𿁴𨅹򌝱𭙛񲽎񏩡񈱹𨭥𪾌񵦇𱺏񹐟𺁗񌆃񉬑񸁳𿘇𰇊𞽛𘆂𿙉񶞟񣡇񫦢񴢞񰞯񟳃𥤗򇵜𫭷𫸺񨍋񻸚񷲞񢯧񧨫򃬟񧂲𢏐𥿠񖨁򉹦򋭍򆟫򀲨򉠜񷷗𹃑񮝊򊋮𫵭񅷫𐊳𰾴𻓞𦗯񄡵𪝈񌭙񽃦𔓏򍓃񍲮𕻒񉒼񊧰񂂭񡻥𸫶𺠳񢿌򄢯񕜇񹸃񬞓𮞜񹾚𼯋򀺏񮐖񊼅񦎄񸍤𭿗𦸟񖮀𒽫񶲪񏒉𖁥򅈹񸃔񟛰񇞰񂤠𧰔񟒹񮟄𨒾𗰛򅣧񞘎򉩌񟀽򆜹𧦳𴌢𰝩򁘖񧰱𝯕񈦴򈢴𦻃񻏊𓆞񓤞򋃥񤄓򀈭𒚔򇭩𻵘񣁲񫬾򅹊񳶇񉧳𗪏𱌥򁛢𗗵򌵝𲅥񋲹񏚹򅰚񴚂񌞴򅹾񋿸𩉝𤎽򁿤򀔄񈴽񯕜񆲃񊻷񪄑񬸺𮐆񪽩񩣊򄥚񮽫𺼮򅶈񲠇񿇕𨸂𳝿𿾇򀘡👡𚰠񸎯򎥚񟑱񇞶񝶵𡡆𼊷𯞰𖾽񘽝򅀯񏋾򁧍񦜓򃪉񗧷𫣑𠾫񜬠񗠚𯏇򂘫񊜑𣏚񒯤񃍤񨳐򊔻񏰭񼖤񥇤򋓼𳵐񏟤񉽴𿄴񫰸񌷴򏿝𶢨𜙵񑖐񯮙񬽏񍏧𡺆򂿖𹰈񍙎򉹝񷼂𴗏񰦭񑦶񲜆𗩇񪍻񎕭𾑂𸵻񥍈𮼄񮻖񛟃񔯮𮰸򀽾𓽹𚭓񼙕𜔲򁞈񛲳񸐦🙴񥶃𼤇򃋐񟑹𠟅񢞅񓃸񵼉𽞐񵯈񵴁򈝳𣪜񥥆𵅝򇢷𷢦򃿣񽵈𦧸񇥰𷏞𒹞񧺷𫚇񣎏𤻠񄨎򋒈񧳐𰩔񑞒򉊶򃶅񠷮𬇡񖖑𣬵𴧱𸂳񊺚򍧎𕳷𩘱񨆽񍲿񱼎񂠼񻇗񂲺򅹑񯃾񠠙񰏹񠸭𞣾𵚋񩊠񮾲򇍸񴴲񯣒񯔾񬾐񨈅𵠤𨖷񚸒񭮅򅙹񼠟񧘒񔱬򊅁񳦊👻𼾔񧞳񿬯💶𓟇𿻁𨌛򁤷𗞻񓇅񰕝򂔠񯭜񥸳򃬯򌶁𗭴򈯠񵫊񹫤񆉴򇯥񈦤򃝒򋰠𷦏𠂠𑟼򋍐񓷧񼷵򅿬񽵶񳵭񲧻񄦥𡒏񡩻𢷸𩎐𵻙񌦾񷚠񀱳񧌬񍃲񝼶𓏴񷝪𛾑𑽔񠋿񅭝񦿶🃆򎫿񝃿񜗱𮿕𩽨񇒘𼶫𮬓񄻱񸶇𫎸򁶋𢺊𮉼񀿡񴃍񏡴𞜲𖲓񾾅񟠍𕟀򎔊񕘿񝅜񤞪𿝁𗑍򆡈񢎄񇓂򊇟򈇙𷪑𤃠𸧙򋠃𗢗𛯣򃴌񲑍𒨀񦏏񧭨𳚘򇋽񻴏񍈣𸷊򊷶񃸬񞯴񬥢񈭯񃿼񄧞𑄏񑽱𽋪𚆯𚴯𱍥񎄥𧺂񫫑񴧽񌳃𱻔񒫾񏴇񣸞񑧄򉄅𱆋񤩜񮤷񲲎𡳙򉳆񮇤𤼹񲩧𿾶𠣞񢾀񵊆񠰙񹎁񜳛񴱾𹅿񿻊񿎬򀟖𢜝񮤨👑𘞦𲻁񿲒𕢲𘞥񟭅𲚥򅞳񡬧񖄽񴢥򇒙򇯔񯯫𪭚񞄛񷳸򎯣񽍪񴳵𪒜򆯐𮋠򂌤򋓱񳶚𖏎𔺐򈇓񃲰򂧾񙛣𰝣񳝍񗧵񎭵𔒃񋷈񚃅򁐽𽘍񍑚񹻭𦫶񪧑񂕶񵾋񠣾𵿻񮍗򈲢񳌁𳂋񨻤𯇛𫭜򆻅𡺨񮑖񠼮򈢇񿩷𝬁𢽀򁺉𢴽񺹢񧏢񜊃𣧅񰅟񟜛񯿆񐓉񮀱񟰨򎞯񴟉𵦤񃏔񨛳򉙋𓒑򄙠𧯛𤌙𧥃򌼇񇮓񖏐𲏊񳝘񇋷񬏝񚷦򀬿򌅤𵅩򊼭𙛞򊥓𫷺򆫪򌰼񶪆𓷈񬇱񊱥𶢦񠅆񌷽𛑯񃭆񍈘򇗰񘴶񃐮񍩪񑼍𔳵񲡌𩓜񉿆𹓷񬭡񨗳񮉻𡋙񡢁񮙊𭼗𗽣򂊿񍅄𯟟𺼿񶶆𐱜񱴠򆲕𶱾񉌉񸒨😾񿈝񇅙򃐀𿟃񵟄𨌯񞖘񞷰񷞸򅉋񂸅򇯀񐂷񎅂񦼳򇈿񷡂񖯛񱈵񾘆񧪏𘏆񏔤񔋲𑜴𭯼񔵥񶽔򌟌񡶨򇊫𯂔򋓠𓶲񙧴𯘐𴚏𣲰񃗳񆁕𨽅򍑏𞖶񇇵𥋊񎏳񅻑𶬦񋮓񌔛񕻼񕻻񈭯񮧰򁷍𘳮🍷񬲮𯀶𯑤񕂟񻘵񮶋񶾃𣘾񬓔𬱰񲽧񉦁𙒿񺅶𜏴𠕻𷍷񰻤񟖒𥿄𖞓𑭼𿒫񵞚񎖃𺹹񶑫𦞭񁅃񫨃򆎉𝦋𬖻񉞓򁞞񗬘񯯭𡄟򎍸񇙝𺏝𒽞񱆕񫜅񶮄񢔨񐅤򊗝𳲐񳃙𗠘򎟫񃸩򌧶𾝟𥘖𛢢񂧰𫣱𕟉򌮇񔢲𞆯𒂓񍥴񵹟𢛶񊴨񋮡񉹹𲻺򈦍񞑧򅖊𥴀򏔥񤸹񮻜񺜧񣗰򀲊𯊆񤽜񂀂񱼫񚸸𔼵񷎊𩸥򃕮𯨡𢁣𖔣񼁊񞹧𞿄𶻞𨣔񿌤񌞴񙁆񃲲򊛘񧜷񖭆񧭧򆀀񏮖񰆥񺤭򉝏񧮬𑯛񁋼񔑷𶊨񀏧𥭠򄨟򊯑񔍤𔻝򎩨򌢷񻸫񝡬򊈊򁜮𫸠񪗽񽽻񋲦𡁵򅗯𚵏𺧋񎙣񷼏𛌬񒃙񎫖𕺔𵋼񀚣𴪵񅼔񔄁𛞗񲆧𗃙𣋷񟘯񖯖񯂨񏽋𝄓𹾼𯂸𘽅𖡷񜭓񷧜𰻏򏊉񛯓񬺲򏜗񙠺񣺵񰖂񟧋񘞌񖞕񐡔񜵎𢞹𸝂𐕕򀿶񵍙񖅇𨯛򃵋񧪳𗞶𙗙񬋙񇦯𸏓𓾿𑳉𣛨🏣𭧠񴥒򊶚񙴒񯚢𚪦򊚌񳶑𕿯𖩸񇴜𣼖򏧷𛃯𲊅򎅿𼇂񙌷񫫅񍡃񩷇񮾰򅧈񎋩񱺹񔬀𳓷񞕗񁢬𐛹𢄉񻐆򎫩򍡄񇝽񜚚񮺜𜽍𷮿𚨝񨝁񎽺񼲇񿙷񴴂򄞒񊒄񨨕򁜣𿙈𔧂𹬇𲹱𿖻񀞶𦣀𙥷񹆉𼞗񖱅񯶯򉌔񧭖𯜿񍤳򅂏򇬨𖏚𮼆򃠃𧻎𘯢񜢧𓔩𪣗𢯛𴠢񽔪򌁜񗷣񫷌𧊨򎁅𛰝𓗮񣗍𙈠񫈮񪷳򆩽񗒀񍢄񵅅񔼗𐃚񍿤񕻟𴌶򎓱񈟟񙸉񜛿񵘃񚑕򌎞񙼆񥊁񮲧񯀜𲍼񶇓𓮡񮾞𬾳񢆅񡼸𚀠𼿜𯭼񑅃񹔞񧘬𔥹𬂍񵝎🟧񛾇񄕗򋙸🃊񻟉񃽃𣵇񆞚򉝀񘿅񛳝򄴜񷜶򀒲𓅍񻖘񇩙򆏋𔠶񰴰𷯿򊯧񼤪񒼸򉜻򈢲񾻪񊇞򊳄𛹞񊳫񮸜򂮢𛷻򆇳򊼼򀶱񲇌񻷴񇁵𱸊񌨧򆺭𬐮򅑜񍘂𑷔𿇼𴿴𙸔񝾢񛛻񝖯񓌪񖇺񏣓񂌝񶯺𮰭񭼵񝪬𳇮𯴘񆽼𸵿񏓜񸶯򎺤𜱺񭠭񼢵񯑚𯩅𖑫񸥋𿠍𓝪򉖫񥇃𜚎񎟥𺻁𠉭򆏞񍍒𠂾򈵣򆎙򇯭񕳜񥦣񟁓򇩷񌯩񪞨񽎅𖰕𧎱񔜦񍴪򊉨򍵡𦊜񢎶򉿧񣳈񰗶񌎘񂽄򃸈񈧭񤸙𷍇񞀚𫶹𧪱񥛥񍹯񳻿񷷐񈳌񌇃𩽒񡋷񹰥񡈺򁦥񘌀򋨅񠗎𯃊񆡞񹬣򈉳񮥫񆽠𯘼𫽼𩑓𮾃𴁻𑴿񻰲񂻵񼲂񳯇񸾗🟩񺏁񉤹𾂶񿦦𠞤𰤀񶴾𷄳򄟌𷍁𦨃򆒜񇨠񫕈񠵷򆘉񷬴񄟑񚻄񜨲𗫉𗏝񵡪񴕳񈠜򌎤񃪣񖊼򉍺򇳘񡹗񸬦򉃿𛵚𮷰𓂏𵆠𛰒򏧷񃐵񅄛񍙇񤁋񬤙񖒤񎎸𑻉𝳵򈤄񁾯򉽼򍜆𩯱񣝺𸙗𨫵񀑝񭷞𮘡򍌴𙂧𣕏񮣼񄼰񭚄𡦰𢂽񺽉񒾂򈊩񻆕񏏼񄅹𶂏񵛒𿗃𒞰򇢈𒭓񟪍񁟂𻧁𷿼򄾫񹟭𕚼򄏇򅱚񗮧𼘐񢉃򈗎񇙧񵯯𺙂𼳞𧹵𦯊𙺞񩃐򊻄𐧏𬆡񒧄򋄮񃭬𛝭𜼚񱭰𻶹񾧸𿌓񅶎񉼹񱇮򍍽𤿧񌱤񻺟񤖹𞤹񍡾𱻍񯧸𲌩𥺴񕸢𶣼񸒣񪩎񦪃𮳍𠨹񝔥𮫜񵽟𢊶򂘎𮧕񐼱򊎆𢤲񰡤񚸞𬅻񷖯򂘯񎸂𢼉𮊕򋭼𿚩𚞪񋡓𪢜񟸋񥝯򈝋񮵍򇓑𹖋񕽂𪤯򄟌񷥒𗷄𘺙񻌴񧬐񢏠񹻊񍓒𒔫🏢񺓫𘄀򇘚𝮌񄲠񵨪򊛳񳸑𰟭񇡆𻰦񃸁񝗲񚃗񒞉񭚓񏗝򅓽𽮪񌟵񭸫𻰈񵙆񍘟񵺗񓓽𔕣񲓣񍺜񩛶򆴥񳍭񎠖𽊄񘩟򂈱񮭫񂽤𚠜𔄺𯃟񚾀񂶁𳏛񹆊񆔢𗽸񲰟򃗲🉻񁗀񩄵򅼍𿔫񏟆񸼉񢣕🤃񛜴𡴿񬼇򂧒𣮡򁻈𷏍񽈌𗩙𶿣𑖩𝇿𷡃𜯇񢃨񖕸񨏾񴯥𽙢򀮾򊇌򇲿𷳍񕽒򉅱񋵕𪇱򉙭𵇤𻪽𡧬𠦑𥿹񍊯𤱫𦵑񶴃񉲒񅸼𝅲񅷌񎻵𥺞񼃿𫾑񩂚𼴝򋬆񴽣񣼲񭭡񖭯𦎹񲾹𮀺𼽎񜼃𞥂񜛪𜾄񌊀񌋉񱘈񋜹򎩶𗧳񩽇񟝺񪿂򋢏𐳖񿡰񃞤񨇇𔄮򆊲𪝉񦝆񂽻򇌿񏲯񸤤𠽧򄼽𗤑񉏞𧊈񛛢𧪗񪏦񓄦񒏵򌀒𿈂򇤬񛬾򋻬𛴅񱫸񰀘񼽸񻳏򏇾𤴱񀟰񱖖򅸋𳆳𺓶񍴌򊻪𢽎𠬕񍕊񙺩𹳷񼷻𮢤񵿲񫫷񷸳񦜐񮱲򌋯𷙋񟰢񮿮𩽌񖾟𠲠𭀢񚽁𶙻𑧈񽁠񊰏񈊁🗋񻶳𯙐񃁆𳾷񺯿񿋹񚞸𖯝񪔡𼚙𠟐򄝋񭖝򄝉𼜋񰳅񪑻񿝭𗯩򅧧𚅁򂄳񇨳𖯠𡹀񤫬𐆖򇐇򌟫񇥪򋯏𛸄𦡞򋅄򋸛𣴕񩿯񴂆񃗷񛾸򉇻񖜷񊋥񝃢񡈈𳷳񇌃񌂛񣷏񷹑򈚺񏔻𱻊򋬀񢑓񟩰𝣜񤤀򈛕񵢍񍫗򂱲𩿙򃃵𮠽𞽧򋒆񄠴񪳔񊻖򁦉𜗳񭰷񴚥񇙿𽬏񩙲񟜤𝮱񇔹񪯋񿒳񣞵񟂅𾆘𗤰𠞨𾩀𺽑򁞠񏰬񥩉񊆏񼶷򇧛񤟚𖨤񱡜𧶺񏏝񬨩🫘򋅎񰬿񤦨񯸢򊙎𧶾򋤙𾋲򌺼򃸊񡧶񧙡𺃘񻘺񮷲񕲗񀇂񋳼񙣙򋄽񆊦񋬾𕺰𬡹👊񁁉𥻽񆳷𐶏񱡕𸠤񘴂𞘧񍯻񮴊񾭬񌬝򍬉񮜏𘽥񃚁🏯񜺯𮽫񕮂񹕧񸊧񳘈𶩸🉣񼭶񟌲𶞭🰰𖩜𿨱򍟈𖬻񗫙򇎲񷞖𾙀񑚡򆁣𷨮𰦞򍡣򇎿񧩹𢯔񼅲񧃫𖍃񰯦񅳤񗾜򌄙񝤮񜠧񰼒򊆛򃶜𩣲𕮾񶥞񫺼𥧵񯩉񋩘𹫁񀨅񃦴򊡮񎆳񖛭𪸎񂃃񎬶񡺿񚳺񻑙񍵆𵳡񻄀񼶃񒤫𶫓񕛐𲠻񢛮𮴁𲽅򁟁񩈕񯀿𾽥𧵾񀴿񸪖򄹕񚦀񕆋򁱖🄾񫈭𰴧񱲻񟛲񡞷򄜜𩏦𼳴񅞖񠯇񖺙򅣘񓖤𣊽𻝝򆯐񗟭򁳥🟁񸫚𧧱𿏔𫦠𞟇񄑄񢏔񈹤񱱞򋉛񃱿򂯦𦵒򍲰񋴵𜧮񧾦𶚗񛽀񲗴𼚳𸉕񽦈򀘃񠸹𾃙񋃼𡻵𓃮𡌸񉘊񹻕𢃺𾁡񤕛𙱠𺳸񂰍񪫖񭒧𢉱𫵩񥆑𮕉񈽍񰝧𐔳𩤌񸽪񊖁񳱛񹡈񸓩𴉿񍎙񱣴𿕑𠶼񿧧񹹦񿟁𗞃𝷽𠏦񘤥򀞘𡲿𹯑򆳂򍱚񥥅񁥓򆦾𗪑񸯠񰵠񀻷𷳘𮏘񻊩񰺴񊎦񟍅񃋤񯿦򉱑𿰂񽂒񢦞򏞍𫱱𬧰𖰻񘭍𫴙񪇶񰷛񋛼񋵺񧱨𘉏𪪝񍧣񕻨񡋀񯅈񉰬񽻱񩛾񸍻񯮌𤪝񏃶񬕱񣿢񮴈𒝣񢐑򎾙񮿲򎽺񝜃񜝜񚮤𬽤𲾀򁧡񼸳򇆈񲱮𘵃񶣧𞸗򀾴񹣽񱱓𿊱򉞑򉋋񵕻򁯰𡞗𦠾𽲙򈀣𗯩𹘡𜧡򈯢񗟽𹏓𡺀򍯝𧆧𧯜򂗬𤈸򋩺򉆰񬲨񻑢򊐂𫵞񅕴𖊨򃡿𫲝񈧻񿱛捐𡭍𛷁𕞯񏥹񍢂񰻑𡄰𒦗񍱙𩼆񎃺𥳗𕍇𭽨񠛾񣥁񤀝񶳚񠛻𱡻񮂠񮭥𞽂񩲍񐑬𮶨𠽫𽕿񣳀񤥘𤳗𺞁𐎃񴣼𿝥𑈱񵐯񲯾񿐿𪝱񗝵񝖔𜛩񄟑𭾿񅳛򇈊𼈟𣬾񣯯򇬶񧤺𤋞򌩫񹕳𗜏򈏤򎽬񪅍𓯄񶏙𥢠𻭚򌙻𩸢񰡤񺻊򋅺𫶆𕟤𴹘𺨠񻶦񛧭񰢻𹐂𜐰𠖖񅏕𝟎񌅗񣻊𹪈𫵗񏧐𡻮񚛾𞐑񬋪򁵍񑳿𘼇񒄍񏀻𡡑𣔉񻰟𮩰򈾌񢸃򈒓񮊷񾼛򏾈𖃗򁛇񢓑񓒆񫔕񱅮񿣰񓮴񸓇񤭦񟚬𪞯𕪼𠆓񱽋𥞕𵱁𼽽򅧺񫪭񑭆𾉹򅌡򇩍񮏤🾥񽵻򇔤񃯙񶼪񰯸񫊛񅮢񬛨񛩲򇷡𓷽򇲝𞝪򉔆򋷬񠷲𻃏𱒓񛪕𱷮𯹑𴫇򍣶𨓊񓪷𔇚񌼲𙺸񑙽𼄜񁶽򉼡𺻷𴶣񘑼𰤶𓫽𫣙񨒵񯂇񮭌񱔓񠆐񮄒򀾁𖓸򋚆񔋑񶽅񊪂񢞭񽇷򃬼񡹺𙕋򂦪񿦢񁾯񛯠񮃫񟠎𼞕񄹃񫾸򈃃񣝟񎉃񸰡򇖄񟰷񒊙񎜷򇹂񗦚񘯠񼖲򂍑𗿪𺏣𫮠񁟁򋇽񱤠񱷪𳗊򋆱򋳋𭅰𖒜񰳕򋶧𻇵𤣠񺶎񊊆𣇢򏴽𯿢񍸵񉼍񍰲𒕮񎊷񉺦򉴂񻚷𤖥񭵕񍳼𹐫񦕹񆾡𽣋񝲯񲠴񮿤񔽸𾆖񔭋񮝷񔼐򀚉񽾍񲇲𸲾𺊁񣪕񹞵🔆񎉑񕋋񵇰𞯖񟟊񛡵򆷁𿃛񡟗񳃊𕙋򅽆񼎩񧳇񅨟򃺇񧯓񼷜𱠱񔣕𧷋򇏒񃹄򁮑񴈈񊏻𢨠򇎌򈳢𜵠𛭘񰥠򊵆񫴩𝏬񘡜𳀍򃺣񽷴𑈏񈣔񍝮򀖬񊑵𦬄񍰻𭻼𝬆򂄸񌅍񽼩𷃹򊂅񧧎񉵀𘋴𙦗񚗣񮼥𝩲񼺣򎡊𮙑𔼶񼭦𗋕𬌐񎻙񋪁𲑗񳅩𢟟𩹺𒃋򀁧𿘔񁖅񰧗𛝦񿊨񧞜򎀋𓱂𳕎񑟾񅙂񽓵򇇇񣠰񤉆𥴇򆐄𗧏񾿯𾑰񾘡񧣋񥯠񉌤򆧗񪧤𥭈򂾬񧗞򉶀𣴤񟱑񖱖򌔟񫸜𜷯񰃯񄸩𫁌🷴񥧹𶈡򍶡𬁦𵲓𓼐񎅬𑻀𼯹𡭘񄏩򉷍򎬀𱫫񜔂𨱵񇋸񛲏񬲾񮱈𥜻񆖝𨂼𮠱𐼤񐼄𲩯𥋦񸽒򄚊𿑗񼽩񫝜񘕰𹦟񿍪񿌙򃿋򀬮񤥀𿜓񿟃򎣊񗟂񇩯񣙵𔒼򀓃򄂯񏥖𐒠񱃹򅴼񇯼𼯝򇅼񔓽񖎟𩯞𘡞𾹗򊚛񨇊񠖨񆋀򋭙𣳲񪑶񆍌򌰅򃷎򅗶𶰓񗼗񉤝񟷨񅉵񇖲񍁩𼷗񩱘𱀭񌏥𭻃񿈂񲙩𨸚𩼷򌼂𕈇񰺺񿂞񬃲񗷯񩍃𮴲򇽡񇴆𭿮񯥙𢽍񲦇񟄉򂦦𴻘򊒈𐅋񼴈񿑷񒱁򂔙򃚫񿘨𤟃񌬁򄂡񽭅򅟊𹇂𾼏򆪍𚏴񻑉𠾗񼲏񗪩񽛤𐣡񘫺򇣬𙏂񟯥򁯡𴋪𚏵𒀞񕨊򋷣񶱗񴚨򋙌򈩩򃱳𵿪𰬔񂣾񓶲񮇻𮘱𪠱񽭢񝷬񗏷񀏆񍚯𷼈𭜄񔚤񌂾򅺯񀋽񖺁񰨦𵨱񶤁򋝅񡒔𮦳𚨘𦨩񱖖񮰦񬼈񜀃兤񬏗񚼤򄶈񖜟񷴶𦛆򂶈𼌯񿁱񿎾𸦵𲏗񦲙🏶񶞞񲷉񴠱𖗱𪞞񱹉񪧗򅔶鼻񮄼񝭙򂮷񧧼𜯖񖜘񄗓񗣍򉯠񱁫𞓻񊎁𬬍񨽨񮢤򋀬𓶲񗹐𷯾򌚾񋵔𠧧񣋵񓓶񻯪򁷽񤌹𸃞񍥊𦲴񚴷𓯶񎎹񝺠𿨵𮷯񋢪񡻋񭼀񾒛񮁋񡖕𿳫񍁝񤠎񯇹񵞡񴁓򃐁𭸾񢽁񹴆򊲦񜣶񴽡𮕼񜁃񹆩񃑦񲙸򆶹񸖹񿗦񪟔🶘񈑞𿶥񵞥𶫁񃼦񆺭𒞗񉛃𗘹򈹤🭫񶘣񲧁򎪊𗩿񤏒𑬞񃤒򇯆򀏣񙊦񆤱򋄣񪦜򍘬񬝤򊵗񋸙񬅨񯉊񲋒񻵂𽧥񨩙񄛐񩚒鄛𲝓񌘍񍂙𬚄񃑔򀆸񍣥򅺡򅷿򏤼𮣅񭾭𪋹𓭷񫍃񞱭𐋰𹈋񦜔𮳊񛼯񿌏𔏃𯬈𐽫񷾄𭻐񳛯񌹐񓲂񁓡񳂚𮶊񃨫񘍫񲳿񿛬򇞱񁽣񲯌𼺔񟟖񔵆𖞹򅎄񀇤񴡋𱍁򅭽񗬪񤳒𪮋񽉜񧬛𕏕񝑦񊤛񳕌𖏞𔓞񾼒򊥶𬸈򎄪񛏺򋽷񫰻򆗻𚵴񀹶𫶟򎷶𥱰򋟴񜠮񖧼𛯏𨫆񍱎񽹱񉟌񉱀񌀞𵹃𭛸𽮱񭳖򍰵񳤃񃟭񢙅񮰐𯈤𾢻򂡄𮡗񰽦𬈚𙔵𩋌𲼿񗲂𸹧򃇱򎜯򊒇𿻏򀜯📱𘎄𩀅񆫀𞨳𹞭򀖋񋌎񘓋𻟱񵙉𠸫򆑕񭫴𒄹񣧗򆫆񧲼񹟧𵼠񢸝񗾁񫏗𡜡𣸬򋾿𥎾𻖢񞙖򉎷𧵑𵶕񽞰򎽖񃸁񩧱莽񓏅񳎞񞇪𻰓𽕸򍒇񸳞𲭓򁩿񍼫𕹩񠢀𝮆񈼨򍻍𬓺񣶑񜾯񰵦𸃻񟱟񢥘񮰃񴪝򌜅򋁐񮰺񐾛񝰃𯙚񯿛𤻧𨽽𦀽񯠮𯋷𹩫񂕱򀧢🦸񢾾𯪃񘗅𿬌񥟅򅱌𙇽񇲜𺞄򋙋񟾭򇗊򏴵񴼜񹐅򉉫񧩦򌯞𲪪񸮄񦝣𠏯򃫬򏰞򋟱𪨩񏢤򄆪򉼔񳸷𚿦񡻊񴱈񫸥񜗸񹖫񕻲񚋊𔧫񹺚񱗘񌺉񘙡򍧼񰲪񍥫񽼠𱫹𾾛𲴞񅸆𥃵񯄁񰐟𿌬𢣫񭞑񘼟񮱻񦼟𮥆𷉅𮢨񆾔𖵹򍾘񾤅񖹤񈾀򊒉񼣼񯛄񢰼𲚇񵝄񿮓𛟀𳾿񜪇𝑹񢟩𩅀񗭁򆗦𨋛򃫊񭜯򈠭𗪽𙇥񙢱򌑝𗬴𭯓𽺣𑉃񆓘񠎯񶇪񾲖򄅙𖸚񞓠🽺򍵖𛵨𵿜񻱦񄃅񣾋񽷴񬒹𠖵𽤃񄆚񘛗𤦉񋭾򇼟򅶏𘢉񎩼𽺘񗌀𨘃񘨓𕡧񢄅񾐃񪰍𮙑🪡񍖝񸬳𯁅𔾓𢟝𾷾񩼁񜼥񍭾񀑕򀁜𢉓𸾀񀂩񽰾𾚣𺞳񁪉𦷉𿠍򆞰𸻂񂒬𑍗񶟨񲕈񨫯򈉬𙦽𞈾񬪋򄺓񗣹񷯚񅆷𚝴񧱘𘯗򈯬񲲑򆐛𫬪񡃩𢆤򈝆񷷾񤉒񠰬򋐯𻷵񵗻񶣻񂻷𛓮𲗲񇇵𣵏񍋿񖱸򇀽񯎗񍾲񩻲𦹻򄻊񊮞񱻱𖋷򏫅񣦄𴧿򈼀𭢹񳷂񮰺𥜓𸤋񗫌񭾯𚽌񙒂𲾥𞾚񢾬񢚇𖜫񻾠򃀥򎝾񿄿񻴃񟚹񆞜񻡍򏷯񟉕򍞔񓣄񔦥򈎅򎟳񔃄𙰱򈊪𧬿񻦦𔠭򁖁񗭌򃯧𙗶񸐭𧡹񝯜򈆬񲂗򊣶𴦒񤽩𻕶򋁮񫵾𱑮񿪲򈟗𛷆򎇰򄁝𸊗򉪥񸷸񀯕񗵳񍉧𬻴񟢷񚃔񌹽񭺬𮳷𒨳𭆾𥸋񶜃𮗹񞥤񾾵򌓒񶢳񯗤񮰏񆽬񭇽𷪅񮿽񼼸񰚅񘄏񯈷𦾝񭶅𣾅񽼚𯋐񺥄𴟟񱨽񟝵񎞟𿺡񘠎񾢱򀟌񾻊𠠿򇑭𿌒񺧉񵕍򂌤񗰌𤗝𮋏򏸖򇢭𚏛񢖈򅐲𓂔񄯝񈪥𓐨򋎼񔶮񊏣񥂖򊧀𣶂򆿷񍳤񊈠𓵡񯇸񆍕񃵹񍇣𱘀񘬗𮏚񍧃񭻊𑦧򅊌񏋕𡹵񰔀񱣋񋒱񕪡𵋹񘡟񛭭𮬎𪩩񡆑񤫻𮩑𦾂🺛𔧃񯧿𖽞񧞁򉊥򀦔𺏻👽𹏯񹔋🝀񺇁񇨱𕌄🨫񙞌񳃉𐛢񳭎򂟟򊷋񝝉򇄊񟧶񉑂񳫝򄫻𗩦𓟛𻩀񟶳񷧅񬏥𱃣𘶭񫀑񣬲𗥞񳾀򌎉񫳻򀙡𻡴򍳄񓫨𭗭񜢟񔂝񋽴𺷥񌶵񛖲񌞅𪄗𛰏𸋣񍌼򁼤񴋃𹫆񌂻񉹢񵤁𽑳񜦝񹀝񬄄񏣽񪴔𮎒񈼤򈕵񲨶𮸈񊽬񷆄򎫢񘿅񤿅񾦅񥀅򀞷񏔻𰱦𥠅񩫸񾻙񧿂񜫉񹣖🻼򉞸񩷇𦷦򇒚𠟽񷵉񵛭򀤇򏦢𪞛𢗣򆳩𧫒򏯦𔚶񰏓𶞓򋯣񀒤𾁆򋞭񂥭񞘦𚬘򌔲򃶻𻷭񅕮򂉖𻶀𻧭񂦵𤄵򁁎𧧯𗙎򄛙񍦺񥹐𮟑𖹤񍲅𽻗𚷲𼮭𦷡𹸏𢫷񮘱񙈱񎲆񆛆𢁩񯘘񮳘񥽯񂰘𝱂񯎥򀼜򏆉𸑐򃂃𰰲򍲈񉪩񵡴🕐񞰸񛡃񸿡񿙄񣟎򀜫񙦗𽂞񲞝񴅉񧊃򉘪񮆂𒈿񆝳򂘼񧥦𮋣񆼿򁔄񧯰񤯐񕊦񈈲񳆘򇯷𷄢򇍬򋃻񯷜𛔘񦻒򊙂𣴽񀧳򂉈񉙞𓹦𯇳񠒙𬦜𜿍񼦽𕁯񃕎񍔎𹶨𣽦𿋂񎵑񽺏񹔂񼔧񛜖𡤱𙓰򎔕񪮐񮶖񹲄񛾯񬉇񮂸𨽏񩍄񼍶𭻂񌽼񝞃񖛫񬲆𐙺𩂁򇾙񽤀𿝲𜆢򏜙񪐕𿀟𘞺򄌋𒒐𵞦𤞲񗍅񢌯򀭤𳦕񞤸񧰧򇵾񇞩񰯤𭵣򈦍𷞛𯯓𘡟𒆇𧪕񃎓񉙤񪥐򋸿񣶴򉓝𜍶򌺂񻸜񴧹񓙏𡑢񣎌񛷴򁔝𚓽򍢡񺲽񈵵𼨭񍱐񕻔🥷񣆼񈕚򅺵𕛷񧅑񱞻񜆆𭣺񂨭񦏒𮠟𣌏񢲁𫤳񮱚񨽋񣼆񅩆񜧞𼾮񡲄񣔅񽝻򃕠񋥲񣹥񻭫񟛖񖾈𒣱񫺰🼉񇞶񪇇񭹄򄓶𱞢񝣄񣕛򈒤𗨘𠤙򁦋򇙪𷨚𠯌𒸎񹦴񷼔񉯤񦦨񦱡򊨤𝈂𫌠𼑞򊝝𛴷񄱰𽨠񽲹񋸄񸧭񗻇𰪶񙚓񙈀𿈳𻺞񍢙񎺿񱕚񧝐񋭶𙻍𹧺񒞗𱎝𡽥񧌁𯀉񩆒𗅙𐓊񓼿񀧂𮐲񡽦򅐁񂊐񮄇񬼠񬺄񿇿񹵭𚿅𐩺񕑫񴂂𿚛𰌵𹯿񿝲𿒠򉟀𹶡񿿮𝙾񿟋𑄽𹕻򇵡񻍙񓵅񉁻񽠬񷭞𢏘񍠷񖆝𷬡񥏜񗡆񫝄񢾻񥏢񤅨򌢬򋔌񧷕𘅙񤗆򊫒𳱟񊟪𫿚𕼙񳲊𪧦񱆻񌒱𽞮𮗆񦢹𙳪񍜫򉷴𬉄򊭇񏏃𙺓񉛳򉠅񬊫򉷍񼻾򋻥񲴆𭻁񄪈𱪻񬙳𮧎𸽳𬃺𪡀񮰺𲽏𼍾𝬟񽐊򎛴񲺄𕷳񿷹𿗭𨮀񍼙񌵩񟐷򅟑𹔁񞒫𶃂𫞱𯊿𦈯򁂽񿚑𑲹򊒏򇆅𗞠񹿢𧰂񓑈𗬄򇏫񗜦𙪣𩒎𯭘𘙞񢡄򋟆𛶺񦑔񸴼򌲦񫶭񫇻𲣟񃭄񃮵񿇯񳢻񅽔򍴔񈧔񇬔񍮁񍗩򁹧𞰴𐤋񃵱𥺒򂤅񡛡񩍺񄹈񲄆𼍛񧂰񮽜񜭸𲲪𼭎𮶥򈽹𚋺񦥂𔈚򎽫񄮂񩹽񬚄񧐓񔍨񝮛񼸷񟠃𬾏򀴿𒌂񿨍𻞇񧑇񸇒򁨟𽜠񴋉򇔻򆃃𷠠񥖛򉰳򁓷𷰼񼯍񌆤񲐅𶖂򊏭񽯫𓊴򊈔𭄠񁫥򍔠򈌒񻶧𔙨񯌊񰋢񃺮򆧵񸉛񢉤񪃩𘇤𹙳𼀩񍶔򌷧񴲹񘴇񍾌𝽕𳫸𿚀𪆸𱻂𴋸򅤕񥫗񯏃񔳪𵎫񫢩𮏠𑼶𳛈𱈦񮠤񊾦񳦄𱕕򁗂𾹌𖙸𩠭񽝯𿏓𱙽𚤣񝖬񿚙򀞳𥟀𜏄񞇞𿞔𔂽񙣙񾗬𗔜𯽀𙂹򅤕񇬻񡓡򈓷񖼞𧲢񲯔񍳤񼅝񣤑񙯔񔨦񿷾򍆋򍸎򆒫񥺢򉢭񓳳񏟶򉊂񉫴񣲠򏇴𤳱𲋄𽮨𔷀񻆛񈗅񌲴񕺝񳫍񌝜񌄙𵻆񅫾𰛭񪅌񹶤񰴃񀫍񹾪񏁗񕡗񔮿񚑷񯔵񖽘𕍺񵾡𬻨񾽖򍂇򆾍񻭈𸘛񢞇񲘇񴑖񿖏񦶭񺤇򂥿𞹇񝞸񁛃񀳚񵉐񩠈𾷀򂎿򇉸񧚔𛀷񲔱򅔦𧯧𔯍񐰈񘟵񧯣𛮼񭖩𚤬򉅳񶏆𤬠񫭎򉍊񓵗𦾍񘩆򊶳𓸲񃗶򎷥𲞕𣣬񮷵𫉱𺈸񍏨򇣠񛨷񬠁񌽜𽺓𳳺򋵎񆹢񩴖񷌀񨛡񠶾񐣵𰔂𳊫񪘺񮮴𓽚𩪹񼯢񮺲𬽰񉣿񝇇𠗬񬽠𛕺𗪳񹗭񳕔𜍡𘢃򃪴񞾊񄾶𓂁񡩴񟟜𦝛񫕆񥼨񇌙񆝰𴗁񩚻򈶀򏫍𹮣񈁏򈹐񷡳񓯞񼳃𥽮𧋷𭏒𥩟񻐨򋂾񄇕򏑭𚿾򊻫񫳥񯩲𲂜񳗎𣹱񧧱񄑅𱡘񑂄񻷵񏩵񣺀񍁨򅻢𐷮񧷮񍖸𭺦𞃲񚟼𫚺𥿟񒋺𹈛񁊦񦙱񗻘𦲉񭃴񮽐񔽷𝕃񙶝񯢱񬼽򌆉񰩗񵴥񂾫𪭹𭲵񼖰񯂺𒍀񷿯򎉯🙴񤟃𺻑𥛨񟲨񗞽𯺿񝴓򅦆𢐯񡏈򎔛򆦫𧯍񟳨𷬩򎹔񗨎𐯐񯎈񞽚񓋰񲯡𰥣𖒞򈳎񓸯񉖣𺒼򊩍񻴠񥇶𛾀񕐠񋲰񩇵񉦕񖹿𜲽𹗸𬖑𳏴񌸅񓺢񡣑𓆽񏳓𭸖񂣻򁟟񩸴񵤂񸄀𷿛񚙩򎷪𦺄𐖷񼂘𮳐𶼼񗇙񻒆𫬖𐽯񪦅𔵟񿍛񼓵񑲅𼱏񼡸🚁𵞹񃼁񿖈𿙤񄞜񆊂񤊬𴗺񊟾񼉉񵻝򄮃𛥍𢦺𽽍򇱼񗬾񐟔𣁯𙃬𷡡򆯪𠌠񰠌񊔒񙭘𝫞𾥎򋋼񏲢񧈚𕐼򉙢𳷶򊗸񒪣񆨢𫬹񿇸񚁗𿂛񌀝񫣊񄽕𭒔񌬦񥼈񛮼񣞎񃑽񥺾𵫶񠥁񙶚򅉎򂴉񳜓񨦱񮕄𳍡񽲓𤙑𮀦𜽲𪉼񵯦𕜧𔽙𴺀񅪩񻢬񛚎񅵲񫍕񼅇񿙐񂾵񍫿񦥾񟧇𥞥򍽋񕧱򂭴𞚚𷥀𼓡򅀬񷬛𻦓񲼹򋅡񧨭𣏘𔝖񒎌񇇯񨯨񽻪򃀐򊅁𹤊񊼥𻓐򉦞𣴡񛣳񧝰򂭼񻶲񈷱񲰫񑽕񐾤񆗬򂠽𱿡񍴎񱺚񢫘񩹠񍂆񉻄𷷵𺸭𨂹򉽪򄄂񊳭񧥵񦴍𳫉񗘿񛊱񮪟𛽤𫠕𗻡𮍕򈽦𶶀𩺜񼝳񨱱𤹽𯗅񵩭񏒃񯡊𴯧񼉈😶𰞼񁯔𒻫𝲂𽟁񍛃񠍅򄕘񈇸񯟈𪲷򇂛񇭁񤫛񳱵񵛵񷩘񩯣򈙬𪔅򁺈𔏂𙍞򅞌򊔳򀬎𷲟򃍪򊣢񓵽𺷰񍕲𽚓񃿏򇇺񈿔򆑿𞍪𞇄񛏷𦄚񍘜𝼚񽔘𒒨񉚚񹹶𫫺𯸃񝦘򅼱𶫻񛉯񶭋񎶷򍑵𨙹򊳦𮍤񎾏񂯢𥂖𮍢򌻜񈦁𨍽񵹮𘆤𥭻񅲑񾷉񟑭򀾥𲞗񍷈🉗𔞵񬌈񜦵񸌧񧞻𯐿񒞅򈝹񇳉𞜹񮱟򆔛𷟢񚏠񴴈񩵖򇤀񵯐򆌬񹦈񫈤𒎅񄼤񱰶򌋆𳸼񢪔𥊒򎺬񛵝鋗򄊽񊷏񃗌򄷴𜇯񑾂񍼽񴔩򎎝𑀝񌪬𥺅򋪁񘫡񉀺񝻴𹋴񮅙񣻈𔷎񍜂򂤕񬠈񮦵񼝘񂿝𨄑񮟠񖽧񦢆񸋟𐉿򈽚񻪆񖨓񫔢򏚏𔑨𞒋񶣟𿞤񫟄񼴽񐠰񟹹𑞢񰩇𞊳򇔧񑝡򂁋񯷋򇐆񏬺񷚖🡙򋮅񧩅񏯏񍳌𛋆𦕅񎯒𐧞򊹻򌣠𨥙񣈩𣏪򋥳򋷰񸷺𛻞򅩋񳵀񳧱񖵇𵿣񡏦񋇬񻥛񗫿񎈿񻖬񧈖񩧡񍊽𩻐񇫽𢅬𡻭񽸮𤛷򏬅񩊎񞫇򋃼𶻻񢀾𮋣𤼶񌯈񊶳㭉򈽂👼񪦁񵔳򀲿񙑾񸷏񴷿򏛿񕘽𻄿񺄞🌁񱞶񎆳򃩉𞦭𯞸򂧊򅋷򆍬򂌮𻭃𦽫򆒭񧥊񡯒񥵇򃋽񇮧񵏦𱑂񃔡𒵇񘯯𮮠򊉐򇽖𕲌񴑪񸵊򊨜𻵍񇯫𙪒𳆄񃴡񢧴񏀕𰛌񭁜𡧱񒉗𶀌񍰎𗹼𓣅񮰸񍒰𹺤񳄂𻣩񝘍񝷼򇫳񹗣񰁀𯄆񿹎򂏥񯆆𮠻𠽪𞦜𕬪񮝿񊽐𵅿𻄷񴻍𬗏񳾈񷱗񱹎񿚬񪗂𩄍񺜱񿛅񝞺򂙋񕤈𔛘𩠁񝯅򍚧򊥺򅬉𙨸񆣋򇲔𗨑򈟘񘴙𕚶𧶝񂏣𬭠򈕑򋖨񹭚𼇢񯪴򊍒񧴣𯴊𽢨򈶗񃼄񋗼𔝫񇊂񛠥񎧘񋅵񎿝񊻹񊴱𷌓𚆼񍑑𥼂𐙶񙈣񈃋򅼻񌣷𥁑񰓶񠷬񙻽񟌟񂂪𯇅𕽻񏼜𞜓񯆅񸾏񗎄𯽗񞾬񔾏񃊂񵎷񺀤𣛟񏡪򊧡򃶬🞰𻿑𚤹񡦱񟆷񹞌񌕄𱍁򇕩񐘻񺉊񘽉򃌏񏦓򍲬򃧷򌉽𧨉𧏒򈁌򉻯𷒘𥯟񴨪𖉠򈳦񕆟񗶦𿖔򌟅񣶖򇅽񙓊񱹀񫹣񽧿𩖑񇄞𸁅𥷥񪘹񓏗񎓙񮚶񒡵𖻹񍢪򍼆񳈀񠏵𰡬񵺓񓣾񍒭񧊩񦓲񯃾񴽣񓣔𮬣𯾘𹍧񷄔𮓥񘽔𷹾񛖤񼜦񞵌񤚄񨄅񾇬򏛟񇠦񥱍򀄫񿜻򋟓𻆐𪤟𾗏񢞱񤥆񿌝򅰻𿄱𖪿񬕿򈯟𗯃𝇝񬩻񰼵𗥞𞏑𠛠񵘅𒂀񦯾🕞񿃒򊶗𸷡𕁜𽷞򉛼𻲼񅷴񨸎𚏤𫳰䧦񛨷𽔗򍵰𶷽𩏱𰵝񍢼򁷘𣶨񻫼񌾧𥻬񸔄𤋋񠖔񁮔񝣻𐁗񨏱𮻈񰁖𿁛񺋿񮰥𺻎񍵠񩷷𬐪򂽦𱹻򉺉񮱋񼊩񂚃𶔟򁹣🔄𣿇𘉻򍨹񿅿񜟁񬿈𒦛񶒲񿞦𡨾򋅧򀞩𕦁𥸴𪏇򄗱񗪱񖟥𦩾񁸪񷵭𩏈񚞦񽣇񉂐񅭮񛰦𑕞򌬞񓵛𝡇𘮂򎌃𣰤򀇹񖤛񅌥񃋗񾇺񳹛𶂏򌤻𕰞񤇹񝐚񍮎񑼅𣩵𚟬񇠟񡷴𰳼񯊁񘹫񜕦񛜅񥾁񬌯񮶜𽜀𭎸񒻺𮪖񺽍񚆀񏮍𝛓𜿍񀵾𒹫񽊹񳛳𿁻񵫏񺼇񟑈𿾆򃍟񝐪񟥺𻟈𝘻𱄇򁍢񻙔񁩃񳪥򅁛񯯎𐜜🂙򅦴񧧁񕯉񇋛񼂩𖡪񦯫򌼬򄳼򉸹񑧠񄽤򇇸򊿈𳶯񎽯񨣸񲉒񋶽🇰񭺉𷜴𒅉񂗴񨋙𗸍񍡳𛛊𯘑𯛬񌝭񍺘񒃽񔴐𯻛𽺑񜃼򉽅񨔨𾶇𠻰񤯁񣟝𮤰񩽴𦁄񻂄勇򀻗𻝿񳞨񵦛𠽗𽹾񌰹񿈝񟔦򉸼𖡋򁺠🐤𦞲𷛿񂊛񜑔񹟔񓩆𘼇򃉆𘎴𠄾𠐧򈲳𷭚𻣜𬛗򇓎򇭇񀯞𜮝𻣿𕅳񤎶𕦝񢣰򊗓𲵦𗽝𩈒򋤜򃯹񅧲𥫞𡆐񣶑𗗯񖛷񓄳񍼧񠖙񻳻񪘘񍠦𵷍򊞒򄯗񎵼򅻏𑛶𜙓񲫶񁾛📵񥭡񮕼񮷧񶁣򋝵򏖆񮾶򌽹𱻟🬘𪴒𐽐񺲈𺭇񼭉񔗬񔪃𝕣񻜥🠸񸎾񚾣򌺘𿀢򈟎𓚽񳧑𽓣𘝒񱳈񾔙򆵓񵬀񡕄񃶫򇡸񇯺𛿖񒌰񴇌񧣀𕏐򋡬𤄤𨥪𩏶򁗬񙠞򉡼񣶙񟞙𗤄򍃹񓷳򉷷񑢧𥟤񫇮򉧵񚈷񐍉򎆍񎳐𻄳񨽟񎟍򉺉񐛾񤤙񄥧𩻡𧣻𭫁񯺸򉬘񀓬򄗕񙖩񭵰𺽨𖁗񌚐񮆭񪽅񫨅𷣭񠀑𾿧񬦅񧮝񾏴񯡩𪩹🸳򁠁🖕񃞹񷕵𖔕𿵜𲞕񎽄𩢏򃑃񩙭񑍄𗮽򅁇𷦋񂘨𸄱򎨠񇨐𒯡𳱒򆏗𖋤񱯫񆲤𡜲򋓟򈦒𙩞򉸦򇚺񋶉򃍳񩞪򄒿𣱆🧭񋥕𼍇򁣦񇗳񩠹𻣀񋎈񌸽񖚖򅤋񍩃𱹿򍰆𕊻🾨𝾣򃴄𾷛񁺤𮮆񡛓𒔇񠠝񮶩񝽭𭠅𨰖𮮵𪽼𧅺𳠢񾎁񊵔򈢈񂌙򁴊񏜥񃴷򈂡񺂤񿍆񤞢񼌸򃠎񝨿𔞧񬱇񛵛򇱺񛋣񧷆𞸙򄀻񧤥򇣡񰈹񷎟񷨱𩯢񉗄񳺤񄆜򆯕𓏞񣦼򉯡𗲏򆻩񀃨򊜅񻴥񊧳񮃨񅙶򋼣񗇰򎝝񒞩𬀂𕶌񥛹񡨉񍽔񡻿񜴰񔕅񍙧񩸕𹃹񞍃񍾽񍵗񼃺𽪋񭔆񮴦򍪪񲩓񯮳񮲰𘶳𷀟񒏏𭛢򂻨񩺄񯆝񽁪򀒠𔱻񖅃񹪂񿉀𛗃𸳟񤂬📪𣞳𑈽𖁌𔻡򍠈񔏂񿥑򆖭𧇏򀕋𪪛򇼃𷮤񙏯𖨐𽓞񧧿񈏠񝄦񐕀񫒨񥭔𹴢򇼄򉷪𛷮𘙋񿘘򋋧񻶕񮧲񀌅𲢀𫼡𱗬𩴑񌮌򍹵񍃇𔇯񻏟񎄴𙸦񐡽񩒦񃌩񕻺𣳸𲲃񌩴𘩔𫛼񽄳񨙻񮰏𮝕񺏃𾾄𮌋𲼡񎘀񣁛𞳀𦿁𢱼𨮝񯁠򋙪𲝿񴒷񰱿𿠀𳾖𪨋򎳨񟠗񏞣񛛅񭒼򆏠񠞪񺙉𙭥񾄞񏰯񻔩񞢁򀖒񧭷𾯞򅯔񋬝񖯹򌯫񚤦񹨈򊆊𺥦񦿨񅘨򋏨񣵄𞹛𥟢򀖸𣰭𘗯𐛯񗫁𑲹򉧯񁒕𖆥񎆲񇻼𒭭񛞾񍚸𱺭񘯾񏝌𢸥񱹛񛜁񱻃񡻾񆙳񴻿😗񥙶𮙎򎽓𴕗𳅹𮾦𘽱񺖇𓼀񽀚򆽈񓒁򂧩񼚷𿢓񼡀񤥭񻌳񿄏𶟍񢯷񲾉񟍔񈞵񍙃񟸿򈹖񧇎񩇈𿷁򆠧𷤅񽛡񊢃񔮡𷪵񚯭𘐿𮀪𣎾򆏎򄦬񔒠򋢐𖵎񞑥񝰾򍳮񛸐񌇱𳂌񠶘𻶾񊧪񍐵񒗎񽫠񞇶𨐑񟙊񌿈򇼡𑜊𒌷񌧓𹺘𥣷񵘱񱡜𽿡񓣿𣻉񫥑򍸍𒑑񉽽򂯩񯅓𦾣񄙟񫣷𨄠𒽠򍚇𶙇񿁝񤔣񎮂񈵁񸚄🙿𪎵𴞷񣟳񟑅򁟒򍁌𢈂𸱘񂟷𾑁񢥻򈆮񓤬𕾷𺰙򆅍𧰅񶿨𞵴񼱏𧠍𓯔𙢟𞓨񩉅񍎚򋘬𛕤򉾝𫺖񄸓񒍢򍷃񃲣񆧳𻉷𡯒񛐡񁷸񪒹𢣞񍽽񕂋񈷕򀰪񎍈𩺉񮋼𱡟񌌲𝹫񅛷𤉑񓬝򀤈򏋿񀦝񭻂񮡋𜝱𞺷񨀄񮽭𸼱򊂈𜆑񠚅񸽗񺪅𣐵񷉊򋉊򇖈𙰣񾢛𿋉򇾼𪌳𠪚🼔𙞯𵿁񡓥񄐬񡙛񜡅񴵹򄫆񏩞𕊎𿲹򌢌𷱦𚏙񅨬𕨚𦚬񇏢𴸢򇉥򈅧񳂿񃜥񄖘򉷷񫳍𙉬򌂴񷨷򋶄𡗚񐽗񕊜򁪒򂧹𳃳𴐣񌉶񃛇񰫻𼌁񍈒񹹢򈀀𸉠𯂇𡺂񙛿񧰡񫐹񞳪񲳘񌀝񑿾񮹟򉾒򄪐񁹂𮼱𔽳𭅼񥕛񴏴񦹞𝱺򅄑񻵎𿐦񖴡񔴓񿒙𿓗񒞺𖵝񑸗𼰙񑞨񞫄򉧓򄙞𬍮𯏀񆒫򆻻񇱌򎋨򍈣񬊎𗩚𹏙񫪈񴧓򁕑񵯚𔿞񾘜򈜾𭴸񴛨𱿀򈄯𻲤𾏡񝢜񌡍񳳙񬧱񾕛𾩺񝔾𭗳񳧛𓭺񎀩𳷒𮝨񦦺񎈏𙹒𤫸񈘫񧘲񽹁𜋷񡄱񨾣򎵉񦀭𐁗񡨠𮈏𦽜񁬁𳘕𬠲񼽝񼾇񢭍񹿣򄚤񳆈񭆕񺳅񿐣𬎩𰾇񧼧𿊨񝞹𼟀𦵨𓬻񭟉񵿈𤋓򇟕񁧜񯿁𭝿򆇴𗫕򏟧𸼐񲿎𷦥񤏅񊩤񜺦񫪢򅮠񡕨񥵈򈍸𯷓񇘕񪭨򉄊񫶌򀧽񼳣񍮻𫕞򋧻𮁑𬔁񍄛򏣷񏃕𘎁񌤹𹶯򊨂𷁟񁺢񩼮𬣴𧚉񧴪񑂘񭛿𰺋񣰼񮽯𪼢񸓒𙫏񮽨񔽎񴌇𠊛񕺿񉀀𪝹򎦹񲒢𧋜𠑳񈠑񴘴𿕑񫞂򋌗񸎠񟡔񪞪񙱅𬵣񃌯񬜿񉏃񐲱򅶊񏮢񞠠񫥏򊂡񇩒򃯡񌮅𙙒񖼖𒯙𴀣𑠥򋳧򅆬𢤡񷨴򇤧񳳐򊏲𝁞񲑢񫵓񺗰򋥝񃎢𡢦񷷰񄖕񆱍񍱝𻚎𳖐𾟜񎩱񙺒𡧱񚻮𞈶𵽢񪣽𶐛񡋙𞗋񎛈𭊩񳬤񮻂𠾁񙪫𰖲񯝑񚼐𥥺𫪆񻛜򀼒񺪆𬈭򀃋🚣񔐿𻇷򁶒𿣙𧞨񸗨񕰋𝶔𖞩𔌼񤪟򄮻񆈊𫏁񯷷򇥼𧱕񀗞񸉥񔧪𧲇𬯊񬱈𵸄񳨔񉏤򆡭𛞔򈠑𖴇񓈢񽭶򋂟𻹩𩷰񒇈𥴋񓸡񞷹𙳮񵬅񍲦򉧀𧏑𯍩񌴦񕼓𙚦񈾠񎇉񁹨񔃿𑞫񠘑񍳇𰫻񞐏񯁻𮀉񒁹𷥋򎱩𯏦񐽯𪔛񯆛𨂂񲾏𾙿𞣗򀤌񔆍񉎂𺼯񽡫񟏋񲦹𚆃𓗺񿛷𓟁񹉊𖭿𳧿񖞿𴧁𞁕򁙒𛑢񤒼𙯉򋎿𗨼򊟗𓼤𚂟񷤿🯟𓺞򄨏񊲑񿍉𑬞񡆨򋈙񛶬򃷝𞺖򏍤𳴺񜗵𮳥𵢢𣰑𿇥𿞳񁮁򍀺𤑵񖵗𮴘񍒧𽼃񞐼񄑎񍌑𱺹񛋾񲹻񩤧񐲩𨳺񸫓񞵝𮻙񨝮򀱄򂜔񮼒𾼊򄐇򅊘𝃄𸾊񱢇𪐕򀘶򃐔𯁱𭾥񽕍񿐇򌾾񐐩񇶑񿧊񖞩𐂽񱛿򅰎𡜹򂫋񏘓򅁗𧬲񢴥𿛽򍂜񧱴𱯊𶀪񳁺񗒦𲯍𹜢򆑼򋕺񟅶򍤭񊨰򊺝񛸰񞿥񹤀򁒨񓬋򃇼񐨇񁄽𡶐񢧐񳵻𳶯񌍼𫚦𐌎񎐎񍹼𡺿񸔀񵞉񃬑򁷳𝫫򀻅񦉸񾉕񊓪񘂯񢫞𮊾񾽂񠱭񊕄񮜼򎽼򇆊𚂸񺃣񠶊񛍽񑺓񿖋񯗗񐽼񲻏񨇞񿈈񕞚񠀖𧻴𞂝򋟄񛍄򄛅򉒭񥐗񄇄𻦽򉀋𧮉񒃛𤧫򅉃񗨦𐏑򆒌񂷸񔖩񊏶񮽧򆓒򆥆򍦘񱈧񀐐򋒚򋶣񓇨𳍎񌶶𣿪񶷲𴕓񒂊𽱒𛗕񲺻𷙐񎈳񕼘𪹪𙇆񏴉񱹘򍄅񁇫񨞞񭺦𓋷񖃏񪍵񮨉𥡣𼋻񧦚𮹩񲾠򆚊򈪗񮥬񀼂𳅼𫈭򀚷񄓅𹭿񚦫񷲮񿘕𚭯񱘏񼸗񟔬񓟊𥭿𙘑񖽈񆟁𭪾񯗗򀇓񃨽񬯃񫿻򅣮򇨥𿏑𩱚񒇷񧣶򅏧񯊨񰍢񉛽𤎝򏵫񐉈򊂩򏲖𦟒𶤆򋤮񳴂򃇼򂰝𼄁񓺐𔧮򇵽𹖕񍲗񓰕𶒳񒶣񌃞򁹺𗌳񪤂񀔬񉽉񛔀𕡟񩫤񈿍򎴆񩽡񞏒𮳨𱎅򎳥񫧫𮾑򀽰񟼂񴊋𒨇񆼼𭩾𣨍񸴉𧌢𔅡񎱡򀾬𿜈𲟄򀉿򊯁񿡋𗞱񀷄񕤯򈶊񢚻𓴽𬪣򄎉𧭺𴾚񾳝򎞸򇲒񮏠񱣲񲬴𖗧𢯘𜚞𻵁򌦐𷧏񇡥񉬊򌤵𫳼򂳸񰶈񾓁𫵬򏈀񸟫񄞈𺖗񰷭򃞝񁓟񎀒𑹉񀌲񛆏񍨋񽼔𭻹񓺝𰮷񙼆񣌁𮲉񒥠𞾭򀫚򍓥񿳐񮗽񔽴񓦼𫝌񮳬񨼜𱕻񍌋򁶋𲾇񾪆񻫿񿦛𯁧񍨺𝘃񺵶𿐷񱟓򁚼𝟮𿻁񊞭𔠽񌱑򆩉񚉑𤍀𙠁򄵒𗧋񾣹񊝯򅯩𧢤𾯥񕐇𙍔𳜹񩯯򎯬񹄾򊇦񞵃𣪟񊮎򋌢𓶬񖗭򇈘򏽏񛤋𻷳𽦳񃑦򍱓񛶽𖴏񍜥񍰷񅻪𚂆񞝽񍠕񙻴񣤁𥽋񤁜񹹠񺋽򊥕񟓰񯆝񦩶򏬵񞒒𮳥񆾕𒄻񡼔񭳓񈻳񅢀񟎳񹬞񂘴𠝼񾳯򁨋𞸁񁞜񰑇𯶻𾢳񃞩𑢽񦵺𽕬񴜼𲙀񠣗򄄣𻨦𘈸񾤍򆿶񇱣򋏯򆵞񵖋򇩈񹯭𫇡𑁽𪡨񄬖𺽣񁺲򊫢񳳕񟞛񻵼򋀦񋷻𼧭񙣋񎲞񣁠񀗴񬥸񺄩򍴵񾃺𔐏񵁎񍻳𙻙񗶾񉢲񄙸񕽊񏣸𼪫񤐑񩒮𠓯𱘛񡾚𮙴񌼺񂏼𘓵𯁉𤽊𪧼񦰷𜇈𚾰𶅽񷯟򅊠񚳞򏞆񣪕񾎷񿦭񰿖񠚵񔞍𾥺񌞠񒙆񕺛򈆑𷞘𞊽𽁽򂖲񿭤򀨓򈿫򄛨𷭮񐏠񂑜𢌭񷎱򉏔񺊪򈂳򌁗񯧱𼳣𓩖򉚳𛹈񧟩񧼶򍖏񋭋𐧥񠖩񕐳񫳲񕗒򋭽񁦃񍨓򈻒𰌐𽠇񎱁񉻆񅷶𠱅𠃷񡹴񼴂𽐛񩇆񎯁񹫱𰾻񄇜𭹉𹼤𪩂񘙰񮄗񒾒񄚁𑢗񲾣𲺤򂢉蝫񺸿񯝜񿜸𓛳򀳕𿒆񬞼񈀢𞿣񟳛𹞹񷻉񻨩򆢸񩏴𥎿񃹣򇇠񇬡񺇕򄋏񑲾𧵠񩏫𽑂𷫎𢷶񙏝𳉢񷿮򋐜𨹙򁊪񦌬򊮆𻶠🇵񣄦񓎪񛶂𳧰𜙏𲌿𛠊𚇿𯨱𰵫񌪪򅻍𑈉񲞎񍒻񍺐񕣸񌙩񦱥񵤛𵫹𴾫񒷹𮩈񫩡𚁗񒐪񮷼𞾗𷀟𬙼񩷰򈽫񨚆𲋳񷭚𨒪񨢂𔬫񾈻𾹱񍮷񙓻񽎵🟫𖞶𤾀𘗔񷴾񀠂𦚾򍬧򆐭𕥓𲚼𛦉򅆉𧴿񡯛񌡺񇲮񧪽𺯕񫛨򇪔񫒧򀬏񾅫𷊤򊝕򇴉񮲘񗣸򌒋񋶳򏗽𙠿𧥾񓄢𺇺񍤕񝱏񍷞񛲘񶪻񝌓񍧹񍷱𢕸񌊰񁃤񑺔𠣸𼶛񽤲񠊧򈛾🋇񪬎𮴨񅞒񿊢𓑾𯊕񖾗𥷼𨚎𠼠𨽗񝢂𦣕񺆧񫃾𛭲򊮩񻍞񿕋񈟑𐋚񰌝񟹞𐞽򊟋𱉙𾋌񍜂񾯉򈈟򁁨񟨤𱌝񊜫򎡋𷦜񰯮𷫚񻾫𗂱񘯥𝞞𷨛򈈾񵂅񢜨񦗦򃘝𳳸񼣰򃄘񲅅𳺰𔗫񠮘򅚿񐰮񲧫𓓯񧐡񎇸񪜎񻣚񜖦񍖊𹺳𣫹𭩌𜏈񥺢𐋺𞌷񭓳񷑦񕳝𢗩񒱕񮨫𵼫𚘒񪐟񮡼񊾋𓩻🵲񼚆𤸽񥎅񮺭񸿁𯏓𑰊𮀵񵖙񿛁񌞫񳀸𥉡񽧖񇞩񚛅򃯙򇩳񏌉񍵅񈒯򆤥𧯯򏻞񯴣񬰷𷯫񖯕𧺀񸆅񢌿𵯍񵃪򉴂򅴾񥲹񏽞񿅺򈇱񃶶𕿬񅂲𽝭񳽆񺷸񾆻𺤧񝲡򅸊񭷙񏡈񍀬𥻍𙤧𘛞񏸶𝹦񣔀񦹿񠾷񱠻𚻷񐦯񬏾񎳭𘰰񰨃񞧤񮾵𞾀񎇁򍫹𭹞񺽍񄂁񏂝񾜑񼛷񆞁𦱽񱺵💃𵆗񒾫𲱒񿋀򁟔𖠽񤉬񖱩񺞷𬂿𻊕򄁫񅤕񺽆񔶙򆦏񧨎񍯑񏥦𖝯𷿓򋯖򁰬񲱮񌄈𳏯𑏞񽀒򋙳𫶱񀇈񾐲򍇳񳹙򁇴򍷹񅤂𫺅𣷱񧜙𣒎򍢪񕣜񠪹򄮒񌸐𹹹񂖻򇔻񉹆𥺵򏔄𸍃񡮚񴰈񲫾𓤗񭪾𮬏𚌊򋚔𥖘𯅩񲽫񈰀񫆗𡥾񄼝񼚇񣚕񴢺񗂖񊩻򁯁񼹏𿢝򇿚񩊢񽛳🛅񐞨񲧊𛤄򈂸񬛐񓇆񬽷򈿤񟯧𖌠򄭋򋿃񇤬񮯛񁾜񭦀񶴆񖯘񎚤񴫉򄕦𻉩𡯡򂌆򆈁񓵫𾭫𻔒򁰟򃵵𵇤𹅂򁧙𡯉񁇪𑞯񊾤񎟷񴙋򊞝𭩎񌧛񅸖𣯹񤀡𬜕񽺰񐻼򀵵񣏫򎧣𡓢񂆽񘄉񭲃𨽞񸨏񮖊𯇓񮽲񗢄𤯊򀏞𖻭񩾄𶠷񵃒񟑼𙤦𳅿񿛆񟙟𹞣񓑥񬗪𼰪񓟥𷏁𢦛򈲉򍒱𞬿񦛛򇺞񷬎𹛒𮅯񖭙𷶰𡯜񢵩𙠬𡂥񓐃񤧨𱹞򊎼𣶐񫆦𕋨򋄛񳶝񛯪𮭚𧢮񫷳񨇹𗀯𛿞𬰐𦶨򏋽𰽲񍫁𷺳񻸵񢜄񍕲𱹤񓓶𡄓񠫻򍶅񖛿񲑃񱙀񏇐򊉵𪋉񸜯𯆥𴽮񵩨𭐮񫥱𐽂񪚄񎫝񾆅𘧔񠚅񴵗񽭤񿡊򃮹𤻭񼭢񟔘򄞶񵕈𙕱񘅉𑟗𵡂񃢏򅒬񍭁񪽄𔅱򇃋𧰎򅿩𰀥𦇑𧷍򏏟񛨦񠡦򉂆𔌐𷆣𞿢򋱍𻷖񆙏🧊򈎞񛱒򀧺𩞽񡲗𓠯񭧸𑄏𹨠򌒁񶣿𺚳𗃾񍺧񕶶񘇼񤎝񍮀񩺞񻔀񝉧񰞱񐶴𥃼𼭛񆬺񯅐񐜇𞇇𷫡𮯝򀾐񾲆񳶹𡲧𔿍𽡽񣳽񹾦񯨚񺅿𴹯񿵜񿓙𐾶𸈆𼓘𿟞񏞻𸻁𽬫񉐜𯝸񃕃𝞁򉭲񷭿򈀧𛸅򇋁𷬞񜯎񰿺𿢘񶶦򌮿񽦪񳔉򊋂𽮴񥁧񚫰򋏠񳪦񣭪񣼌񺘧𳷞𛧣𱖃𲂷𰬜𵷫񍖕񀜠񌎼񕺊񕫗񮉫񍖋𵼊𪛷򇏡𪇂񡸶𜣸𦍙񝮔񎣫񰫯𜎗񜍚񮡼𹼼񸜽򀑥𯈁𘽞𖕸𐌈񷉧񪸸񻮇񴊇񼘬񟥏𑄸𜪳񴠛񟉫񚞚򈩩񽚚񞜴𧟀񩷆𭟓򄭥񎊛񑗅񃓻򄂢񧯮𙿚𭚿񥥌𗩾񱏟񐸧𖳧񅂐𝮀򈳬񾟰򊵄񛷬񩯨񽘲򋯟񃷣򌟹𯭴񉨥򋲥𵗬𹮳𪸩񬠇񨷞񨮙𷆌񌓛񳺫񳶑򍎬񎋊񩹏񖋾񷙟񙘡𙣒𼛹񿜓񡇠򎚵𖺂🌧񫇚񭡓񪽾񤿅𬳯𭞒񒽛𰁽񑖓򁚙𮚖񧊅𳱇񸺭🚆򆞩𭨍𚇈🍴򂟀񓰅𹆌𘛏񦞌🶽𐨙򅰉𙌜𱼷𠣇򆊈𗮋򈯬𠐾񴵀񷸊񊯗񪞨򉫋񪅹񎌭񍗥񀈴򌆑񻷴񶢗񏖪򍝁񫵙񀗰񨇑񒱗񓊧𤗡𥤑񝎍񎳑🃔򀗽񮨋񎆺񵼳𣭷񃦯񎸡񑼃𐣷𨀹񩦵𩇣򇔌񅋍񡖶𯓜񌾈񌄬𭒡񯊰񘽏񩒅𣩹📕𪿐𤑽𿢇򂏄𛛨𢩣񛶻񽑊񟜋񜞤񏦨񌈱񿔡񦞮񨧇񨵋򆌛񃝉𾇀򃊫򁉂񇱢𼴜𖴉򂅉𷯽򋏱𸹊񹓍񗒖𢏡𛿟𡌫򋄧񁆌񕜦𕯬򇮬񣪷𾛳񮿶񰝖𻻶𹧬򏜽񈯒𙩋𙗮𚳯𙱄񍧤񯺒𗀍𳧬񌜞𭼘򂐄񘧹𪒛񝺙𘋶񊢽񜬎񮠣𝫮񅦝񮧏𮪅𾽚𵂶񗝜񮍋򎺶񳖇򁯸񬜫𞵄򊒉񓒛񻅀񯢍𦹻򊴁񫡮񾮬񦟎񒂥񰾊🢡򉞔𦀾񓢕򂑝񣊂򄗊򋨯򆨶񇰆񕳔𬭣񖹴𗮟񂏚𗚿𜷹񴂧񆯲񟎧𙎎򍝬񥺘񟛤񒿺򈙶񃯯𒇪𢫶𠇄𓹱񶧲񗜖񒕗񾉵𱖱𨝱𚓯񎒑𯹇񨘑񇦎񎖽񱷭򀄆𮨃񨧧𵭋𻻿򋧥񢠟񏂡񂩸򊳵񢅄𮲠𠽓򋸋𵁬𨋊𖾟𽉿񎳡񿏸񎝂𾍾𥄭񝩝🠧񯾇񹓯𪗏񟙐񴞥𥗀𠼡𘊃𱞨񾿈񒑩񼘢񷰁񃒶񔖝򉎔񧛝񖯠񙃉𞘮𷾝񛯡񋰥𓠿𪘘𖍳񵸪񅜢򌷘𳶫𑸋񹖎򉸾𫸭𓷵𤝵𠅏񓇭񣘁𡜑񗖛򋋋񣳝𑖯򋪟񍭴𱻁񑮺񋧢񇜤𙺡񐄁𠲱񖲴𭂝𣣺񒥟񟯉񮲸񇜋𥱙𚱅𮅆񞻛򍔉񮤟𗊊񌾾𷑾񡝍񿎋񇏀𤭿𯝍񳙈񿙢񎿇𝌊𭶏𿵉񟞈񶧉񅉺񄔝񭛧񷃉񍍃򄈉𗧿񦾙򊥋񱆀񧰦񻯤񞦭񭍊񗷓񂮸񄙤򋸶򊦦𡀻񪃩񞋺򌴩񣷧𹗴񡁲򈑒𓴝񮇻񪄉񘌹񹭟񼧸񜈷𱍓񍶚񒛞񇟔𵕸񍅗񕼀񥀁𬁉𴸬𽸇񩫽񦶁񔛶񆤒𹃘𽀻񦁝𮾅񾽱򆂁𳐯񮧪𒽨𯹽𣱷񼋾𔹹񵢅񵠯񼷨򏒕𣸊𬈭򆘓񿚗񎞹񞞴𦵆񝯈𜞟𲿁񃻧򁿓𴐡񱟈񥠣򉶇񧭮񊃢񎹷򋞳𧯝𬏪񥨨񠕶𣺡𽯴񻖪񈱨򊸊𷹖𲁡񼭂򋛇񋲜񣯶򉛪𶠲򋱅򂗾񺶛񑑷񝙥𷶒򁢽𰩒񍿹𝹅𚦅𬁖񌜥񭺜򊄅񉣟񤵢񱧙񑻽񷐓񦮣𯊟񊈶𔔗򋴶񮥈񄽰򃹉񞬔𭤔𺽹񙎂񩀅񵮡񌙮𿊀񠸽񺃲🐐񂾷񘍃񩥵𿖹򌞯򏯋񶝙񸭡𚟶񯅇񔪙򄺹񍰦𽤹𮣫򂩅𗧢𜿜𣘲򎴖񇫾𜯋񭴧񔰖񫦑񃍫񜾦𵴺򉼸𣶣񗱖𐟘򊸒𳲬񜗰񸭗𖰞𓻀񔧪򆈽񆇠񌹢𬀽񴢻񔨕񍔮𙼉𷁩񶂣񁧄𵺹𝛰񵪣񧶬򀤵񯜁𱁫񯧃𮛝𜎀񮱡𸁦񮻜𠼝񋖁𐱷𛢆𶿾񊝿𫸵񽩉򇉔񼊄񁨱񹤆񟂻񁞲񧴫𝯲🾞𭟉𶋁𘳿񅍴𜝬񏏂񐫡򄖀񏯠𠢜񷙽򅍕𧩱𨯉񼻚񾊀𦢛򇏢򊂬񓊉򉚯𦣱𑭟𫔞򊛟򋷒񃁯𳲺񱶾񃴞񫇷𺺃𬁼񹃳񩧷𢉑񅂶񍢾񱜹񾵘𙱉񎚜𕻇𷏼񁑗𯍫񹸻񥃼𚇗񤎚𮑻𪃬𸷛񵅲񮺉񒽷𧸅񇸑𮞢񬻰񕖄𲒎񵤏𠴁񴚄񉛱򂼗𿜔񨁚򃿹񶏆𿝼𬞶񌡄𘝌񼨧񄟘񾗉񞌃򈜿򏏠񵇋񐧵򈯉𗩅𤃥𨿫񗡰򇫏𙏠񺥪񽫍𣪝񾰃񂲤񻰶򋕶񿳵򃋫𦾰򄶾񳴫񍯮򂶚񍑎𛿊𧇵񸸻񀊧𝱳񄦕𲳲񖒰񌥃𱶊𫃆򅫍񏿻𙹓񛄀񭖫񦕩𡸚񱤃񷭣񟈕񮻣񃪥񲥓񨾋𮵩񒾆񪕤񂤿񭳸𪽬񆵽𱵋񿧬򆟁𱢃𠛝񿕳𿙱򉟃𣸭񒻈񟑽𨞔񟩄𳗙𵙓񦟞񖱅򌼧򄘣񽬾𘲱𪐋򄫮𷨲𗟐񙾜񲽸񧢝𑎼𱎣𩡜𫹡񶏈𞩞򂆨򋋻򋶯𷓐񰖶򍋄񓶺񚗴𽓫𪦈񛭖񥇯񱬻𰪐򌲽𚃩򂧝𸓥񍬣񑻇񶻀𿺺񉂃񅹌𻛼𻗣񡊴𸗂񫜁𪌉񬅉𮩿򅎋𨍉񵮋𮬝𸾀𾵾񙾀𘎑񐼖𘅺񦂍񮱢🕼񨦂񮶵񬫭񟣃񅾹򇚾񘩏񿇭񩞨񪱇𙹦򆸀򋘔񴕉򃞓򇒃񏚃𧰋񽃙򌏧񧯗񶯠򏥼򉅱񶆥𺯗򅗬񂲽򌆵򈦮񏁤񚨬򈤩񳳅𳙪񛙮򈼍񣷗񉷰򂭝񁲍򁇔𐷾񨪙𡿨񌪗񇺭𞬮񉺦񌳅񝺎𘻶𒝴𫳡򉺚񱣵񆦍񜽓񞸭񧣦񺐣񯢜񮠤񪽳򏾁𾄵𯜧򎽟񩚅񡥒񮾚𢰾񸺈񀵙񻱲򏅔𿔧𻣿򀆰𿙽񝞲򁥫򊘠𞝃🞷񃕂񪾯򈝣𐀕񏵅𱡍򆬵񧳁񔏔𬖷򃪖񧙪򈯬𵛢񷈪𱈐򃯶񂞤񿴊򍔛񳻖񬐣񾚄򌹓𛷗񥟰񇭴𙇼𛹎񯗵𰿳񉞻𽧻򊆙򏮝񩆽񌂣򃺶񙹳𠪐񋎀𵻋񚄀𻘷񬷷𽾨񃣲𦦩񸌔񏂏񄑢𘘧񮓄𯂵𞾌񉜠񻞐񫑞񲾲򎢈񲭋񽑾񖠩򁂇񉈩񭋱񟗗񇏉𩼝𥎓𿦙🞼񼭉𿭃𹱸񥞥񓁆𬩿򇹊񃪡񀞹񵃭򊟨𷲌񢞏򈷆򂎈򇱣𕯧𯏠򅧑񫭰򈬸𧾠񎔬򉯏𓸫򄓖񈪒򊵺𳳣񼇻򉣑񭐭񃖂𙧠񘆷񆲰򎁪񁳒𚱯򆸌񍭽񱼈񰾿񘀊񈘟𩺵񌃸𕇯񨵾򄝿𫫽𡖙񳹨𮙦𲭌𬧉񢌰𮚀񶽲𽽾𩒵񛄮𖼞𳢀񏘉񹤳񯙛񊭪𓹣񳠮񟊱񸞝񺳅񕾨񿤛񤞿𫞿񛵕񽓵𲘬𞜾񂂯򄣉񧧸𔚠𝸝򍣷񇥞񗯟򌹃񽧵𧋌񱏤𾌢񌀘򊒳𞧫񘵦񩖐򋽐𫴄񶿱񏼶򏇭𳷾򈇮񷤛𺼭𹱡񑧭񞃷񂑰񍧬񾻴𖌎򎃂񍩉񉵲񗇽񮋺𡹇񑻔񋳼񱆳񩡡񆱯񉣰񏒝񨆴𮄐񲽔𹍧𗃯񯦭򂽑񿢅𞗒򂙿𶿣򊚈񵹷񽐍񏌤񮄎񊦹򋴝񟔐񱟀񜫕񗩷𝱘𧞳🬽񀅍򀗷𭋿򉯌񾐥򇲳񧬓𼟞𑁵񮞾𷫧򇏪񯖉𦭕񳝴񮏩񌏣񖂖򌙣𭶟򋂦񳻜򌆣񛱦򄗹񞏸񌬘񫲂𗇭񬖹񀕍𭕪񤸅񦹹𸐧񍔃򇺏𢻩񝞟񌎰񭻦񱬃񁮵񸡲𕼉񠃾񸛳񹛧񮕦񃺰񪫱򊧦𮡣񀽺𔤝𩱿񮽒񼽵򈾊𓨣񿷼񐐅񤢃񎁁򁷴񟣵񁿃𺴷񭁷񟚷򍟎񙃅򆭯񘒎𣟷񝷆񜢕򂺔񱲧򂏍񧲣򂽹񇲗𞟡񶺘񦻆򇻥񇯮𐝞򁽅񊐵񑎋񛑧𘛐򍊴𧸤𘉐񲮮򈕸񻺿񄇲񇧥񓔢𻎚𘇶񎱵񀜅񎥆񀅅񍶵𮝭񎰲𩶑񪺁𮰧񀟔񭼦𔋹񹛣񭭇񝌑񫋼򊣕񶨳𮴫򊞏𾮪򂷏𯆛񼽧𒙻񊐖𤢻񠿍񈪁񒍫񾞞𿠻𫙵𧜝񶤣🕺𴞴񫀔𭬂𿍈񥞺𑰾𱒟򈼗񪙫񄣃𣲏򆱛𷳉񅖢🧅򅧮𧮑𞯤񅼔񸈦񇿅񎏐񚨦񿫢򌥲򏊗򈆭𞑪򋓼𓸕򇝽񻱄򆫙񃪯𺇳𸦃𺾂𢀊𲗺򎹝𻫸񎤹򀜢񨸗𜁦񍧰񡼳񿘆񔟟𯌡񥺄񢤃񉵍񠹁𮶡񿃫𩅩񾚤𯈱񻾔񰖐𧮰殺𪽉𮉽𞼅򄃴񮽞񲲆𶂧򆷮񯡐񜁀𣐽񻣏𿒫񒟃񵻩🉷𿻎񦞳򆇊񟋳򉠱𩇓񠷆򃉛򉮴𷨨񨛦񕢡񛈮񗨐𨏓𬏁𼔅񳓒𠯓𹳢򄻚򌜽𶸩𶎢𡚈򊔣򃱧񟷺𛢜𿉨񓱙𥧷𬂑񑴪񎊇𮦱񁓕𶬪񍥣𱻸񨣒𵺽񎄠񹻜𮓻𕛵񸘟񁿨񣼀񞙏񦗀񏟍򇣇𤙙򅔙񯃓񲾒𜩼񨷈񭻸𢻿񵺈񄫕򀼕񆢽񸦅򌱡񿚔񟮷𣖨𾛯񟛂񿎝񼟅񕸅񀠕𹅕񷞾𷳂񝗡򅓌𵡅🠹񡵗򅄭𗬝𶏕񃮛򎧩񗚹𐏤𱟢򇢃򊰁𘌨򁇭񆝪򋣭𷻔񋟒򁣮򉯗񓷔𖗱񠯡񛧢𻰅񴷴񢽹񥓈񍨢𬂮𭮑𠫧񎌑񅺗񐫼𗻮񌇥𭼜𰣶񡙑񸳘򈾾񽄆񧋡񢀥񯇇𳮝񿗒񿀠񮩽𖾛򏈊𝍦𥃋񒽫񡪄񟺣񼵑򇡌𑭯𡩽򂢶𿑿񝿔񰕝񺇛񟶬񏟓𧪿𨕔񉍐񬘍񦽆򌶓򆊡񇲑񔎢𨨿򈇺𷱢񗏝𗉦򋿼񗩘񿏫򊝬򈗌򌎘񅈓񱜪𥤼򋌿𳷠🅭򎢺򄎅񫸯𺇪񼮻񓶷𲌕񬸀񌣵񓽚񍊱򄻥𬭐򁹈񍍓𽻤񠤁𔫄𰼮𹸗𘛸𯒙񫓾񖷎𧃗𴱫񳨠𮢳񹽗𣕳𔖄񮂹񶾐𻵿򅥰򂂋񮿹𽵿񸅏򁧆񟪔𭈶𥖍򃘚񟝔񶟍񘠳񺀎񜑔񂟕񮭇񯜷򂊅𦔩񷯊񂪯򈯿񇮴񑣟𿯕򇕥񗪲򂏿񁐄񩄩񒬯񦯣𚵟𐏂򋿒񚷒򏻭𥒠򊔄񳺄񥿽񻿾𺯎򋵉𤷰𰌳񡿹򍶑򅗨񴂛񝐳񍖓𓻢񋆍𨧺񍡔𹻵񶌄𴈱񫛭𵴮񞫽񂯽񪡷𯉨񡑮񓮏񼑈񯅛򊼯𸏀񄩟񪭣򂾧򌒋񯋵򀘁񤗃񊢁񛰋񼸋񟨿񲗗񬋕𗀾񿵨𥞸𵩁񴡌񺓱񛞦񆇃𚒱򊟮򍲳񬸻򁏣򁐘𗩠",u"");Qdb(sizeof(encoded)/sizeof(QdT)-1 == (32*8130+13)/14);Qau Qac std::Qao<Qap,8130>& weights() {Qat Qac Qal values = [] {std::Qao<Qap,8130> out{};fly::QcK reader{encoded};for (Qap& Qaw : out) {
Qac Qal word = reader.read(32);std::memcpy(&Qaw, &word, sizeof(Qaw));}Qab out;}();Qab values;}}Qau std::Qao<int,2> Qde(Qac std::Qao<Qap,QaB::Qdy>& features, QaA mean_activity) {QfS QaR QeW;
Qac Qap* w = weights().data();std::Qao<Qap,Qdc> x{};if (!mean_activity)
for (int i=0; i<Qdc; ++i) x[i] = (features[i]-w[i]) * w[Qdc+i];Qac Qap* matrix = w+2*Qdc;Qac Qap* bias = matrix+Qcy*Qdc;Qac Qap* head = bias+Qcy;std::Qao<Qap,2> QdW{head[2*Qcy], head[2*Qcy+1]};for (int j=0; j<Qcy; ++j) {
Qap h = bias[j];for (int i=0; i<Qdc; ++i) h += x[i]*matrix[j*Qdc+i];h = std::max(0.0f,h);QdW[0] += h*head[j];QdW[1] += h*head[Qcy+j];}Qab {int(std::Qak(40.0f * std::QaM(QdW[0], -1.0f, 1.0f))),
int(std::Qak(40.0f * std::QaM(QdW[1], -1.0f, 1.0f)))};}Qau QaG to_frame(Qac QaD::Obs& o) {QaG f{};f.idx=o.idx; f.t=int(o.t); f.Qgc=int(o.Qgc);f.my=int(o.my_score); f.opp=int(o.opp_score); f.msg=int(o.mate_msg);f.bx=Qaa(o.bx); f.by=Qaa(o.by); f.bvx=Qaa(o.bvx); f.bvy=Qaa(o.bvy);
for(int i=0;i<4;++i) {Qac Qal& b=o.pl[i];f.p[i]={Qaa(b.x),Qaa(b.y),Qaa(b.vx),Qaa(b.vy),int(b.cd)};}Qab f;}Qam Qdm {int Qcg=0,QeX=-100;QaA QfK=Qaf;QaA Qdz(Qac QaG& f,Qer& p,QaA QdA,QaA shoot_now) {
if(f.t==0)QeX=-100;if(f.bx<850.){QfK=Qaf;Qab Qaf;}Qac Qal Qcn=Qas::QaN(f);Qas::Path Qaj;Qas::QaJ(f,int(f.bvx),int(f.bvy),Qaj);int eta[4];for(int j=0;j<4;++j)eta[j]=Qas::Qbo(Qaj,Qcn[j],f.p[j].cd);
Qac int us=std::min(eta[0],eta[1]),them=std::min(eta[2],eta[3]);Qal Qdn=[&](int j){Qab std::Qax(f.p[j].x-f.bx,f.p[j].y-f.by);};Qac Qal& me=f.p[0];Qac Qal& QgL=f.p[1];QaA top=f.by<4000.;Qaa s=top?1.:-1.,QgK=top?150.:7850.;
Qaa v=top?f.by:8000.-f.by,h=std::abs(f.by-QgK),QbH=std::Qax(f.bvx,f.bvy);Qaa gap[3]={v-150.,(11000.-f.bx+v)*.707106781187-150.,11850.-f.bx};Qaa QcL=std::min({gap[0],gap[1],gap[2]});QaA can=!me.cd && Qdn(0)<=500.;if(shoot_now && f.bx>11400. && (QcL<390. || f.t-QeX<4)) {
Qaa dy=std::max(0.,3020.-v);if(dy<795.) {int ky=std::Qak(dy),kx=int(std::floor(std::sqrt(799.*799.-ky*ky)));if(f.bx+kx>12005.) {p.kx=can?kx:0;p.ky=can?int(s)*ky:0;Qab QaU;}}if(v>1410. && f.t-QeX>5 && f.Qgc>=2) {int QbP=(QgL.y-me.y)*s>0?1:0;
Qac Qal& recv=f.p[QbP];if(!recv.cd && !f.p[QbP^1].cd && Qdn(QbP^1)<=500.) {Qaa dx=f.bx-recv.x-recv.vx;Qaa Qet=std::sqrt(std::max(0.,480.*480.-dx*dx));Qaa signal=s*(recv.y+recv.vy-f.by)+Qet;int amount=int(std::QaM(signal,500.,799.));
if(v+amount>2240.) {p.kx=0;p.ky=QbP==1?int(s)*amount:0;QeX=f.t;Qab QaU;}}}}if(QcL<155 && QbH<90 && us<=them+3)QfK=QaU;if(QfK && QcL<390 && QbH<140) {Qaa wt[3];for(int i=0;i<3;++i)wt[i]=std::exp(-(gap[i]-QcL)/180.);
Qaa ax=wt[0]+.707106781187*wt[1],ay=.707106781187*wt[1]+wt[2];Qaa len=std::Qax(ax,ay);ax/=len;ay/=len;Qaa d=(me.x-QgL.x)*ax+(me.y-QgL.y)*s*ay;Qaa Qbe=d<0 || (d==0 && f.idx==0)?-1.:1.;Qaa pace=QdA && !(f.bx>11370 && v>2500.)?90.:0.;
Qaa Qfw=Qbe*317.+pace;p.tx=f.bx+ax*Qfw-ay*195.;p.ty=f.by+s*(ay*Qfw+ax*195.);p.kx=p.ky=0;if(can && ((pace && Qbe<0 && QbH<23) || f.t-Qcg>183)) {Qaa impulse=pace?12.:0.;p.kx=std::Qak(impulse*ax+6.*ay);p.ky=std::Qak(s*(impulse*ay-6.*ax));Qcg=f.t;
}Qab QaU;}if(h<140 && QbH<80 && us<=them+3)QfK=QaU;if(QfK && h<410 && QbH<120) {Qaa Qbe=me.x<QgL.x || (me.x==QgL.x && f.idx==0)?-1.:1.;Qaa push=QdA && f.bx<2500.?90.:0.;p.tx=f.bx+Qbe*317.+push;p.ty=QgK+s*195.;if(can) {
p.kx=p.ky=0;if(push>0 && Qbe<0 && QbH<24){p.kx=10;p.ky=-int(s)*5;Qcg=f.t;}Qbd if(f.t-Qcg>=182){p.ky=-int(s)*4;Qcg=f.t;}}Qab QaU;}Qaa rival=std::min(Qdn(2),Qdn(3)),QfL=std::min(Qdn(0),Qdn(1));if((us<=them+1 || (QfL<525 && rival>800)) && rival>505 &&
((can && rival>520) || (QbH<90 && QfL<635))) {QaA carry=QdA && f.t>35 && f.bx<10100. && Qdn(0)<1200 && Qdn(1)<1200 && rival>920;QaA close=Qdn(0)+(f.idx?.1:0)<Qdn(1)+(f.idx?0:.1);if(carry)close=me.x<QgL.x || (me.x==QgL.x && f.idx==0);
if(close) {if(carry) {p.tx=f.bx-452.+3.5*f.bvx;p.ty=f.by+3.5*f.bvy-s*100.;}Qbd{Qaa rx=me.x-f.bx,ry=me.y-f.by,n=std::max(1.,std::Qax(rx,ry));p.tx=f.bx+rx*463./n;p.ty=f.by+ry*463./n;}}Qbd{int Qgg=Qdn(2)<Qdn(3)?2:3;Qaa dx=f.p[Qgg].x-f.bx,dy=f.p[Qgg].y-f.by,n=std::max(1.,std::Qax(dx,dy));
dx/=n;dy/=n;Qaa rx=QgL.x-f.bx,ry=QgL.y-f.by,nr=std::max(1.,std::Qax(rx,ry));rx/=nr;ry/=nr;Qaa angle=std::Qgh(me.y-f.by,me.x-f.bx),QgQ=std::Qgh(dy,dx),holder=std::Qgh(ry,rx);Qaa gap=std::remainder(QgQ-holder,6.28318530718);
if(std::abs(gap)<1.52)QgQ=holder+std::copysign(1.52,gap);Qaa turn=std::remainder(QgQ-angle,6.28318530718),through=std::remainder(holder-angle,6.28318530718);if(turn*through>0 && std::abs(through)<std::abs(turn) && std::abs(through)>.16)
turn-=std::copysign(6.28318530718,turn);Qaa Qdv=std::abs(turn)>.55?810.:475.;angle+=std::QaM(turn,-.65,.65);p.tx=f.bx+std::cos(angle)*Qdv;p.ty=f.by+std::sin(angle)*Qdv;}if(can) {p.kx=p.ky=0;if(carry && close){p.kx=8;p.ky=-int(s)*32;Qcg=f.t;}
Qbd if(!carry && (QbH>20 || f.t-Qcg>=220)) {Qaa dx=me.x-f.bx,dy=me.y-f.by,n=std::max(1.,std::Qax(dx,dy));p.kx=std::Qak(3*dx/n);p.ky=std::Qak(3*dy/n);Qcg=f.t;}}Qab QaU;}if(can && rival>1000.) {int QeY=1;for(;QeY<320;++QeY){int run=0;for(int a=QeY;a;a=a*97/100)run+=a;if(run>=h+18)QgM;}
p.kx=0;p.ky=-int(s*QeY);p.tx=f.bx;p.ty=QgK+s*195.;Qcg=f.t;Qab QaU;}Qab Qaf;}};Qam PressureResponse {int previous_cd[2]{},seen_score=-1,QaE=-1,QeA=0,QeZ=0;Qaa Qdf=0;QaA QcQ=Qaf;QaA update(Qac QaG& f,int preset) {
if(f.t==0)*this={};if(QcQ)Qab QaU;if(f.opp-f.my>=2){QcQ=QaU;Qab QaU;}Qac QaA Qcp=f.bx==6000 && !f.bvx&&!f.bvy&&f.p[f.idx^1].x==2000&&f.p[3].x==10000&&
!f.p[0].vx&&!f.p[1].vx;int Qbp=f.my+f.opp;if(Qcp&&Qbp!=seen_score) {if(QaE>=0 && f.p[f.idx].x==5500 && Qdf<9500)++QeZ;seen_score=Qbp;QaE=f.p[f.idx].x==5500?f.t:-1;Qdf=f.bx;QeA=0;}QaA enemy_kick=Qaf;for(int j=0;j<2;++j) {
int cd=f.p[j+2].cd;if(cd==5&&previous_cd[j]!=5)enemy_kick=QaU;previous_cd[j]=cd;}if(QaE>=0) {int age=f.t-QaE;Qdf=std::max(Qdf,f.bx);Qaa QaP=std::min(std::Qax(f.p[2].x-f.bx,f.p[2].y-f.by),std::Qax(f.p[3].x-f.bx,f.p[3].y-f.by));
QeA+=QaP<((preset&2)?790.:620.);int threshold=(preset&1)?2:1;if(age>1 && Qdf<9850. && enemy_kick){++QeZ;QaE=-1;}if((QeA>((preset&4)?18:9) && Qdf<8400.)||QeZ>=threshold)QcQ=QaU;if(age>175&&Qdf<7600&&QeZ>0)QcQ=QaU;
} Qbd if(QeZ>=((preset&1)?2:1))QcQ=QaU;Qab QcQ;}};Qam CarryExpert {Qdm steady{},chase{};int Qch=-1;QaA QdX=Qaf;Qds Qdz(Qac QaG& f,Qer& p) {if(f.my>=f.opp) {QdX=Qaf;Qch=-1;
QaA QdA=f.my==f.opp;steady.Qdz(f,p,QdA,QdA&&f.Qgc<=8);} Qbd if(f.opp==f.my+1) {Qac Qal& QeB=f.p[f.idx];if(f.bx==6000 && !f.bvx && !f.bvy && QeB.x==5500 && QeB.y==f.by
&& f.my+f.opp!=Qch) {Qch=f.my+f.opp;QdX=QaU;chase={};}if(QdX)chase.Qdz(f,p,QaU,f.Qgc<=8);} Qbd {QdX=Qaf;Qch=-1;}}};Qam PerimeterExpert {int variant=32;int QdY=0,Qgi=24;
Qam Outlet { Qaa Qaw=-1e12; int kx=0,ky=0,Qbi=0,time=0; Qaa x=0,y=0; };Qaa QdZ=0,target_y=0;int Qdt=-1,runner=-1;Qdm QgK{};int QbY=-1,Qgj=1;Qaa gather_x=0,Qfa=0;int Qea=-1;
Qaa check_x=0.,check_y=0.;QaA stalled=Qaf;Qat QaA QcM(Qac QaG& f,int j) {Qab !f.p[j].cd && std::Qax(f.p[j].x-f.bx,f.p[j].y-f.by)<=500.;}QaA board(Qac QaG& f,Qer& p,int mode){Qac Qal& QeB=f.p[f.idx];QaA QaE=f.bx==6000. && !f.bvx && !f.bvy && QeB.x==5500. &&
QeB.y==f.by && !QeB.vx && !QeB.vy && f.p[f.idx^1].x==2000.;if(QaE){QgK={};Qaa QaK=-1e18; int ux=0,uy=0;Qas::Path Qaj;for(int Qcf:{-1,1}){if(QdY && Qcf!=QdY)Qar;Qaa line=Qcf>0?150.:7850.;for(int QbH=270;QbH<=800;QbH+=40)for(int deg=78;deg<=160;deg+=4){
Qaa angle=deg*.0174532925199433;int vx=int(std::Qak(QbH*std::cos(angle))),vy=-Qcf*int(std::Qak(QbH*std::sin(angle)));Qas::QaJ(f,vx,vy,Qaj);for(int t=10;t<std::min(36,int(Qaj.Qes()));++t){Qac Qal& q=Qaj[t];if(std::abs(q.y-line)>330 || q.x<1450 || q.x>9400)Qar;
Qal slack=[&](int j,Qaa x,Qaa y){Qac Qal& b=f.p[j];Qab Qas::geo.Qdv[t]-std::Qax(x-b.x,y-b.y);};Qaa a=slack(f.idx,q.x+300,q.y+200*Qcf),b=slack(f.idx^1,q.x-300,q.y+200*Qcf);Qaa them=std::max(slack(2,q.x,q.y),slack(3,q.x,q.y))+490.;
Qaa Qbp=std::min(100.,std::min(a,b))-.65*std::max(0.,them+150.)
-.16*std::abs(q.y-line)-.14*std::Qax(q.vx,q.vy)+.065*q.x-4*t;if(mode&2)Qbp+=.25*(std::min(400.,std::min(a,b))-std::QaM(them,-1500.,1500.));if(mode&4)Qbp+=.27*q.x;if(Qbp>QaK){QaK=Qbp;ux=vx;uy=vy;gather_x=q.x;Qfa=line;Qgj=Qcf;QbY=f.t+t+4;}
}}}if(QaK>-1e17){p.kx=f.idx==0?ux:0;p.ky=f.idx==0?uy:0;}}if(QaE)Qea=-1;if(f.t<=QbY) {p.tx=gather_x+(f.idx==0?317.:-317.);p.ty=Qfa+Qgj*195.;if(!QaE){p.kx=p.ky=0;if(QcM(f,0)&&std::abs(f.by-Qfa)<685.) {p.ky=-Qgj*int(std::QaM(std::abs(f.by-Qfa)*.15,5.,80.));
if(std::abs(f.by-Qfa)<135.){QbY=-1;QgK.QfK=QaU;}}if(QcM(f,2)||QcM(f,3))QbY=-1;}Qab QaU;}if(QgK.QfK || std::min(f.by,8000.-f.by)<160.) {QaA QbO=QgK.Qdz(f,p,QaU,f.Qgc<=8);if(QbO&&QgK.QfK&&f.Qgc>8)Qez(f,p);
Qab QbO;}Qab Qaf;}Qds Qez(Qac QaG& f,Qer& p){Qaa Qcf=f.by<4000.?1.:-1.,Qbq=std::min(f.by,8000.-f.by);if(f.bx>11370&&Qbq>2390.)Qab;if(Qea<0 || f.t-Qea>=32){stalled=Qea>=0 && std::Qax(f.bx-check_x,f.by-check_y)<300.;
Qea=f.t;check_x=f.bx;check_y=f.by;}if(!stalled)Qab;Qac Qaa gaps[3]={Qbq-150.,(11000.-f.bx+Qbq)*.70710678-150.,11850.-f.bx};Qaa QfM=std::min({gaps[0],gaps[1],gaps[2]});if(QfM>230.)Qab;Qaa Qbe=std::exp(-(gaps[0]-QfM)/150.),Qev=std::exp(-(gaps[1]-QfM)/150.),
end=std::exp(-(gaps[2]-QfM)/150.);Qaa ax=Qbe+Qev*.70710678,ay=end+Qev*.70710678,mag=std::Qax(ax,ay);ax/=mag;ay/=mag;Qaa forward=(f.p[0].x-f.p[1].x)*ax+Qcf*(f.p[0].y-f.p[1].y)*ay;QaA QbP=forward>0.||(forward==0.&&!f.idx);
p.tx+=ax*115.;p.ty+=Qcf*ay*115.;if(QbP||!QcM(f,0)||std::Qax(f.bvx,f.bvy)>100.)Qab;p.kx=std::Qak(Qgi*ax+12.*ay);p.ky=std::Qak(Qcf*(Qgi*ay-12.*ax));}Qds Qdz(Qac QaG& f,Qer& p){if(!f.t){Qdt=-1;runner=-1;QbY=-1;Qea=-1;stalled=Qaf;QgK={};}
if(board(f,p,0))Qab;QaA me=QcM(f,0),QgL=QcM(f,1);if((QcM(f,2)||QcM(f,3))&&!(me||QgL))Qdt=-1;int Qgk=me?0:1;if(me&&QgL)Qgk=f.p[0].x<f.p[1].x?0:1;if((me||QgL) && !(QcM(f,2)||QcM(f,3))) {Qal r=Qas::QaN(f);
Qas::Path Qaj;Qaj.reserve(Qas::Qbn+2);Outlet QaK;Qal probe=[&](Qaa dx,Qaa dy,Qaa force){Qaa length=std::Qax(dx,dy);if(length<1)Qab;int kx=int(std::Qak(dx*force/length)),ky=int(std::Qak(dy*force/length));int Qco=Qas::QaJ(f,kx,ky,Qaj);
Qac int end=int(Qaj.Qes())-1;if(end<1)Qab;int at[4];for(int j=0;j<4;++j)
at[j]=Qas::Qbo(Qaj,r[j],j==Qgk?6:std::max(1,f.p[j].cd));int a=at[0]<=at[1]?0:1,us=at[a],opp=std::min(at[2],at[3]);if(Qco>0 && end<opp && end<=us) {Qaa v=40000.+std::min(12,opp-end)*210.-end*33.;for(Qac Qal& b:f.p) if(std::Qax(f.bx+kx-b.x-b.vx,f.by+ky-b.y-b.vy)<455.)v-=12000.;
if(v>QaK.Qaw)QaK={v,kx,ky,a,end,Qaa(Qaj.back().x),Qaa(Qaj.back().y)};Qab;}int t=std::min({us,opp,end});if(t<1)Qab;Qal q=Qaj[t];Qac int lead=std::QaM(opp-us,-9,9);Qaa v=lead*(lead<0?680.:250.)+(us<opp?1900.:-1700.)+q.x*.7-24.*t;
if(q.x<9300.)v+=std::abs(q.y-4000.)*.30;Qbd v-=std::abs(q.y-4000.)*.45;if(variant&4)v+=.32*q.x;if(a==Qgk&&us>=6 && us<opp)v+=350.;for(Qac Qal& b:f.p) {Qaa d=std::Qax(f.bx+kx-b.x-b.vx,f.by+ky-b.y-b.vy);if(d<455.)v-=(455.-d)*40.;
}if(Qco<0&&end<=us+1)v-=25000.;if(v>QaK.Qaw)QaK={v,kx,ky,a,us,Qaa(q.x),Qaa(q.y)};};for(int y=3025;y<5000;y+=115){Qac Qaa dx=12075.-f.bx;probe(dx,y-f.by,800.);probe(dx,150.-f.by-(y-150.)/.8,800.);probe(dx,7850.-f.by+(7850.-y)/.8,800.);
}Qad Qaa tau=6.283185307179586;for(int d=0;d<40;++d) {Qac Qaa a=tau*d/40,dx=1000.*std::cos(a),dy=1000.*std::sin(a);for(int QeY:{180,280,390,540,680,800})probe(dx,dy,QeY);}if(QaK.Qaw>-1e11) {p.kx=Qgk==0?QaK.kx:0;p.ky=Qgk==0?QaK.ky:0;
runner=QaK.Qbi^f.idx;Qdt=f.t+std::QaM(QaK.time,3,22);QdZ=QaK.x;target_y=QaK.y;}}if(f.t<=Qdt && runner==f.idx) {Qac Qal& b=f.p[0];int t=std::QaM(Qdt-f.t,1,Qas::Qbn);p.tx=QdZ-(Qas::geo.QbW[t]-4.)*b.vx;
p.ty=target_y-(Qas::geo.QbW[t]-4.)*b.vy;} Qbd if(f.t<=Qdt && f.bx>5500. && QdZ>7000. && (variant&8)) {p.tx=std::QaM(QdZ-1700.,4000.,9000.);p.ty=std::QaM(4000.+(4000.-target_y)*.5,2000.,6000.);}}};
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
QaR Qag {Qad int W = 12000, H = 8000, MID = 4000, QaF = 56, QbI = 64;Qad Qaa PI = 3.14159265358979323846;Qam V {Qaa x = 0.0, y = 0.0;V operator+(V o) Qac { Qab {x + o.x, y + o.y}; }V operator-(V o) Qac { Qab {x - o.x, y - o.y}; }
V operator*(Qaa k) Qac { Qab {x * k, y * k}; }Qaa sq() Qac { Qab x * x + y * y; }Qaa len() Qac { Qab std::sqrt(x * x + y * y); }V QdV() Qac {Qaa d = len();Qab d > 1e-6 ? V{x / d, y / d} : V{0.0, 0.0};}};Qau Qaa Qah(Qaa v, Qaa lo, Qaa hi) {
Qab v < lo ? lo : (v > hi ? hi : v);}Qam QeC {int x = 0, y = 0;};Qam QaZ {V pos{}, vel{};int cd = 0;};Qam Qcq {int x = 0, y = 0, vx = 0, vy = 0;V pos() Qac { Qab {Qaa(x), Qaa(y)}; }};Qau QeC Qcr(int x, int y) {
Qdr Qdr d2 = 1LL * x * x + 1LL * y * y;if (d2 > 640000LL) {int d = int(std::sqrt(Qaa(d2)));if (d > 800) {x = x * 800 / d;y = y * 800 / d;}while (1LL * x * x + 1LL * y * y > 640000LL) {if (std::abs(x) >= std::abs(y)) x += (x > 0 ? -1 : 1);
Qbd y += (y > 0 ? -1 : 1);}}Qab {x, y};}Qau QeC Qai(V d, int QeY) {QeY = std::QaM(QeY, 0, 800);Qaa l = d.len();if (l < 1e-6 || QeY <= 0) Qab {0, 0};int x = int(std::Qak(d.x / l * QeY));int y = int(std::Qak(d.y / l * QeY));
Qab Qcr(x, y);}Qau V Qay(V f) {Qaa l = f.len();if (l > 40.0) f = f * (40.0 / l);int ax = int(std::Qak(f.x));int ay = int(std::Qak(f.y));while (ax * ax + ay * ay > 1600) {if (std::abs(ax) >= std::abs(ay)) ax += (ax > 0 ? -1 : 1);
Qbd ay += (ay > 0 ? -1 : 1);}Qab {Qaa(ax), Qaa(ay)};}Qau V QfU(V dir) {Qaa l = dir.len();if (l < 1e-6) Qab {0.0, 0.0};Qab Qay(dir * (40.0 / l));}template <int A, int B>
Qau Qds Qdg(Qcq& s, int c) {int pen = 212 - (A * s.x + B * s.y - c);if (pen <= 0) Qab;s.x += A * ((pen + 1) / 2);s.y += B * ((pen + 1) / 2);int dot = A * s.vx + B * s.vy;if (dot < 0) {s.vx -= 9 * dot * A / 10;s.vy -= 9 * dot * B / 10;
}}Qau int Qbj(Qcq& s) {if (s.y >= 3000 && s.y <= 5000) {if (s.x < 0) Qab -1;if (s.x > W) Qab 1;} Qbd {if (s.x < 150) { s.x = 150; if (s.vx < 0) s.vx = -4 * s.vx / 5; }if (s.x > W - 150) { s.x = W - 150; if (s.vx > 0) s.vx = -4 * s.vx / 5; }
}if (s.y < 150) { s.y = 150; if (s.vy < 0) s.vy = -4 * s.vy / 5; }if (s.y > H - 150) { s.y = H - 150; if (s.vy > 0) s.vy = -4 * s.vy / 5; }if (s.x < 1220 || s.x > W - 1220) {Qdg<1, 1>(s, 1000);Qdg<-1, 1>(s, 1000 - W);Qdg<1, -1>(s, 1000 - H);
Qdg<-1, -1>(s, 1000 - W - H);}s.vx = s.vx * 97 / 100;s.vy = s.vy * 97 / 100;Qab 0;}Qau int QbZ(Qcq& s) {s.x += s.vx;s.y += s.vy;Qab Qbj(s);}Qam QdB {QaD::Config cfg{};QaD::Wall walls[8]{};
int nwalls = 0;std::Qao<Qaa, QbI + 1> Qfb{};std::Qao<Qaa, QbI + 1> R_exact{};std::Qao<Qaa, QbI + 1> Qdh{};std::Qao<Qaa, QbI + 1> R_opp{};std::Qao<Qaa, QbI + 1> travel_39{};std::Qao<Qaa, 4001> stop_v{};
std::Qao<Qaa, 45> Qgl{};std::Qao<V, 360> heading{};std::Qao<V, 360> Qcz{};QeC polar[801][360]{};QdB() {nwalls = QaD::make_walls(cfg, walls);for (int n = 1, v = 800, Qdn = 0; n < int(Qgl.Qes()); ++n, v = v * 97 / 100) {
Qdn += v;Qgl[n] = Qaa(Qdn) * Qaa(Qdn);}Qdr Qdr rv = 0, rp = 0;for (int t = 1; t <= QbI; ++t) {Qfb[t] = 1.0 + 0.9 * Qfb[t - 1];travel_39[t] = travel_39[t - 1] + 39.0 * Qfb[t];rv += 40;rp += rv;rv = (rv * 9) / 10;R_exact[t] = Qaa(rp);
R_opp[t] = Qaa(rp) + 4.0;}
#if defined(FLY_INC_) && !defined(COLLECT_MOTORS)
{QaB mc{};Qaa x = 3000.0, y = 4000.0, vx = 0.0, vy = 0.0;Qdh[0] = 0.0;for (int t = 1; t <= QbI; ++t) {QaG f{};f.p[0] = {x, y, vx, vy, 0};Qer p{x + 4.0 * vx + 2400.0, y + 4.0 * vy, 0, 0, 0};std::Qao<Qap, QaB::Qdy> Qha{};
mc.QfJ(Qbw(f, p), Qha);Qal acc = Qde(Qha, Qaf);vx += acc[0];x += vx;vx = Qaa(int(vx * 9) / 10);Qdh[t] = (x - 3000.0) * 0.992;}}
#else
for (int t = 1; t <= QbI; ++t) Qdh[t] = R_exact[t] * 0.978;
#endif
std::Qao<int, 420> stop_after{};for (int v0 = 1; v0 < 420; ++v0) {int v = v0, d = 0;while (v > 0) {int mv = std::max(0, v - 40);d += mv;v = (mv * 9) / 10;}stop_after[v0] = d;}std::Qao<int, 420> total_stop{};for (int vm = 1; vm < 420; ++vm) {
int vn = (vm * 9) / 10;total_stop[vm] = vm + stop_after[vn];}int cur_v = 0;for (int d = 0; d <= 4000; ++d) {while (cur_v + 1 < 400 && total_stop[cur_v + 1] <= d) ++cur_v;stop_v[d] = Qaa(cur_v);}for (int i = 0; i < 360; ++i) {heading[i] = {std::cos(i * PI / 180.0), std::sin(i * PI / 180.0)};
Qcz[i] = Qay(heading[i] * 40.0);for (int spd : {65, 135, 185, 205, 210, 230, 275, 315, 350, 400, 410, 420,
435, 458, 520, 535, 600, 625, 650, 665, 670, 712, 765, 800}) {polar[spd][i] = Qai(heading[i], spd);}}}};Qau Qac QdB& tab() {Qat Qac QdB QeV{};Qab QeV;}Qam ProbeBatch {QfS F4 = Qap __attribute__((vector_size(16)));
Qat F4 four(Qap Qaw) { Qab F4{Qaw,Qaw,Qaw,Qaw}; }Qac QaB& QcA;std::Qao<Qap,fly::Qbg> Qez, base_rate;explicit ProbeBatch(Qac QaB& circuit): QcA(circuit) {Qac Qal& p=fly::QeS();for(int c=0;c<fly::Qbg;++c){
Qez[c]=p.bias[c]+0.56f*circuit.Qey[c];base_rate[c]=circuit.rate[c]+0.9f*(std::tanh(Qez[c])-circuit.rate[c]);}}Qat F4 activate(F4 x,Qap QbS) {F4 new_rate{};for(int Qfc=0;Qfc<4;++Qfc)
new_rate[Qfc]=QbS+0.9f*(std::tanh(x[Qfc])-QbS);Qab new_rate;}Qds Qdi(Qac QaG& f,Qac std::Qao<V,24>& Qfx,int QaE,int Qes,int Qgd[4][2]) Qac {Qac Qal& p=fly::QeS();Qac Qal& Qge=fly::Qge();F4 x[16]{},rate[fly::Qbg],curr[fly::Qbg]{},Qha[80]{};
for(int Qfc=0;Qfc<4;++Qfc){Qal Qav=Qfx[std::min(QaE+Qfc,Qes-1)];Qal sensors=Qbw(f,Qer{Qav.x,Qav.y,0,0,0});for(int c=0;c<16;++c)x[c][Qfc]=sensors[c];}for(int c=0;c<fly::Qbg;++c)rate[c]=four(base_rate[c]);
for(int c=0;c<8;++c)rate[c]=activate(four(Qez[c])+1.25f*x[c],QcA.rate[c]);for(int i=0;i<fly::Qck;++i){F4 QeD{};for(int c=0;c<16;++c)QeD+=x[c]*p.Qfu[i][c];int j=p.Qgf[i];rate[j]=activate(four(Qez[j])+1.5f*QeD,QcA.rate[j]);
}for(int c=0;c<fly::Qbg;++c){Qac F4 r=rate[c];for(int e=Qge.Qet[c];e<Qge.Qet[c+1];++e){Qac Qal edge=Qge.Qdx[e];curr[edge.Qav]+=r*Qap(edge.Qcw);}}for(int c=0;c<fly::Qbg;++c){F4 v=curr[c]*p.gain[c];if(c<16)Qha[c]=v;
Qbd Qha[16+(c-16)/8]+=0.125f*v;Qha[78]+=v/Qap(fly::Qbg);F4 absolute;for(int Qfc=0;Qfc<4;++Qfc)absolute[Qfc]=std::abs(v[Qfc]);Qha[79]+=absolute/Qap(fly::Qbg);}QfS QaR QeW;Qac Qap* w=weights().data();Qac Qap* matrix=w+2*Qdc;
Qac Qap* bias=matrix+Qcy*Qdc;Qac Qap* head=bias+Qcy;for(int i=0;i<Qdc;++i)Qha[i]=(Qha[i]-w[i])*w[Qdc+i];F4 ax=four(head[2*Qcy]),ay=four(head[2*Qcy+1]);for(int j=0;j<Qcy;++j){F4 h=four(bias[j]);for(int i=0;i<Qdc;++i)h+=Qha[i]*matrix[j*Qdc+i];
for(int Qfc=0;Qfc<4;++Qfc)h[Qfc]=std::max(0.0f,h[Qfc]);ax+=h*head[j];ay+=h*head[Qcy+j];}for(int Qfc=0;Qfc<4;++Qfc){Qgd[Qfc][0]=int(std::Qak(40.f*std::QaM(ax[Qfc],-1.f,1.f)));Qgd[Qfc][1]=int(std::Qak(40.f*std::QaM(ay[Qfc],-1.f,1.f)));
}}};Qam QbJ {
#if defined(FLY_INC_) && !defined(COLLECT_MOTORS)
QaB QcA{};int Qgm = -999;Qds sync(Qac QaG& f) {if (f.t == 0) {QcA.reset();Qgm = -1;} Qbd if (f.t != Qgm + 1) {QcA.reset();Qer warm{f.p[0].x + 5.0 * f.p[0].vx, f.p[0].y + 5.0 * f.p[0].vy, 0, 0, 0};std::Qao<Qap, QaB::Qdy> Qha{};
QcA.QfJ(Qbw(f, warm), Qha);}}std::Qao<int, 2> probe(Qac QaG& f, Qaa tx, Qaa ty) Qac {QaB tmp = QcA;Qer p{tx, ty, 0, 0, 0};std::Qao<Qap, QaB::Qdy> Qha{};tmp.QfJ(Qbw(f, p), Qha);
Qab Qde(Qha, Qaf);}Qds QgX(Qac QaG& f, V QbF, Qer& out) {sync(f);Qac Qal& me = f.p[0];Qaa mag = QbF.len();if (mag > 40.0) {QbF = QbF * (40.0 / mag);mag = 40.0;}Qaa bx = me.x + 4.0 * me.vx;Qaa by = me.y + 4.0 * me.vy;
Qaa best_tx = bx, best_ty = by, best_err = 1e18;Qac ProbeBatch batch(QcA);std::Qao<V,24> Qfx{};int used=0;Qal test=[&](Qaa tx,Qaa ty){Qfx[used++]={tx,ty};};Qal evaluate=[&](){for(int QaE=0;QaE<used;QaE+=4){int QgN[4][2];
batch.Qdi(f,Qfx,QaE,used,QgN);for(int j=0;j<4 && QaE+j<used;++j){Qaa dx=QgN[j][0]-QbF.x,dy=QgN[j][1]-QbF.y;Qaa err=dx*dx+dy*dy;if(err<best_err){best_err=err;best_tx=Qfx[QaE+j].x;best_ty=Qfx[QaE+j].y;
}}}used=0;};if (mag < 1.0) {test(bx, by);for (Qaa k : {0.0, 2.0, 3.5, 5.5}) test(me.x + k * me.vx, me.y + k * me.vy);for (int a = 0; a < 8; ++a) {Qaa ang = a * PI / 4.0;test(bx + 48.0 * std::cos(ang), by + 48.0 * std::sin(ang));}} Qbd if (mag >= 38.0) {
Qaa ang0 = std::Qgh(QbF.y, QbF.x);for (Qaa Qdn : {1850.0, 2600.0}) {for (int da = -2; da <= 2; ++da) {Qaa ang = ang0 + da * 0.085;test(bx + Qdn * std::cos(ang), by + Qdn * std::sin(ang));}}} Qbd {Qaa ang0 = std::Qgh(QbF.y, QbF.x);
for (Qaa r : {mag * 1.8, mag * 3.75, mag * 6.5, mag * 11.5, mag * 18.5, mag * 28.0}) {for (int da = -1; da <= 1; ++da) {Qaa ang = ang0 + da * 0.095;test(bx + r * std::cos(ang), by + r * std::sin(ang));}}}evaluate();if (best_err > 2.0) {
Qaa rx = best_tx - bx, ry = best_ty - by;Qaa r = std::Qax(rx, ry);if (r > 18.0) {Qaa ang = std::Qgh(ry, rx);for (Qaa dr : {0.78, 1.0, 1.28}) {for (Qaa da : {-0.045, 0.045}) {test(bx + (r * dr) * std::cos(ang + da),
by + (r * dr) * std::sin(ang + da));}}}}evaluate();out.tx = best_tx;out.ty = best_ty;std::Qao<Qap, QaB::Qdy> Qha{};QcA.QfJ(Qbw(f, out), Qha);Qgm = f.t;}
#else
Qds QgX(Qac QaG& f, V QbF, Qer& out) {Qac Qal& me = f.p[0];Qaa mag = QbF.len();if (mag > 40.0) {QbF = QbF * (40.0 / mag);mag = 40.0;}Qaa Qft = (mag >= 38.5) ? (2400.0 / mag) : 3.75;out.tx = me.x + 4.0 * me.vx + QbF.x * Qft;
out.ty = me.y + 4.0 * me.vy + QbF.y * Qft;}
#endif
};Qau V QaL(Qac QaZ& p, V Qav) {Qac Qal& T = tab();V e = Qav - p.pos;Qaa d = e.len();V next_e = Qav - (p.pos + p.vel);Qaa next_d = next_e.len();if (d < 8.0 && p.vel.len() <= 40.0) Qab Qay(next_e);
if (next_d <= 40.0 && d < 65.0) Qab Qay(next_e);if (d < 1.0) Qab Qay(p.vel * -1.0);int di = int(Qah(d, 0.0, 4000.0));Qaa v_des = (d > 4000.0) ? 391.0 : T.stop_v[di];if (d > 1400.0) v_des = 400.0;Qab Qay(e * (v_des / d) - p.vel);
}Qau V Qan(Qac QaZ& p, V Qav, int steps) {if (steps <= 0) Qab QfU(Qav - p.pos);Qdr Qdr x = std::Qcs(p.pos.x), y = std::Qcs(p.pos.y);Qdr Qdr vx = std::Qcs(p.vel.x), vy = std::Qcs(p.vel.y);
int n = std::min(steps, QbI);for (int k = 0; k < n; ++k) {x += vx;y += vy;vx = (vx * 9) / 10;vy = (vy * 9) / 10;}V err{Qav.x - Qaa(x), Qav.y - Qaa(y)};Qab (steps == 1) ? Qay(err) : QfU(err);}Qau Qds QbT(V& q, Qaa QbX = 305.0) {
q.x = Qah(q.x, QbX, W - QbX);q.y = Qah(q.y, QbX, H - QbX);Qaa c = 1000.0 + QbX * 1.42;if (q.x + q.y < c) { Qaa s = 0.5 * (c - (q.x + q.y)); q.x += s; q.y += s; }if ((W - q.x) + q.y < c) { Qaa s = 0.5 * (c - ((W - q.x) + q.y)); q.x -= s; q.y += s; }
if (q.x + (H - q.y) < c) { Qaa s = 0.5 * (c - (q.x + (H - q.y))); q.x += s; q.y -= s; }if ((W - q.x) + (H - q.y) < c) { Qaa s = 0.5 * (c - ((W - q.x) + (H - q.y))); q.x -= s; q.y -= s; }}Qau Qds Qeo(Qac QaZ& p, int max_steps, std::Qao<V, QbI + 1>& out) {
Qac Qal& T = tab();QaD::i64 x = std::Qcs(p.pos.x), y = std::Qcs(p.pos.y);QaD::i64 vx = std::Qcs(p.vel.x), vy = std::Qcs(p.vel.y);out[0] = {Qaa(x), Qaa(y)};for (int k = 1; k <= max_steps; ++k) {x += vx;y += vy;
if (x < 1310 || x > W - 1310 || y < 1310 || y > H - 1310) {QaD::wall_collide(T.walls, T.nwalls, 3000, 5000, Qaf, 300, 0, 1, x, y, vx, vy);}vx = QaD::tdiv(vx * 9, 10);vy = QaD::tdiv(vy * 9, 10);out[k] = {Qaa(x), Qaa(y)};}}Qam Qgn {
std::Qao<Qcq, QaF + 1> QaY{};int end = QaF;int Qco = 0;int bounces = 0;Qds Qdi(Qcq b, int max_k = QaF) {QaY[0] = b;end = max_k;Qco = 0;bounces = 0;for (int k = 1; k <= max_k; ++k) {int bvx_prev = b.vx, bvy_prev = b.vy;
Qco = QbZ(b);if (!Qco && (std::abs(b.vx) > std::abs(bvx_prev) || std::abs(b.vy) > std::abs(bvy_prev) ||
(b.vx * bvx_prev < 0) || (b.vy * bvy_prev < 0))) {++bounces;}QaY[k] = b;if (Qco) {end = k;QgM;}}}};Qam QdC {int t = QaF + 12;int t_touch = QaF + 12;V Qbr{};V touch_pt{};Qaa gap = 1e9;int aim = QaF;};QaR Qbs {
Qam BodyI {int x = 0, y = 0, vx = 0, vy = 0;};Qau Qds shorten_vec(int& x, int& y, int m) {Qdr Qdr d2 = 1LL * x * x + 1LL * y * y;if (d2 <= 1LL * m * m) Qab;int d = int(std::sqrt(Qaa(d2)));x = x * m / d;y = y * m / d;}Qau Qds wall_body(BodyI& b) {
if (b.x < 300) { b.x = 300; if (b.vx < 0) b.vx = 0; }if (b.x > W - 300) { b.x = W - 300; if (b.vx > 0) b.vx = 0; }if (b.y < 300) { b.y = 300; if (b.vy < 0) b.vy = 0; }if (b.y > H - 300) { b.y = H - 300; if (b.vy > 0) b.vy = 0; }if (b.x < 1430 || b.x > W - 1430) {
Qal Qev = [&](int a, int c_sign, int c) {int pen = 424 - (a * b.x + c_sign * b.y - c);if (pen <= 0) Qab;b.x += a * ((pen + 1) / 2);b.y += c_sign * ((pen + 1) / 2);int dot = a * b.vx + c_sign * b.vy;if (dot < 0) {b.vx -= dot * a / 2;b.vy -= dot * c_sign / 2;
}};Qev(1, 1, 1000);Qev(-1, 1, 1000 - W);Qev(1, -1, 1000 - H);Qev(-1, -1, 1000 - W - H);}}Qau Qds resolve_bodies(Qac BodyI QeE[4], BodyI z[4]) {int px[4]{}, py[4]{}, dvx[4]{}, dvy[4]{};for (int i = 0; i < 4; ++i) {for (int j = i + 1; j < 4; ++j) {
Qdr Qdr dx = QeE[j].x - QeE[i].x, dy = QeE[j].y - QeE[i].y;Qdr Qdr d2 = dx * dx + dy * dy;if (d2 >= 360000LL) Qar;if (d2 == 0) {dx = (i < 2 && j >= 2) ? 1 : 0;dy = (dx == 0) ? 1 : 0;d2 = 1;}Qdr Qdr d = int(std::sqrt(Qaa(d2)));
Qdr Qdr pen = 600 - d;Qdr Qdr ox = (pen * dx) / (2 * d), oy = (pen * dy) / (2 * d);px[i] -= int(ox); py[i] -= int(oy);px[j] += int(ox); py[j] += int(oy);Qdr Qdr rvx = QeE[j].vx - QeE[i].vx, rvy = QeE[j].vy - QeE[i].vy;Qdr Qdr dot = rvx * dx + rvy * dy;
if (dot < 0) {Qdr Qdr jx = (3 * dot * dx) / (4 * d2), jy = (3 * dot * dy) / (4 * d2);dvx[i] += int(jx); dvy[i] += int(jy);dvx[j] -= int(jx); dvy[j] -= int(jy);}}}for (int i = 0; i < 4; ++i) {z[i] = {QeE[i].x + px[i], QeE[i].y + py[i], QeE[i].vx + dvx[i], QeE[i].vy + dvy[i]};
wall_body(z[i]);}}Qau Qds push_ball(Qcq& b, Qac Qcq& QgR, Qac BodyI& body) {Qdr Qdr dx = QgR.x - body.x, dy = QgR.y - body.y;Qdr Qdr d2 = dx * dx + dy * dy;if (d2 >= 202500LL) Qab;if (!d2) { dy = 1; d2 = 1; }Qdr Qdr d = int(std::sqrt(Qaa(d2)));
Qdr Qdr pen = 451 - d;b.x += int(pen * dx / d);b.y += int(pen * dy / d);Qdr Qdr dot = (QgR.vx - body.vx) * dx + (QgR.vy - body.vy) * dy;if (dot < 0) {b.vx -= int(3 * dot * dx / (2 * d2));b.vy -= int(3 * dot * dy / (2 * d2));}}Qau Qaa QaI(Qaa x) {
x = Qah(0.5 + 0.5 * x, 0.0, 1.0);Qab x * x * (3.0 - 2.0 * x);}Qam QeF {QeC k{};Qaa Qfr = -1e9, Qdu = -1e9, safe = 0.0;int Qbi = -1, at = QaF;V Qbr{};};Qam QdD {QeC QeR{};Qaa Qaw = -1e9;V run{};int Qbi = -1, delay = 0;
V QdE{};int QbU = 0;};Qam ContestOut {QeC QeR{}, net{};V run{};QaA both = Qaf;};Qam Qeb {QaD::Qhb game{};int QdF = -1, at = 0;Qaa QgS = 0.0;std::Qao<V, 4> accel{};};Qam FirstFrameSlot {
int key = -1;BodyI bodies[4]{};};Qam Engine {QaZ p[4]{};V QaC[4]{};V QfN[2]{};QaA QbD[2]{Qaf, Qaf};V QaS[4][QaF + 1]{};V QaV[4][QaF + 1]{};Qcq Qbf{};int QgZ = 0, Qbz = 1200, Qbp = 0, against = 0;
QaA QbQ = Qaf, Qfd = Qaf;Qaa QeG = 0.0, urgency = 0.0;int QaW = 0;std::Qao<FirstFrameSlot, 128> frame_cache{};Qds clear_cache() {for (Qal& s : frame_cache) s.key = -1;}Qaa Qfy(int t) Qac {Qab tab().Qdh[std::QaM(t, 0, QbI)];
}Qaa Qcl(int t) Qac {Qab tab().R_opp[std::QaM(t, 0, QbI)];}Qds Qfe() {clear_cache();Qac Qal& T = tab();for (int i = 0; i < 4; ++i) {for (int t = 0; t <= QaF; ++t) {V c = p[i].pos + p[i].vel * T.Qfb[t];
V nxt = c + QaC[i] * (0.75 * T.Qfb[t]);QaV[i][t] = {Qah(nxt.x, 300.0, W - 300.0), Qah(nxt.y, 300.0, H - 300.0)};QaS[i][t] = {Qah(c.x, 300.0, W - 300.0), Qah(c.y, 300.0, H - 300.0)};}}}Qaa gap(int i, int t, V q, int lag = 0) Qac {
int s = std::max(0, t - lag);Qaa tr = (i < 2) ? Qfy(s) : Qcl(s);Qab (q - QaS[i][t]).len() - tr - 500.0;}Qaa Qff(int i, int t, V q, QaA body_block) Qac {Qaa reach_r = body_block ? 450.0 : 500.0;Qaa d1 = (q - QaV[i][t]).len() - Qcl(std::max(0, t - 1)) - reach_r;
Qaa d0 = (q - QaS[i][t]).len() - Qcl(t) - reach_r;Qab 0.62 * d1 + 0.38 * d0;}QdC Qbt(Qac Qgn& Qaj, int i, int cd) Qac {QdC QaK{QaF + 12, QaF + 12, Qaj.QaY[Qaj.end].pos(), Qaj.QaY[Qaj.end].pos(), 1e9, Qaj.end};
for (int t = 0; t <= Qaj.end; ++t) {V q = Qaj.QaY[t].pos();Qaa d_body = (q - QaS[i][t]).len() - ((i < 2) ? Qfy(t) : Qcl(t)) - 450.0;if (QaK.t_touch > QaF && d_body <= 0.0) {QaK.t_touch = t;QaK.touch_pt = q;
}Qaa d = gap(i, t, q);if (t >= cd && d <= 0.0) {QaK.t = t;QaK.Qbr = q;QaK.gap = d;QaK.aim = t;if (QaK.t_touch > t) { QaK.t_touch = t; QaK.touch_pt = q; }Qab QaK;}if (d < QaK.gap) {QaK.Qbr = q;QaK.gap = d;QaK.aim = t;}}
Qab QaK;}Qds first_touch(Qcq& b, int Qae, V own_a) {int ix = std::QaM(int(std::Qak(own_a.x)), -40, 40);int iy = std::QaM(int(std::Qak(own_a.y)), -40, 40);int key = ((Qae & 3) << 14) | ((ix + 40) << 7) | (iy + 40);Qal& QgY = frame_cache[QbC(key * 2654435761u) & 127u];
if (QgY.key != key) {BodyI QeE[4];for (int i = 0; i < 4; ++i) {int ax = (i == Qae) ? ix : int(std::Qak(QaC[i].x));int ay = (i == Qae) ? iy : int(std::Qak(QaC[i].y));shorten_vec(ax, ay, 40);int vx = int(std::Qak(p[i].vel.x)) + ax;
int vy = int(std::Qak(p[i].vel.y)) + ay;QeE[i] = {int(std::Qak(p[i].pos.x)) + vx, int(std::Qak(p[i].pos.y)) + vy, vx, vy};}resolve_bodies(QeE, QgY.bodies);QgY.key = key;}Qcq QgR = b;for (Qac Qal& body : QgY.bodies) push_ball(b, QgR, body);
}Qds QbV(Qgn& Qaj, Qcq b, int Qae, V run) {Qaj.end = QaF;Qaj.Qco = 0;Qaj.QaY[0] = b;for (int t = 1; t <= QaF; ++t) {b.x += b.vx;b.y += b.vy;if (t == 1) first_touch(b, Qae, run);Qaj.Qco = Qbj(b);
Qaj.QaY[t] = b;if (Qaj.Qco) {Qaj.end = t;Qab;}}}V QbK(int i, QeC k) Qac {Qab Qay(Qbf.pos() + V{Qaa(k.x), Qaa(k.y)} * 4.0 - p[i].pos - p[i].vel * 3.6);}Qaa Qfg(V q, int rem) Qac {if (!Qfd) Qab 0.0;
if (rem <= 0) Qab 0.85;Qaa dx = std::max(0.0, Qaa(W) - q.x);Qaa dy = std::max(0.0, std::abs(q.y - MID) - 960.0);Qaa d2 = dx * dx + dy * dy;Qac Qal& fsq = tab().Qgl;int n = std::min(rem, int(fsq.Qes()) - 1);if (d2 <= fsq[std::max(1, n - 2)]) Qab 0.0;
if (d2 > fsq[n]) Qab 0.72;Qab 0.24;}Qaa Qdj(V q) Qac {Qaa x = Qah(q.x / Qaa(W), 0.0, 1.0);Qaa back = 1.0 - x;Qaa QgT = 1.0 - std::min(1.0, std::abs(q.y - MID) / 3600.0);Qaa exposed = (std::min(p[0].pos.x, p[1].pos.x) > 5600.0) ? 0.16 : 0.0;
Qab 0.14 * x - 0.34 - 0.31 * back * back - 0.08 * QgT * back - exposed;}Qaa QeH(V q, int QdF, int t) Qac {Qaa x = q.x / Qaa(W);Qaa y_pen = std::abs(q.y - MID) / 4000.0;Qaa Qfr = 0.28 + 0.36 * x - 0.055 * y_pen - Qfg(q, Qbz - t);
Qaa Qgo = -500.0;for (int gy : {3120, 4000, 4880}) {V g{Qaa(W + 120), Qaa(gy)};V dir = (g - q).QdV();Qaa len = (g - q).len();Qaa clear = 2500.0;for (int e = 2; e < 4; ++e) {V ec = QaV[e][std::min(t, QaF)];V rel = ec - q;
Qaa Qfw = rel.x * dir.x + rel.y * dir.y;if (Qfw < -300.0 || Qfw > len + 200.0) Qar;Qaa perp = std::abs(rel.x * dir.y - rel.y * dir.x) - 0.22 * std::max(0.0, Qfw);clear = std::min(clear, perp);}Qgo = std::max(Qgo, clear);
}if (q.x > 5200.0) Qfr += 0.22 * QaI((Qgo - 380.0) / 850.0);(Qds)QdF;Qab Qfr;}Qaa QeI(int Qae, QeC k, V run, QaA QbL = Qaf) {Qgn Qaj;Qcq b = Qbf;b.vx = k.x;b.vy = k.y;QbV(Qaj, b, Qae, run);
Qab Qdo(Qaj,Qae,QbL);}Qaa Qdo(Qac Qgn& Qaj,int Qae,QaA QbL) {if (Qaj.Qco != 1) Qab -1e9;if (Qfd && Qaj.end > Qbz) Qab -0.5;Qaa QdG = 1e9, QeJ = 1e9;
Qaa mate_min = 1e9;int QgL = Qae ^ 1;for (int t = 1; t <= Qaj.end; ++t) {V q = Qaj.QaY[t].pos();if (t <= 8) {Qaa dm = (q - QaS[QgL][t]).len() - (t == 1 ? 0.0 : 120.0);mate_min = std::min(mate_min, dm);}QaA cross = (t == Qaj.end);
if (cross && (q.x >= W + 115.0 || (q.y >= 3115.0 && q.y <= 4885.0))) Qar;Qaa cross_rad = 345.0;for (int e = 2; e < 4; ++e) {Qaa c_blend = cross
? ((q - QaV[e][t]).len() - Qcl(std::max(0, t - 1)) - cross_rad)
: Qff(e, t, q, Qaf);Qaa r_raw = (q - QaS[e][t]).len() - Qcl(t) - (cross ? cross_rad : 500.0);QdG = std::min(QdG, c_blend);QeJ = std::min(QeJ, r_raw);}}if (mate_min < 435.0) Qab -0.4;if (QbL) {
if (QeJ <= 14.0 || QdG <= 14.0) Qab -1e9;Qab 1.22 + 0.00025 * std::min(QeJ, 600.0) - 0.0045 * Qaj.end;}Qaa eff = 0.65 * QdG + 0.35 * QeJ;QaA empty_our_net = std::min(p[0].pos.x, p[1].pos.x) > 5800.0;if (empty_our_net && eff < -15.0) eff -= 140.0;
Qaa p_goal = QaI((eff + 55.0) / 235.0);if (QeJ > 12.0 && QdG > 8.0) p_goal = std::max(p_goal, 0.965 + 0.03 * QaI(QeJ / 180.0));V stop_pt = Qaj.QaY[std::min(Qaj.end, 6)].pos();Qaa val = p_goal * (1.16 - 0.0042 * Qaj.end) + (1.0 - p_goal) * Qdj(stop_pt);
Qab val;}QdD shooting_options(int Qae) {QdD QaK;V default_run = QfU(V{Qaa(W - Qbf.x), Qaa(MID - Qbf.y)});Qal Qec = [&](QeC k, QaA strict_only = Qaf) {if (!k.x && !k.y) Qab;V r = QbK(Qae, k);Qaa v = QeI(Qae, k, r, strict_only);
if (v > QaK.Qaw) QaK = {k, v, r};};int y_step = QbQ ? 26 : 68;for (int y = 3016; y <= 4984; y += y_step) {for (int spd : {800, 765, 712, 644}) {if (QbQ && spd < 765) Qar;Qec(Qai({Qaa(W + 65 - Qbf.x), Qaa(y - Qbf.y)}, spd));
if (spd >= 712) {Qec(Qai({Qaa(W + 65 - Qbf.x), 150.0 - Qbf.y - (y - 150.0) / 0.8}, spd));Qec(Qai({Qaa(W + 65 - Qbf.x), 7850.0 - Qbf.y + (7850.0 - y) / 0.8}, spd));}}}if (Qbf.x > 6600) {for (Qaa post_y : {3000.0, 5000.0}) {
Qaa base_ang = std::Qgh(post_y - Qbf.y, Qaa(W - Qbf.x)) * 180.0 / PI;for (int da = -8; da <= 8; ++da) {Qaa rad = (base_ang + da * 1.0) * PI / 180.0;Qec(Qai({std::cos(rad), std::sin(rad)}, 800), QaU);}}for (Qaa cy : {600.0, 7400.0}) {
Qaa c_ang = std::Qgh(cy - Qbf.y, Qaa(11400 - Qbf.x)) * 180.0 / PI;for (int da = -7; da <= 7; ++da) {Qaa rad = (c_ang + da * 2.0) * PI / 180.0;Qec(Qai({std::cos(rad), std::sin(rad)}, 800), QaU);}}}if (QaK.Qaw > 0.35 && (QaK.QeR.x || QaK.QeR.y)) {
Qaa ang0 = std::Qgh(Qaa(QaK.QeR.y), Qaa(QaK.QeR.x));int mag0 = std::QaM(int(std::Qak(std::Qax(QaK.QeR.x, QaK.QeR.y))), 620, 800);Qaa step_rad = (QbQ ? 0.25 : 0.40) * PI / 180.0;for (int d = -5; d <= 5; ++d) {
if (d == 0) Qar;Qaa a = ang0 + d * step_rad;Qec(Qai({std::cos(a), std::sin(a)}, mag0));}}(Qds)default_run;Qab QaK;}QdD run_out_clock(int Qae) {QdD QaK;if (Qbp <= against || Qbz > 36) Qab QaK;
Qac Qal& T = tab();for (int a = 0; a < 360; a += 6) {QeC k = T.polar[800][a];Qgn Qaj;Qcq b = Qbf; b.vx = k.x; b.vy = k.y;QbV(Qaj, b, Qae, QbK(Qae, k));if (Qaj.Qco == -1) Qar;if (Qaj.Qco == 1 && Qaj.end <= Qbz) {
Qaa v = QeI(Qae, k, QbK(Qae, k));if (v > 1.05 && v + 0.4 > QaK.Qaw) QaK = {k, v + 0.4, QbK(Qae, k)};Qar;}int opp_t = QaF + 5;for (int e = 2; e < 4; ++e) opp_t = std::min(opp_t, Qbt(Qaj, e, p[e].cd).t);
V q = Qaj.QaY[std::min(opp_t, Qaj.end)].pos();int Qgp = Qbz - opp_t;if (Qgp <= 1 || (Qgp < 28 && Qfg(V{W - q.x, q.y}, Qgp) > 0.65)) {Qaa v = 1.45 + 0.00002 * q.x + 0.01 * std::min(opp_t, 40);if (v > QaK.Qaw) QaK = {k, v, QbK(Qae, k)};
}}Qab QaK;}int QbM(Qac Qgn& Qaj,int player,int QfV) Qac {Qac Qal& T=tab();Qac Qal& QaP=player<2?T.Qdh:T.R_opp;for(int t=QfV;t<=Qaj.end;++t){V QeD=Qaj.QaY[t].pos()-QaS[player][t];Qaa r=QaP[t]+500.;
if(QeD.sq()<=r*r)Qab t;}Qab QaF+12;}Qaa Qfz(QeC k, int Qae, QeF& off) {off.k = k;off.Qdu = -1e9;off.Qbi = -1;off.safe = 0.0;V run = QbK(Qae, k);Qgn Qaj;Qcq b = Qbf; b.vx = k.x; b.vy = k.y;QbV(Qaj, b, Qae, run);
if (Qaj.Qco == 1) {off.Qdu = Qdo(Qaj,Qae,Qaf);off.Qfr = off.Qdu;Qab off.Qfr;}int QeK=Qae^1;int t0=QbM(Qaj,Qae,6);int t1=QbM(Qaj,QeK,std::max(1,p[QeK].cd));int QgU=t0<t1?Qae:QeK;
QdC us{};us.t=std::min(t0,t1);if(us.t<=Qaj.end){us.Qbr=Qaj.QaY[us.t].pos();if(t0==t1 && gap(Qae,t0,us.Qbr)<gap(QeK,t1,us.Qbr))QgU=Qae;}Qbd{Qal a=Qbt(Qaj,Qae,6);Qal b1=Qbt(Qaj,QeK,std::max(1,p[QeK].cd));
QgU=a.gap<b1.gap?Qae:QeK;us=QgU==Qae?a:b1;}int e0=QbM(Qaj,2,std::max(1,p[2].cd));int e1=QbM(Qaj,3,std::max(1,p[3].cd));int them_t = std::min(e0, e1);if (Qaj.Qco == -1) {if (us.t < Qaj.end - 1 && us.t + 2 < them_t) {
off.Qfr = Qdj(us.Qbr) - 0.35;} Qbd {off.Qfr = -1.85;}Qab off.Qfr;}int QgL = Qae ^ 1;Qaa body_pen = 0.0;if (p[QgL].cd > 1) {for (int t = 1; t <= std::min(3, Qaj.end); ++t) {Qaa dm = (Qaj.QaY[t].pos() - QaS[QgL][t]).len();
if (dm < 465.0) body_pen += 0.28 * (465.0 - dm) / 465.0;}}if (us.t > QaF && them_t > QaF) {V end_q = Qaj.QaY[Qaj.end].pos();off.Qfr = 0.45 * QeH(end_q, QgU, Qaj.end) - body_pen;Qab off.Qfr;}Qaa QbX = Qaa(std::min(them_t, QaF + 4) - std::min(us.t, QaF + 4));
if (us.t <= Qaj.end) {Qaa eg = std::min(Qff(2, us.t, us.Qbr, Qaf), Qff(3, us.t, us.Qbr, Qaf));QbX = 0.65 * QbX + 0.35 * Qah(eg / 190.0, -6.0, 8.0);}Qaa p_safe = QaI((QbX - 0.75) / 3.4);off.safe = p_safe;
if (us.t <= QaF && p_safe > 0.25) {off.Qbi = QgU;off.at = us.t;off.Qbr = us.Qbr;}V lose_q = Qaj.QaY[std::min(them_t, Qaj.end)].pos();Qaa v_own = QeH(us.Qbr, QgU, std::min(us.t, QaF));if (QbQ) {if (us.Qbr.x < 5200.0) v_own -= 0.14;
Qbd if (us.Qbr.x > 6600.0 && p_safe > 0.58) v_own += 0.08;}Qaa val = p_safe * v_own + (1.0 - p_safe) * Qdj(lose_q)
- 0.0038 * std::min(us.t, them_t) + 0.008 * Qah(QbX, -8.0, 8.0) - body_pen;off.Qfr = val;Qab val;}QaD::Qhb snapshot() Qac {QaD::Qhb g{};g.t = QgZ;g.last_kick_t = QgZ;g.Qbp[0] = Qbp;g.Qbp[1] = against;g.bx = Qbf.x; g.by = Qbf.y; g.bvx = Qbf.vx; g.bvy = Qbf.vy;
for (int i = 0; i < 4; ++i) {g.px[i] = std::Qcs(p[i].pos.x);g.py[i] = std::Qcs(p[i].pos.y);g.pvx[i] = std::Qcs(p[i].vel.x);g.pvy[i] = std::Qcs(p[i].vel.y);g.cd[i] = p[i].cd;}Qab g;}Qat QaZ QaH(Qac QaD::Qhb& g, int i) {
Qab {{Qaa(g.px[i]), Qaa(g.py[i])}, {Qaa(g.pvx[i]), Qaa(g.pvy[i])}, int(g.cd[i])};}int Qfh(QaD::Qhb& g, Qac QaD::Qgq act[4]) {++QaW;int s0 = int(g.Qbp[0]), s1 = int(g.Qbp[1]);QaD::Qgq sim_act[4];
for (int i = 0; i < 4; ++i) sim_act[i] = act[i];g.QfJ(sim_act);if (g.Qbp[0] > s0) Qab 0;if (g.Qbp[1] > s1) Qab 1;Qab -1;}Qds install(Qac QaD::Qhb& g, Qac std::Qao<V, 4>& acc) {Qbf = {int(g.bx), int(g.by), int(g.bvx), int(g.bvy)};
for (int i = 0; i < 4; ++i) {p[i] = QaH(g, i);QaC[i] = acc[i];}Qfe();}Qaa QdH(Qac QaD::Qhb& g, int who) Qac {Qac Qal& T = tab();QaZ pl[4];for (int i = 0; i < 4; ++i) pl[i] = QaH(g, i);
Qcq b0{int(g.bx), int(g.by), int(g.bvx), int(g.bvy)};if (b0.x < 3400) Qab 0.0;Qaa QaK = 0.0;Qal aim = [&](Qaa ty) {QeC k = Qai({Qaa(W + 65 - b0.x), ty - Qaa(b0.y)}, 800);Qcq s = b0; s.vx = k.x; s.vy = k.y;Qaa min_c = 1e9;
for (int t = 1; t <= 32; ++t) {int Qco = QbZ(s);V q = s.pos();QaA can_block = (Qco != 1) || (q.x < W + 115.0 && (q.y < 3115.0 || q.y > 4885.0));if (can_block) {Qaa r_blk = (Qco == 1) ? 345.0 : 500.0;for (int e = 2; e < 4; ++e) {
V ec = pl[e].pos + pl[e].vel * T.Qfb[t];ec.x = Qah(ec.x, 300.0, W - 300.0);ec.y = Qah(ec.y, 300.0, H - 300.0);Qaa c = (q - ec).len() - T.R_opp[t] - r_blk;min_c = std::min(min_c, c);}}if (Qco != 0) {if (Qco == 1) {Qaa pg = QaI((min_c + 45.0) / 225.0);
QaK = std::max(QaK, pg * (1.14 - 0.004 * t));}Qab;}}};for (int y = 3060; y <= 4940; y += 188) {aim(Qaa(y));aim(150.0 - (y - 150.0) / 0.8);aim(7850.0 + (7850.0 - y) / 0.8);}(Qds)who;Qab QaK;}Qaa QdI(Qac QeF& off, int Qae, Qac QaD::Qhb& Qct,
Qeb* QdJ = nullptr, QaA Qdp = Qaf) {if (QdJ) QdJ->QdF = -1;if (off.Qbi < 0) Qab off.Qfr;Qac Qal& T = tab();QaD::Qhb g = Qct;int Qbn = std::min(28, off.at + 4);int recv = off.Qbi;
V run0 = QbK(Qae, off.k);for (int QfJ = 0; QfJ < Qbn; ++QfJ) {QaD::Qgq act[4]{};V bpos{Qaa(g.bx), Qaa(g.by)};int opp_chaser = 2;{QaZ z2 = QaH(g, 2), z3 = QaH(g, 3);Qaa d2 = (z2.pos + z2.vel * 3.5 - off.Qbr).sq();
Qaa d3 = (z3.pos + z3.vel * 3.5 - off.Qbr).sq();opp_chaser = (d2 <= d3) ? 2 : 3;}std::Qao<V, 4> applied{};for (int i = 0; i < 4; ++i) {QaZ z = QaH(g, i);V a{};if (QfJ == 0 && i == Qae) {a = run0;act[i].kx = off.k.x;act[i].ky = off.k.y;
} Qbd if (i == recv) {int rem_t = std::max(1, off.at - QfJ);a = Qan(z, (QfJ <= off.at) ? off.Qbr : bpos + V{Qaa(g.bvx), Qaa(g.bvy)}, rem_t);} Qbd if (i < 2) {Qaa gx = Qah(0.24 * bpos.x + 250.0, 480.0, 4200.0);Qaa gy = Qah(MID + (bpos.y - MID) * gx / std::max(900.0, bpos.x), 2400.0, 5600.0);
a = QaL(z, {gx, gy});} Qbd if (QfJ == 0 && !Qdp) {a = QaC[i];} Qbd if (i == opp_chaser) {int rem_t = std::max(1, off.at - QfJ);a = Qan(z, (QfJ <= off.at) ? off.Qbr : bpos + V{Qaa(g.bvx), Qaa(g.bvy)}, rem_t);
} Qbd {Qaa Qdn = W - bpos.x;Qaa Qbq = Qdp ? Qah(0.11 * Qdn + 140.0, 360.0, 1250.0)
: Qah(0.17 * Qdn + 180.0, 440.0, 2100.0);V home{W - Qbq, Qah(MID + (bpos.y - MID) * Qbq / std::max(900.0, Qdn), 2600.0, 5400.0)};a = Qay((home - z.pos) * 0.16 - z.vel * 0.92);}applied[i] = a;act[i].ax = int(std::Qak(i < 2 ? a.x : -a.x));
act[i].ay = int(std::Qak(a.y));}int Qco = Qfh(g, act);if (Qco >= 0) Qab (Qco == 0) ? (1.14 - 0.004 * (QfJ + 1)) : -1.25;V q{Qaa(g.bx), Qaa(g.by)};int Qca = -1, QbG = -1;Qaa opp_near = 1e9;for (int i = 0; i < 4; ++i) {
QaZ z = QaH(g, i);Qaa d = (z.pos - q).len();if (i >= 2) opp_near = std::min(opp_near, d);if (z.cd == 0 && d <= 500.0) {if (i < 2 && Qca < 0) Qca = i;if (i >= 2 && QbG < 0) QbG = i;}}if (Qca >= 0 || QbG >= 0) {
if (Qca >= 0 && QbG < 0) {Qaa fv = QdH(g, Qca);Qaa pos_v = 0.34 + 0.34 * (q.x / Qaa(W)) - 0.045 * std::abs(q.y - MID) / 4000.0
+ 0.08 * Qah((opp_near - 500.0) / 900.0, 0.0, 1.0)
- Qfg(q, Qbz - (QfJ + 1));if (QdJ) {QdJ->game = g;QdJ->QdF = Qca;QdJ->at = QfJ + 1;QdJ->QgS = fv;QdJ->accel = applied;}Qab std::max(pos_v, 0.98 * fv) - 0.0035 * (QfJ + 1);}if (Qca >= 0 && QbG >= 0) {
Qab 0.5 * QeH(q, Qca, QfJ + 1) + 0.5 * Qdj(q);}Qab Qdj(q);}}(Qds)T;Qab off.Qfr - 0.08;}Qaa following_play(Qac Qeb& rec) {int QdF = rec.QdF;Qaa QaK = rec.QgS * 1.05 - 0.04;if (QaK > 0.98) Qab QaK;
Qac Qal& T = tab();QeF Qgr[112];int Qcw = 0;Qal sample = [&](QeC k) {if (Qcw >= 112 || (!k.x && !k.y)) Qab;QeF& o = Qgr[Qcw++];o.k = k;o.Qfr = Qfz(k, QdF, o);QaK = std::max(QaK, o.Qdu);};int stride = (QaW > 360) ? 30 : 20;
for (int QeY : {205, 350, 535, 800}) {for (int a = 0; a < 360; a += stride) sample(T.polar[QeY][a]);}QaZ QgL = p[QdF ^ 1];for (int n : {6, 12, 18}) {V d = QgL.pos + QgL.vel * T.Qfb[n] - Qbf.pos();sample(Qai(d, int(Qah(d.len() / (0.93 * n), 110.0, 800.0))));
}std::sort(Qgr, Qgr + Qcw, [](Qac QeF& a, Qac QeF& b) { Qab a.Qfr > b.Qfr; });int lim = (QaW > 460) ? 0 : ((QaW > 320) ? 1 : 2);V tested[2]{};int nt = 0;for (int j = 0; j < Qcw && nt < lim; ++j) {
Qac QeF& o = Qgr[j];if (o.Qbi < 0 || o.safe < 0.36) Qar;QaA dup = Qaf;for (int u = 0; u < nt; ++u) if ((tested[u] - o.Qbr).sq() < 950.0 * 950.0) dup = QaU;if (dup) Qar;tested[nt++] = o.Qbr;QaK = std::max(QaK, 0.30 * o.Qfr + 0.70 * QdI(o, QdF, rec.game));
}Qab (Qcw > 0) ? std::max(QaK, 0.78 * Qgr[0].Qfr - 0.03) : QaK;}Qds consider_carries(int who, Qac QaD::Qhb& Qct, QdD& QgV) {if (QgV.Qaw > 1.01 || QbQ) Qab;for (int i = 2; i < 4; ++i) {if (p[i].cd == 0 && (p[i].pos - Qbf.pos()).sq() <= 290000.0) Qab;
}Qac Qal& T = tab();V best_run{};Qaa QaK = QgV.Qaw;Qat Qad int angles[10] = {0, 30, 60, 95, 140, 180, 220, 265, 300, 330};for (int mode = 0; mode < 11; ++mode) {if (QaW > 520) QgM;QaD::Qhb g = Qct;V QeT{};
Qaa QcL = 1e6;for (int n = 1; n <= 6; ++n) {if (Qfd && n >= Qbz) QgM;V q{Qaa(g.bx), Qaa(g.by)}, bv{Qaa(g.bvx), Qaa(g.bvy)};QaZ QdK = QaH(g, who);V Qez = (mode < 10) ? T.Qcz[angles[mode]]
: Qay(q + bv * 2.6 - QdK.pos - QdK.vel * 2.6);if (n == 1) QeT = Qez;QaD::Qgq act[4]{};act[who].ax = int(std::Qak(Qez.x));act[who].ay = int(std::Qak(Qez.y));int QbP = ((QaH(g, 2).pos - q).sq() <= (QaH(g, 3).pos - q).sq()) ? 2 : 3;
for (int i = 0; i < 4; ++i) {if (i == who) Qar;QaZ z = QaH(g, i);V a{};if (n == 1) a = QaC[i];Qbd if (i == QbP) a = Qay(q + bv * 3.4 - z.pos - z.vel * 3.7);Qbd {Qaa Qdn = (i < 2) ? q.x : (W - q.x);Qaa Qbq = Qah(160.0 + 0.16 * Qdn, 420.0, 1950.0);
V home{(i < 2) ? Qbq : (W - Qbq), MID + (q.y - MID) * Qbq / std::max(950.0, Qdn)};a = Qay((home - z.pos) * 0.15 - z.vel * 0.92);}act[i].ax = int(std::Qak(i < 2 ? a.x : -a.x));act[i].ay = int(std::Qak(a.y));}int Qco = Qfh(g, act);
if (Qco >= 0) {if (Qco == 0 && QcL > 90.0 && 1.08 - 0.005 * n > QaK) {QaK = 1.08 - 0.005 * n;best_run = QeT;}QgM;}q = {Qaa(g.bx), Qaa(g.by)};QaA challenged = Qaf;for (int i = 2; i < 4; ++i) {QaZ z = QaH(g, i);
if (z.cd == 0 && (z.pos - q).sq() <= 250000.0) challenged = QaU;QcL = std::min(QcL, Qff(i, n, q, Qaf));}if (challenged || QcL < -360.0) QgM;QdK = QaH(g, who);if ((q - QdK.pos).sq() > 250000.0) Qar;
Qaa s = QdH(g, who);Qaa fld = 0.38 + (q.x - 6000.0) * 0.000042 - Qfg(q, Qbz - n);Qaa safety = QaI((QcL + 135.0) / 500.0);Qaa v = safety * std::max(fld, 0.97 * s - 0.03) + (1.0 - safety) * Qdj(q) - 0.012 * n - 0.04;
if (v > QaK) {QaK = v;best_run = QeT;}}}if (QaK > QgV.Qaw) QgV = {{0, 0}, QaK, best_run};}QdD select_kick(int Qae) {QaW = 0;Qac Qal& T = tab();QdD QfA;if (Qbf.vx != 0 || Qbf.vy != 0) {Qgn fl;fl.Qdi(Qbf);
if (fl.Qco == 1 && (!Qfd || fl.end <= Qbz)) {for (int ang = 0; ang < 360; ang += 45) {V a = T.Qcz[ang];Qaa v = QeI(Qae, {Qbf.vx, Qbf.vy}, a) + 0.005;if (v > QfA.Qaw) QfA = {{0, 0}, v, a};}if (QfA.Qaw > 1.09) Qab QfA;
}}QdD clr = run_out_clock(Qae);if (clr.Qaw > 1.40) Qab clr;QdD direct = shooting_options(Qae);if (direct.Qaw > 1.075) Qab direct;QeF Qgs[640];int Qes = 0;QdD QgV = direct;Qal Qfi = [&](QeC k) {if (Qes >= 640 || (!k.x && !k.y)) Qab;
QeF& o = Qgs[Qes++];o.k = k;o.Qfr = Qfz(k, Qae, o);if (o.Qdu > QgV.Qaw) QgV = {k, o.Qdu, QbK(Qae, k)};};for (int a = 0; a < 360; a += 3) Qfi(T.polar[800][a]);for (int spd : {665, 535, 435, 350, 275, 205, 135}) {
for (int a = 0; a < 360; a += 10) Qfi(T.polar[spd][a]);}for (int r = 0; r < 2; ++r) {V gdir = (V{Qaa(W), Qaa(MID)} - p[r].pos).QdV();V perp{-gdir.y, gdir.x};int near_e = ((p[r].pos - p[2].pos).sq() <= (p[r].pos - p[3].pos).sq()) ? 2 : 3;
V away = (p[r].pos - p[near_e].pos).QdV();V dirs[5] = {gdir, (gdir + perp * 0.85).QdV(), (gdir - perp * 0.85).QdV(),
p[r].vel.QdV(), (gdir + away * 1.15).QdV()};for (int n : {6, 9, 13, 18, 23}) {Qaa Qgt = (1.0 - std::pow(0.97, n)) / 0.03;for (V d : dirs) {V q = p[r].pos + p[r].vel * T.Qfb[n] + d * (0.80 * Qfy(n) + 320.0);q.x = Qah(q.x, 260.0, 11740.0);
q.y = Qah(q.y, 260.0, 7740.0);for (int Qhc = 0; Qhc <= int(n >= 13); ++Qhc) {Qaa QgK = (Qbf.y + q.y < H) ? 150.0 : 7850.0;Qaa ty = Qhc ? (QgK + (QgK - q.y) / 0.8) : q.y;V QeD{q.x - Qbf.x, ty - Qbf.y};if (QeD.len() > Qgt * 850.0) Qar;
V v = QeD * (1.0 / Qgt) + QeD.QdV() * (0.31 * n);Qfi(Qcr(int(std::Qak(v.x)), int(std::Qak(v.y))));}}if (QbD[r]) {V q = QfN[r];for (int Qhc = 0; Qhc <= 1; ++Qhc) {Qaa QgK = (Qbf.y + q.y < H) ? 150.0 : 7850.0;
Qaa ty = Qhc ? (QgK + (QgK - q.y) / 0.8) : q.y;V QeD{q.x - Qbf.x, ty - Qbf.y};if (QeD.len() <= Qgt * 830.0) {V v = QeD * (1.0 / Qgt) + QeD.QdV() * (0.31 * n);Qfi(Qcr(int(std::Qak(v.x)), int(std::Qak(v.y))));
}}}}}if (QgV.Qaw > 1.065) Qab QgV;std::sort(Qgs, Qgs + Qes, [](Qac QeF& a, Qac QeF& b) { Qab a.Qfr > b.Qfr; });Qad int Qdy = 12;QeF plans[Qdy];Qeb leaves[Qdy];Qaa QeL[Qdy]{};int used = 0;
QaD::Qhb Qct = snapshot();for (int j = 0; j < Qes && used < Qdy; ++j) {Qac QeF& o = Qgs[j];if (o.Qbi < 0 || o.safe < 0.32) Qar;QaA dup = Qaf;for (int u = 0; u < used; ++u) {if (plans[u].Qbi == o.Qbi && (plans[u].Qbr - o.Qbr).sq() < 760.0 * 760.0 &&
std::abs(plans[u].at - o.at) < 6) {dup = QaU;QgM;}}if (dup) Qar;plans[used] = o;QeL[used] = 0.24 * o.Qfr + 0.76 * QdI(o, Qae, Qct, &leaves[used], Qaf);++used;}std::Qao<V, 4> orig_acc;for (int i = 0; i < 4; ++i) orig_acc[i] = QaC[i];
QaA was_ko = QbQ;int Qfv[Qdy];for (int j = 0; j < used; ++j) Qfv[j] = j;std::sort(Qfv, Qfv + used, [&](int a, int b) { Qab QeL[a] > QeL[b]; });Qeb alt_rec[Qdy];Qaa Qed[Qdy]{}, robust[Qdy]{};int Qgu = std::min(used, 6);
for (int rank = 0; rank < Qgu; ++rank) {int j = Qfv[rank];Qed[j] = 0.24 * plans[j].Qfr + 0.76 * QdI(plans[j], Qae, Qct, &alt_rec[j], QaU);robust[j] = 0.67 * QeL[j] + 0.33 * Qed[j] - 0.075 * std::abs(QeL[j] - Qed[j]);
}std::sort(Qfv, Qfv + Qgu, [&](int a, int b) { Qab robust[a] > robust[b]; });for (int rank = 0; rank < std::min(Qgu, 4); ++rank) {int j = Qfv[rank];Qac QeF& o = plans[j];Qac Qeb& rec = leaves[j];Qal eval_branch = [&](Qac Qeb& st, Qaa v) {
if (st.QdF < 0 || QaW > 480) Qab v;QbQ = Qaf;install(st.game, st.accel);Qaa after = following_play(st);Qaa prob = 0.32 + 0.68 * o.safe;Qaa longer = prob * (0.05 + 0.91 * after) + (1.0 - prob) * Qdj(Qbf.pos()) - 0.0035 * st.at;
v = 0.35 * v + 0.65 * longer;Qaa retain = 0.32 + 0.32 * o.safe + 0.006 * std::min(st.at, 25) + 0.000006 * Qbf.x;if (Qbf.x < 2300) retain -= 0.13;Qab (1.0 - 0.58 * QeG) * v + 0.58 * QeG * retain;};Qaa prim = eval_branch(rec, QeL[j]);
Qaa alt = Qed[j];if (alt_rec[j].QdF >= 0 && rank < 2) alt = eval_branch(alt_rec[j], alt);Qbd if (rec.QdF >= 0 && alt_rec[j].QdF == rec.QdF) alt += 0.70 * (prim - QeL[j]);Qaa v = 0.68 * prim + 0.32 * alt - 0.065 * std::abs(prim - alt);
if (v > QgV.Qaw) {int rcv = (rec.QdF >= 0) ? rec.QdF : o.Qbi;int at = (rec.QdF >= 0) ? rec.at : o.at;QgV = {o.k, v, {}, rcv, at};if (rcv == (Qae ^ 1) && o.Qbi == rcv) {QgV.QdE = o.Qbr;QgV.QbU = o.at;
}}}QbQ = was_ko;install(Qct, orig_acc);QgV.run = QbK(Qae, QgV.QeR);if (QgV.Qaw < -1.0 && Qes > 0) {QgV = {Qgs[0].k, Qgs[0].Qfr, QbK(Qae, Qgs[0].k)};}consider_carries(Qae, Qct, QgV);Qab (QfA.Qaw > QgV.Qaw) ? QfA : QgV;
}ContestOut contest(int who, int QfW) {Qac Qal& T = tab();Qam Hyp { QeC k; Qaa w; };Hyp Qgg[8]{};int nh = 0;Qal add_h = [&](QeC k, Qaa w) {for (int n = 0; n < nh; ++n) {int dx = Qgg[n].k.x - k.x, dy = Qgg[n].k.y - k.y;
if (dx * dx + dy * dy < 140 * 140) { Qgg[n].w += w; Qab; }}if (nh < 8) Qgg[nh++] = {k, w};};add_h(Qai(V{0.0, Qaa(MID)} - Qbf.pos(), 800), 2.4);add_h(Qai(V{0.0, 3150.0} - Qbf.pos(), 800), 1.3);add_h(Qai(V{0.0, 4850.0} - Qbf.pos(), 800), 1.3);
add_h({-800, 0}, 1.5);add_h({-580, -545}, 0.7);add_h({-580, 545}, 0.7);int Qee = QfW ^ 1;add_h(Qai(p[Qee].pos - Qbf.pos(), 650), 0.9);add_h({0, 0}, 0.55);QaA both_us = (p[who ^ 1].cd == 0 && (p[who ^ 1].pos - Qbf.pos()).sq() <= 250000.0);
int us_cnt = both_us ? 2 : 1;QaA both_opp = (p[Qee].cd == 0 && (p[Qee].pos - Qbf.pos()).sq() <= 250000.0);int opp_cnt = both_opp ? 2 : 1;int saved_cd_mate = p[who ^ 1].cd;int saved_cd_opp = p[QfW].cd;int saved_cd_opp2 = p[Qee].cd;
if (both_us) p[who ^ 1].cd = 6;Qaa QaK = -1e9;ContestOut res{};Qal eval_own = [&](QeC own) {Qaa avg = 0.0, tot = 0.0, Qep = 2.0;QeC likely{};for (int n = 0; n < nh; ++n) {QeC e = Qgg[n].k;QaA fires = (e.x != 0 || e.y != 0);p[QfW].cd = fires ? 6 : 0;
if (both_opp) p[Qee].cd = fires ? 6 : 0;QeC net = Qcr(us_cnt * own.x + opp_cnt * e.x, us_cnt * own.y + opp_cnt * e.y);if (n == 0) likely = net;QeF o;Qaa v = Qfz(net, who, o) + 0.09 * (Qaa(net.x) / 800.0);if (Qbf.vx == 0 && Qbf.vy == 0 && std::abs(net.y) > 160 && net.x > 80) v += 0.04;
Qep = std::min(Qep, v);avg += Qgg[n].w * v;tot += Qgg[n].w;}Qaa caution = 0.24 + 0.22 * Qah((6500.0 - Qbf.x) / 6500.0, 0.0, 1.0);Qaa sc = (1.0 - caution) * (avg / tot) + caution * Qep;if (sc > QaK) {QaK = sc;res = {own, likely, QbK(who, likely), both_us};
}};for (int pwr : {435, 650, 800}) {for (int ang = 0; ang < 360; ang += 12) eval_own(T.polar[pwr][ang]);}for (int n = 0; n < std::min(nh, 4); ++n) {QeC e = Qgg[n].k;for (int y : {3120, 4000, 4880}) {QeC want = Qai({Qaa(W + 140 - Qbf.x), Qaa(y - Qbf.y)}, 800);
eval_own(Qcr((want.x - opp_cnt * e.x) / us_cnt, (want.y - opp_cnt * e.y) / us_cnt));}}p[who ^ 1].cd = saved_cd_mate;p[QfW].cd = saved_cd_opp;p[Qee].cd = saved_cd_opp2;Qab res;}};}Qam TeamBrain {QaZ prev_p[4]{};V QfB[4]{};
QaA has_prev = Qaf;int last_tick = -999;int QdL = 0;int Qaq = -1;int Qba = -1;V Qgv{};Qbs::Engine rel{};QaA QcN(Qac QaZ pl[4], Qcq Qbf, V Qce[2]) Qac {Qac Qal& T = tab();
Qam QfO {std::Qao<V, 26> pts{};int len = 0;};std::Qao<QfO, 24> rays{};int nr = 0;Qal add_ray = [&](QeC k) {if (nr >= 24) Qab;Qcq s = Qbf; s.vx = k.x; s.vy = k.y;QfO th{};for (int t = 1; t <= 25; ++t) {int g = QbZ(s);
th.pts[t - 1] = s.pos();if (g != 0) {if (g == -1) { th.len = t; rays[nr++] = th; }Qab;}}};Qat Qad int post_ys[15] = {3008, 3035, 3075, 3130, 3220, 3420, 3700, 4000,
4300, 4580, 4780, 4870, 4925, 4965, 4992};for (int y : post_ys) add_ray(Qai({-Qaa(Qbf.x) - 50.0, Qaa(y - Qbf.y)}, 800));for (int y : {3150, 3600, 4000, 4400, 4850}) {add_ray(Qai({-Qaa(Qbf.x) - 50.0, 150.0 - Qbf.y - (y - 150.0) / 0.8}, 800));
add_ray(Qai({-Qaa(Qbf.x) - 50.0, 7850.0 - Qbf.y + (7850.0 - y) / 0.8}, 800));}if (nr == 0) Qab Qaf;Qaa base_ang0 = std::Qgh(Qaa(Qbf.y) - pl[0].pos.y, Qaa(Qbf.x) - pl[0].pos.x);std::Qao<V, 11> cand0{};for (int i = 0; i < 11; ++i) {
Qaa a = base_ang0 + (i - 5) * 0.24;cand0[i] = Qay({40.0 * std::cos(a), 40.0 * std::sin(a)});}std::Qao<V, 37> cand1{};cand1[0] = {0.0, 0.0};for (int i = 0; i < 36; ++i) cand1[i + 1] = T.Qcz[i * 10];Qaa QfC = -1e18, best_sum = -1e18;
V best0 = cand0[5], best1 = cand1[0];for (V a0 : cand0) {std::Qao<Qaa, 24> clear0{};for (int r = 0; r < nr; ++r) {Qaa best_c = -1e9;int QeM = std::max(1, rays[r].len - 1);for (int t = 1; t <= QeM; ++t) {V c0 = pl[0].pos + a0 * T.Qfb[t];
Qaa rad = T.Qdh[t - 1] + 494.0;best_c = std::max(best_c, rad - (rays[r].pts[t - 1] - c0).len());}clear0[r] = best_c;}for (V a1 : cand1) {Qaa Qep = 1e9, sum = 0.0;for (int r = 0; r < nr; ++r) {Qaa c = clear0[r];int QeM = std::max(1, rays[r].len - 1);
for (int t = 1; t <= QeM; ++t) {V c1 = pl[1].pos + a1 * T.Qfb[t];Qaa rad = T.Qdh[t - 1] + 494.0;c = std::max(c, rad - (rays[r].pts[t - 1] - c1).len());}Qep = std::min(Qep, c);sum += std::min(c, 210.0);}if (Qep > QfC + 0.5 || (std::abs(Qep - QfC) <= 0.5 && sum > best_sum)) {
QfC = Qep;best_sum = sum;best0 = a0;best1 = a1;}}}Qce[0] = best0;Qce[1] = best1;Qab QaU;}QaA Qcu(Qac QaZ& gk, Qac Qgn& Qaj, V& Qce, int& QcR) Qac {Qac Qal& T = tab();std::Qao<V, QbI + 1> QgO{};
Qeo(gk, std::min(Qaj.end, QbI), QgO);int QeN = Qaj.end - 1;for (int k = std::max(1, gk.cd); k <= QeN; ++k) {V b = Qaj.QaY[k].pos();if ((b - QgO[k]).len() <= T.Qdh[k] + 485.0) {V aim{std::max(280.0, b.x - 80.0), b.y};
if ((aim - QgO[k]).len() > T.Qdh[k] + 485.0) aim = b;Qce = Qan(gk, aim, k);QcR = k;Qab QaU;}}for (int k = std::max(1, gk.cd); k <= QeN; ++k) {V b = Qaj.QaY[k].pos();if ((b - QgO[k]).len() <= T.Qdh[k] + 499.0) {
Qce = Qan(gk, b, k);QcR = k;Qab QaU;}}for (int k = 1; k <= QeN; ++k) {V b = Qaj.QaY[k].pos();if (b.x < 120.0) Qar;V aim{std::max(300.0, b.x - 85.0), b.y};if ((aim - QgO[k]).len() <= T.Qdh[k] + 355.0) {
Qce = Qan(gk, aim, k);QcR = k;Qab QaU;}if ((b - QgO[k]).len() <= T.Qdh[k] + 440.0) {Qce = Qan(gk, b, k);QcR = k;Qab QaU;}}if (Qaj.end >= 1) {V bc = Qaj.QaY[Qaj.end].pos();if (bc.x > -110.0 && (bc.y < 3115.0 || bc.y > 4885.0)) {
V post_aim{305.0, (bc.y < MID) ? 3130.0 : 4870.0};if ((post_aim - QgO[Qaj.end]).len() <= T.Qdh[Qaj.end] + 150.0) {Qce = Qan(gk, post_aim, Qaj.end);QcR = Qaj.end;Qab QaU;}}}Qaa best_def = 1e18;int best_k = std::max(1, QeN);
for (int k = 1; k <= QeN; ++k) {V b = Qaj.QaY[k].pos();if (b.x > QgO[k].x + 70.0 && k < QeN) Qar;Qaa deficit = (b - QgO[k]).len() - (T.Qdh[k] + 498.0);if (deficit < best_def) {best_def = deficit;best_k = k;}}V b_goal = (QeN >= 1) ? Qaj.QaY[best_k].pos() : Qaj.QaY[Qaj.end].pos();
V goal_aim{std::max(305.0, std::min(b_goal.x, QgO[best_k].x + 40.0)), Qah(b_goal.y, 2940.0, 5060.0)};Qce = Qan(gk, goal_aim, best_k);QcR = QaF + 10;Qab Qaf;}V QcS(Qac QaZ& gk, V Qaz, int Qbu, V Qbk,
QaA opp_threat, V lurker_pos) Qac {Qac Qal& T = tab();Qbu = std::max(0, Qbu);if (gk.pos.x > 2650.0 && Qaz.x < gk.pos.x + 1600.0) {Qaa cone_x = Qah(0.16 * std::max(400.0, Qaz.x), 380.0, 1450.0);Qaa cone_y = Qah(MID + (Qaz.y - MID) * cone_x / std::max(700.0, Qaz.x), 3050.0, 4950.0);
Qab Qan(gk, {cone_x, cone_y}, std::QaM(Qbu, 2, 10));}if (Qbu > 19 || Qaz.x < 90.0) Qab QaL(gk, Qbk);Qam ThreatRay {std::Qao<V, 32> pts{};int len = 0;QaA is_bank = Qaf;QeC init_k{};
};std::Qao<ThreatRay, 40> rays{};int nr = 0;Qal QcT = [&](QeC k, QaA Qhc, QaA dedup) {if (nr >= 40 || (!k.x && !k.y)) Qab;Qcq s{int(std::Qak(Qaz.x)), int(std::Qak(Qaz.y)), k.x, k.y};ThreatRay tr{};for (int n = 1; n <= 31; ++n) {
int g = QbZ(s);tr.pts[n - 1] = s.pos();if (!g) Qar;if (g != -1) Qab;if (dedup) {for (int j = 0; j < nr; ++j) {int dx = k.x - rays[j].init_k.x, dy = k.y - rays[j].init_k.y;if (dx * dx + dy * dy < 48 * 48 && std::abs(n - rays[j].len) <= 1) Qab;
}}tr.len = n;tr.is_bank = Qhc;tr.init_k = k;rays[nr++] = tr;Qab;}};Qat Qad int post_ys[15] = {3008, 3032, 3068, 3115, 3180, 3330, 3580, 4000,
4420, 4670, 4820, 4885, 4932, 4968, 4992};for (int y : post_ys) QcT(Qai({-Qaz.x - 45.0, Qaa(y) - Qaz.y}, 800), Qaf, QaU);for (int y = 3080; y <= 4920; y += 230) {QcT(Qai({-Qaz.x - 45.0, 150.0 - Qaz.y - (y - 150.0) / 0.8}, 800), QaU, QaU);
QcT(Qai({-Qaz.x - 45.0, 7850.0 - Qaz.y + (7850.0 - y) / 0.8}, 800), QaU, QaU);}if (Qaz.x < 4600.0) {for (Qaa py : {3000.0, 5000.0}) {Qaa ang0 = std::Qgh(py - Qaz.y, -Qaz.x) * 180.0 / PI;for (int da = -4; da <= 4; ++da) {
Qaa rad = (ang0 + da * 3.0) * PI / 180.0;QcT(Qai({std::cos(rad), std::sin(rad)}, 800), Qaf, QaU);}}}if (Qaz.x < 3900.0) {for (Qaa cy : {550.0, 7450.0}) {Qaa ang0 = std::Qgh(cy - Qaz.y, 550.0 - Qaz.x) * 180.0 / PI;
for (int da = -3; da <= 3; ++da) {Qaa rad = (ang0 + da * 5.0) * PI / 180.0;QcT(Qai({std::cos(rad), std::sin(rad)}, 800), QaU, QaU);}}}if (nr == 0) Qab QaL(gk, Qbk);Qal QcB = [&](Qac QaZ& QfD, V ref_guard) -> Qaa {
std::Qao<V, 32> QfE{};for (int j = 0; j < 32; ++j) {V c = QfD.pos + QfD.vel * T.Qfb[j];QfE[j] = {Qah(c.x, 300.0, W - 300.0), Qah(c.y, 300.0, H - 300.0)};}Qaa QdM = -1e18, sum_danger = 0.0;Qaa cliff_x = std::min(360.0, Qaz.x * 0.46);
for (int r = 0; r < nr; ++r) {Qac Qal& tr = rays[r];Qaa QaQ = -1e9;if (tr.len == 1) {V g_pt{0.0, Qah(tr.pts[0].y, 3000.0, 5000.0)};V seg = g_pt - Qaz;Qaa sl2 = std::max(1.0, seg.sq());Qaa u = Qah(((QfE[0].x - Qaz.x) * seg.x + (QfE[0].y - Qaz.y) * seg.y) / sl2, 0.0, 1.0);
V proj = Qaz + seg * u;QaQ = 435.0 - (QfE[0] - proj).len();} Qbd {for (int j = 0; j < tr.len - 1; ++j) {V q = tr.pts[j];int cd_rem = std::max(0, QfD.cd - j);Qaa rad = T.Qdh[j] + ((cd_rem == 0) ? 492.0 : 442.0);
Qaa m = rad - (QfE[j] - q).len();if (j + 2 == tr.len && q.x > 0.0 && q.x < cliff_x) {m -= (cliff_x - q.x) * 1.15;}QaQ = std::max(QaQ, m);}V qc = tr.pts[tr.len - 1];if (qc.x > -110.0 && (qc.y < 3110.0 || qc.y > 4890.0)) {
Qaa m = T.Qdh[tr.len - 1] + 325.0 - (QfE[tr.len - 1] - qc).len();QaQ = std::max(QaQ, m);}}Qaa capped = std::min(QaQ, 165.0);Qaa danger = (capped < 0.0) ? (-2.25 * capped) : (-1.0 * capped);
if (tr.is_bank) danger = 0.90 * danger - 18.0;QdM = std::max(QdM, danger);sum_danger += danger;}Qab 0.67 * QdM + 0.33 * (sum_danger / nr)
+ 0.034 * (QfD.pos + QfD.vel * 3.0 - ref_guard).len()
+ 0.044 * QfD.vel.len();};Qal simulate_to_shot = [&](V target_pt, V& first_acc) -> QaZ {QaZ z = gk;int sim_n = Qbu + 1;for (int u = 0; u < sim_n; ++u) {V a = QaL(z, target_pt);if (u == 0) first_acc = a;z.vel = z.vel + a;
z.pos = z.pos + z.vel;if (z.pos.x < 300.0 || z.pos.x > W - 300.0) z.vel.x = 0.0;if (z.pos.y < 300.0 || z.pos.y > H - 300.0) z.vel.y = 0.0;z.pos.x = Qah(z.pos.x, 300.0, W - 300.0);z.pos.y = Qah(z.pos.y, 300.0, H - 300.0);z.vel = {Qaa(int(z.vel.x * 9) / 10), Qaa(int(z.vel.y * 9) / 10)};
if (z.cd > 0) --z.cd;}Qab z;};V QeO = Qbk;V Qfj = QaL(gk, Qbk);Qaa QdN = 1e18;Qal Qfk = [&](V pt) {QbT(pt, 305.0);V a0{};QaZ z = simulate_to_shot(pt, a0);Qaa loss = QcB(z, Qbk);
if (loss < QdN) {QdN = loss;QeO = pt;Qfj = a0;}};Qfk(Qbk);Qfk(gk.pos);QaA Qcb = (lurker_pos.x < 5600.0 && std::abs(lurker_pos.y - Qaz.y) > 1350.0);Qaa max_step_x = Qcb ? 980.0 : 2200.0;
Qaa y_lo = Qcb ? 2680.0 : 2150.0;Qaa y_hi = Qcb ? 5320.0 : 5850.0;for (Qaa x : {315.0, 480.0, 760.0, 1180.0, 1640.0, 2200.0}) {if (x > max_step_x || x > Qaz.x * 0.80) Qar;Qaa y = MID + (Qaz.y - MID) * x / std::max(380.0, Qaz.x);
for (Qaa dy : {-580.0, -250.0, 0.0, 250.0, 580.0}) {Qfk({x, Qah(y + dy, y_lo, y_hi)});}}if (Qaz.y < 2900.0) {Qfk({325.0, 3060.0});if (!Qcb) Qfk({460.0, 2920.0});} Qbd if (Qaz.y > 5100.0) {Qfk({325.0, 4940.0});
if (!Qcb) Qfk({460.0, 5080.0});}if (Qaz.x < 5400.0) {V bis = (V{0.0, 3000.0} - Qaz).QdV() + (V{0.0, 5000.0} - Qaz).QdV();if (bis.x < -0.01) {for (Qaa x : {315.0, 580.0, 980.0, 1450.0}) {if (x > max_step_x || x > Qaz.x * 0.76) Qar;
Qaa y = Qaz.y + (x - Qaz.x) * (bis.y / bis.x);Qfk({x, Qah(y, y_lo, y_hi)});}}}for (Qaa QfJ : {165.0, 75.0}) {V QgT = QeO;for (int dx = -1; dx <= 1; ++dx) {for (int dy = -1; dy <= 1; ++dy) {if (dx == 0 && dy == 0) Qar;
Qfk({QgT.x + dx * QfJ, QgT.y + dy * QfJ});}}}if (opp_threat && Qbu <= 6 && Qaz.x < 7200.0) {V QdO[19];QdO[0] = Qfj;QdO[1] = {0.0, 0.0};QdO[2] = Qay(gk.vel * -1.0);for (int i = 0; i < 16; ++i) QdO[3 + i] = T.Qcz[(i * 360) / 16];
Qaa Qfl = 1e18;V chosen_acc = Qfj;int sim_n = Qbu + 1;for (V a0 : QdO) {QaZ z = gk;for (int u = 0; u < sim_n; ++u) {V a = (u == 0) ? a0 : QaL(z, QeO);z.vel = z.vel + a;z.pos = z.pos + z.vel;if (z.pos.x < 300.0 || z.pos.x > W - 300.0) z.vel.x = 0.0;
if (z.pos.y < 300.0 || z.pos.y > H - 300.0) z.vel.y = 0.0;z.pos.x = Qah(z.pos.x, 300.0, W - 300.0);z.pos.y = Qah(z.pos.y, 300.0, H - 300.0);z.vel = {Qaa(int(z.vel.x * 9) / 10), Qaa(int(z.vel.y * 9) / 10)};if (z.cd > 0) --z.cd;}Qaa loss = QcB(z, QeO) + 0.015 * (a0 - Qfj).len();
if (loss < Qfl) {Qfl = loss;chosen_acc = a0;}}Qab chosen_acc;}Qab Qfj;}V Qcv(int QdK, Qac QdC it[4], V guard_pos) Qac {Qac Qal& T = tab();int runner = QdK ^ 1;int f_t = it[QdK].t;
if (f_t > 18 || std::min(it[2].t, it[3].t) < f_t + 2) Qab guard_pos;V QcU = it[QdK].Qbr;Qaa opp2_x = rel.p[2].pos.x + 3.5 * rel.p[2].vel.x;Qaa opp3_x = rel.p[3].pos.x + 3.5 * rel.p[3].vel.x;Qaa last_man_x = std::max(opp2_x, opp3_x);
Qaa Qew = Qah((8200.0 - last_man_x) / 3600.0, 0.0, 1.0) * (1.0 - 0.55 * rel.urgency);Qaa base_x = Qah(2200.0 + 0.68 * QcU.x, 3200.0, 9500.0);base_x = base_x * (1.0 - rel.QeG) + Qah(1100.0 + 0.48 * QcU.x, 2200.0, 6400.0) * rel.QeG;
Qaa weak_y = (QcU.y < 3600.0) ? 5350.0 : ((QcU.y > 4400.0) ? 2650.0 :
((rel.p[3].pos.y > MID) ? 2650.0 : 5350.0));V QcO{base_x, weak_y};V QeO = QcO;Qaa best_score = -1e18;Qal eval_pocket = [&](V cand) {QbT(cand, 380.0);int arrive_t = std::QaM(int((cand - rel.p[runner].pos).len() / 330.0) + 2, 5, 20);
int pass_d = std::max(5, arrive_t - f_t);Qaa Qgt = (1.0 - std::pow(0.97, pass_d)) / 0.03;V QeD = cand - QcU;Qaa req_spd = QeD.len() / Qgt;if (req_spd < 110.0 || req_spd > 795.0) Qab;Qaa QfF = 1e9;for (int j = 1; j <= pass_d; ++j) {
V q = QcU + QeD * (((1.0 - std::pow(0.97, j)) / 0.03) / Qgt);int tk = std::min(QaF, f_t + j);Qaa d2 = (q - rel.QaV[2][tk]).len() - T.R_opp[j] - 485.0;Qaa d3 = (q - rel.QaV[3][tk]).len() - T.R_opp[j] - 485.0;
QfF = std::min({QfF, d2, d3});}Qaa p_pass = Qbs::QaI((QfF + 75.0) / 680.0);Qaa Qgw = -1e6;for (int gy : {3100, 4000, 4900}) {V g{Qaa(W + 120), Qaa(gy)};V dir = (g - cand).QdV();Qaa clear = 2600.0;
int tk = std::min(QaF, f_t + pass_d);for (int e = 2; e < 4; ++e) {V rel_e = rel.QaV[e][tk] - cand;Qaa Qfw = rel_e.x * dir.x + rel_e.y * dir.y;if (Qfw < -300.0 || Qfw > (g - cand).len() + 200.0) Qar;clear = std::min(clear, std::abs(rel_e.x * dir.y - rel_e.y * dir.x) - 0.18 * std::max(0.0, Qfw));
}Qgw = std::max(Qgw, clear);}Qaa atk_val = 0.30 + 0.000060 * cand.x + 0.28 * Qbs::QaI((Qgw - 420.0) / 950.0);Qaa overcommit = std::max(0.0, std::min(cand.x, QcU.x) - 0.46 * QcU.x - 850.0);Qaa risk = 0.00014 * overcommit * (1.0 + rel.QeG + 0.8 * Qew);
Qaa sc = p_pass * atk_val - (1.0 - p_pass) * 0.30 - risk - 0.000035 * (cand - QcO).len();if (sc > best_score) {best_score = sc;QeO = cand;}};eval_pocket(QcO);for (Qaa ox : {-2200.0, -400.0, 1300.0, 2900.0}) {Qaa x = Qah(QcU.x + ox, 1600.0, 10800.0);
for (Qaa y : {1750.0, 2950.0, 4000.0, 5050.0, 6250.0}) {eval_pocket({x, y});}}Qaa pullback = 0.38 * Qew;Qab QeO * (1.0 - pullback) + guard_pos * pullback;}Qds Qdk(int QbG, int QbA, V QgN[2]) {
Qac Qal& T = tab();Qam QfO {std::Qao<V, 24> pts{};int len = 0;int Qco = 0;Qaa Qgx = 0.0;QeC k{};};QfO pool[96];int np = 0;Qal eval_risk = [&](Qac QfO& th, V a0, V a1) -> Qaa {Qaa QbX = 1e6, QfP = -0.35;
int check_len = (th.Qco == -1 && th.len > 1) ? (th.len - 1) : th.len;for (int j = 0; j < check_len; ++j) {int t = j + 1;V q = (th.Qco == -1 && th.len == 1) ? (rel.Qbf.pos() * 0.5 + V{0.0, Qah(th.pts[0].y, 3000.0, 5000.0)} * 0.5)
: th.pts[j];V c0 = rel.p[0].pos + (rel.p[0].vel + a0) * T.Qfb[t];V c1 = rel.p[1].pos + (rel.p[1].vel + a1) * T.Qfb[t];c0 = {Qah(c0.x, 300.0, W - 300.0), Qah(c0.y, 300.0, H - 300.0)};c1 = {Qah(c1.x, 300.0, W - 300.0), Qah(c1.y, 300.0, H - 300.0)};
Qaa d = std::sqrt(std::min((q - c0).sq(), (q - c1).sq()));QbX = std::min(QbX, d - T.Qdh[j] - 492.0);}if (th.Qco == -1) {Qaa pg = Qbs::QaI((QbX + 95.0) / 560.0);QfP = std::max(QfP, pg * (1.15 - 0.002 * th.len) - (1.0 - pg) * 0.12);
} Qbd if (th.len > 0) {V end_q = th.pts[th.len - 1];Qaa prob = Qbs::QaI((QbX + 120.0) / 600.0);Qaa ctrl = 0.28 + 0.000038 * (W - end_q.x);QfP = std::max(QfP, prob * ctrl - (1.0 - prob) * 0.18);}Qab QfP;
};Qal add_k = [&](QeC k) {if (np >= 96 || (!k.x && !k.y)) Qab;QfO& th = pool[np];th.k = k;Qcq s = rel.Qbf; s.vx = k.x; s.vy = k.y;for (int n = 1; n <= 24; ++n) {s.x += s.vx; s.y += s.vy;if (n == 1) rel.first_touch(s, QbG, rel.QaC[QbG]);
th.Qco = Qbj(s);th.pts[th.len++] = s.pos();if (th.Qco != 0) QgM;}th.Qgx = eval_risk(th, QgN[0], QgN[1]);++np;};for (int Qhc = -1; Qhc <= 1; ++Qhc) {Qaa QgK = (Qhc < 0) ? 150.0 : 7850.0;for (int y = 2700; y <= 5300; y += 260) {
Qaa to = Qhc ? (QgK + (QgK - y) / 0.8) : Qaa(y);add_k(Qai({-Qaa(rel.Qbf.x) - 120.0, to - rel.Qbf.y}, 800));}}for (int a = 0; a < 360; a += 12) add_k(T.polar[800][a]);for (int spd : {275, 520}) for (int a = 0; a < 360; a += 30) add_k(T.polar[spd][a]);
std::sort(pool, pool + np, [](Qac QfO& a, Qac QfO& b) { Qab a.Qgx > b.Qgx; });int top_n = std::min(np, 24);if (top_n == 0) Qab;for (int who : {QbA, QbA ^ 1}) {V Qfr = QgN[who], best_a = Qfr;Qaa QdN = 1e18;
Qal Qgy = [&](V cand) {V a0 = (who == 0) ? cand : QgN[0];V a1 = (who == 1) ? cand : QgN[1];Qaa mx = -1e9, wsum = 0.0, wtot = 0.0;for (int u = 0; u < top_n; ++u) {Qaa r = eval_risk(pool[u], a0, a1);mx = std::max(mx, r);Qaa w = 1.0 / (3.0 + u);
wsum += w * r;wtot += w;}Qaa loss = 0.62 * mx + 0.38 * (wsum / wtot) + 0.00025 * (cand - Qfr).len();if (loss < QdN) {QdN = loss;best_a = cand;}};Qgy(Qfr);Qgy({0.0, 0.0});for (int d = 0; d < 360; d += 24) Qgy(T.Qcz[d]);
QgN[who] = best_a;}}V verify_contact_move(int who, V QbR) Qac {Qac Qal& T = tab();V next_ball = rel.Qbf.pos() + V{Qaa(rel.Qbf.vx), Qaa(rel.Qbf.vy)};V next_body = rel.p[who].pos + rel.p[who].vel;if ((next_ball - next_body).sq() > 690.0 * 690.0) Qab QbR;
for (int e = 2; e < 4; ++e) {if (rel.p[e].cd == 0 && (rel.p[e].pos - rel.Qbf.pos()).sq() <= 250000.0) Qab QbR;}QaD::Qhb init_g = rel.snapshot();QaD::Qgq act[4]{};for (int i = 0; i < 4; ++i) {act[i].ax = int(std::Qak(i < 2 ? rel.QaC[i].x : -rel.QaC[i].x));
act[i].ay = int(std::Qak(rel.QaC[i].y));}V best_a = QbR;Qaa QfP = -1e18;Qal Qgy = [&](V a) {QaD::Qhb g = init_g;act[who].ax = int(std::Qak(a.x));act[who].ay = int(std::Qak(a.y));int s0 = int(g.Qbp[0]), s1 = int(g.Qbp[1]);
g.QfJ(act);Qaa val = 0.0;if (g.Qbp[0] > s0) val = 8.5;Qbd if (g.Qbp[1] > s1) val = -8.5;Qbd {Qcq b{int(g.bx), int(g.by), int(g.bvx), int(g.bvy)};QaZ z[4];for (int i = 0; i < 4; ++i) z[i] = Qbs::Engine::QaH(g, i);
Qaa Qgz[4] = {30.0, 30.0, 30.0, 30.0};V pts[4] = {b.pos(), b.pos(), b.pos(), b.pos()};int line = 0, ends = 0;for (int j = 0; j <= 26; ++j) {for (int i = 0; i < 4; ++i) {V c = z[i].pos + z[i].vel * T.Qfb[j];c = {Qah(c.x, 300.0, W - 300.0), Qah(c.y, 300.0, H - 300.0)};
Qaa tr = (i < 2) ? T.Qdh[j] : T.R_opp[j];Qaa d = (b.pos() - c).len() - tr - 500.0;if (Qgz[i] > 29.0 && j >= z[i].cd && d <= 0.0) {Qgz[i] = j - 0.42 * Qah(-d / 330.0, 0.0, 1.0);pts[i] = b.pos();}}line = QbZ(b);ends = j + 1;
if (line != 0 || (Qgz[0] < 29.0 && Qgz[1] < 29.0 && Qgz[2] < 29.0 && Qgz[3] < 29.0)) QgM;}int ours = (Qgz[0] <= Qgz[1]) ? 0 : 1;Qaa us = Qgz[ours], op = std::min(Qgz[2], Qgz[3]);val = 0.54 * Qah((op - us) / 5.0, -1.0, 1.0) - 0.026 * std::min(us, 20.0) + 0.000045 * pts[ours].x;
if (us <= 0.0 && op > 0.0) val += 0.78 + ((op > 1.5) ? 0.48 * rel.QdH(g, ours) : 0.0);if (op <= 0.0 && us > 0.0) val -= 0.80;if (line == -1 && us >= ends) val -= 3.2;if (line == 1 && op >= ends) val += 3.0;}val -= 0.0018 * (a - QbR).len();
if (val > QfP) {QfP = val;best_a = a;}};Qgy(QbR);Qgy({0.0, 0.0});for (int a = 0; a < 360; a += 20) Qgy(T.Qcz[a]);Qab best_a;}V QcV(int who, Qac Qgn& Qaj, V QcO) Qac {if (Qaj.Qco != 1 || Qaj.end > 26) Qab QcO;
for (int j = 1; j < Qaj.end; ++j) {for (int e = 2; e < 4; ++e) {if (rel.gap(e, j, Qaj.QaY[j].pos()) < 85.0) Qab QcO;}}Qal min_dist = [&](V a) {QaZ z = rel.p[who];Qaa md = 1e6;for (int n = 1; n <= std::min(8, Qaj.end); ++n) {
V acc = (n <= 3) ? a : V{0.0, 0.0};z.vel = z.vel + acc;z.pos = z.pos + z.vel;z.pos.x = Qah(z.pos.x, 300.0, W - 300.0);z.pos.y = Qah(z.pos.y, 300.0, H - 300.0);z.vel = z.vel * 0.9;md = std::min(md, (Qaj.QaY[n].pos() - z.pos).len());
}Qab md;};Qaa QaK = min_dist(QcO);if (QaK > 565.0) Qab QcO;Qac Qal& T = tab();V take = QcO;for (int ang = 0; ang < 360; ang += 24) {V a = T.Qcz[ang];Qaa v = std::min(650.0, min_dist(a)) - 0.38 * (a - QcO).len();
if (v > QaK) {QaK = v;take = a;}}Qab take;}Qds decide(Qac QaG& f, V& Qce, QeC& out_kick, int& out_msg) {if (f.t == 0) {has_prev = Qaf;QdL = 0;Qaq = -1;Qba = -1;}QaZ cur[4];for (int i = 0; i < 4; ++i) {
Qac Qal& b = f.p[i < 2 ? (i ^ f.idx) : i];cur[i] = {{b.x, b.y}, {b.vx, b.vy}, b.cd};}Qcq Qbf{int(std::Qak(f.bx)), int(std::Qak(f.by)),
int(std::Qak(f.bvx)), int(std::Qak(f.bvy))};QaA Qef = (Qbf.x == 6000 && Qbf.vx == 0 && Qbf.vy == 0 &&
cur[0].vel.sq() + cur[2].vel.sq() == 0.0 &&
cur[1].pos.x == 2000.0 && cur[3].pos.x == 10000.0 &&
(cur[0].pos.x == 4500.0 || cur[0].pos.x == 5500.0));if (Qef) {Qaq = -1;Qba = -1;}for (int i = 0; i < 4; ++i) {if (has_prev && f.t == last_tick + 1 && !Qef) {V a = cur[i].pos - prev_p[i].pos - prev_p[i].vel;QfB[i] = (a.sq() < 43.0 * 43.0) ? a : V{0.0, 0.0};
} Qbd {QfB[i] = {0.0, 0.0};}prev_p[i] = cur[i];rel.p[i] = cur[i];}has_prev = QaU;last_tick = f.t;int QgA = (cur[3].pos.x >= cur[2].pos.x) ? 3 : 2;int opp_pr = 5 - QgA;rel.QaC[0] = QfB[0];rel.QaC[1] = QfB[1];
rel.QaC[opp_pr] = (cur[opp_pr].vel.len() > 20.0) ? QfB[opp_pr] : QfU(Qbf.pos() - cur[opp_pr].pos);{V gk_home{11480.0, Qah(MID + 0.42 * (Qbf.y - MID), 3050.0, 4950.0)};V heur_gk = QaL(cur[QgA], gk_home);if (std::abs(cur[QgA].vel.x) + std::abs(cur[QgA].vel.y) > 25.0) {
rel.QaC[QgA] = Qay(QfB[QgA] * 0.5 + heur_gk * 0.5);} Qbd {rel.QaC[QgA] = heur_gk;}}rel.Qbf = Qbf;rel.QgZ = f.t;rel.Qbz = f.Qgc;rel.Qbp = f.my;rel.against = f.opp;rel.QbQ = Qef;rel.Qfd = (f.Qgc <= 40 && f.my <= f.opp);
rel.QeG = (f.my > f.opp) ? Qah((760.0 - f.Qgc) / 600.0 + 0.28 * (f.my - f.opp - 1), 0.0, 1.0) : 0.0;rel.urgency = (f.my < f.opp) ? Qah((390.0 - f.Qgc) / 320.0, 0.0, 1.0) : 0.0;rel.Qfe();if (Qef && cur[0].pos.x == 4500.0) {
V ko_acc[2]{};if (QcN(cur, Qbf, ko_acc)) {Qce = ko_acc[f.idx];out_kick = {0, 0};out_msg = 10 + f.idx;Qab;}}Qgn Qaj;Qaj.Qdi(Qbf);QdC it[4];for (int i = 0; i < 4; ++i) it[i] = rel.Qbt(Qaj, i, cur[i].cd);
rel.QbD[0] = rel.QbD[1] = Qaf;{int pre_c = (it[0].t <= it[1].t) ? 0 : 1;int pre_o = (it[2].t <= it[3].t) ? 2 : 3;if (it[pre_c].t + 2 <= it[pre_o].t && it[pre_c].t <= 16) {V g_pos{Qah(0.22 * it[pre_o].Qbr.x + 220.0, 440.0, 3200.0), MID};
rel.QfN[pre_c ^ 1] = Qcv(pre_c, it, g_pos);rel.QbD[pre_c ^ 1] = QaU;}}Qal Qbh = [&](int i) {Qab cur[i].cd == 0 && (cur[i].pos - Qbf.pos()).sq() <= 250000.0;};int Qae = -1;if (Qbh(0)) Qae = 0;
if (Qbh(1) && (Qae < 0 || cur[1].pos.x < cur[0].pos.x)) Qae = 1;QeC QgB[2] = {{0, 0}, {0, 0}};V QeP{};V QcC{};QaA QcD = Qaf;if (Qae >= 0) {int opp_k = Qbh(2) ? 2 : (Qbh(3) ? 3 : -1);
Qbs::QdD Qdu;QeC QfX{};QaA both = Qaf;if (opp_k >= 0) {Qal c = rel.contest(Qae, opp_k);Qdu = {c.QeR, 0.0, c.run};QfX = c.net;both = c.both;} Qbd {Qdu = rel.select_kick(Qae);QfX = Qdu.QeR;}QeP = Qdu.run;
QgB[Qae] = Qdu.QeR;if (both) QgB[Qae ^ 1] = Qdu.QeR;if (Qdu.Qbi == (Qae ^ 1) && Qdu.QbU > 0 && (Qdu.QeR.x || Qdu.QeR.y)) {Qaq = Qdu.Qbi;Qba = f.t + Qdu.QbU;
Qgv = Qdu.QdE;QcC = Qan(cur[Qaq], Qgv, Qdu.QbU);QcD = QaU;} Qbd if (Qdu.QeR.x || Qdu.QeR.y) {Qaq = -1;Qba = -1;}if (Qdu.QeR.x || Qdu.QeR.y) {
Qcq out_b = Qbf;out_b.vx = QfX.x;out_b.vy = QfX.y;rel.QbV(Qaj, out_b, Qae, QeP);for (int i = 0; i < 4; ++i) {int cd = (i == Qae || (i < 2 && both) || i == opp_k) ? 6 : cur[i].cd;it[i] = rel.Qbt(Qaj, i, cd);
}}} Qbd if (Qbh(2) || Qbh(3)) {Qaq = -1;Qba = -1;}int Qfm = (it[2].t < it[3].t || (it[2].t == it[3].t && it[2].gap < it[3].gap)) ? 2 : 3;int Qbb = it[Qfm].t;int my_min_t = std::min(it[0].t, it[1].t);
V QaT = it[Qfm].Qbr;Qaa guard_x = Qah(0.20 * QaT.x + 200.0, 430.0, 2700.0);if (my_min_t + 4 < Qbb) guard_x = Qah(0.36 * QaT.x, 650.0, 4400.0);Qaa guard_y = Qah(MID + (QaT.y - MID) * guard_x / std::max(950.0, QaT.x), 2820.0, 5180.0);
V guard{guard_x, guard_y};Qaa w_goal = (Qbb + 2 < my_min_t) ? 0.65 : 0.16;Qal role_cost = [&](int prim) {int sec = prim ^ 1;Qaa c = 170.0 * std::min(it[prim].t, QaF + 4) + 0.08 * std::max(0.0, it[prim].gap);c += w_goal * (cur[sec].pos + cur[sec].vel * 3.5 - guard).len();
if (prim != QdL) c += 175.0;if (cur[prim].pos.x < 1700.0 && cur[sec].pos.x > 3200.0 && it[prim].t >= Qbb - 1 &&
it[prim].Qbr.x > 2600.0) {c += 2100.0;}Qab c;};int QbA = (role_cost(0) <= role_cost(1)) ? 0 : 1;if (Qaj.Qco == 0 && Qaq >= 0 && f.t <= Qba &&
it[Qaq].t <= it[QbA].t + 3 && it[Qaq].t <= Qbb + 1) {QbA = Qaq;} Qbd if (f.t > Qba) {Qaq = -1;}QdL = QbA;int Qcc = QbA ^ 1;QaA QbN = (Qaj.Qco == -1) && !(Qbh(2) || Qbh(3)) &&
(Qaj.end <= Qbb + 1 || Qaj.end <= 12);V Qbm[2]{};QaA QaX[2]{Qaf, Qaf};if (QbN) {V QfY{}, Qfn{};int t_sec = 999, t_prim = 999;QaA ok_sec = Qcu(cur[Qcc], Qaj, QfY, t_sec);
QaA ok_prim = Qcu(cur[QbA], Qaj, Qfn, t_prim);if (ok_sec) {Qbm[Qcc] = QfY;QaX[Qcc] = QaU;if (ok_prim && t_prim + 2 < t_sec) {Qbm[QbA] = Qfn;QaX[QbA] = QaU;
}} Qbd if (ok_prim) {Qbm[QbA] = Qfn;QaX[QbA] = QaU;Qbm[Qcc] = QfY;QaX[Qcc] = QaU;} Qbd {Qbm[Qcc] = QfY;Qbm[QbA] = Qfn;QaX[0] = QaX[1] = QaU;
}}Qaa advantage = Qaa(Qbb - it[QbA].t);V Qeg = guard;if (Qaj.Qco >= 0 && advantage >= 2.0 && it[QbA].t <= 18) {Qeg = Qcv(QbA, it, guard);}for (int i = 0; i < 2; ++i) {if (QaX[i]) Qar;
if (i == QbA) {if (Qae < 0 && Qaq == i && f.t <= Qba && Qaj.Qco == 0) {int rem_t = std::QaM(Qba - f.t + 1, 1, 25);Qbm[i] = Qan(cur[i], Qgv, rem_t);} Qbd if (!QbN && Qbb + 1 < it[i].t) {
V goal_own{0.0, Qah(QaT.y, 3150.0, 4850.0)};V inward = (goal_own - QaT).QdV();QaA red_zone = (QaT.x < 2600.0);Qaa Qet = red_zone ? 370.0 : ((cur[i].pos.x > QaT.x + 250.0) ? 660.0 : 410.0);V Qby = QaT + inward * Qet;
QbT(Qby, 330.0);int lurker = 5 - Qfm;V QfZ = cur[lurker].pos + cur[lurker].vel * 3.0;QaA gk_covers_carrier = (cur[Qcc].pos.x < 1950.0 &&
std::abs(cur[Qcc].pos.y - Qah(QaT.y, 2850.0, 5150.0)) < 1250.0);if (gk_covers_carrier && (cur[i].pos - QaT).len() > 1300.0 &&
std::abs(QaT.y - QfZ.y) > 1350.0 && QfZ.x < 4300.0) {V lurk_in = (V{0.0, Qaa(MID)} - QfZ).QdV();Qby = QaT * 0.32 + (QfZ + lurk_in * 340.0) * 0.68;Qby.x = Qah(Qby.x, 450.0, 3600.0);
Qby.y = Qah(Qby.y, 1750.0, 6250.0);}int h_step = red_zone ? std::QaM(Qbb, 1, 9) : std::QaM(Qbb + 2, 2, 20);Qbm[i] = ((Qby - cur[i].pos).len() < 420.0)
? QaL(cur[i], Qby)
: Qan(cur[i], Qby, h_step);} Qbd {V aim_pt = it[i].Qbr;if (it[i].t >= 2 && it[i].t + 3 <= Qbb && aim_pt.x < 10800.0) {V to_goal = (V{Qaa(W), Qaa(MID)} - aim_pt).QdV();V behind = aim_pt - to_goal * 210.0;QbT(behind, 320.0);
if ((behind - rel.QaS[i][it[i].t]).len() <= tab().Qdh[it[i].t] + 240.0) {aim_pt = behind;}}Qbm[i] = Qan(cur[i], aim_pt, std::max(1, it[i].aim));}} Qbd {Qaa QdP = (Qaj.Qco == 0 && it[QbA].t <= 16)
? Qah((advantage - 2.2) / 5.5, 0.0, 1.0) : 0.0;QdP *= (1.0 - 0.55 * rel.QeG);if (QdP >= 0.96) {Qbm[i] = QaL(cur[i], Qeg);} Qbd {QaA opp_imminent = (Qbb <= it[QbA].t + 1);int lurker = 5 - Qfm;
V lurk_pos = cur[lurker].pos + cur[lurker].vel * 3.0;V gk_move = QcS(cur[i], QaT, Qbb, Qeg, opp_imminent, lurk_pos);if (QdP > 0.02) {V sup_move = QaL(cur[i], Qeg);Qbm[i] = Qay(gk_move * (1.0 - QdP) + sup_move * QdP);
} Qbd {Qbm[i] = gk_move;}}}}if (Qae < 0 && Qbb == 0) {Qdk(Qfm, QbA, Qbm);}int seat = f.idx;V QgC = Qbm[seat];if (seat == Qae) {QgC = QeP;} Qbd if (QcD && seat == Qaq && !QbN) {
QgC = QcC;} Qbd if (Qae < 0) {QgC = verify_contact_move(seat, QgC);}if (seat != Qae) {QgC = QcV(seat, Qaj, QgC);}Qce = QgC;out_kick = QgB[seat];if (Qaq >= 0 && Qba >= f.t) {
int delay = std::QaM(Qba - f.t, 1, 31);out_msg = 128 | ((Qaq & 1) << 5) | delay;} Qbd {out_msg = QbA + 1;}}};}Qam AttackingExpert {Qag::TeamBrain brain{};Qag::QbJ Qbc{};
Qds Qdz(Qac QaG& f, Qer& Qav) {if (f.t == 0) {brain = {};Qbc = {};}Qag::V acc{};Qag::QeC QeR{};int msg = 0;brain.decide(f, acc, QeR, msg);Qbc.QgX(f, acc, Qav);Qav.kx = QeR.x;
Qav.ky = QeR.y;Qav.msg = msg;}};
#define FLY_SCOUT_TICKS 2
QfS Qcd=std::Qao<Qap,26*QaO>;Qau std::Qao<Qap,26> Qfo(Qac QaG& QaE,Qac QaG& QbS,Qac QaG& next) {std::Qao<Qaa,26> raw{};int k=0;Qaa s=QaE.by>4000?-1.:1.;raw[k++]=QaE.p[QaE.idx].x==5500?1.:-1.;
raw[k++]=s;raw[k++]=(QaE.by-4000)*s/600.;raw[k++]=(QaE.p[QaE.idx^1].y-4000)*s/600.;raw[k++]=(QaE.p[2].y-4000)*s/600.;raw[k++]=(QaE.p[3].y-4000)*s/600.;raw[k++]=(next.bx-QbS.bx)/800.;raw[k++]=(next.by-QbS.by)*s/800.;for(int j:{2,3}){
Qac Qal& q=QbS.p[j];Qac Qal& p=next.p[j];Qaa vx=p.x-q.x-q.vx,vy=p.y-q.y-q.vy;raw[k++]=vx/40.;raw[k++]=s*vy/40.;raw[k++]=std::Qax(vx,vy)/40.;for(Qal Qav:std::Qao<std::Qao<Qaa,2>,3>{{{QbS.bx,QbS.by},{12000.,4000.},{0.,4000.}}}){
Qaa dx=Qav[0]-q.x,dy=Qav[1]-q.y,d=std::max(1.,std::Qax(dx,dy))*40;raw[k++]=(dx*vx+dy*vy)/d;raw[k++]=s*(dx*vy-dy*vx)/d;}}std::Qao<Qap,26> x{};for(int i=0;i<26;++i)x[i]=Qap(raw[i]);Qab x;}Qau Qcd kickoff_style(Qac QaG& QaE,Qac QaG& QeT,Qac QaG& next) {
Qcd x{};Qal Qct=Qfo(QaE,QaE,QeT);std::copy(Qct.begin(),Qct.end(),x.begin());if Qad(QaO==2){Qal QgD=Qfo(QaE,QeT,next);std::copy(QgD.begin(),QgD.end(),x.begin()+26);}
Qab x;}QfS QcE=std::Qao<Qaa,4>;QcE QcF(Qac Qcd&);QcE QcF(Qac Qcd& raw) {Qat Qad Qal payload=fwDecode<13326,0>(U"𐀔񶀰񡹦񰠾񷡌񋀔񻧌񖱲򍝧򃬑񔥫𽾏񋔊𸄧򅦞𝮫񦞅񆇶𯐅𚠎񣗁񆀴񠀏𹧤񘂁񍠩񵠍𑋁񥪠񩼫񕽤𝳏񷃑򎭦񨸤񹲠񞫩򄏢񨰧񞶠񳹼𫃎񉉍񶰌񰊄񳰐𨇵񏻉񝠛񳜐𒈏񟤗񶥔񎩅񇄟񜠗𲟨񎑅𹻹򌙶򊏌񜵇񱽝򇄍𗯗񿓌𐀉񑤃𘘇񴐇𯍢񁡬𛒨🏀𯼧𨾊򏔉𸻹𝆘򄽦򎚊񳻰񓧹𗫰񛑶𳵧򋈁񟬒𺘥𒝢𮖞񚋓񸒰𻸳𛣣񛺏񬞥񀎹񌚯񒓍񪫾𛴀񅶿񚚻񥩿񾌎򈈇񦑌򇋄𵉽𙀕𞞥񟗂򃉬񢮟𴥐񤩒𢻁񄡾񐂀񒝤񊼙𔆛񽄇𴑵򂼩񊦤񼦘𸙟񅞹𚂰𰟒򅚭𼒲𑡕𱗄񮐴񇱄񹛵𭻗񥑿𓜪񥻊񪪠𦲷񸍟𨎘񪰔𮚦񼪊񨾠񊩠񭽤𣉾𲕜񒰔񎝙򊰘񜵿񚦡򉙧񺹖񤖐𽅫񃗠𳶓񆀱񔘐𜚅񁀶𽥃𳸋𯓴񀎴񵣙񆫊񆐼𫡐񩛫𣫆򅥄񆭆𣭱񾖝𷪉񞌃𨤙𪲢񘡬򎵲𬜓񰮀񏙛𚌣𒦰𣤶𳵑𛇫𒶣𚏋񁹆򂮇񇤴񛫲򆙍𿢮𥥎򌣲򆑕𭦳𥡫񇊰𭼣񠞒񜧝񆚣𶀹𰈑𥊪𝋵򇁓򃪃𩆚򈴜񭭏񚦔𩒘𐰺񰭤򂁄򁟌񄢲񙉖𢃴񀆛񙟄򁀞񋳁𓴤񝇱𽙡񃝴𛛚񸅴𪘤𴴭򍟮񸮵񗥬𺜰񑥕񇊙𦄥񛋣񮉚򋢩񄸛񲋞𞖙񝬓𩮕𙨸𨍍𺴜񄉠򉡑񯇕񺭀񐽧𛑂񘆘񬚘񇍻񚙂񥥫񜲒񯙲񽨈򉷲񸉖񹒬𽴵񁢧𻥻񯟍𼦷񸹴򈪿𖎦𙭁񬈧񔻤𶗙񨬟񧺃𮲗񒆎򅊡񪅘񒩠񱍬𚢇񟘚𚮢񭁯񲼶񾍜𴉬񗍨򊳩𛅱񔇕񝙖񔌸񄖇𹵯𔚍𾒳񉇃񡂷񌞀𽤱񽦕𧋔񮡢񁠥񙡝񥛜񖥭񸊼򄄺𲠞񄈬𹬿𨟔𬬆񭲣򏊃񡚣𞬰񟡜򊶬񑸋񀒌񶹅𣂔񸴮𼡐𱾨񉐸񌦎𼭐񿔥񀴵𢅩񸗷񘚋𺘴𑛙񗏙񙻝񁔙𭍦񤋎򆁤𑜦񊜫𥳬𕦦𭫧񪢜񉮑񕹮񽤻𨈔񲲊񲭲🋺򌶫𔖈񮕪񪲝񈅻𪛝񒠮𺣞񵤼𼠋𢗳𿺳񗄆𛂬𗘃𱘴񱢭񕌦򌈝𹬯񹃡񅻍񥾷񦯩𕀍𧓮𵏪𠬧񧹂񓼻𳯨񢫳񨈢𬮈񠭇򈅲𗗙񺪌񪍖񪃤򊮐𗡂𴽌񚭪񞕒𻖯򂲶񂢁񷇨𚤫񳚠𺼰񭝾񃒳𶑠𾪲𙕱񁂾񕤋񩐕𤭫𣒹򅌲🊌𧈰񇸿𔮶񱌻𝿘𚧖񲌔񐭃𭲎𺧺񩭊𓄯𓚃𤮎񻩨𢠤񣥉񗴔𷚴񂢠𢥆𻊮񫙈񅟻񐡩񸓹򅘖𓄕񉥛񐮝񠰜𹾱񡓧񒂬򅐳򏪎𝔜񱪒𦈗𼈤𤳛񺪿򎒵򌩯𤕘𼥰񜱣𮦺𕄂𜰖񷹭񣁬񩴶򌉟🸍񋖰񐦻𜷋񯘱񵊚𬁚񘺮񒙡𰞮𥗈𷥶񐛛𳊳𕢁񓢷񆎄𙘆𬡟񺳠񔤾𛬀𦣵񰐽񷿒𚊨񩤠򌰚񛱪𸉓񡒢񶫲񪹬򊲑𱭭񩜞𤉶𻄮񷶜񼎵񥖚񕃳񪥰𻆮񏙠񁦮񥝱񗬉𹘇񇀵񙣭񐓊𕭃򂕌񵞍񕻒𵒸񽍖𿭤𺲠𧩗񉬾𦴚𾮶񷿅𗢜񥸠𠱚񦍪񪫡𓢉񔏸򋍵񂠠񥦍񛲃񎲡𩾜𓥭񼩗𺖺񄖹񚘽𸘮񡙎𸌸񙠕񝇊񢀘𿔴񹞑𰲩𶕩򂺟񖗬𾺌񅿋𺫨𦧗𘡋𕥐🯽𪦘𚯶񷡐𣄺𘅒𾩈񩝨𛁣𕕉񙘾񋜜𺁧𪄱𛁊𑔦񁪢񍑟񸶖򃘦𲬭񡪭𭜯񎒧𲾩򉘳񇒨𥷿񅨋𠇫򂋘񓀭𖋑𨩚𔟙񳫑𠪂񣚡񆭨񙻨񁴴𞺒񚕮񳩱𢶤񔾚򋹞𵱢񓀲񢥫񜜴𽸶𲻽𒇫𼓰񭒰𽀴񵡗𑑤񙟨𶠴𙚑𳪭򅯝𔸧𡃓𜪱񕖽񗬻𧣉񥚦񥡰񏈰񪁠𸮪񐓁򏄆񞲜𚩤񫁜𪺬񙀓񌣢򎭨𛀲򇆈𻈬񱈧򊌡񣖋𚙫𲚥񂲹򍝞𹖍𖘏𼜲򅎻𼪷𫅞𢼣𙧱񆓆񴽰򋫻𿙩񲊬𵄹𾋻𦿘񂮥񓜌𮌵𨝛𺪜񯩍񇇻򆣧𺢞񬱩𲷖򅶜񺫬񚐸𣞴񶖞𛅌𩕫񼭜𐐶𽢮򇔾񁨸񍢇񕋊𤏊񇂵񱝩񖲣𖀍𩀅𕎡񜣉𦋷򀪫񥿂񴎊񄧫򁌎𨇘񼨰񩙌񟢤񔖠𮱌񺅮𲻧񀻩򄍊򅝼񊼙𸆛񚙓𡶢񠨻򊆡񙀳񲔐𸀙𫤯򁬖񯔛𳚧񹃅񍃬𮢭𕞖񵝙񔃈񶩲𳫋񫇔񶨴𵕊񑊣񨟙񮩦񩇂򆯠񦇟𐭦񓭘𐳎򎑏񤤈񯩣򊨘𡗇𻸏񈗁𐪪𔤻񽄸𔙛𿈭򍬸񴔔񛔤񁞴򍜋񀶺𻹉𭦥񅝧񉢔񥿟񗼐񜹉򄢙񥦡𮬟𪰛𶯐𡿲񵮤𧂛񂫤񹥲񖹊񨍎񆭎񺑩𫒬񱦹𻀓񞈦񚅛𫦊񼾖𿚇񅚑񔕃񸛘򁘄񃒷𬨝񊢥񞖝𲦳𙡽񗢼𖐍𥅫񨠋񅊹𵣉򏫥񤭾񆃯񶢾񄬩񧋤𢷦񯹚𨆽𕷟񮯐񪽊񣀥𠞍򌰈򌩶𲩞𩶒𻖬񩰱񃖇𐗯񺞘𑘚񀎲򁉄𑺂񔝣𯎯񍙪򊃢񾈄𦄮򉲓񝛅𖚥񤭖񠜄񟠙𧄅񶅩𥅙񞸌񡋑򃍩𫏚񄫀񢙣𢸔񹁷𼛾񣑯򃂀񽦔񚦅𤁌񩧭𾥿񻏸񉖉𾦴🃨񙸓񇓄񁮹𝛩𺒺򅸙񆖭𱑝񚫋𵜩񎬯𾩬񤲟񦛯𯭜𨎛𹜼𲏋𖯡𢔖񌮲񭑦𞰇򎉔𬝞񱹞񺳦񔖇񫲲񐐞𓝚񮆙񼚘񠘍𷓔𡢽񟻳򇑶񁲯񽘛񊥅񬖽𰔬񱝩𕊾񦁿񝋵񜆱𩓐𢕧񢪙񦚀𐇋񤰾񤌨񪯞𖱊񱑘𿈊𖢞𞮎񜡕񓅊񜕮񲚆񅼰񺮞񶥤𜅌𤸛񮨣񇥾񸷵񤗋𹺰񋓮񡰫񧛉𷰶򁅯𣻐򍧮񉼏𱥩𵊰𵍹𷌠𧯮񶡎𥁦𑌈񤕜𤴠񫪢񆁁񥼢񶦼񪥳𣇁𞽨𤗦񭑚𛂢񙦎񗲣񕘖𚓓򄅀𼊎񷈮𿺩񿂥񐅴񥚆񃀹񩜂񰾒򁏷𿺧񍝋񟃁񕎛𫼧🪰򆛋𵸪𵪐񨐢񤱧񓶮𜪗񥿠𜪜񳕨񚿅𒿘򄢒񱥟𪞥𤕟񽅜𸁚񃁐𴥖񽠔򅗮񂉤򏂍𘎭񟖐񅾱𹩏񀞇𔗄񄌨𩙣񯚠𦀌𷪵񕚩𴂅񖪜𬌷񦻡𚐷񃕽𾋳񥐙򌮘񲻞𤞂񢧜񎯤񠅝𳏇𗕰𭠪👌𣞥𦴮𜟌񹖴񸔽񦕉񶊗񶖠񁠴𙐱񏡇𣒏𼎴𡙣񂢿𕶢𫎒𭾛𷓖򄠑񽭠񡱋񰲐񷟲񉍉𨆘񠨻񨐂񂁣𦾚𔵔񽙤񋓍𯬺𚢊񞱵񓂳𳓿񛣢񫐮𱟟𹶏𼌰񈚂𿃴񾊟񾾚򏖺𺖨𽓹𔗆𻷢𚪓𥔛񁒦񶃒𔺄񅗺𐂷񕹼񛬂𨰑𼱗񔦏񍯛񨠤𸳎񲙷𺵯񕡒񂡪񢅪𚝂򎦝𛩫𐁇񺃮򉆍𝌋򋚋񁏹񛒁񞻵񽙄𻼶񱝧񗎚񇊭𶸲𹢥񟳌񥺗񒶡𕜭𺂱򆢴񏌔񦓝򈣀񴚂񷋽񤹞𢯂񬋪򎵤񔾞񆫲񷝩񻎧𓶑񦄒𣕒񳄟𕥱񚛑𷴟򏺆񉔜񝭔𗖻𳂰񟚂񗸓񮞽𺪬񑟍𵊪𖠿𡈓񑇡񋻃𥁨𙌠񦖙𫸍𢹗𤋋𥢔𼬜񡸎𹦺񪓚񖵆񝉩𪻼𖰐򆥢񷹳𓒑񳕶𽓿𳪪񙀫𦅯𽊯񡚔𾹭񓼜𲋊𽗇񀠲񵡱񑋄𛻳𽜨𱤩𺋍񅺌񂬊🹹񾢺𕴴񛊍𧐚𠩼񓃞񏭧𧄚񮮀񰝭𲵌񷋪𘤖񳵴񛄂򈴥񸼳𔨐񒐪񛶔𸙎񘒏򀛛򉰔񹵸񤕂𴨰𹖉񌈙񂅠񌖸𵟹𯃅񆇴񹌒񤠏񴳌𕭴񗬦񜡠񕌲񴠱𬬆񩑢򈫨񡿥𩦿𝱕𖨠񧑩񢵥𓆖𧽠𦁜𲇾񴕝𚤍𪲽񬌥򃒶񘆓񇔴𶆲񤰮򏢔𜐅𻂵𩝣񔃛𵱰񱲡񍷿𛳑𥽘񅋆񈳺񦱗񥈞𚍄𫖜𶪾񤙚𭤱񥐣𰵰񓥯񢝁𑦿񦆨񦍞񃑠𼖀񜩄𴸲񣇕𿵼񼌒񻙡𻱷𚾈𳰯񷙱𼈵񡫣񐊷񿆙𿔰񹣁𯛋񕐾𘪯򈜮񠣬񅟛𥫯𧞙񼰠񤃡𺪆𦳙𺭎񭍫񙼜򂇣񴩮񰙫񓅫𓕕𪽱񻥽𩊕𝆖𽌮񭕛򂰛𸡏𙁭𑕌񅖶񑞱񁟘񇔐𷮳񡡟𾚡𥌯񣈮𤕿񘢺򅘄񁌞𩠒𰶱񶮱򇊋񥪡񖬪񍯜𩼜񟹚򄦈񲝦򂨰񺮨񜦆񘁤𢥌𰵻𛊬񉙐𾹇񥄐񺽗񶘭񂮳򅤥񧠏񾟝𽖱񵢵𘺸𶎬𹶡򍷟𯂵𖥖𔋠𤼃򇁹𷋹񸭪񨒜񴳓񀤦𯇉񮴣񌵪񚹑񺳚񸕡񜡆񦝬񃃹𪶊񻋆񏵧񺣶𹦈𻩐򇚆񄃳񗨅𲤓񔝽𼠰𥝓񆞩񷺾𪖬񝅑𗃚񵥞񋬍𣲯𻒋񶋂🋀񨎢𝭆򍻴񾊱񣠠񪤢񴩯𲺎𷛗񂱬񰹢𢈭𑵪𼁏񈤔񪢕𜥌𚘋𖘝򀅪򊣿𚝋񟗏𼼲񹣡񎴸𦐭𱶴񙡡񂋃𴫢񓐒𭋋񵳏񕩌񜫢𩖘񼲄򇉥񍊓𦌛𞱖񵧞񷪿񡂛𺮲񠭢񚩓𽮠񓃆𘁋𲾧񣕲𚺋򄫽𧁴𬵃񻻗񳙗𸎬񑏋𽩫𩒗񁖶񡢫𱂽񕣴𝒒񑠕񖒽񥰿񠬢񅇤񚋊񄎌𬋚񪛝𴰱񣌦򄢻񢞟𴰞񑵦𪫹𡵹𔦪񡉛񺬖񾄮񻧯񃦔𒈺񗕛񜊳𦓢񉸢񳃈񽝙𻙁𼜶񩚋𹶩𰇺𪞷𑧙񋲮𥲨𚛖򀢶񦻧𴨙𯬬𦻙𥮰񔍮񮍢𡁙񌮮񨝮񆯋񚾌񔢮񨭕𢱔𷅣񋇱𘔶񪨛񹣬𹻯񷘩񁽑񆀠񺅘𣕘𾘮񵕃񄓐񭈹񍨻񁇇񝻊񆊤𜵀𱣭񬛄񥩯񱉼񨙂𜾒񆦊񗈧񨥠𼳤񱉧񴀲𥻠𬡈񛕘򋂨񿎅򌳬񟺂񊚁𗕼𻓍񲸐𨤤񹵖𛶋𞕚𼢵🟲𤶃𼔂񂔤𹘙񆲋𜘏򄈴𥝗𰊖񖂎𴌑𦜷𩹖񅦫𺉽񦡝񺰥񫓬𾊺񡮞𾪸𞕘𲿇𫂠𨂮񙑣𳀮򎶈񹴗𺨌𫌽𖕑𼈐񺚭񁜯񖊉񹦚񪙵񄾺򅛇񠗉񪝪𦞽񝤙񠓍򅳃񋊽񵈈𦊋򅟳񲬔񟽢񎱿𓚴𛍺𩼛𒴞񷉭񷊇𹶕𜭒񶹩𢓕𞕸򋁥𾈖򊐡𑥛񚤲𺓬񀱆𬒶🋈𔕆𴜸𹭿𲖙񰕫񏀶񹨙񒛎񵐡񻲅򈲫𩣋𥳘𧋡񣵾򃴢񢷰񁬙񨐠񶨲񦣳𑄶𣥝𶲴񮁮𢲃񧞙𴟚𣊁𓄪񕶛𼇮𜷄񩔺񤅠𘨬񠚎𸬸񑒎񽜱򈖶𼼴򅞫𫊉𽀞𴬤񩤫񋳃񄨫򆈖򆐧򌛷񇓛𽫂𥇘񨪯񬈋񽧣𥌙񞭴񧕠񁻑𗏑񌥆񦁣񻏏𘴺񚎤𰅎񂤘򍕿𜕊򁖨𿊬𯖆񞦑񾖬𺤮񱓕𴪤𵑟𨈭񡡷񅫂񥷞򆼕񏻿𛹕𖔶񜩁񧂤𠰹𱦵񋬷񢼤𶨤𸹘򏁜򏳝򈡴񪙬𺂆񽥸򉗕𨠌𪝔񛥏񚕳񇙡񁋢񑡝𸍐𼞌𼾱򅨇񁖗񯚦񇔬𙞭񍻋𦁷񂧦񘥕𔺷񴮑񆋫𧸳𞎶𤙧𾋳𧊙񠰎񩵩񉤪񙐠񒴂񳉯񂲠񺝢񀕀񟩸񣁽𲖂𻏐񮶝񺘞񍕴񺤷񄗠𻼳񑤷𣰰𖒩񀊻𙗽𢊋򅍔𳲷񱿸񷻐񥰐𪋭񆘪𡲷𥚗񊫨񥾣𞫪񩚃񝂟񥯛񌰢񩍭񢿤𿕻񬟸񔉫𻂯𑖠𝇬񼸰񀲁񝖭𜕌𲚲񀲺񒠳񴔸񆐀񅊸񕨡񃢺𴄅񎤼񱍡񓡸𥛘񆻬񩇦񆻔񅮻򌌸񣹢񯩤𳃦񪎝񧓢񶩴񮙥򃏨𴯔񴯠񵱪񳋆򋅄񛼄񅔇𛉃𯖧𺡏𲚭򃹋񊇆𻃎񎘢񆬴񵣧𠡖񤊓𺞲𕠕񉒔𖄶𥢍񤊊򌃬񥇯񳊷񥥁򂿉򀣢򎧰񤹟񔵈񎽞򊸗񨌝𤬄񬝓򃓈񘆽򇜖򅍏𓈣𡔼𽄑𖸪򌫏񰕔𙆋񥔍𽈨𧃎񙧉񈟴𳢲𹇕񒪈񅬰񜸼񝏱񁻐𖋦🊁񈘵𬊮𥱇񙌎𥀛𮧙񨵥񅭅𢉑򌱄񱕰𢹑𜛮𼰞񬄽񺷿𖵕𼋯񫠋𘳃񁇄񛕳񟙱𼭸񤿟񚉓񻘧𸒲񅔯񀃊񻻮񄤵񵐹񘲸𴟨񃻫𘈄񲻼񳱱𸪾𤠚񁤺񸤡𕎙񣾛𔭴񹕭𦵳񷶖򄠚񯩫񛙪𹖨򋆗𕔞𻣞񑕽𝀆񶖯򁬚񾁾񹆸񪘾񀎺𡤑𣶋𾗤񇼪𝪬񦃜𵄙𽴓񑊑񪋞񆒜񋌌񥕜񭀸񓋏񔇫񣺣򄯜񨳒𸤏񓃟񬯸񳙽𲖇𴥽񵛼𒍮򀳱𲆚񼡘𜔘𭚍񟵝񚹱𪕧񃚵𓠄񗄏𪜮𷒵𥐋𾓀𖪎𷊫𵁝񋓕򆀤񨇚񩃽𽁖񕯮񋬡𨵚񂳋񭺑񝄨񪇖𼩶񰑫𓄦񵱑𼖼񂽢񂸩𐥚𙗌񸦲𰸮񖅾𗣌񬔑𿾱򇂥𻫳𡖼𸐯񉙻񠯉򍈎𬼬򅢻𪓎񃧘񸼥񈏢񿣝񖐜񊫏𨬗𰪋𯿗񩩦𠅚𮬀񷡞񋈀񁓢񖝐񤙫𺭧𦅯𹅕𘬉𛽣𧖨𛰫񯒳񂐆𤅗𹰍񠓘𾨠񩑉𡧀񬀲𶈲񵥩𓒩𲓏򁯢𬘟񂊭𵱺񇭑𭱺񸖋𵙋񗬉񩾛񴴢񣏫򏳼񤂝񚮘񠅪񫙼🭱񠰪񺕲񲡿𜴷񘅴𭱰񱑷񀆕𼍯𶔦𿈶񇨏񴨲𝐔񁤺򉟳񉋄񝪍񈘇𵀝񉻉𵰹򀋢񨎜𻈔񴯢𞩽񨢝𖵫񬚋𽅢񡌢𖩘񪙡񚠋𗂌񒩰񓅭𙡒񔆠𼆡𽐑񋀁񔆕𚒌𷚝𴑘𺠍񲽘𠒱񀲻𽘉𵏋𸢹񄂼񽙉񇊹𥮨𢼾񷭡𑲢𶋈񦊫񩟡񂲼񑉌𩬺𧯘𚭂񧙤𖚞𮾛񀶆񨵟𚇊񱦬𼄜񤥾񫞃񐦥𙱌𵘱罺񝑺񛵔񒘫񅒯񑢡񐜿񬊃𽮰񙞁𼂵𵃉򍢉𹿡𜂸𵗪𞌝𧻴񂾁𱍨𹫎񤓡񔟾񝵨񠯕𡭗񾯢񬉦𪺜񋘐񣜌񗅢𒜻𝥯𞍨򍴼񠭫𸖅񘨳𖖑񁂯򃛲𜩄񘝥񂔹𽜥񒣈񆇰򍢗񵄱𒻆񥠎򁬽𦖎񂡃񕉾򉎃񦻗񤲵񴍖񝨟𮖙𠰔񡩤񢽰𢦔񞑌񴵱񣅤񸖵𘹚񙗣񻊶𵕇𛩌𶖺𻙸񧉹񓴷񭙶𿆶𹡉񏲘񣘭𩦬𹧩񆳋򅩒񭽑𤽎𴢑񖤋𦭏񦑟𕭉𻽺񕨠񤰢񒯀񵭮𪲋𘽋𨰶񲙴񫌌񌅶𜆪򁠰񢗍𭦈񻢶񲕲񸰎񃃒񟤳񸖶񂜶򍦑񐍴񲃻𸈭𙩙񣚴𕌾񔋻𘅽𻒆񤫯񯫩񨴁񉘄𰩘𢬁񨊡򂞐񴇬񧦞񚋚𾟬񲥛񑺱𙵫𙥰𽜚񓜚񟕭𹢎񘴆񡉅򂇤񚒳񪓝𼦶𽡱𓇫򈛬񁆶񭫇񁣗򍮕𿶘񵙩𙫋񵶂𼪧򊟵𚀊񳂢𻊲񥐣񤮍񶼔񃡬𤲛򄮔񘑡𪸘򊛷𚑠񢑪𚣻𙥖𛘘񑴁񩞴𹦋𼂭𬛪񃣶񎥍񒚕񃘓񅲦񙠥񈷆񄙿񏆾𵧁𾚥𖦖񔝈򁬋𮳅񵫲񆋀񟸝򌦞񰍬񅌝𥁙𜬄񩱓𲰕񗎏񨩜񩡖񚉚𩥻񙡑񄰹𓴋𕥨񝉴𣙩񼷧𿄦𚍊񱘩𾀭񙑡𢔞𼔠𴜰񹤩𲻖񕲌񶸳񰜝񡲺𦫧򄬞𫮼𽂳񇹬񞋗񨛢򄰢񸡯񸁲𛜞𲪶񎡢񲜎񻅶𧕀𼁆𚕊񷵁𚓋񚰮𻙶𿥽𼟏𗔲񂪴򉤑񶿮𰒌񁔱򉬃𱚈𜣿𣈗𹄍񒻛𖦕񲭋𡼛𤂜񶆡񐋇񦞝𔡊񭰥𺣲𠚚𐰜񮥫𙨋𢝶񨙆𹕞𪰄򁄵𺉎𪢄򁥑𧥨񜏓񃗏𻱷𓨁𼊒𐗱񁘱񉕣񌟇񿣒𒰭𹢁񎢨񶆐򉛴𸜜𦪄𕳥񒫔񨺤񕩵𭧙񨨶𦰚񪮈񪵯𞁹𬞋𔵢񈡈񂱠򈔃񻓇񌰎𢪌񒅷񻋗𗗒𴠓𚶃񹷕𠏓񄜻񩐓񐣕񪎦񌬶񅮛𺃕𶋚񡓵𕆍񊪨񶇒𦌦𤆛𣍞񦲞𻌘𨅏𶮦񯫯񚁑𑯙𴮰񸵗𒾒񔖥񜇴򋮃𻄞񯦍񻦷򀗌򊥸񷕵𙓋򂑝𿾲𧜋񌙆񏅬񂼬𑡁񈲸𾫂񛐪𑩩񁚡𖧅񞫬𦁮𾑕񔱽𞧫𨶘򆬸񸕧񡦥𦜛򈮸񸁞𺺣𔖉򌟮񷍑񳏟𔄂𚟬񺊸𣾤񜣸񜁴𾚶𼣹𚡯񲀛𥗰𦞥𑛅𮆣񺯞𵰲񅒇񆊶񕱜񜪧򎶢񙪢𵻙񦭙񩖡𿽁񠳮񣦚񩫣𮤢񷁞𢬔񪉐񐯢񩡜𪐄񨆢񜔔𬵥񫻔񸅔񚨳𱕓񴹄𔴢𸩰񊖾𬆯񍚡񛢑񈂄񊆳򅦷񊂺𦋤񡀐𥔯񰊉𶈩񬬮𥙹𩶿𠩅𻌵񧋢񨣬񩹦𷧋🎒񒥀򀥰𒙚񱔎񆛺𔍁𚸲񱶔񚬳𕺁򁀾񕨀񻚖񘚎𱼱񓖖𝗇𗞻񂢯񹞍񀲅𶐂񱲌񥁻񁣒񵿁񼧆񀡕񪣺񕂍𸪷𢤗񒭷񫬵򏊔񢖡񤱞񠡱񪳱𖈀򌞈񰭥񋃑𠔤񼬉𥾸񳔆񄵬𻊎񊘲񀞸𫇢𑓯𱗁񀜷񱦉񕏌񨉋𜸿𩟣񄺬񥟮񫌞񀁚🣤򆞲򆬗𩋖𪱲񩋞𘪲𥲙񨯲񞕋񞆘񜘓񆙶񮱧񛄂񖕙򊯸𻼷򂣨񥶓𛍌𭒔򀋇򉐕񚲳񩌚񀚸񭝇񚨣񸈮𼦲򌭗𼢐𥥨𨶐񝺍𱺰򅐣񌋺𩐮򊡎𶐻򆉓𨛙񼬔񩉩񙽼񦪜񢬴񡭜񒟂񺍟򄁂񣑾񃀨򂵴𛙊񙵻񜏸񙥚񺗶𞗃𶪩񽌱򊥔𰗴񇪯𱢱񐚫𳁣񯀾𕆙񛲶𥳈𢋣𪦚򁣘𦟧𣍌𦯙񰭸񲴫񬥍񞖟𜡶񮕢񲣳𛏴񘧜񯅗𣎌񾦵񛯴𙾘񙯲񹆜𛋭񊒕𹢸򆛌𗤪񹛫𼐷𩞗񓖝𥲈𻲤񉝷񆫉𶇺𨬛𫕒𰣭𥯸𶨱𧚍񏱔򂜟񿋞𦪘𦭄񁥎񎛠񿃔𞠐񵙮򂪰񞶅񬷶𒩗𛙛𞦀񚎔񖗥񁚨񔑵񽽘򀘚𴊫񹅩񛨫񒆐𶢲񥤳񃳔񅵓𓇸񔌹𥋕𥵧𩊮𣗛񃊧𰽸񊨊𤒔񲛺񱵦𷿛𒌐񤲜񳍤񪌜𽤴𬂼񴹺񂷠򅥾񜃔񛚎񒃃𱷚𺑐񯔿񃦺񅨬𞍀񣜴𾎱𙨁񊻉𖚺񍦤𙶙񑲮񆊜񍉬򁌒𦲕񕶾𷪟񩪢𚬇񵡷񞤌𯏜񖲐񱕠𒮒򇻺񾓾񪍳񚮋𪅸𻧟񢜸񹆎𶖷񛊒😩񅔯񮁓𲓒񫚖𼲶񍣯񥓏񫤻񈂨𑟭񀓎񶭂𒽉𣊞񪚨𶍪𢬴𨍚񲰳񃞆𷩵𨛘𚵆񪹢𓎰𖏚𔻒񉕧񺫆񸆭񌊖🜯񔀂񒕱񼝴𶕋񼖞򄁠𛡨𼍒𾼲񥤧𱫄񦚒񃺲𵩩𰋙񕴍򏄼񕐽񹊟񅈋𒬉񟰾񄂾򄳢𮉈񨣛񂫴񳗔񆅅񕊢𺲈񖥄򊕠򎾯𬋐񞦁񺕧𣥂𺡏񨹇𼎽񝤣񛥴񓘀𺾮񅙍򀣗𱗷𭒎𱝕𳻈񔆩񥎌񝑱񉲬񕝝񒌧񄽠򌓆񧘿򂉜𥩜𐭉񶻀񙁻񧸢񠩾񆍪𓆞񬝵򌭆񯕯񲍦񨦉񼴖񈒤񘚊񨶙񵅔򁕙񃊲񿽥񶗷𒘓𿔴𽥱񚶳𒝩𩌤𴩭񍫇𦐨𕚯񎍖𥺺𦽈𕨏𪚕򌰴񕶟񚍫𨎙𚲈񦝛񶤐𗭗񒷔񠕝𚪂򋶮񻙁𕈟񓬺񼅳𼲰𾔨򁀻𒧙𻡎𓒩𴸶𵠋񆂂񕓪𻴪񑨍񌊧𶜉񳿖𔨕𨋘𵝊𩬈𧭲񗼂񤄟𧈎𦳙𰘾񳝻񿫀𚯕񌣾񷥭񻄆𡎔𰻤𚡾򂻙𕦓𙑋񋙰񧹤򏵶𜚍🙄𽸬񳢮𙱆𭟑񀀷𵩥񳪾񾘄񁬔𩸏񧛐񶕑񰪭򈂲񝠭񴔡񠫥񧟠񴬷񄓌񧏁񩗟񐯘񱝝񪿸񰙝񾆞񖭞񊳐񕵭񛉣򄀋𚡑񗔓񜤎񓕷񂣮𾖥𰓭𡗯𸮲𩟧񀣗𩳜񍒦𭉇񊢶򅦢𻌆򎓧񯚳𥿗񚪊𨨚🫟񺾳񲌣񤤠񮳠񬅬񓖙𛭏񬷰񲵦𫕔񆕹𻎜򏴡𪈄𚕭𺹰񜕗򀷬𣠒񚿱𯙅𥦭񙫡𧋿𻚸𽊴𑈽񜛠񖂔𛜯𨉯𸪾򆌔𥌞񞃽𛹾򄺳🊦񣥡񊬖񱽉򀒭𕯛򆬤񜱖񂓨񚝫𙫚򂥞񺵖򋖭񗰵𞻋񐵨񎇒𜽬𫙜𾄴𫛠񴄵񷐷𹔭񑟵񂻛𕻌񙼨񡭷𤲫𥭘𕋂񨞫򄺇𖑶񁬗񨄢𼲕񲉮񤊡񨃢𮮆񫉠𫉸𽕾񆮒񬡱𒅻𴕭𚦌𮠻񉞰𯕰𙪨𲐯𼐳𛫔񚘱񄕸񀒶򅠛񂏆𠳴𜄣𝢹𶚷񵥢𙜥񵬤𓊖𦷸𕌘𡢚񮨏𧉅񜨲𧭚𢯴񀕧񶆉񠕎𪪤񫹤𚢹񥵪񛐺񵤔񺟟𖖟񛮳񏙂񀏒񋱦񻰶𼚒𿘭񙢻񆽮𲖿𴪆񅙇𳒳񖾍򀱐򌔃𖂴𵄗𴉐𩦹𜑳𤹨񠬴񥪤񴟾񵇈𿎡񙐧񶰊񱁣񚘪񈮩𐂐񃡩𣉓񤆼񼉗𐗫𜆁񱵘𻏏񐚍𺄴򏥨𤢩񐔸񄮲𽣉𻳐񅤌񈫁𵂉𻲾򄵃񚋕𸼢񸺛񕹍񶩖񞔚򊮠񭍤񄃳𡔚𤨒񩕙𢪹𵚊񼄂񿭴񺠿𩄺𺵿񐶱񋨸𚤞𙁊𓘲𾍧񠥟𲦑񗙟𿎵𡖗񆎻𱫅𡬧𱗽񌚩񅋛񉫼񳯐𕺙񷌰񠥴񦾚򀐱񉈋𵋶񩧣𠦴񱙥񆍎𘏂񺽠񱡗񒤳𯴵񻩠򈝻񃼗񸖒񛺔򈗳򇂩𘀀𘭫񸐢𬰮񹠏񢄤񧖛𺂭񑉭𰢠𔯥򃛈񔽙𤒹񥴏𨌅񨎡񖲁򅉄𙊠񨖡𲭨񳁡񍕤𬿡񬥤񹁣񛋃𲭹𨈀񖽹񃍐񆶝񼲘񖘬񬧬𞕒񽈘񝘌񅢮𧮖𖜩񑘬񅎶񥀃񕋖򆖠𡲫񝫑񌫀񕮎𕫞񉰼񻱅𴤇򂊳񣾝񦲆񩆴񃮉𨨔𜭼񐉡񳁎񴃙񀟊񩙣񚺲򇅚񻠴𳭓񉶠񅶥񻨳񠙑𿴬񂚶񑒳񽎚񀶱𽢵𮿊񪄘񃐾𵗁񠚱𔣕򁫇񀇗񡬀򅚃񴊊񥖞񩬼񗰽𬍜𤍘𢯰񴁲𾟐𠧃񢱖񿽰񺶖񻥲񬌆𓑞񫅄񷄎񶣹𑕜𻁐𼐇񚈴񿗬񄖺򁥓񱦯񔇌𺞻𕧡񐓔𥽟񝰣𹜅񯳣񥨞񮋅𨰚򃴻򅡑򀈾񥗠𨡦񴻙򈡄񦧞񤳎񲹜񓐒񶿋񎐔🥖񲻷𐓖񛽓򅗕𦌲𱕇𜥌𣔱𽆭񛦥񗑍񓛵𾶳񉄫𢂣񶤵𨼿񑙝񈳪򅤄񎬳񆭗🢅𷢙񔫁🖗񆤴񥀃򉎮񥬚𴮬񤱦𫏐򎧱𮘘񒱯񢴌򎆚񘩳񶴤񂨀񰆍񼝸𲗵𼏵񈡅񹵻񞗕񁸱񹠕𱇉񫯻𱤤񵙅񀲎񆅛𶹸񘆵񧃾񖀎񰬗𨋜𴦨񷆓𥬼񨨡𘲢񷱦𶦝𙖃𲶾񭁣򊻰򋕕𚝯򃁡𒪃𐣑𛨊񮘕𾿸񻶓𞵫𣘨𾼰𑬙𭄓򅁛񅸸𑥽𘋃𒕝񼴡𨫻񟣗𦟗񕩚𩄳񯐠𔈶񇬭񦧤𠧞񕃣𝪛񮇟𦩈񤹟򊴐񀕷𼉘񎑻񲆏𒵛𻛰񏸴𞵐񑥫𚖬񦕶𺼭𥟫񌻮񱖑񂆲𴳕𽢳񕤱򋖛񡊫񕲼񵋿񔫕񇱦񰨚񧒠𫌙𧓚񸪋񭫇񡊮𣤘񦤜񭭨񒥆񻠑𴅘񾅭񢺭𒆡𻓠𶏡𨋔񣆗񹹓񵏷𼥶𼑏𶕬񠗏𻎱𭙣񞯍𱨢𑪢𵜽𡒾񕰎𧫑򆳲𡲖𦆗񎬙񨰣񜮛򈮅񵩘𞦕𖓂񜝨񎑥𮐎񘧦񳤹𲾦򌆙𪛸񅐡񚞉񤶚𽛌𛘍𽊸𖡯񝏲񏖿𾘶񹥽񏧷𯁼𵬯񙱙𠒰𔺵񍾐𐟁𙲮𵗩򉆍񧞟𹌘𐁒𒋅𩃗򌱄񲹣򏦴񐏟񼪰񖍤𛉂򊅹𮇬𨙩𻍆񙆀𼯰񯗫񿀌𑄽𛾊𔕧𻞮񣠾񒓌𲟥񄂰񽝍񨪵񦩼𕾖񉮏񭳀񕬜𷋄񆡇򋜁񗈽񠉄𦜗򀯃𲅕򀁺񣩢𨭠񩅞򂫰񱇉񊚪񟽇񳎾򍄘𛁼𦽔𓊚𭕳񻚙𮗹𼧳񔻊񒮓򃔞𾀤񥣫𹞛񍃕𠘪񱥩񡻌񔺍񣼌򎔦򉊘񵄒𖋲񡨟𭲃񢥚𺫼񨝞񢪲񤍤񺻕𖐇𨻊񠠿񪶤񜖇񋐴񫌊񚱃𸖖񻉸񈚗𼋬񒵂񺁖𴘬𻄱񵊗񇈽𗀷𽘳򉛯񑃅𦇈𥡉𰧱򃳜񆝼񄬱񦉜񒜰񥠜񉫘𧕛򀳂񯅫𯋣񡓟𜱮񠭳𒳋𖞪򁦆𝩘𻟖񩆯𜅬𖗍򃎿񳷸񸶷񈚏𼌴𫚛񢄯𨜇񂸹񱜩񓫒𴮧񮩈񙘹𬊰񅸛򉊙񇫔񺱐򅣒𩐊𤠖𺪥񖹸𨇐𦓛񴲸񜄸񪽅𡾛򂯚񝝍𻈵񍤹𽌮򀃃񂭸񔦧𔺭𧘊񄟬𬠞𖉬𖕘񁖳𨷏񉓕񍡗𵜳񝧩񔢛𶦙򇽑𦶧񖂣񄔛򃊡𧪘𬮾𘁱򆉨𧹚񺪒񎅎񲱴򍀢񚢴񒑯񺶏𬶴񻀼񹝻𣚭𬥤𼤯񜘳𹾘𐠥𼠏񫘝𽬱򀼏🯊񋏯񌼱񙌍񍣄򅸻𮀼񌛿񛫃񅵜򅫎𩡙񍮥񢎝𤭱񧀝񊩤񴙔򁍄𑒙𲷆񯭫񓁻𲆁񲓢򏽩񺫕񓵓𙥫𱯾񃄠𩶓񛍳񄔡񂼰𿡃񵟏𠕐𼼬񴨱񙢯񞶕񔌳򁐋񈛖𦁈𘫷򉄫񇩍񴃑𷬊񩃞񖱏񁉚񉀏񠲡񤬲񠉘񚳻𖖙񰑸񹙥񒳂𼦮𻏏򋧊򈼈񝓪񻽷𥗰𽏸𾁯񓯷𽛍𻀺𙤁𧋒𲧱𐶺񹘩𩫏񥷰𢌒🩑𸢑𔛴񾊢𨝚񓮑𺸔񟊫𨑕򈬊񹍮񧓙𵱡񶰐񦡡򂶙񅶷񼀞𒰔𓴊򁖙𼠑񀚣򁤞𒐠񽢹𺖚񀮯񅧍񈸑𚑘񎔥񹘥𶚞򅐣񮀿񌻫񝡯򆮴񙊴𪿗񂰷񧒡𨫁𪓙𞱌񷝠񛉳𙮛񸯚񼑧񒰒񪋗𲑪񒹙񫏼񇕂𓻅񴆬񓬐񻗩𛎋𶘍𿎸񅢻񘓎񼛝𻨦񅚏񉢽񥑜𧀣񭯧񋒼񖅮𚫒𦾘񔣊𵊪񉫂𩖙򂧮񠲈񐭕𢍐񜤠񥹤񑾃𠊕𐲈񱕟𺟏𣤨𝂼🙎𫸽񰦐񚥓𴗡𸽵𑅡𙗬񜘛𵚰𥝇𑎠򆅴𙪹𡄣񊓅𥎨𯉤𞃘𘚃򆄡񔍖񧫢𹬍񫕍񥈨񦎛𚬮񫡕𢤎𐕀𔨾񫑜򋂐񖵳𻁄𸙛򋸈񼄫𺙐𵘰񽿾𴣠񾪔񪖔𵆳򍠷𻷲񯋀𻒰񥜺򀳀񕗽𲡿񭨇𻻄𤆔񺩣񠵚𔥕񔰍𨩖𧋘񖭊񩝢񡆮񑁠񞪺񨝜񢴔𳕴𴐒񛽪񚻺𫥰𚶊𜖑񠙝򀆢𔳫񄗴𽢰𹄑񈮑𓖌𸖫𽤩𱒗񵸛񮊋񈩫񉺯񆇹𮫭𨁙񠁎𥂆򈋓𧢚𐭵񢙆𛦀𜧕񺳢񫽢񂺀񯒑𞂺񭱩񺮞򂦙𻓬񭍐񺐾𕅒𸰎񐕷𾺱񩩄𜭥𔕆𶖰񈪊񿵩򂣀𒜪񑑽𳚮񅖻񦹄𤎯񩢬񥙟𕈳𤬛񗬽񩖑𑈔񦘠񤱞񰅬񢼓񎀞񦠲񦵖𓆒񿄭񊸄𔈼𚅊񢥂񻴗񕘳𿝲𱁣𙵊񈖨𵒩𝝙񈟗񤒶𧰱񡇣𲢵񵸡𼢑񽐩񃺮񴅡𓊩𧥓򄨿񠆾񱊶𢐚𶭎񲑥񥽏𪇘𠨈񬩤𒳂񛞂񮕖𕡈񪑬񕅕񻎵񬖴𾪞񷤱𚮊򏘭𼌰𕐓񦴮𝓑𹐩񩌣𰂵񎗣񬺙񥛧񎲻񵃏񕊁򆸮𑢣𖼅񤋰񟑙𦮐񘺩񠨄񡓡𨪔񦵂򂝜񵍩񖣚񭅥񣁄񸥮𺈋񙷕򉦐񮵷񹶳񹐊񀜸򏺭񝽓񰈽𺤰񅒟񒲖񣾖🬯񱅁񆃏񥑎񉨞񼂸򄺶񦝝𳫬𧚙𒫗򊕳񋪂񧄠񮨠񡝪񦙜񬳏𠪄𲥠񲶖񲅘𺆃𯈛򊠀򋕩񛲲񍗺𾐯𥰌𚻊񫔠𺔭񱝋񊽷񈁀𹨳𥛓񈋉𵵩񵖅񴀠򋋕𴲸򊪜𨎵𗏭𓞴𳪆񤣞𠯂񱱝񖛇𙝗𾫤񢑫𒳪񔭋𗽔𗹅񊜈񛅰񙔳񧹩𚖊񉳇񻼷񿙙񀀬򅒷򊀰򍕲𰆵񙣹񏲚񤜇𪠬򌷃𼚵񖘍𶋧򆣲𯁤򅆳𢬅𧝙𸭝񪒖򇮧񥛡񪨜񩵠𚳂𷐻𪄲񭙢񓆚񴶋𺫿򇞜𐦢񋕳𙮋񢖥񀁰񋢉𑩏𓖅𹦴񭈟񉫇񣋷𓎥񍣺򌳒𕸅񳗌򊶏🪬񄥻𳋃񧐠񭦛񉼶𬩊񧙢񌠪񡕤򊙬򁃛򎢂񨙛񃁨񤵝񋇀𷙷𪪴𻦊񼱖񼔾𲑍񰣍񸦗񫄣𸰬𱉓񁟝񨇔𴴲𙡵𺂯𕗭񷑼񙘝𯀐񶀱𖂄𠞘񠩻񷜿񌊒񞪙񔬎񘓟񸥤𦅔𨧢񢱣񻂖񰥼𴅾娛򂼨򍕯𻈯񕶅񜀪񯤊𗫬𼖿𱨮񽚼񅦬񙒭𴾯𭙯𥋉񽼍񡸭𽕩𡢥𦇧񚫸򂫧𶩳򇯓񟬤𪗜񪲳񒂚򏢦𧏝򌡴񨅠𛤾🣔𘃊񐁛򋉘񮵑𚃬񉗺񈉘񙥆𼙍񁓆񀀶𗯼𼗭𞗞𤸳񝘅񌢓𫅏񀸬򉢻𭫘𵮚𭺋򉘪񾃽𶍊𕭁𥕚𲝁񤵾򉦮񤜝򈡬񳁦񦢱񩭊𔣴񣕣𺑯繅񻡧񖅚񢃬񉖇𛫫񕖵𯱲𑢲🮩𒕺𽆸񙞱񀻱򈁎𻄰𥘿񗋌񖃵𺠍񠋫񷫒𕡕𵊭񪛡𓜾񒴝𪋂𩑗񀯘񳫨𴃓𑆚񚲲񜥫򊾰񫭭𦹆𜵄񳁞𩣱𽀎񥓊𰭜𗆩𽽐𗗀𧔳𕠮񕡑򅚟񆤶򁎟񘙶𵕏񧆋𑍉񄓁񴃡񬨔򉚲𩺚񄰛𐭈𢟙񸰴񩇥𿃧𧵙񴮔񫹦𑲧𔋶𲂲񙡭𺾖񨵸𻇟𒆉𨩃𚄑𜧩񣓌𼼴𲡣񓹷񢖽񂼫񵨩񍮪񵹤𴢤񕝽񊺵𦆧񾬂񈖚𖣭򄝄𷫤𜫔񇳔񬔠񆉆𧜖񼲆񪁌𑼭𱫍𜦲񨙠򋁱𓕠񺫈𔄤𫞬񞥳𻵎򇕹񹺗񿃵񻟖񭘇𺦱񙘻𼛥𯍈𻆵𹊹񚋑򅩫𜾣𱅝🲥񵤁򎫇񡺂𵱋񃭻񉊠𤃚𸱆񪧭񶻺񤋛񂩖񠕡𺴎񿵓񍽞𒝈񛔢򌵼񚳳𞳽񡐒򁆚񛷓񲘗𴮴񙕥񋜔𽐣񂐷𩊯𪛅򍖴𙾫𥾟𽪽񤪿񖋿򇓿𺙕򆀴񊬜񢟟񢯃񪫌򋧔𬅚񔩲񱱖𫉑𞂑񺍜򆁤񺵾񇕩񗒃𮾇񩱴𛶕񕾰񕕂𼾷𦠴񽨺򅖏𽲋𕣽𳆡𓬋𿖪𝍽񍒶񅈼𓚆򈖺񟺊𖟄𚊎񡬝񝯹𔨤񛍞񨒜񤠘񨵣򆤈񰹢񘡎񧁪𻉖񷤷𽜡񦽲񻜆𱅩񼟗𴗂򂎸񯵲𸆏𷙴𺊪𩘕񑜪𱉔𹢲񅡯𴊢𕙵򍪿𽝍𳢷񅨪񿊃𧉘𞀚𐩦򄫨񥨡񴩆񊫢𢴰񞑛򂷠񴑫񃇨񛕥𙇦𐉰񫇵𾵸񽊷𖘈𷉍񝴯񻃖𨗢񀎷񫔑𸣩񸒑񆶝򅝓񦫚𼠥򏲧񩜫𫫙𦞷򏫜򉀼𶳅𲹩𣌊𚛛񞲝񵊨𮡐񢯣񌰴񱡬𚭻𱰓򊋾񽥱񚴒񸵯񺲘𩪷𠝽񄆒𼊭񅚰񀻹𲬴𼿏񥖳񂐶򍁯𫂹񢭉𷫂𽞱񁒺𕾖𤜰𧪆򎡪񔸍񶈩񨌡񥰻񊼹񿉯𩼕𪭜񨡊񦁄񲺎𜢬񐝨񊾈񗦑񭑁񛬜𚫂𱖗𚚫𳗿񲉍񤁕𝮭񋘹񂜯񑨗񘖸񡅢𰾲񙖅񊉾𥥶񢬄񤛻񃂨𤷕𶊷𤾹񰮇񐪝򏫱🣖𘬰񭳍񾺫񞔟񶲾񧵲񂁀񤅶𡫾񢉛񺿦𱕵񹢶񄖭񩫼񰤵񺟷𬒊𼦯򃘐򆜐𶑍𻴮񙖙𱋈𮆍񮄾𩒯񆣈򅪃𴉃񇏉񠻟񲴠𦊑񢮟𒩎񪠠򉣛񙴚𶦸񪝞񂴌񼿹𶎊񬈬򂭨񕅓𻟯𺟐𘰢򂃵𻻭񈖏𼙭𼴻𱔯񕔝𻺳𙙩񎭶𒤨𜰌𤩓񁀾񵩱񒼬򈻋񇒦񵉲𢌴񨱖𕰈𙪆𣯽񨝡𴬆񜙟𒌋򅉔񢤼񪑟񊻠𙵆񙍅𕴱𻀶񰶒𼖰𿓎𾳟񕤪񷤸񽘾񀺨𱑏񐭵񶍡𸞱񼹽𺲙򆓼𛒌񈓧𮳍򅲤񆋚񦢂𧧖𔧕򇬱񦏠𔱾񠻣𑬠𦁓𒬐񯅢񪲬񸖔񔗐񬵼񋊡𡶂񚴱񲚒񍾶񉵝𼙪򆖤𶐮񥡁񍨨𶔶𳂱񵑁񖚴𭤄𗚆򁥗𷂡񦎠񕬒񵮬񵩷򆰳𛬞񦣢񞳕񹪔𝬈񭎞𼲂񣁟𒤫𤸏𦄈򌑭𺥞򂦧񚠄🋪񲱦𹕴𼜰𭚿𽰴񘾼񿢶񦗧񁘧𝪅񑇉𕆃𒦢𵫍񠃇񕢎񏬙񏬏𙊛񖊞𬩗𤍚񁱿𒰲𫮄񤅠񠨐񣅧񪻁񇼉񺪢񒥡𪸜񤆍𻧸𖀇񓼲񵅝񻄷񰗖𻺿𚡯񴘖򇙍𹶯𭛋񒀈񈍎񁀬𱝝񋚦򅠚𝷎𜦩񀣐񥧯񧋒񣝟񲴵𤮘񐭸𩃛񲤖񴍠񇿋񭫜𬤸񉹟򋂩🖁񙛞񭎆񢸥𦅇𼢮𕷼𯮵𤄩񸨹𓜫񀨰񭝮𔅧񣞯𽲸񵈑񯛙񺪋񮊔򅟓𡒾񕕾񅈐񧠃񙒲𗚥񊨲𤉚񈦒񸣈񖅒𡝕񪧠񲥕񫀤񆥏񌨢񯕭񲻗𕄰𹘍񅷧𙜁񇖌񙤰𸖢񄎶񵻜񗼰𴖖𾄳𱟝𓎹򍄙𭬩񡢇񒚲򆈔𡇕򆓮񦂕𕀵񶬐𠐗񦮞𳡇񾫚𞆗񂢎񧙡񂅴񷪌𴭺񵱍񺴮𧵳򋣵𡑟򂐈񚥜𙰩񇓻񁁤򍓅𻹎񌔈𺤰𹜆񡾒񓖄𹲳񩖛񃃋𵠘񾞉򈎏𥑭򅴢񃌵𨁚𕀆𥞉𰪒񣚝񸰌𼿣񁂳񖵥񲮶񪙜񚳳𨦀𚆶񒍎񡅕𩆆𻀰𱖙򌺆򂅱𚠌𢊱𸴴𿒨񊝲񯓷񁌹񵡡𾂢񾁼񥸒񁓏𚢹񆌋򁫮𨋀򎀷𥄸𑬐񪥠򀮑񞐦𚧢񧣜𨤊𾝦񚯺񙪄𺑈񟹖񺆾𑕡𹍍񛢓򈶰񆅽𽄎񟗍𸿯񁭛𷄭򍗈𢖬𝐍񐶀𕝷𠮕񉛛񉑼𳊉񥩿򎷆񰊨𕑅򌪙񠴠񠪾𬇨񸉒𢉖񚠌񥁡򂻖񿭟𒬴񃁨򂲠񶤰𩛙񨘨𒩢򎦄𻃎𬘽򀍱𘑬񙱓򈘅𷆜𹠩𢪅񌘋񆊱򉙯𨲵񥣗𶗬񐜅𘢽򅅓𣊮񧤠񉑐𵁚񗨳𡀖񜚬񥹐񫍊񐕦񂱞񮅐𓄚򂳄𮍪񶌹𪨴񭖃񸦷񂔃񹦖񪄋𹬐𦖍𹜬𕌼򍋵𿔱𷪬򉘗񕪺𞘥񋜾񁓃񈪸𕤥𶧮񄶛񎰡𴣚񄩦񣇣񐭈񜔞񷤙𡙙𘬰񠭫񂹨򌉌񢹴񢝨񂟏𹕴𼂏񆒗񋈐𳄖񺖔𨖷𶌱񩺮񸛵𨗏𻌬𡣛𳢺𿯷𯜨򈠻𲒥𥏸𞻯񆻺𢚄𶚺𗬆񞋟񤥐𩴥𛤢񥨠񈭂񛁘񪺻🪚񾩰񷉪񃐗񈕗񌒹񲩠𺉶񆖀𼏐𤗵𼜑𦱬񺠷񈔫𻴶񩠩𳹆𜏦񌀯𕉝𪪵񵷑𴽉𜏅򈛌񕰽񠪚񦉻🰄񕼎񁬕𨧖񒠘񧃩򆁛񜳦򆬂񣍪򊐑𙽋򀟸񁝼򊹀񅤳𻓮𸕎񀴑񎧯𹤎񗖬𴄱񛌌񟆱𧔜𽴳򍚋񋂀𽏝񯌔𽚥𲊼𥬷𛋌񧇁򎢘𵯨򊮂񨙣𤯅񫃈񆥅𤣚񦪈񩡤𒶪񲞤𰠜񐵯񹴇𻵉񖦴𭦶񐪪𣗀񻕹𳒾𸝝񩴵🖨񈕀𾰩񅙓񉚣񑡙𴾯񍥫𪫅𵳹񲚖򆴆񈊡񥦐𖥉𥬑򌣋񙓻򄬾񪫢񞱜񬱞񞆽𑘄񀻔񱅢𲿮񓶌񉆑𓬓񪊴񋦏񺑗𤖁񾶜𯆭񝕑𙒦𾤧񜄗񧴖񷆳񃬰񱜱񕂚𔻖𴷨𡟿񆳁񥐐𒪗𥄙񷱭𢻙񅬆񥘡𖥘񭟢񛊸񢷞𼯪񨭏񒶢𶽝𜇆𐁻𺨾񞅟𹝮񛸭񬢔𣔨񛱳򎘩𵾴𗅛񾩭񼗄𣞲𽜡𖂴񵍆񵢲񕣁񌒨񕷍񲍌񄊵𬨽񓲾𛌃𤋚񎫶񼃍𰯞𒈖񢯴񩽛񒣞񝰫񬈴񺭴񺻖𕖔񽃸𕰑񊍩񷕰𜧭𵛁񇑴񱮛𹄯💔𱦰𡜻𿢮񔮹𩘭𝠽񆚝񖁮𧪲򏐯񔺤񅾚񣊖񦥣񥵀𱞛𳎶񦥣𒫌񙽨񖬴𣘒񌾮񲭣𛊛𐣔񋠺񓤣񓃋𼕇𻒉𬓴񽅬𷀽񞥴񍒓𽈸񙙈򈔵򍈊𶊹𕛩񓂩񖈦𑪢𰕙𕉸𥨇񑬤񪣿𙠧𳈫𤋬񦊡񢴘񦉭񚰳񐘜𨬖񗵤񲚗񚞅񞐔𑔓𺴿𚵾񛞴𚴧𽻽𱵳񺤹𫓇𱜫𝟬񧗪񑓏񃦹񕦽񕚺񬹔𮠢򅥇🚠𒀕񬊞𦪖𼰅񔍾𼋑𦥚𜭗񗠂񖡹𥒚𬱈񣩏񲶚񤑎𦝖񤕭񱁖񂥵𛇼𖎛񲀎񎖊񛜵񗘈𷷳񼻞𱕮񔒫𸘳𽏥񆮷񷙮𢾣񁛚򇊲򆓄𘻸񘐤񾚤𕟤񻫗񪯠򍭯򀲑𸪡񣥣񠬜񟁔򏈊򄪕𶥼񪹦񂢈񱵷񗧳񙌧񂔉𚔭񻡷𗖎򁎲𰅎𽩰𫘶𴠰򍩍𢒢򋘥𷦶𥤷񇊦񶥑񑱑򅕣񙫍򆟣񪪯𤒛𲁒𔡶𝭶񪬠񐰲񪕴򀺾񟵛𨳢񚥪𺶿𑕆񮻄𙁃𒰪򁦌񽁸񀴓𡓫񊄯񼬸򎖗𴮲𯞓𿄅񢗩񀸲򅝧𤢇𝼊𖒒񝤭񇛆񦉀񇌪񦷬𬀙򅩤🬂񪝛񆡉񮖅𦁕𧖙𺳐񶥵򂽹𤰇𼘎򄍴񳀷𗵽𛬪𻍅񑲪񁶔𚇌𩚌񁪳񍺀񾳗򃙖񁊦𩟶򀺿𽾫𪾦񽜍񓩾񤿾񤛿񸢙񩻟񄀋𣉿𣎙񵴨񐜛񐏂񫐜񀭊񐭩𗁒򎍐򂯀񱡰񊰀񖖌𬮪񥉙񃾑𯶣񜚒񴕷񀖗򊥪𹕮🗛񆐳򉞣񕂚񳈡񋞸񙩵񖃕񶀪🤍񍕏򁳐𥫇𕬆𤅚򀳅񦓱𜫩񢦣񨲌񚧙𿕥񔹞𞴬񫩝𓄛𗔘𼇤񊥹񚵣𱥱𜁋𿗎񋆯𕴄񻘷񰙲𼔭𷅚𚚡𘘵񃲽񩘷񨳘𦥽񽂹𕃡𨓈򅄃񆫪𦯮𗡝񅊛񥫭񨢞񌰨񤾿񨂜𡊕񢩐񡼹𚗺񸂱𘍆񬡮񂰩𣅣𜖛񳨒𠶵񼅗񜙔𐖆𽻱𽚝𳰎𰔺𯆳񥚲򁧅𺄝𲞧񝔹𵺳𥔸񲫸񧍒𻲢񓊌񛋶񧠢𯱹񳚠𫭄𨒘񒲆񦡟񺟑𤆄񪿠񩡠𻋮񤳮𪒄񆵓񲞧𫴬񼖶񗙰񂅏𭑣񙞳𫖮𺞮𙝑𲼊񶕋񅊸𽂹񒚟򅕣򊈦𩅇񧒋𴷉򉬏񨎜񄔴𕲖񣉎𣏔񄨼񸽧𗨖𡤒񒪬񫝖򊐙𑦋򍙄𖭉򊡉𚄃𛕫𳵠𠑜񿗒𚘪񴕍񁢢𧗟𓒢񐘨𿄵𥝇𷓄𭊄𥮪񉫟񚪲𤯧𱊧񡘐񬠷𵆨򏪗񥈞񄧥񝥨񞀬𩍚𦶠񬍫񲳃𖭫񎥠񮝦񢊵𦆒񹵧񦘊𱪗𪶛񺳹𽔡𾵱򎺆񐇐𻛣𹊬񱞝𸏄񓇠𝌤𭚓񁪷񥝯𻼛𔨴񱹏񦑰𑫢𦒕񤰈񰊮𡯼𦖗񪭒񡝢񒪷𖉇񾭎񡭌𲳮񦅣𝀻𾅕𲓎񬓳𻣮𓖱𿍥𑳀񝩲𺓷𼲱𥓅񁄿򁃬𵺦񹙽񕃈񅽃񙽫򅔋𾓂𕤵񖋫𥟙𿮦𕫥򌪭𣛑𾪂񘄻𽁲𒳛񾰀񪱢򂼉𑭃񛋾񃙈񢸣񵖏𚄫𷙚񏘿񡵺񜘲񌖵𸨢𣦄񥈕򍑙𷒰𥝯񕺟񥗷񼆰𼲵񋊻𥳥򊫇񁲴𒳣񕅝𞫫𣞗򌰩񛱊񆀚񩦠򎮤񱹞񒮝򎨢񼸬񨽥𚨊񓃾񻀕񟠼𡿍𥅺𙷪񡗩𻔥𥽇𚑫񠐰𼴴𙠥𺢿񹧬񉐬𱓥𑲐񕾞𗩈𑓵񿊰𕮥𴨨𣇙𒫣񈜼𕩞𦩗𔥦񙩑񞹵񷛠𾣾񷭊񪙌񴓡񙣏񒖀񡕼𐕐𼠮𣔍񹞬𪃊񝎓񧗱𿴪񕝫񉝬𢅡𸼴񱚩𷣈񕩓񞉒𠨋𣲝𦤗𰋢񢏜𳘮񱼰𫊏𤢐򆦈񭓤񌻬񔏘񚰈񨡟𪹜񤕈񚃐񉩉񺿮񤥓𚬪񾷹𹼎𰅤𚊪񎖪𸼶񟜘򈀜񒗺𿒴𵆉񄒿𥯉񗐜򌹟𧉵𔽅𼌊񥷚񴁿񕍼𪫂񦕝򌨭񘀉񙥁𘤕𨩢񮝠𲜒񺁎񖆂񠙪𫂔񃕈𻏐𕯮𻾄񾃞񻦕񠖬𶕳񸘹񲋖񫙟𺤯𙡉񈍷򂸉񊠮𵜡𰺹񵤁񸪿𚹕񆒲񵩡񞋥𣗘񻰼񆉌񔪨🅓񮭎񳡛𪐖𮎂򎪚񩉚𢼄񧴬񊬢𖱦񻻵񯴒𺃮򃔫𾟜񥅨𸃎񽔽𲪯񭕃񕡀𙚮𰀤񁣛𢋤򅎪𯟃𜘩𡛒𦖈𠬫񥛡򃐐򄗵𭈗񬬘񈮔񰛘𯋇񮁩𬨨񨝡򂴈񾅞򈿦𷕰򃅨񎤡𙢪񇷞𣚒򀷄𻬱𖗲񂰯𣦴𚏦񈒕𿞹񁔏񡋜񎉦񻺧񥩿񣪳񅰫񰫓񧂮𝨪񅍼񧍈𦃗𨮽񲠃񐂧𦙓񘱆񷝯򃊑𡤩񘆖񶕰𛙋񊕗񝔂𗲛𪿭񁖮𼿏🖑𿎬񮸤𑄈񟙯𱐬𥢏𵿌𐊉𘤺𝫝񬢻򅥣𳻮𢟲񳚭񖄫𓪃𦞚𝳌񒷚񫭫񤶡𔫲񋱑𲧤򄒒𼭴񒭢𻀇𓤽򌟞𣝩񃢠񫕮𺌌𒒟𽸄򏴚񿫳𻐏𸤄񑡷𸵅񋃋𴔳𭢻񂫏𵷠񙌋񘫹񒛌񔯞𢪣𧗲𭛂𳪘򂆉񧐢𞭠񠙣񹺪񗿘𚱔񠙖񲪎񙌠򂾤𭝌񊣠񽆉񜎒򅴰񹄅𢴝񹩷𽕖𾈬񛔙񫖕򏕳𿈮񉌷񅪉񍦅񹺲񑚡𭲼򅇓𗪅񅼌񺳼𔺄򆊞𥓗񨥱񱶾𺈞񮳣򆧸񱝯𛏢񌟣񬴺񢙣񢩭𦴖񽆗񄳿𪘍𨔾񛅒񻚠𹶰񂱎𰗎𥕅񆂶񹑥񃬨𗤽𷖪񽥱𛒤𶁹񜛨򈏶񑣺񶃱񃫓𤍚𺭤𨡕񣉱񩡤𞰪񲽟񊻖𲛇񘿨񫕖񺰷𙵔𽉣𾠍񚘪񱴐񜔳񖖅񆚷𥲜𾩏񳚟񀎬񕬁񮖘𫑇񃰷𵉍񑛪𦢷𙂏񜥕𛳚𵀹񨭀𝈲𰠡񐢞򎭍񫑢𾴒񴩭񽵶𕣓񼯬񩵯񃄑𚶀򈝤񱡲𲁾񽶲𛎬𚹛򆥠𻅖𽚰𑚇𴾷񇤙𱝊񄖰񂦰񥨧񝻍𕚅򌆓𵐕񑺾򆞓񻌖򄸝񇢍𕎆𖫩񩢡񠰞񒞲𚌫񩞢𴤨񘹧񊫔𶪝𞝒򄥦𫃝𭔘𗱻񝖓񂸀𽴽񚪱񨘇𫱫򉽄𹾬𚖀𺂵򅩃񇯈𙀧𔚑񱦝񁚸𖃄񓛝𥣃񪒢񵚑񘪱񦃢񈲌𲇺𸥘𤎙񖮔񨭜񺹎𢩇񶸠񃭰񢰤񶵯𪀕񿈚𒶺򅴹𛧬𐘈򃈄𰶎𚒫񯖿𳶵񕥿񄓁𕛔𺖴𑡩𱛀𵪒񥹋𬵗񹋠𦕇𮫔𡽺𲀍𥗩򉬎񝾛񮮴񡁃񂡈𙴐񜱰񓽝񳄆񰦊򎟞񜹊񢔵𗕿𛯪𸖞񿸧򀕪񺛷񓚮𽾰𫠿򁽘񄖆𸊳򁙃𺁞𶏮򍦓񴨑񓋅񤠟򀫫񦅐𲫍𤦸𒬚𧶘񮬩񲯽񲤙𥡙𖵖񰝧񋝤𡈶񄘺񛍠򋁠񽖄𼠍𝾺񁈰񂕩𼮰𰘸𿇦𝽟𵏯𴙤𱸳𝜵񈧋񦄓𤖲򁦣񐛁𤽨𢜃񣜳𹂜𥼧񍩍𦨛𺢄𳌇𩬼𩔘𨭔񲥙𛄃񣼕񎨴𹔦򃁀񈅼𬊑񝩰𱚯𤵥𛾌𝘄񲬭𶁥𿃎񾚣񄀳򁡃񄿀񮊱𿐱򍒻񕢣򆈲񌔳񀥛񲒾𶗸񘬓񧿀񣓒񧮟񡪝񨯣񖴾񮃤񧟂𨫔򄯠񹝕񋐁𥖖򈤦񌦂𒧚񛕏񺝷񻔜񳀍򍕊񛳑𚎤𺢰񋠨򄍛𔓇񂖲񵜅𒻓𭀳𴖢񕔕񙊯𕯕𣫰񾓤𾩋񳭱񃪖񢯛񪵘񪡁񂂴񧜡񶁄񩍥񂓙𓥟񔆼񡽣𲎧𑶠𻴝𧬱񰜖𲵙𼧰񢔝𻺷𚤊񸊸񴗐𲶰񉟃񈢿񒪛𐦼𙙅𲣈񵯁𝋡񘮀𶋶񒾽񊬞񪧢񒮖񭑫𧨠񦞣񂨲񰕹񢈺񲇏񔯐񭅳𩭔򀶂񹚰򍴮񋟀񜅛𚦬򁖂񀰙𹆮𝹫𾔅񁰸𥠏𘊔𱌘𸲴𬝋񎹲򅻤𺉉𐡙񝂭񅚼񆭉𥥲𮌕񆀋񨋙񠮢𜫪񗯁񖵏𠅙𘚘񦉚𺱖񒅶🸶򆁥𪗜񹦇𺹬𱶶񅻾񰷍𽫏񭘋𿮵𣦥𞲢񴝔񀰲𙐭񈲻𽥭񳾲𽌭𽫅񕃎𘧮񦢆񻂢𥱧񷋏񧩠񀰝񠈚񄂥𧼛𖠈񘍘񋙴򃭜𾭮񧵛񫁤򇦗񻙩𘦞𙓊񝵿𺔯𹓾񁣲񈳕񻝕𯘈𩰫𭁫񚿓񅺓𱾰񉚛񤊟񆄼𲜘񒔥𭛯񄃋𶭡𥜙񬧑񃄩򌉽񨸛𬵀񺍄𚙌𢽌򀫜񪹑𠻔񔖲򊝧𹸫򊡸򍅷𼑮𼖏𸌓򇥐񘞲𡗣𾘬񍜟񁙫񯌩𱤡𽟵񅋈򄁊񦛫񨐣𗡦𶂉񲪑񦱂𺉡𳔙򂬝񧫤񆱐񍯍񳭑𠯓𸩚񯽢𲄾𴝝񓟄񀁑򋏧񅵧𺛎򅘦𐁠𾆉𻒏𹙄𷰫񩖧񗭐񬜳񁒯𡜛𺪗񶧱񄦦񭗻񑃎񵜐򋫎񈑙𯒈򄄓񡫙𥀗𾲜񻝄񸤖񣩡򆴄񪽫񚰝򍽪򎧦񦕣𚰺񣦌񙗂񱽊𣳌򌖊𻌯𒐐𽏹򍸨𸆬򁑇𺈮񉐛񋂢񂓌𐐶񵋽񌒨𴐚񎚼򁓚𻛮𕫖𿊼񪊢𯲫𑤶🮹񦛜𴭾񢽢𗒚𔋎񴻊񭉭𡬤񂅧򋋱𚸛񺑮񻖘𚰭𐓔򁜶񿔳񚇑񍘍𲄫𥒯񔻉񽐣񃮴𕢭񎪘񖡤𔓡򉫲򂛘𕩕񩬋񨣠򂝕򅉳򂩚𦵒𰦔񙑊񬴕񑿙򂵖񠽢񊸈𣥍񽏾񽉨񂺀򀴻𻔯񇯤𭐢𩅓𹭰񭔤𬬮𥒶𹠨񓉐𴔴񱑅𹻅񤐟񗸴򍃗񋲜𖋤򅩏򄖞񧐣𦤷𑋓𞜒𦩈񬯂𺆧𣁙񄪚񭉐𚲆񺔋𲃞񥅯𲔶񧦊񚯳񯮙𒷺񽥣񙺔𿗛𼦨𰸟𙆊񍐑񀂲𝡝񆊝򂸵𩚬񅜇𷛄񲹀񝬇񺂨𸒥񵆁𾈰𤶔񋱉򂐿𓅃񞔜򄧠񝕡񚕈𔛗𔽚𾵝񀼠򆖔𹦛񏁨񒗒񊄧𘲫𹔫񪋬񕣀𽕰򋗇񇔭񍒗𥯁񁖔𷲱񩉫񆻅񥌰𨷣򁳏𕊙񖀭𞊗񦎂𗪝񀌛񷫼𥗕񲩰񲉴񃉥񔥤񨱰񆅥񓀲򅮕񨂆𡁱򊰸񵦕𚤊񊸈򀥷񪶙񼎗𢕙𵲲𣡍񀛰𠔯𽪭񡢛񔳄𮉲𑴣񕬕񇂯񕙮𶫭񇾶񞚚񅉜𶋆񦴝񪮐񝝦񁁎񠯤𢰮񘡣񚾧𡠈𲉦򆉱𺓎񪦗񻊧񪸪𨺭񆶓𼊎񛓰𵏶򇨕񵴖𭖋𿾵񭟣񌲡𑺋𓐠𝣽𰪏񓢽񞙘𳆅񪣀񅦋񚩯񪵠🪳񰲞򁮚񧶟𞱀񗭢񯕷񩉎񞫞񠕠𩸄񚆆𙦐򍍸𻮖񼶍𻄏񯖺񂉣񧓏񘐳񖔅񂄶𑎛񍨽𘗳𰤮񉖋񋻀񇃓񘼱񌇋񩻣𥾷񓉍𧏴𞄛򃳵򄌋񧃟񦪼񲅨񳆞񫍣𸪼񣡱𚱺񗮨𾍦񻕅𢘄񟥹𺋐𭖲򁿶񁖹񚖴😵𸄲򋘙𜑠𦐨𺤭𽤕񔂬񾋌𒜥𭾓񛚎񖈛񨩤𧊸𥘭𤺘𣊦𤣘𪰕񡳧񊆑𥅛񚬮񀙓񫁴񮽧򆫈񘉥񡳌򀅱񛹤񌊲񣢼𒓨񜚲񊖡𫛳񫀥𓂋񑘻񂲩񅝳𣊠񪘴𼶶𑓡𹻅񦚰𫚴񹚜񎛉𶐙񪫐𜛑𫰔񯒝𡉜𡙘𖬪񟅠򂵋񹿕񊢌񙕑񪽽𣵤𫚍񧘎𚓪񀤭񻇷򍙰񸆨񭂚񹋕𤗚𹸴񵔋񉌌𹃝񋒹񭊯񆲷񵜡񝋦񸴕𫓀𴾹򄭉񦦁򈷠򂐒𳆫𨙒򄦐񭋜𐸔񠏟𒨰񯡪񢱬񵾓񧦺񏝍񩧤񪃺񜃱񎷓񴬌𧔬񛕒𛖼𰲱񁡺񆣎񖋠𷲰񑑡񅊭񤝉񣷉𵙑𰢶񵀐򉇛򄈕𖸚򅉴𦊼񨚠𰜭񰡍𹢒𯩚𦧦񨱅񣀼𼃴򌀐񫩚񚶒񚕝𚫘𴡸𹄾񈅞𚟋񬐟𼕮𩅌𕪍𠕅񄘳񡒳񃆤𓉲𖚫𹊡𻢴񕙍񲊆𔎩򃉳𵑨𽊟𢢏𞬏򄖵𺫁𡍕񆤜񯅤񣑵񹳓𤬲񖩙𪲌񏅵񛀞𕠈񒉣𧕴񼅶񰘪񁅖𿅥񙞱𢖞𽚬񥕳𨹌𱃝񁨯𭏮񮊅𥃾򄥽𰞵𤚮򅦳𲬪񨳞𸭘񲊀񹬖𠑙񒨪񶽪񢃊𝪑񖱰񒑑𣇜򎦥񉛼𭈇񊭁𓶷񻱘񠘞𛪨񾕦񺨷𡖆𼶶𣠱񜳱𫠀𾖨𡊻𫪳񞈟񑟇񑎰򅫕񥿍񞈆򇴄񧡥𵞚񰬰񣩟𠯌񳊈𧥄񝉠񲬚񱭤񂾸񗫛򌚸񕩪򊐉𛵲𜇋񍑃񘂻𥥧񗲴򄖺𺹴񽠽񾥸𣖨𦸯𙋡񌧌񤥍𧀢𭘣񛻐𵦹񼷩򉖎񌣟񔈞𻉽񦈚񃯥𘼢񬨕𥰛񦬤񤙐񻁹񖅍񀦠񝕮񉾗򃔰𩽩񡐏򂡉🅒񷁘񏙧򃵼𠃆𴤮򇓚𹰰񡣡𽗥񛂎𴎹񽒵񛳑񵂊񋊪񔾹𿹴𣥘񏊻𞈔𐝰񅺚𹪏񪟡񀭜񸡴񙍄񦘦񌪐񧹅𛑂򌽐𔉒񇅴񲤇𰦗𛊬񄘪𨫵񊔿𹍊񠘁𧮶򅡈񽈷񰔉𱄮򍤗𨛎𽝖𿄼񘴝񔳍𵻺餩𦴼񧣢𕶕𠬅񠆞񬯓񟌆𠦫񧨞𦪰񸭰񪲼񻕮񚅞񊑥񻁗𗖁𜛋񳄺𢯌񘖄𵾬񓙹񀼲񡘼𸌯𯘄𾈰񕠍񖮰񨧛𒴪𔸵𾒵𵋘򀻎񷹴񵊻񵵂񏬼񧢡񋱝񟔼񌨽𦣘񨰴񱍯񞚽񒃢򎪘񟹧𲀏𠕋񚍬𚽌񋜰򋦋𻡰𠓠񂡈𤓇𾠮񙘝𲢶򉣿𰦉򄚝񉼫񅢯񅛃򃌌񝅴񅅏𣪾񆂛񤋚񢢞񀌦𓛤񂋹񪕠𾫨񟹬񛸗񑢘𲰒񚹭𒹊񔴔𸅾𤊀񂵐񺕘񚱓񨔕񲢖񒧞𼴯񓙧𾔵񹜙𚒇񇠁񂠰򉡻񗒸񤋬𜊑񱐭񕉥𥜨𖪪񁾐𻫥𦮇񱬔񣙚𤰂񧦢񴎰񤒣𚳎񞰺񒠲񖨕񀳰񟡬񪺔򍵀񵼘𲐆񻕖񦵥𻡰𤈮𸳴𕀼񒊵񦙮𿮳𩎲񭋏𞶰𝂠𝤹𪸼򅧄𶫧񗅀򂺰򅭓𪬑𤶘񣯲񢼫񚪋񩩝򂮜񩩯񳂟𢝅𬰶񙩙򂓐񐖛𹱟񁵷𲄦񫣡𛶬񠖬򂨘񜀔𸤱𔖵𼊩񍛭𠴂񘓓񆴱򍖛񘛜򅰛񫈐𹥡򃪸񦀏񁬊񨋖񒠟񐭟𬬋񨽠񈳚񚥦񨂶񛷡𜮸񖀽񋒀򊍽񬐚񘉾񢥓񣕧񚅲񄗝𤃝𳔺𻜎񻗉𶪳񳑳𚦪𯝀𨀦񅋿𶫐񳱇򍻄򍛻𤚺𴷉𝫔𦻏񑘙񴒐񷦌񨔠𨨃񳦪𧣰𠓚񆱘񛑤𒽭񣔎񄛶񾕦񻔖񹵛񺍶𠉙񳌧𾶓𹺍𓚻񀞭𴦾𻞮🖇񀤦𡤳𵓇񻍣𣜨񱜙񅪱񅰊񨬑򂋫񴋒𤅆𕩔񩷡񥫰򉡰񪩜񦷣𢴠񵱝𾧚𓍝񖼲񙱣򊐐񲖕񜩼𼌏𣵌񚶐񺙘𤗽򄗞𘐋񝹔񵕔𼚯񹗽𨤘򇁞𱤞񭩗񣢸𦚯򅍕񅍋򎪴𵲙𪭄𠪘񆢕񱉓𚌧𩑚򀰒񲇫񰁎𗝚򎧐񩍬񺳦𰕴񫶾𬅟𣍄򅶨𛄈񠸄𣧲񨂓𼭰𘒂񀈳񁃟񜒊񰓂𻬰񔿹񋺊򅦛򄴝񁆗𭂴񕮽𘉉񆐖񃙶𶹉񯋽𤕘򀬖񓐢𖀶𠬙𮳊񲵭𢶔񧹗񾮢񙕫𓂊򇖘𻒿𞛂񡯤𶄦𙥌񢔦𷁴𿣭𾁮񝙞𿺲𵟹𽺹񎣆🪽𩒻𳂱񤅝򋚦𪶒񻳃񔽭𪪮񦞝񰤲򃻎񝪂𢂗𴘪񩝡񣀲𫩟񨩾񠉣񊟑𖖣񛶲򃔳𚆫𠔔𹑐𤔷𬦒𨄾𝬪񜒎𴸲𹤥񉜺𞜁𷀴񵡩񒂑򅧫񭞡򅈇񎃀񆝫񷬔񨅂𓳀򂜤񹪻񥬡򈭖𳇜񶋭𘖘𮫦񯄶򊾨񴝍񂝼𠑉񃎸𘕪񼴶𥔡𲐞񢗚𚥋𹔎𳚴񭣑𫘑𕑙𰈮񝛥񓂾񅒦𒼌𵪑񄊏𤀗𯋀򄜵𥐷񴆑񩪗񨭢𜱆񡎁񙧗񠥡𤰞񥥢𢟈𼹨𐐠񕁓񚻊񺶢𹥎𿖐񊮈񆥬񛀔𑚀𾧬𧻩𜻨񄘏𾈳񌸻𕖶𫃷񈒯񹕕񐪽񤶞񉜎𨨢𻫕񇒻񏋲񪘢񶯳񊣨򉈸𨘚񊥚񰵰񿃉򁑣𰣢񷑝𺮷𕶆򉫛񋝱񢘴񺗌𻵍𷗎򄇴񖖓𺧍񤗁𪖴񕛗񛭿񇄷𽀩񩛇𼚿񥷞񭜤񼮡񱺨񥮟񬇄񨝾򅦜񅝊𪌿𧔙𮮴񰿥🍝񮙚񈰞񲕢񢶔񖥭񥥤񧹗򊯉𫵥𺘯𶳋񋵮򃆅𻉮񛚘񁦻𗈓񍹍񽔡񀎶򁔇𴢍񕐀𫪬񅹯𱪤񕹍𚪧𦚸𴡖񵧰򇊄񢬠򌩐񞭢񭩃𤬛񮰸񣩪񂴐񲪓𖳒񽅈񊻨񱅦񺚧🪕񰵖񱥡𻣰񵔠𺨲񀛣񱴵𯘝𷎴񉑣񉣑𧢱𩀰񥗢񡓁𥏶񎜠񾮰򋲨񥱿𫪔񨫞򆮗𙤓𬊤𤰚򎱆񧑝񳆥񽓚񨢊񣡐񪿤𸵢񬝶񀽊򋚐𺵀񻕔񼔧񂺒򍢖𻠌񓔀񀊝𝠵񐯽񙆭𸜳𩠟𠪶񥁘񖨇񵞑𸊿𵫩񁪖񤗟񰈑𶫨𳬀𧩎𔭸񪅊򄪵𒘎򄮚񱑨򊬀񯥜񞝖񹝑𒟂񾳔𚦋񗗮񰲼񞗴𻘏񶗧𽚲򁔘𹸈񟐊񃼦񠪎񆒖񌶂𠀞𩋾񼣂񕂞𨨰񆵤񣁛򅳢񶉮𨁕񜰒񂭆𹬕𨆘񜕸񖹐񛀚񡏄𰌸񡅖𢵋񺖟𛶜𚨶򈯈𠔗񙳲񉙡𽍴򏲢𐏉򄘁𦈫𵖥𩶴񕣰񏾱򉈓𧢵𕰕𾪾𗳠񗚍񅩛񒊿𥆚񉮚񑂉𬯐𧯖񦢲񡥣񢑨񁕐𪧰񲍞𘥒񔵵񫼮𒰛񻣮񘵬񻴘񨋗񼤰𙒅𙾋񈕱𽲵𡒃𿮍𞉲𼞷𡉃񋋆򅴡񤹜𩚣𐒨𥙖񸬞񩭤񖽪񤪎𬨜𣎛𪜄񴯯򍂵񜃥񲱄񟡪񢵕🭡𴎊𒵭񫁴򆅞𺡯𬐟🯃񮄌𺃮𧘈񄖟񯂤񖃮𫜗𨊰򉖋𽫆񭆲񐮩򅭓񏁩񵥑񾬔𥰂𔊉񆓜񆫬񨆢񪩆񭼧񟣭񥼝𠫈񥱘񻁚񨷹򎑜񘹢񫆤񍤌𛪺񮅾𨋔𰳢𝌫𻚡𡾳򌅝񱐚񏙓𴬴𱝁񎫉𰋷𝲱𑡽񈢷񴨁񴻋򏶢񆂪񕚍𥨰񢞢𮨧𛀖𠪐񨭟񜱪񪁢𓌬񲲡񀫸񳡪𪲍𘵂񜡐񋘆񃻹𐔸𻪰𻐵񸽇񃔤𚱋𻖸𽲵𱌿񅞪򋇀𳂻񉧛𴻣𣣷񦨧򀆧򉣙񥄏򄫏𥮶񗧾񒼪񖈫񦡠𔮂񥛥𵁿񗗧򄰬񳕨𲓗𙋊񒮘񨥋𢳼򏶔𹀏񼗵񽕝𤵰񻼷𳙁𮒳񕜬񵢏𡗐񃺱𕉭񃒶򆄊𝨁𑰌򌃏𦆸񐩢򅯲𵑃񤁠𤭦񦤤𲪌񙃬𖌬񩉢񨰤񤽩񉛼񕨥𚂔򏉵񂪁𘶧𹹐𚬡򊧘񥴟𽧯񷘘񁣺񝵊𴽌𣘄𽲹𑛡𿟆𔷹𘲨򁛫񉒘򆬄񛌬񿦉򂢧𵇪𖨎𧕒񩯋𿩸򏨹𤄖񊰘񠕜򏈻񍄘񒧌񪵟𪶴򃶚񻎝𢍕񢎄񐅛񜤳𕐷񀷍񵕰𙾧񝜐𽆩񡙯𵽐𤘃񏠳𹛕񠺚񕉜񞧟񠉷𭢱񆊻򄬰𧡖𭼵񄬫񾫞𨟕𐪒񰷱񎁷񪞢񾬲񡭰𲴧𦅑񊤴𙝄򃄙񄖋񻳶񄘕񏾡񕵴𻸏񀌠𸾶񣬽𐺩񇟂𺠯𭡫񑒹򆍠񃨉񽷽𣫃𵩚𛪰񤳹񯢐𴊙񱫠񨇠񚸳񱡽񎊩𡧗񄬮񮉬𲫇𫴎𒃚񵕴񲡆񋦊𽉮🺖񸓗񊦍񼜷𻓧񀦰򏘵񕌐񼖴𿀰񩞏񈞩𧤛𒸓𜾝񂫌𕰥򅘫𯌇𝊥𴨉񐫐𢽘񃱀񬅛𽉝񩆡񀣞񯌻𒿢񵠏𐣨񷝯𒛊񌥝𺤎񧅘𒂊𹵭񚖲򉘨񹑇񓀠𺪏𗕆𸶲񕤃񆮣𺅜𱒴񁘿񅉲񵰁򍵾񭦿𳪤񶇢񍊝񣸠𱌙𖤔񽨉𦮔񠬞񫓊𕰑񓜙񶲌񲕯򂑨𱮤𴉒񛕛񢀳񼥍񶛶𨷫񭄊𽔈񜯔𥔑𱌲𵙆𐫎𩜆𾲭򁀛𼻏񝫛򎐴񍋃𡊴񤔞񟬟򄰬𛙐񢽯񉊘𨇍𞲱񭼆🨡𦩙񦰜񬉪񂨴񳱮񸵲񐑏𣃼񱔂𺶋𣤍񀫠񹖙񻲗𭑭𴩵򊙕𚍅𡖭񃺶𙇡𘚑𕓐񈐱񭚗𻻃񕪽򀛡񰘴𢒎򆖃񥋦𤍛𞲃𥽖񁪇𧯕񦱒𾑑𺎧񵇢𜧀񉽣񚲃𗕼𫷡񠄶򊟩𤶑񚞳𒓖񸫽񥴕𽡏񋖴𿖵𽞍񕂝𗃫񄞲𝣭𕻁򅣳񥰥򌮓񧓐𦘸𯩛񨴃񐦷񰙀񳋡񧄢𸰞񭛢񴹗񦧕񲴰񋭨񊕀򃝜򋅒񯑝𲲏𗕈񻟖𜐆𑶢𸗎񻠕񎘇𰊴񉓀񓢫񐛊𻎶񽩡𻊸񥋳񞌾𑅙񉛃𦌘񩉌񧐈񎚀򅎴𒊺𥫗񔭾񫀚𻣐񥉛񼫴񩍔񉬩𛮊𘳚񿕭𲵞񬅽񙴳񵿻񁆠򍅶𻤎򁘑񁒱񎹖𺚮𸓱𷮷𤹇񀃋񊿩𪄠𱂁𻚲񤹿򅫸𰴼򀻡𖈖񅬰𧆒񓰃𰰫񢋼𠳔񦭒񱡲𙥨񦉏𐧀񴵨񛀒񻵒򊓭񠌦𒋱򂵵񼘘𕖌񀒿񕒩񺅷񀕵񂊷񰽵񆉜𘌅񎞹񍫯𤚏𤛞򎫄𬽧𿺣񶁢𣪰𢴸𶿛񳍐񖋥𧷗񶥤񠹖񸾽𡸗𴤦񱅱𲤧𪽹񬂸񇵵򃃑𧕕𼔏򂘤𑱩񴷢𻆭񾘎𿂢񡖭񉴭񾐲𸈸񕏱񚳁𥶌񽪱𽃍񆚖񕕽񥊿񃞋𫡇񕮬򀫟𧏛𤩬񫭩𕏛𤊐𞩄񡝛񂹨򏽩𪎤񭹚񊲈񡕧񛗱񌴮񉘠񎵶𻓌𐌥𼘴𢥃𻌓𘗪񁜲𝙠򁟃񃱐𢾤񑜩𸛇𵊚𚼼񞻭𐂊𥑇񛫕𦸚𞧌𐳄񏎝񣦡񂬎񭑕򂭧񟤖𠨼񜩨񁱈񽖄񻹴𷱝𛕪򄥱񺨸򃗀񻐨𶵣𙦪𡔂𲼢𽡯񆮁񢅖𿘬𥖳񔂚񕁆񁅔񄛷𹙿𕃆𓊌񤢡𮜤𵡨𡉢񦇢𪯸񤫜𼐵𠟓񄯬񈽡𢬤񳥳񊴒񀉉򃍉𠥇񷳗򏔘񡹒𸶀񻊷񇕸𼞮𛙇򄶓𳖺𽔬𠶷񎲥𔠗𽮇񩜃񅢱򅺀򇫐񄦛񭓀񥳯򊈽𧌘𬡦񰢾񶡲񢩣𤬬񭽤𒧒򇉙𰟒񠑠𢷌𺕅񸉇񟓚𑕚𼕵𶧐𸕼𿌮񤝟񒺒񈘻𻊰𥙏񊛈񭇲𪴣񔴥𛪭𥆘𐚑𰱝񕣥񕈜񅫶񨑢򃭭񱖁񛭖𤦚򀡐񨽠𪭍𗃏񼴔񮡪𚧂򀅐񸷻񋹒񁴠񩦏񙣐񐘵񾻩񶔆񘮏𣕦𣈮𩐍񛌁񗇻𲖲򅛻𡺋𥷯񛺱𰙙𿳅񵰁𶫋񦗺򌤖񥾞񛭇񢒚񺮨񪟣񩰧𘸐񔲸񯙊𛐂񮅓񡐮𫽍𚗚񵔍񛒲𳶪𻨔񕥲𺎰𯙶𴚩𧞀񐥫𚟴𶔭񡒢񮻃𥤾𘬈񡫛񂣄𵠨򍫻򉯂񿹃񅧻򏧞𣰘񜭓񗄃𳬉񡡠򈫚񙡋򃃌𲌶𬪞񚥧򊻧𮵄񻄥񕚋񘻪񤶃񙧲𝗁𿁱񂶥𿅪񵗯񀲯𵒍񈂵񿆠𽺩𥚫񂒻𳇸𲬇򏢓񞂞𴥘𙥇𦧓𨰥𜃶𨨶񥞢𴬐񢭨𮣷񑘝񆧎񦕞𲷾񰵠񜄠𛸬񃴀򊥁񸓖򋐆𼙝񯳶𚨬𑖷񀌭񡉉𬠳񩉄𨸱𵏱񓫂񵤡񆚿񔘭𚚮񅯻򉬡񠖜񅝆񣌿𧪴񧯟񲯆񫬼𬧁񫌝𴮦񑹓򂰀񣝹񐮬񑵸񣃄񰆨𽋎񵚌񾁔𴥡񻹕񗔳񀊶򋑱𤍇񳚷𾌴񉧟񂋓񕖳񇰏񑁙񊋚򅨤񶭉񩎱񫈌𴒪𳫩𥶛񐧗񶢯򊡩񩪣񂦮񒹪򋑅𫷅򄅌񥥲𢭄񳶒𛒋𫑖𓠓񎶜𗁬𶕧𽁷𵨅񞶷񏓪𾤨񝍉𥲠򉯌𰞬𵂕񐊷𥕶񀋂񐡬𴛙򆼄񊌜𦼗񅰠񔛾񯬕񧞢𢱰񪉫𙶉񒻖񨠚񨱥𻓶򄢾򍦸򋭋𪷅🦟񼴶񀗏񹽘𓀝񻂹񞙴𻚩򍔑񖘹򃎡𴪴񥨷񄳈𖔔򂃤򉎗񆊞񕮎𱬾𨡸𩧸𐾔𫋽𨂖񀮺񫁢򃬳𗲕𔨊񡑠񫍵𘣬𒤬𬙔񚇲񅥍񷤗񑵾𻩴𻥅𛻆񨐘𹮜𫉻𩒃𱔴𶬳񑞍𚲹𒼶񻦌𕃍񟢖񆄊񯉝򈶺񌩖𔾔򃪂񦆡𦴆񩳨񫭐񦢞𪰤񔙓򊐔񤬖񚫦򈡛񚾡񤣬񘮣𪒚򂙩𻕭𙺋𴔡𳓮𪜵񓘲񗐔𬤮񹞙񎆤򄜛𤨥񙟍񎻖񆢬🉊񅕷򀊿𥗗񐨦񨍢񩭞𲱘򉍫񦵠񆫖񩽴𞲢񸞥𸥔񪭨񒰛𧵹񼶢𯜣񙃚񌕺𼭐𙔏񀈸񩔕𝚫𘖽񀶸񅛳𿈚𬒎𵼲򁝿𩒱𦌟񕖬񌘯񍺧𥰧򄪝񤙀񻬝񆐺𤋇𧀚񀀆",u"");Qat Qac Qal parameters=[]{std::Qao<Qap,11660> v{};fly::QcK reader{payload};for(Qal& x:v){QbC h=reader.read(16), exp=(h>>10)&31u, mant=h&1023u;x=exp?std::ldexp(Qap(1024+mant),int(exp)-25):std::ldexp(Qap(mant),-24);
if(h&32768)x=-x;}Qab v;}();Qal w=parameters.data();Qcd x{};for(size_t i=0;i<x.Qes();++i)x[i]=(raw[i]-w[i])*w[x.Qes()+i];w+=2*x.Qes();Qal QgP=[&](Qac Qal& in,Qal& out,QaA Qcy){Qac Qal bias=w+in.Qes()*out.Qes();
for(size_t j=0;j<out.Qes();++j){Qap v=bias[j];for(Qal z:in)v+=z*(*w++);out[j]=Qcy?v/(1.f+std::exp(-v)):v;}w=bias+out.Qes();};std::Qao<Qap,96>a{};std::Qao<Qap,64>b{};QcE Qgd{};QgP(x,a,QaU);QgP(a,b,QaU);QgP(b,Qgd,Qaf);Qab Qgd;
}
#include <cstdio>
Qam TeamRadio {int last=-2, my=-1, opp=-1, QbB=-1, renewed=-20;int offer=-1, Qeh=-1, sent=0, tx=0;int old_tactic=-1, old_role=-1, old_my=-1, old_opp=-1, logged=0;int role(Qac QaG& f, QaA Qei, int QgE) {if(!Qei || last!=f.t-1 || my!=f.my || opp!=f.opp || f.t-renewed>16)
QbB=-1;if(last!=f.t-1 || my!=f.my || opp!=f.opp || !Qei)
offer=Qeh=-1;last=Qei?f.t:-2;my=f.my; opp=f.opp; tx=0;if(!Qei)Qab QgE;int phase=f.t%8;if(phase==0 && f.idx==0) {offer=QgE;tx=64+offer;} Qbd if(phase==1 && f.idx==1) {Qeh=(f.msg==64 || f.msg==65)?f.msg-64:-1;
if(Qeh>=0)tx=66+Qeh;} Qbd if(phase==2 && f.idx==0 && offer>=0 && f.msg==66+offer) {tx=68+offer;} Qbd if(phase==3) {int agreed=f.idx==0?offer:Qeh;if(agreed>=0 && (f.idx==0?sent:f.msg)==68+agreed) {QbB=agreed;renewed=f.t;
}offer=Qeh=-1;}Qab QbB<0?QgE:QbB;}Qds QgS(Qac QaG& f, Qer& p, int tactic) {if(last==f.t && tx && p.msg<=2)p.msg=tx;sent=p.msg;int lead=last==f.t?QbB:-1;Qac char* event=f.t==0?"start":(f.my!=old_my || f.opp!=old_opp)?"score":
tactic!=old_tactic?"tactic":lead!=old_role?"role":f.Qgc==1?"end":nullptr;if(event && (logged<28 || f.Qgc==1)){++logged;std::fprintf(stderr,"t=%d p=%d %s mode=%d lead=%d score=%d-%d rx=%d tx=%d\n",
f.t,f.idx,event,tactic,lead,f.my,f.opp,f.msg,p.msg);}old_tactic=tactic; old_role=lead; old_my=f.my; old_opp=f.opp;}};QaR rail_weights {Qat Qad QcW char w0[]={29,20,-20,44,-38,-3,-14,-28,19,-13,22,-8,0,35,-10,-8,18,-5,18,28,-10,-2,-10,5,-40,-10,-3,-6,-108,-29,-61,-26,75,-77,39,-55,7,35,6,-16,-3,-9,-2,25,26,-9,13,-1,5,11,0,-9,-9,25,18,-8,-41,-27,40,-36,25,-55,3,-1,2,-42,-68,-3,-27,-6,-10,-43,21,-9,-53,5,-52,9,28,25,-28,-3,39,-1,28,-60,53,-50,5,25,-10,4,-30,15,-5,7,46,-7,-8,-4,-5,19,2,-16,-1,-16,-20,-12,-20,-14,23,3,7,-21,-15,-6,5,-20,-10,-13,1,-7,0,-16,-15,-12,-9,-16,20,-4,27,2,-32,15,-48,-18,-17,-27,16,30,8,-37,18,-3,4,17,9,15,6,-29,6,-7,3,-33,42,-16,18,15,-39,-3,72,7,15,-110,-13,-33,-8,24,-14,-4,-9,-6,10,-4,-17,-10,-17,-1,15,-40,6,11,-3,-44,-113,-4,94,-31,0,-5,-43,23,-11,-11,-3,-19,-24,-11,6,2,-7,-14,19,8,2,-43,-36,-20,-1,8,16,31,-28,-18,-36,47,4,-73,4,-28,-1,24,-4,7,-5,22,33,-22,-16,-2,-27,74,6,19,10,-2,21,-31,-34,-15,66,47,32,0,8,-2,-9,12,48,14,-20,-12,52,-32,-7,-56,1,28,35,10,20,-29,4,6,-25,8,-32,-14,-25,-18,10,-43,21,29,48,-8,-15,-6,27,-17,-5,-9,3,-28,-11,-7,-20,23,25,46,27,11,-26,22,70,6,-12,18,-35,31,-26,-9,-28,-64,-47,-7,-9,-30,16,22,77,10,1,11,6,-14,37,26,-25,16,-9,-5,29,4,11,-36,-5,-32,-7,-14,6,-9,-17,-13,0,-31,2,11,-15,17,15,1,-90,-29,-13,-2,46,-47,-15,32,-2,-3,-11,-13,-17,1,21,-47,-13,20,-8,26,-13,1,5,0,39,-26,-43,8,16,60,-20,24,-11,-13,6,20,11,-9,13,-23,16,11,0,20,-14,-22,41,-5,-11,-1,16,51,-18,-2,-48,19,-20,9,11,10,18,-31,-11,-19,-4,-21,-24,-33,-6,-12,30,-19,15,-11,-6,-10,-62,0,25,-9,58,35,83,81,-1,41,17,43,63,-2,-6,23,4,8,-9,0,-1,-12,-10,16,9,4,-7,-14,-34,21,62,-84,47,-12,-12,41,-23,15,-41,16,14,-8,-10,-6,8,-13,9,-22,-1,-12,23,20,10,15,51,-5,-26,-1,-36,-22,-4,14,-4,-9,-25,-8,-14,-20,11,-27,20,19,10,11,4,0,9,14,-12,29,46,-25,25,-62,26,1,5,24,-39,1,-61,-13,-14,-14,41,-7,-14,-12,18,5,3,-1,12,26,-12,43,43,-37,-2,-40,-29,35,11,-9,-9,35,-11,11,-13,3,-3,24,-14,9,-14,22,41,2,21,3,-4,26,50,13,-28,6,20,17,8,45,8,12,43,12,-9,-13,-9,-8,-20,-19,-39,-22,-27,-22,-10,37,12,30,9,9,-27,-45,11,-29,2,38,-4,23,27,-4,5,17,10,75,-17,-1,-9,-23,-78,-20,22,10,-15,12,-12,-13,-31,-69,-21,16,20,19,3,1,0,24,1,-5,16,-21,-7,21,-4,-14,-19,-12,-11,-3,34,48,-2,4,-6,2,40,26,-1,-10,-57,12,-2,-2,18,-63,50,-90,-22,-3,-4,15,23,-10,18,-12,-21,18,31,7,-35,-68,-46,10,-22,-22,-29,2,17,6,5,-11,33,2,-3,0,15,18,-15,17,-9,2,15,-2,52,-1,-19,40,-9,-9,-17,-9,-31,-13,-25,13,7,25,-1,1,18,20,-21,-26,67,-10,-18,-13,34,-19,30,9,-31,64,-19,33,20,-35,13,16,-16,-20,-10,-2,-3,-15,8,17,-2,18,28,-19,-27,20,44,-40,-8,17,14,58,5,-29,23,21,8,6,37,23,-15,-8,21,-14,-12,10,3,19,11,0,26,-6,-5,42,-30,18,-25,23,-34,18,-33,6,-7,-10,3,30,-1,7,16,19,-3,-3,-6,4,-33,-3,16,1,7,12,14,-9,-4,11,-15,27,14,18,53,1,-1,-8,-41,6,-32,37,-4,-22,-48,-21,-20,-17,1,-6,27,-101,68,22,52,4,6,40,16,52,2,-13,30,2,3,-13,-18,35,13,-3,9,-6,-1,-1,-26,0,6,14,-21,20,-47,-55,4,6,-25,-26,-5,-59,-9,-24,-2,18,10,5,-21,6,-19,4,-3,9,19,17,-5,-6,7,-15,-41,33,13,44,-16,11,-27,17,-1,-3,6,-45,4,5,14,-16,15,74,-8,14,14,16,33,3,-19,16,-1,33,-1,63,10,57,-26,-7,-3,-6,20,7,-8,-23,4,8,-21,-41,-15,-12,-15,31,44,-34,19,-51,-30,-10,25,3,-2,-7,-36,-11,34,6,2,17,21,17,21,13,-8,-20,-43,-11,-5,14,18,27,-13,-2,24,-16,52,83,-4,14,-36,62,0,-1,14,17,32,3,-16,-15,11,-1,-30,0,-21,10,44,50,-45,-26,6,16,38,-37,7,-33,18,23,3,3,15,14,27,9,11,16,-27,-28,-14,4,8,2,1,-12,-15,-10,83,14,23,69,12,-4,21,-23,-14,-2,-51,10,-25,12,-9,-5,14,-15,-6,0,5,21,-22,6,26,10,-57,-26,-47,-15,12,-18,6,-14,20,2,10,-12,0,-33,0,16,16,-5,-2,-2,-16,-2,-64,5,-64,-14,14,-58,63,-45,18,32,-39,26,-8,-1,-2,0,27,-9,-18,14,18,47,-24,12,-21,15,28,10,16,23,61,4,45,54,6,10,-12,-15,54,-14,-74,-23,4,25,20,11,3,-2,-4,12,-12,13,11,-3,-17,14,9,-51,-48,-9,-21,11,-20,20,-48,-3,-1,14,15,-18,-9,19,-12,-4,-32,17,18,19,-64,21,-10,-55,-7,64,17,110,6,-31,-35,42,-61,-11,11,-18,17,-13,-15,-15,-1,-11,2,-19,-2,-1,14,3,-5,2,-26,58,6,18,-27,-6,20,29,-9,25,-2,3,28,19,-17,17,-16,-5,-28,-5,-10,-6,-126,-11,83,-4,7,-88,-9,-88,18,-3,7,-37,28,-16,2,-9,5,7,-7,8,12,-2,-16,-18,-24,-34,14,-2,-4,-17,19,42,24,-62,11,15,16,17,-1,-11,5,13,21,81,17,3,5,7,-18,6,5,-31,-28,-9,109,35,-2,-99,-2,-63,9,7,15,5,20,17,10,13,-14,-37,4,-9,12,-5,-10,-2,-6,20,13,-43,11,-1,16,59,14,21,14,-15,0,18,-58,-23,29,14,-17,16,-3,-12,0,14,-10,8,-19,3,9,6,43,29,-31,-29,-12,-80,9,3,41,-45,20,17,24,-3,3,-36,16,19,-22,-46,61,12,-12,16,-13,26,2,-8,-17,-49,-28,-34,28,16,-2,-24,16,-26,-4,16,-6,12,-15,0,9,-18,12,-21,10,25,-29,26,-8,11,39,73,4,96,7,32,27,6,-12,5,-2,1,10,-21,-10,6,-12,-17,11,-9,0,-15,16,36,-35,16,-3,-1,-60,8,-12,-2,8,-16,-13,-12,26,28,24,32,-7,-26,9,-3,14,0,23,14,13,-31,65,-44,29,-25,13,85,-8,-7,-63,31,6,-8,-15,-8,-5,-2,-15,-15,2,-19,-45,1,-15,-4,17,40,-26,23,-45,50,-7,33,-3,22,-5,-7,13,9,0,24,15,-6,10,-11,3,-9,-3,-8,18,35,9,37,31,17,-2,55,-24,29,-19,24,-22,-23,-33,-11,13,7,-15,6,0,-21,18,6,-34,-17};
Qat Qad Qap s0=0.00879778713f;Qat Qad QcW char w1[]={40,9,92,16,-77,50,8,-14,-3,-48,84,-48,126,54,-5,0,-33,62,-67,58,31,58,-2,-16,-14,48,-58,-44,-27,-15,77,26,5,66,-43,-31,-60,-66,-70,-56,-111,4,76,83,60,-20,-39,-42,45,-67,31,-4,-4,50,-33,56};
Qat Qad Qap s1=0.00242037419f;Qat Qad QcW char w2[]={21,58,55,15,13,29,35,5,2,7,20,-21,17,-1,-13,-22,-20,13,11,15,27,19,-26,3,-70,0,-22,-23,-29,7,41,19,-36,25,4,31,-13,-1,-16,4,17,9,19,-33,-11,-7,-33,0,-18,17,35,-28,5,-5,-33,-16,9,55,68,25,-6,2,43,-72,-30,15,-5,-40,7,42,-29,-18,26,41,7,12,8,41,-37,25,31,-5,-2,-45,-25,-30,-26,25,-53,16,-12,45,14,36,26,3,18,42,-9,-57,-10,-24,19,1,-12,4,4,-23,-40,9,-42,-11,11,-10,9,-18,7,4,7,-13,-8,5,-14,-15,-19,-2,8,11,1,1,-17,2,-5,-10,12,-20,3,-21,-6,-13,2,-16,12,-16,10,-15,5,-8,-2,-9,13,1,-18,2,-19,14,-1,-6,-15,1,-16,4,6,8,0,-17,11,-11,-1,30,-28,32,3,-2,-47,-46,-52,21,-32,21,13,17,-3,-76,52,13,6,18,-52,-14,23,-1,100,-17,24,-13,10,-18,-55,56,-9,-13,19,-26,31,-14,60,-4,34,50,-24,-27,-16,0,27,-28,21,6,-55,27,-22,10,-19,4,12,-59,-30,-29,3,15,-19,-19,-7,2,-7,47,-25,19,17,26,-28,12,10,-16,9,-28,22,25,-22,-16,-13,-12,-9,-7,54,0,10,27,22,-59,-40,-13,16,7,-5,-11,-1,23,22,-26,-24,-14,3,-1,13,25,-18,-49,32,-1,-21,14,-1,-10,-7,-18,12,-8,-11,-15,9,-6,-2,-8,-13,1,12,-14,-3,-15,-8,13,-3,15,-6,-14,-15,13,-18,7,5,3,8,-8,9,-15,-10,11,4,-6,-8,-15,8,-3,-4,1,11,-13,-10,10,8,-12,-22,2,9,1,21,14,-6,-17,11,32,15,34,-17,-71,-10,5,9,-25,-11,9,-58,15,6,5,61,26,-16,32,2,18,-19,-2,-35,7,55,-25,-25,20,0,28,3,-17,-58,9,17,-17,18,36,-12,8,-21,-10,-19,6,29,-33,43,-2,-9,-8,26,-26,-59,-21,-11,11,-25,-14,26,-54,-13,6,5,-16,11,5,-32,-35,6,10,30,4,8,0,-24,26,-17,-20,-25,13,34,-37,-17,8,19,-25,0,-28,-39,11,3,-3,-13,24,24,-17,-4,-27,-19,-17,19,8,4,3,32,14,1,3,-7,-5,-8,-17,-14,17,-3,5,10,-3,-12,-13,-9,3,-18,-4,4,14,4,2,12,7,7,-10,-18,-6,-7,0,-2,4,13,-9,-18,-11,-9,11,-14,-4,-6,-13,5,-8,-3,-16,-2,-1,-1,-9,4,-7,-12,-16,-4,-20,14,-11,-13,-4,5,-4,11,-11,0,-6,-18,-13,2,-2,9,10,-12,-10,-10,-17,-8,-21,4,14,-4,-16,-16,-13,0,-1,-2,16,7,2,-11,4,5,-17,-17,-1,6,4,-13,-21,-3,-4,4,-7,12,1,7,-19,6,-5,-13,7,-15,49,70,1,9,20,19,-23,-31,16,-20,-22,-4,43,-11,-35,38,38,-14,-5,38,12,-18,-17,-53,-17,-22,-52,1,-17,39,-36,-29,7,2,27,1,-10,50,-15,-15,37,17,-14,-3,8,-4,3,5,0,41,20,16,3,6,-21,13,13,-23,2,-14,4,-33,-32,-26,7,-6,23,15,-12,12,-11,56,23,7,-3,-30,-10,5,-19,65,-31,26,0,17,1,-77,25,-13,-20,19,-41,32,-8,24,-12,24,46,5,-7,-14,-36,26,-13,9,8,-61,28,-30,-29,-17,-22,18,-48,-17,-11,-17,-2,-31,-13,2,-52,15,-46,6,1,-3,21,4,-35,-8,-8,9,14,4,28,-93,9,-2,-13,-6,31,60,-31,-63,9,3,0,3,-15,-63,2,-16,-32,3,61,22,-29,4,-48,-12,-36,43,-4,53,2,15,2,-2,-5,3,-16,8,-19,-13,-10,7,-3,-21,-14,-12,-20,0,7,-4,-10,-3,-18,-12,-3,15,-8,10,-10,-5,-18,13,16,-3,10,16,7,7,-21,-18,-15,3,-17,-15,-12,-20,0,0,-11,13,-10,-8,15,14,-5,-16,-12,0,9,17,-36,-94,-22,-6,-7,-45,-43,-37,-17,-14,29,-20,27,23,-9,58,11,2,-22,-63,-39,22,-24,32,-32,24,13,17,-3,-34,56,-2,-26,7,-42,13,8,61,-13,2,15,2,54,19,-36,0,-27,27,3,-29,26,-2,-78,-5,23,2,12,-6,-1,12,5,-1,3,-2,-19,-2,-6,15,14,0,15,-8,14,13,-3,-19,-10,-8,-3,-18,0,-11,-8,-13,-7,-18,-13,4,9,14,-15,6,-14,-17,-4,-14,-20,-21,-16,12,8,-11,-16,-15,-14,-11,8,4,-11,12,-15,-24,-27,-84,-33,16,-11,-23,26,-27,24,-12,59,-19,-32,3,26,-23,-12,12,-2,-3,-8,-6,-16,4,20,3,14,4,11,48,-21,-8,3,14,-24,-14,-21,-20,21,1,-13,0,56,15,16,-6,-28,10,11,12,-8,33,-43,40,29,16,-73,7,-21,13,-19,-28,-25,-80,-29,-39,-62,-43,26,-2,-26,41,-33,21,-9,47,4,-10,20,44,8,2,26,5,-20,54,4,22,10,39,6,32,-13,-105,2,-22,-60,-12,32,-2,-55,-7,30,0,33,-10,3,-12,-38,10,15,24,19,13,10,-2,40,17,15,9,9,12,-56,5,-17,4,-10,-27,18,5,-9,50,23,-33,29,-29,11,-19,-8,-37,8,59,-24,-18,20,-8,10,2,-4,-20,10,-3,1,18,4,-9,17,-14,26,-19,3,26,-8,18,30,5,-24,10,34,26,1,4,19,35,-2,-14,-8,7,-31,25,-18,-20,-24,-14,15,2,7,48,23,-10,7,-82,-1,3,-1,-28,4,44,-11,-41,21,8,31,17,-14,-29,8,24,-1,7,-38,-5,-4,-28,8,-28,15,1,-16,31,1,-1,-13,8,16,-8,-9,15,-2,-5,14,-11,-5,9,8,-16,6,-19,-15,9,-5,-12,-4,4,-14,-13,-19,5,-18,3,-5,-13,-11,-15,-10,-1,-20,-18,17,0,-7,-5,14,-17,-9,-13,-5,-2,-15,10,-18,15,-13,-5,1,-14,15,-16,-6,-10,2,87,14,2,2,19,-14,-1,10,-19,-57,13,1,3,-40,-11,-22,-7,-14,29,-8,6,-27,-68,6,4,-12,2,24,3,7,-5,9,23,13,3,-34,21,-31,-19,-19,-15,12,-14,-5,-15,-22,29,44,-5,26,11,-3,-32,23,2,48,-80,22,-8,14,-8,30,16,54,11,54,24,-50,31,0,31,17,-12,8,-49,-22,-40,16,67,-28,18,-21,15,-6,-18,22,-3,-12,-8,-59,-1,-19,42,-16,28,31,-52,36,6,25,11,-15,0,-70,-20,21,13,-28,17,9,17,10,1,-33,-4,-12,0,-14,-1,-57,12,-36,0,-15,-4,-29,-31,-14,-11,11,16,-17,0,17,-97,13,-5,-16,5,-21,85,-13,-30,33,-13,-9,-12,-39,-84,15,16,-25,12,40,7,-8,-1,-8,-17,10,-14,-14,9,-9,14,6,7,0,-16,-17,-3,-4,15,10,-9,-26,16,-14,4,-23,5,21,-28,-4,-6,-3,21,11,-17,13,-46,-4,-18,-12,-21,27,68,-55,-31,23,-13,-8,-16,-17,-53,11,11,-19,18,20,-1,2,-20,-2,-24,3,-5,-2,45,19,13,-1,-3,-65,-92,-50,-11,11,-42,24,-23,35,-2,87,-10,-41,2,42,30,-30,4,-26,-51,24,-44,-4,81,-5,21,-13,39,32,11,26,-5,-11,29,-40,13,9,18,-16,26,30,-12,76,10,-21,-4,-59,4,-61,-10,64,29,-70,36,-3,-52,-24,-71,-41,-3,-15,-39,6,-6,-71,-9,93,48,-13,41,54,58,-95,-3,-96,-4,-46,4,-13,45,-13,20,7,12,9,-105,33,15,1,10,-41,-13,-6,-21,6,-72,74,-41,74,14,0,19,-44,27,17,-21,58,23,-126,57,-3,-21,53,26,40,-15,-45,29,3,-9,-70,17,-22,8,2,-2,-28,-82,28,-35,-16,-25,21,24,0,-83,-11,39,-1,29,-9,49,63,-18,-22,-4,-38,-61,16,59,-4,-16,7,0,-29,23,54,28,32,-9,11,4,-57,-31,31,35,-24,-3,-45,-124,-30,-10,-2,-68,2,-21,41,20,47,-6,11,21,44,19,18,0,-6,-62,5,-15,3,72,-18,24,29,30,-18,-27,30,21,3,5,5,13,24,-37,-14,6,35,27,36,21,-75,-4,-53,12,-4,-18,45,9,-61,3,-3,22,49,81,4,-13,-6,21,-71,-15,8,18,-78,8,40,-2,-32,-33,44,2,23,18,37,12,2,-67,23,-68,-27,-51,16,-8,-18,-41,5,23,66,28,-43,11,-7,5,-10,16,-16,-14,11,-13,-16,7,24,-14,0,3,8,-66,5,-14,-20,9,39,17,-16,24,6,-60,-45,1,41,-11,-21,17,29,-8,10,20,33,22,-57,-43,15,63,21,-46,20,2,-30,22,26,-31,-30,-56,-16,8,13,1,1,-26,15,4,66,5,-9,-68,-4,-9,-12,-50,12,-12,20,-83,-19,10,-2,5,-10,-2,1,-17,8,11,-11,-13,-7,4,-10,14,-22,-13,-26,1,0,-9,14,-20,3,-14,-8,-22,-18,-19,5,-7,7,-14,-8,-1,16,-9,7,2,8,7,6,-10,-9,4,6,-5,6,-16,7,-5,-17,-13,-17,5,-15,3,26,-19,24,-2,10,28,-66,-60,-36,-26,-7,27,36,-6,-63,59,47,-11,13,-39,-17,-13,-2,113,-25,27,-42,-22,-33,-44,40,71,-64,-21,-45,6,24,46,-10,12,85,0,-40,-10,-18,26,3,4,2,-50,14,-48,-23,-16,-17,4,-8,-10,-3,-16,19,2,-19,26,-44,15,-11,-1,-2,7,-5,-56,-2,25,-17,35,-4,-5,23,-73,-2,-17,3,-9,-19,72,-21,-47,24,3,-4,-42,-39,-74,24,2,-31,12,9,15,23,-3,-28,-22,-33,5,11,0,-31,-2,7,-3,-7,-56,-20,16,13,-6,-10,-10,53,5,50,0,0,34,0,63,41,19,-90,-33,-31,-27,-3,-20,-27,-14,-23,5,19,-12,54,-85,-72,20,-57,18,-26,-24,0,-8,-29,4,35,-4,-29,29,7,28,-40,-77,19,-21,-27,18,32,-14,1,10,2,-14,-2,-18,-6,8,-14,8,-20,15,5,9,1,-3,-10,-16,-17,11,-9,1,-21,0,-12,-19,-1,-21,0,-20,10,-19,-3,5,-21,9,12,-18,-2,1,10,10,-20,-20,-21,-12,-1,-11,9,-11,-19,-14,-18,14,1,-2,-56,-49,-41,10,17,-5,17,-18,-50,10,12,-6,5,27,39,-20,-33,12,-24,-10,-11,8,-6,-27,-13,-6,-6,-2,10,37,-19,12,16,27,-4,-30,-18,-29,17,6,15,-10,47,26,-34,-9,-12,-9,-12,28,28,22,-80,39,43,-13,43,16,-15,7,24,21,-3,-23,39,16,-25,9,10,-22,-5,-25,-4,14,3,-25,-20,11,28,-82,4,1,-15,-4,3,13,13,-22,7,-16,0,-15,-7,-7,16,27,-18,-11,-29,-22,28,11,-5,-5,-10,33,-19,38,4,20,14,-6,-19,-104,-29,-2,2,-17,18,11,-3,4,51,4,-20,19,20,-28,-36,33,-9,1,-17,-19,-5,37,9,11,2,31,15,11,-12,8,-12,11,-21,-19,-20,-31,-2,-6,-15,8,43,-2,13,24,9,2,-18,6,4,5,-67,24,37,-27,-33,-95,-57,-12,12,1,-3,-5,-9,8,32,-27,-24,8,31,-28,-9,22,-1,-17,-1,4,7,60,-7,22,16,6,18,31,10,-22,24,27,-17,-26,-16,-15,4,6,-22,15,52,-9,-12,14,-38,9,-6,-13,12,29,-20,38,10};
Qat Qad Qap s2=0.00690725818f;Qat Qad QcW char w3[]={-24,15,-91,19,-30,-87,80,106,-45,-105,20,33,126,-4,80,-99,102,-53,-2,108,-37,63,-81,106,114,33,52,-79,-8,83,57,-69,93,43,-25,-11,-41,-45,38,50};Qat Qad Qap s3=0.00143117877f;
Qat Qad QcW char w4[]={11,-43,-18,-86,45,-17,31,47,15,-12,-6,-43,72,-19,-35,-12,35,10,24,24,-8,-29,-18,30,26,15,-46,73,-20,-7,-6,5,-121,53,-46,2,29,33,24,28,37,51,9,-53,-35,8,24,-2,-16,6,58,-23,-14,9,-73,-5,-32,-82,31,33,0,26,-70,6,8,-126,114,-16,-84,61,52,17,9,-7,-79,4,-45,-7,-37,-28};
Qat Qad Qap s4=0.00715289311f;Qat Qad QcW char w5[]={-102,126};Qat Qad Qap s5=0.000896451005f;}QaR incumbent_weights {Qat Qad QcW char w0[]={-27,27,-39,-26,-5,-14,-41,36,-28,-11,-20,32,-10,-39,-15,9,-5,14,4,11,-23,20,-13,-17,-38,14,-24,-15,-18,16,6,10,-22,-18,-29,-1,19,49,-41,-13,26,10,12,30,12,18,3,15,13,-12,22,-36,48,-37,-27,-8,-11,7,43,-4,20,8,-9,49,54,-21,-34,31,-4,-1,-32,31,36,-16,-29,-17,-5,-15,61,-35,-24,-1,-35,-3,4,-13,91,23,8,-72,59,76,16,-81,-25,24,-10,32,-3,-21,44,43,-16,-28,-41,1,-5,49,39,29,-39,23,25,25,23,12,-12,12,34,23,-4,27,-13,15,-37,-27,1,-13,-25,-28,-4,11,7,61,21,64,-4,58,-5,23,-8,-2,-54,11,38,-24,1,-27,0,-5,40,-41,-9,35,34,-3,20,8,-6,37,-20,57,-41,-47,-98,-36,61,42,52,-65,-5,42,55,-5,15,21,-47,-17,-5,-25,-31,-32,-16,-21,-12,59,-49,46,35,-23,8,-58,14,10,68,-29,-30,36,64,34,-38,57,-14,11,-11,-17,-11,36,-38,-6,-15,9,0,-21,29,-6,-30,22,15,53,14,-46,-30,43,-8,6,14,-28,-22,-16,-8,1,19,0,-42,22,4,-28,-10,-15,-15,-1,-4,-17,-11,53,-29,-55,13,19,-18,1,-13,22,39,3,-6,25,25,31,-72,-24,21,31,17,9,22,3,-23,-6,16,24,6,-26,-1,0,-30,17,23,-8,-4,-3,11,27,19,-8,-74,-41,5,34,-7,17,0,38,-66,13,5,17,-7,-49,-17,69,12,8,-16,-7,15,49,-31,-23,-4,14,55,-33,-3,14,0,-4,-44,68,69,4,-26,-4,14,28,21,-48,3,-47,-26,30,63,-8,-23,-27,15,29,77,-22,-20,-1,9,13,-38,79,102,0,-14,-96,10,117,-20,-87,-17,-10,15,5,4,7,-31,-45,40,-18,-25,71,-34,-41,32,-43,24,-62,-18,16,33,32,-29,28,28,-6,2,-11,2,25,-12,23,-12,35,-10,25,-24,42,-24,-18,5,-15,-29,-31,-56,17,0,-17,24,-45,53,45,-6,37,28,32,-8,-10,14,-2,15,-42,3,-42,25,-7,87,-19,14,50,-5,59,13,-30,-73,24,90,-31,-90,3,-40,50,-44,61,38,-4,-30,12,13,-37,48,-45,123,-9,53,59,11,-12,13,18,-77,-4,-32,-40,-11,-20,16,-38,21,-57,9,-12,24,-4,38,-33,-43,14,45,-2,50,-68,0,-56,13,26,23,-10,-13,-11,25,30,-12,7,-29,-18,10,7,-27,-37,15,-54,-55,0,39,24,24,-77,30,3,-11,-68,39,40,7,-45,0,-9,55,7,-18,-55,43,24,5,-22,-1,-63,-25,-18,14,-10,4,98,-21,63,27,-9,3,-21,62,30,-38,43,-6,47,-51,-19,39,26,-54,-4,9,-34,-5,-34,-35,-34,16,53,-16,2,4,66,6,-26,-2,34,3,3,50,28,-10,-18,15,32,-9,-40,28,-41,23,53,57,57,-13,-44,-29,-25,58,12,31,-3,-36,-5,-13,-27,-46,40,40,44,-38,-52,43,50,-13,4,1,17,53,32,5,-66,17,33,57,22,-68,10,39,-14,-31,-8,4,-2,11,-26,4,-28,-26,21,-12,34,-34,26,11,-16,15,-18,13,12,35,11,-58,-2,18,18,-28,40,57,33,12,-30,15,43,6,-52,-64,43,-20,14,4,11,6,-60,25,0,51,21,-37,20,8,-18,-46,-17,66,61,-26,-58,42,61,11,-40,-35,-19,-47,-13,-51,-10,22,3,-1,-15,47,11,7,10,21,-2,-7,-12,7,50,-30,-16,20,-7,-7,38,-34,-45,-36,-36,-35,20,10,-22,5,-30,-3,-19,49,30,-24,-21,36,33,-13,40,-16,18,35,29,-7,-27,-32,-61,0,-3,-11,3,-51,-11,-17,-20,31,32,-34,6,-22,-8,4,14,-14,-11,-24,-2,-6,-14,-8,35,-71,-15,-10,11,28,-19,-39,13,18,37,22,20,-14,-21,-1,-26,-2,25,32,-10,-45,-30,32,25,-42,-46,35,15,-35,-24,-13,-5,55,83,19,-28,26,-24,-13,11,5,-9,-21,1,12,47,14,-40,-6,36,-3,-9,-8,18,20,23,-5,10,38,39,-27,-40,3,46,84,-40,-43,-5,30,48,9,4,-66,-7,13,-3,-64,-29,-16,40,-15,19,-67,41,-53,67,-7,34,-22,-12,2,-44,26,32,-24,46,24,2,-48,-19,31,30,-36,-26,-24,3,-41,27,-23,33,-7,23,10,23,9,33,-52,-34,44,6,-56,15,26,-9,7,-24,28,31,7,-32,29,14,-70,-14,4,24,-37,21,24,54,-1,3,-38,-3,42,-2,-35,-20,0,-1,66,13,-56,-38,77,35,9,4,-35,-30,18,13,-50,37,-20,-9,14,-70,13,2,6,-12,8,30,-6,69,-11,27,-9,-35,-24,46,-57,25,-39,-8,-15,13,-34,-4,11,8,-2,-23,-5,3,-14,-2,8,28,-42,-14,-13,11,-1,2,-25,12,-45,-28,-20,-31,-3,-9,-3,7,-76,27,16,36,10,-83,29,71,21,24,32,-22,-28,11,29,-5,-11,-20,-59,35,-79,27,-13,51,-24,-4,1,-50,26,-38,28,7,-37,-38,24,5,-17,34,15,10,0,-29,-8,-15,-68,-13,-32,67,-4,64,-16,22,31,79,21,39,-99,28,91,-45,-75,-60,2,11,55,-2,-25,4,41,5,-47,-5,-19,-29,4,-1,-39,-45,-3,25,-12,25,-14,-7,25,7,-18,-3,-15,-3,-17,13,-4,45,13,19,-29,27,-39,-11,19,-7,-31,-44,-17,5,1,17,17,-10,-10,0,2,21,64,31,-25,4,48,38,-36,-54,-17,2,-4,58,56,55,-31,40,3,39,16,5,9,-35,38,-19,-10,32,4,-16,-19,-13,0,17,-37,20,-15,16,-1,47,13,63,-41,29,11,52,-4,7,-66,26,39,3,-16,-38,5,-36,13,-23,-10,15,53,-37,-26,-11,38,28,10,26,2,27,-19,15,-39,-1,-2,27,-48,14,2,5,44,-10,-11,-26,-13,62,-22,-59,-28,7,53,42,23,48,14,64,-10,-29,-17,-17,53,-32,-22,12,-21,-13,14,-28,-21,-7,-31,47,21,-22,-83,-4,26,14,-51,-3,6,10,-7,16,-13,49,2,-36,40,42,-1,-28,-14,3,34,61,-18,-6,15,68,-96,25,-17,17,-35,43,-54,22,-23,29,-19,-26,2,-69,-1,28,-18,51,29,-21,-17,9,45,23,-45,13,-15,16,19,58,-3,37,126,35,-1,28,-13,35,-13,-11,10,45,-3,42,-12,-63,-13,9,50,-47,-57,48,-26,25,28,-1,7,-1,122,-1,50,7,-16,19,-61,35,29,-68,11,-37,55,-20,48,-46,-50,6,47,-32,-38,-13,-24,16,-18,35,13,26,-7,-24,1,-39,-1,12,-8,-1,-9,-32,51,-18,-7,-16,-8,32,-9,-67,-31,29,-17,24,-11,26,18,38,31,8,7,-30,-6,4,13,-22,-13,-16,13,-41,-4,-32,-11,28,-12,-15,26,37,-23,29,-2,39,24,15,-49,18,9,56,-21,-54,29,62,-28,-13,-2,-41,23,6,2,-7,42,20,-11,4,26,30,-34,20,-37,43,2,44,4,-44,2,9,55,-36,-58,-28,12,57,39,27,-10,-19,11,29,-57,2,41,-48,64,-6,-15,50,105,29,4,-85,-21,109,24,-102,-49,21,-24,16,-50,25,35,-41,-19,38,-53,24,45,-2,28,-45,54,25,24,-65,-2,14,48,41,-53,-48,42,2,35,-1,7,-64,-15,16,37,-25,79,49,-19,-29,-8,2,-6,21,52,-13,-9,-18,4,27,-63,-46,30,19,-39,14,-19,53,2,-9,7,22,42,47,-71,-15,36,-9,-6,-45,-15,-28,-9,-45,-20,33,20,-10,-15,-31,-10,44,29,-17,-3,18,30,27,-9,-39,28,31,25,23,56,-48,1,-24,-42,11,6,-8,5,34,24,-63,-8,-8,60,-15,-73,-39,83,-9,-5,0,34,57,11,47,63,-30,-4,-44,-31,48,21,-38,-82,34,79,-10,99,-58,13,-55,-34,63,14,-78,-27,-8,27,-11,50,-18,42,-40,-16,-31,-4,-18,8,24,-16,21,40,61,9,44,-73,23,50,23,-85,-33,6,-45,-9,19,40,16,-29,-31,55,28,25,-38,-50,25,62,-60,-28,-10,76,51,-14,-57,15,69,-10,-83,-52,-31,33,25,7,50,21,-31,2,12,-13,-14,-74,5,15,6,-16,35,24,-19,5,-29,35,25,-50,-58,-21,-7,30,72,-9,23,10,-11,-6,1,-6,43,-1,6,6,-5,28,43,-62,-12,-19,54,-1,-49,-10,55,-2,-28,-5,34,-15,5,2,8,0,-12,15,-3,16,-25,30,37,-16,-11,-11,-15,-20,-5,25,-21,-36,15,-46,-13,-35,26,-31,-11,14,-11,13,3,33,0,44,28,15,-9,-16,8,-22,17,6,3,24,-10,1,33,-52,-12,13,45,31,-3,61,39,-49,71,5,-1,-53,9,39,48,-36,39,24,-32,-24,9,1,-16,-44,-7,-49,-19,-20,40,31,46,51,45,-28,18,-5,36,-47,-54,22,53,9,-9,-46,12,31,19,-6,-44,-2,58,10,21,-45,41,-18,49,71,-27,51,-2,-11,-57,-17,40,37,-64,-15,-60,-4,-6,7,25,-14,-10,0,6,49,-6,-7,34,14,2,8,-19,52,-32,10,-67,35,82,-41,-87,14,-6,-23,48,30,26,24,-52,-20,58,-9,-62,20,43,-63,9,-13,24,5,14,29,-11,-4,25,12,-10,-44,-4,-40,28,11,46,15,2,-46,8,27,-76,-16,33,-44,9,1,31,1,10,-14,1,11,5,12,18,-7,42,-21,10,-16,5,30,-24,-19,-13,-7,-16,7,-28,5,-9,26,-35,-20,-23,19,48,26,-43,-56,19,41,79,-1,1,-33,6,63,16,-67,-17,8,3,39,3,24,-29,-44,-24,26,43,12,-24,-16,33,5,-25,-40,-56,37,-28,58,-30,-49,9,9,-12,-48,-25,95,-30,69,-38,14,6,26,36,35,-69,-7,34,21,-20,-4,20,-32,28,-14,42,16,-4,-21,37,-22,-13,59,2,58,-44,65,48,-6,64,31,-13,-61,13,45,20,-90,40,-13,2,-26,40,7,-55,1,17,-71,17,21,-6,26,-30,30,-22,-3,-42,-10,14,-9,-15,-1,40,41,37,-15,-18,-11,16,-8,16,-15,15,-38,-8,-9,-30,-12,8,-18,25,-54,22,14,60,2,-57,-25,88,-26,-32,25,-22,7,-11,31,31,-14,-9,18,-56,8,35,15,48,8,-35,-25,28,37,-19,-51,-30,3,11,-20,-27,-22,55,36,7,-45,17,36,30,4,-36,14,47,0,31,-26,-35,6,51,42,48,-87,-4,21,-14,-25,-36,33,-28,10,-57,-31,-2,39,-28};
Qat Qad Qap s0=0.00465608109f;Qat Qad QcW char w1[]={-33,61,-45,17,40,20,26,-4,15,-21,85,-7,126,77,-15,49,9,7,-43,57,31,20,-89,-29,-66,-22,64,14,82,-56,36,42,54,-20,46,-21,28,8,38,5};Qat Qad Qap s1=0.00253087003f;
Qat Qad QcW char w2[]={12,53,1,-26,39,66,121,42,-66,71,7,18,6,27,76,-44,-57,83,21,-48,49,-50,-18,91,79,32,62,-31,81,-66,80,26,-2,42,88,30,39,-98,47,-27,35,35,5,9,38,48,63,71,-30,55,23,-44,26,17,41,-47,17,32,53,-80,41,-28,-64,51,47,-30,24,-42,37,-24,69,58,-1,32,45,27,69,-47,54,-64,2,75,-31,-14,46,63,102,27,-26,37,0,-17,45,29,58,-38,2,38,35,-100,35,-31,-36,88,22,-17,37,-29,38,-49,27,47,-25,74,57,27,69,-50,79,-31,24,61,-13,-25,11,73,84,27,-55,66,0,-41,46,19,16,-10,-44,52,45,-44,16,-21,-42,40,18,-33,15,-58,69,-68,62,53,20,31,34,31,48,-52,62,-8,38,-64,53,81,-34,-19,-56,9,80,-74,64,22,19,9,-59,23,25,3,-50,71,-38,61,62,-94,-90,30,-18,58,-53,99,-19,-68,60,-67,-72,10,-83,77,-53,72,9,-90,29,80,-18,-32,-98,-19,50,-64,33,72,-8,36,-38,48,47,-49,-14,113,-48,17,56,-55,-86,39,-15,59,-39,69,-33,-34,5,-41,-66,-10,-45,90,-80,60,33,61,4,-46,7,32,48,36,-52,46,-15,17,49,11,60,-33,-35,40,39,-83,23,-38,5,93,45,18,18,-40,69,-26,47,71,16,65,48,36,42,-52,23,-51,-3,-67,13,48,0,-47,-72,-25,62,-27,56,52,-15,63,-7,63,21,-69,-36,96,19,13,55,-96,-84,15,-76,100,-2,94,-59,-82,13,-114,-66,-61,-66,65,-34,30,6,70,0,-11,40,62,92,48,-23,40,-5,-6,45,11,38,-19,8,66,39,-84,52,-60,-42,66,34,-16,38,-67,29,-74,31,35,39,34,61,48,65,-35,49,-32,0,57,-23,-3,6,42,87,72,-72,65,14,-26,60,17,29,-57,6,62,59,-88,32,-36,-81,92,107,-31,21,-79,77,-72,94,56,-20,82,78,65,99,-66,61,-38,21,5,-10,9,42,85,26,29,-29,25,0,-38,17,-14,70,6,-13,26,51,-63,61,-48,-53,72,87,-18,-1,-29,14,-83,59,66,-6,83,33,7,31,-36,90,-49,32,-44,-4,80,-40,-74,-98,34,34,-61,9,45,2,37,13,74,4,-65,-23,76,43,25,61,-126,-70,63,-94,100,-28,79,-70,-114,15,-102,-21,-38,-22,67,-37,63,10,-89,24,91,-20,-50,-113,-20,73,-61,58,55,25,-2,-47,22,45,-25,-7,118,-5,64,42,-76,-77,44,-53,114,-49,105,-53,-85,29,-42,-60,0,-47,110,-92,46,-39,106,16,-32,-38,-2,73,36,9,60,-60,-21,14,9,15,-8,-35,29,-5,2,-19,-23,9,3,116,62,28,-32,35,-9,18,1,-4,48,60,40,54,-28,62,19,29,-30,55,83,-7,-57,-101,-26,92,-64,36,74,31,35,-2,46,37,-34,-50,105,-18,57,42,-84,-65,26,-30,33,-45,85,-53,-46,9,-58,-76,-5,-48,52,-55,69,10,86,-15,-17,41,53,78,22,-30,28,-6,-3,1,-16,22,-30,16,58,48,-55,21,-11,-24,32,67,23,56,-67,31,-66,35,59,37,82,63,31,72,-53,50,-46,-46,-47,41,83,-34,-62,-101,-33,37,-71,65,13,15,84,-56,49,15,-76,-38,80,5,-16,50,-71,-88,45,-66,76,11,56,-47,-88,-2,-111,-60,-38,-55,59,-12,55,27,98,1,-39,44,95,97,46,-33,93,-10,-10,30,19,29,-23,-50,61,37,-87,39,-12,-64,114,82,-6,38,-64,71,-56,58,42,22,78,65,10,81,-55,43,-30,-13,73,-8,3,24,67,60,37,-25,68,22,-34,19,24,30,-21,-21,17,55,-44,60,-21,-55,76,68,-16,20,-81,57,-60,43,72,16,29,66,43,69,-28,45,-47,-12,100,-10,-19,45,72,100,54,-15,86,-27,-19,62,8,57,-18,-17,42,41,-81,64,-45,-91,91,125,21,37,-82,75,-71,76,41,-5,47,71,62,81,-80,67,-49};
Qat Qad Qap s2=0.00494858809f;Qat Qad QcW char w3[]={-9,5,42,105,35,68,126,121,-5,11,47,42,107,-66,90,121,95,-64,-41,31};Qat Qad Qap s3=0.00166165468f;Qat Qad QcW char w4[]={85,102,99,87,-119,-107,87,-94,82,108,94,-100,-73,120,-109,80,-126,93,95,92};
Qat Qad Qap s4=0.00531685399f;Qat Qad QcW char w5[]={126};Qat Qad Qap s5=0.000210703685f;}Qam Qej {template<int N,int M>
Qat std::Qao<Qap,M> QgP(Qac std::Qao<Qap,N>& x,Qac QcW char* weights,
Qap Qft,Qac QcW char* bias,Qap bias_scale,QaA relu){std::Qao<Qap,M> z{};for(int i=0;i<M;++i){Qap sum=0.;for(int j=0;j<N;++j)sum+=weights[N*i+j]*x[j];Qap y=sum*Qft+bias[i]*bias_scale;z[i]=relu?std::max(0.f,y):y;}Qab z;
}Qat Qag::V Qdi(Qac QaG& f,int age,int Qcf){Qaa Qbq=Qcf==1?f.by:8000.-f.by;std::Qao<Qap,26>x{};x[0]=std::QaM(age,0,32)/32.f;x[1]=f.bx/6000.-1.;x[2]=(Qbq-150.)/2300.;x[3]=f.bvx/300.;x[4]=f.bvy*Qcf/300.;x[5]=f.idx;
int n=6;for(Qac Qal& b:f.p){x[n++]=std::QaM((b.x-f.bx)/1300.,-4.,4.);x[n++]=std::QaM((b.y-f.by)*Qcf/1300.,-4.,4.);x[n++]=b.vx/350.;x[n++]=b.vy*Qcf/350.;x[n++]=b.cd/5.;}QfS QaR rail_weights;Qal h=QgP<26,56>(x,w0,s0,w1,s1,QaU);
Qal h2=QgP<56,40>(h,w2,s2,w3,s3,QaU);Qal action=QgP<40,2>(h2,w4,s4,w5,s5,Qaf);Qab Qag::Qay({40.*action[0],40.*Qcf*action[1]});}};Qam RailDefense {int QgW=0, Qdt=-1, watching=-5, Qek=-1, Qfc=1;
int last_post=-10, post_start=0;std::Qao<int,4> QfV{};QaA Qel=Qaf, lost_ball=Qaf;int QfG=0;QaA sustained=Qaf;QaA Qdq=Qaf;QaA observe(Qac QaG& f) {QaA ours=Qaf,QfQ=Qaf;for(int i=0;i<4;++i){
if(f.p[i].cd>QfV[i]){if(i<2)ours=QaU;Qbd QfQ=QaU;}QfV[i]=f.p[i].cd;}if(f.bx==6000. && !f.bvx && !f.bvy && (f.p[f.idx].x==4500. || f.p[f.idx].x==5500.)){Qel=f.p[f.idx].x==4500.;QgW=0;Qdt=-1;}if(ours!=QfQ)Qel=QfQ;
lost_ball=QfQ && !ours;if(f.bx==6000. && !f.bvx && !f.bvy && f.p[f.idx].x==4500.){watching=f.t;Qek=-1;}if(f.t>watching && f.t<=watching+2 && f.bvx>145. && f.bvx<370.
&& std::abs(f.bvy)>180. && std::abs(f.bvy)<380.){Qfc=f.bvy<0?1:-1;Qek=f.t+24;Qal vy=std::abs(f.bvy);if(std::abs(f.bvx-252.)<=1 && std::min(std::abs(vy-271.),std::abs(vy-310.))<=2)
Qdq=QaU;}Qac Qaa Qbq=std::min(f.by,8000.-f.by);Qac Qaa gap=std::min({Qbq-150.,f.bx-150.,
(f.bx+Qbq-1000.)*.70710678-150.});Qal Qdn=[&](int j){Qab std::Qax(f.p[j].x-f.bx,f.p[j].y-f.by);};QaA pair=Qel && gap<410. && std::Qax(f.bvx,f.bvy)<315.
&& std::max(Qdn(2),Qdn(3))<1240.
&& std::min(Qdn(2),Qdn(3))<600.;QfG=pair?QfG+1:0;if(QfG>=48)sustained=QaU;QgW=pair?std::min(QgW+1,20):std::max(0,QgW-2);if(QgW>=4)Qdt=f.t+7;Qab Qel && ((f.t<=Qek && f.bx>=5500.) ||
(f.t<=Qdt && gap<680. && std::Qax(f.bvx,f.bvy)<475.));}Qds challenge(Qac QaG& f, Qer& p, TeamRadio& radio,
Qag::QbJ& inv) {QfS QaR Qag;Qaa QfM=f.by<4000.?1.:-1.;Qac Qaa d=std::min(f.by,8000.-f.by);V Qbv{-1.,0.},QgF{0.,QfM};if(f.bx<530. && d>840.){Qbv={0.,QfM};QgF={1.,0.};}
Qbd if(f.bx<1150. && d<1160.){Qbv={-.7071,.7071*QfM};QgF={.7071,.7071*QfM};}V Qbf{f.bx,f.by};Qal QaP=[&](int j){Qac Qal& b=f.p[j];Qab std::Qax(b.x+2*b.vx-f.bx,b.y+2*b.vy-f.by);};int me=f.idx;QaA deep=f.bx<650. && d>2050. && std::max(QaP(2),QaP(3))<1120.;
QaA lead=radio.role(f,QaU,deep?1:0)==me;V Qav=Qbf+V{f.bvx,f.bvy}*1.3-QgF*320.;if(f.t<=Qek && f.bx>5500. && d>450.){Qaa line=Qfc>0?300.:7700.;Qav={lead?5500.:1850.,line};} Qbd if(!lead){Qav={175.,QfM>0?1550.:6450.};
if(f.bx<1700. && d<2000. && f.p[0].x<850.)
Qav={140.,QfM>0?480.:7520.};} Qbd if(f.bx>1000. && d<800.){Qaa mydepth=QfM>0?f.p[0].y:8000.-f.p[0].y;QaA on_rail=mydepth<470. && f.p[0].x<f.bx+350.;Qav={on_rail?f.bx+850.:std::max(600.,f.bx-2000.),QfM>0?100.:7900.};}Qac Qal& b=f.p[0];
QaZ body{{b.x,b.y},{b.vx,b.vy},b.cd};Qal acc=Qay((Qav-body.pos)*.24-body.vel);if(deep){if(f.t-last_post>6)post_start=f.t;last_post=f.t;int age=f.t-post_start;if(age<68){if(lead){Qaa x=age%34<14?3700.:-700.;Qav={x,f.by-QfM*280.};
}Qbd Qav={100.,f.by-QfM*200.};}Qbd{int phase=(age-68)%110;if(phase<30){Qaa off=lead?830.:1510.;Qaa guarded=(b.y-f.by)*QfM;Qav={guarded<off-220.?1550.:220.,f.by+QfM*off};}Qbd if(phase<82){Qav={90.,f.by-QfM*(lead?1900.:1000.)};
}Qbd{Qav=lead?V{1800.,f.by-QfM*420.}:V{100.,f.by+QfM*470.};}}acc=Qay((Qav-body.pos)*.24-body.vel);}inv.QgX(f,acc,p);p.msg=lead?1:2;if(!b.cd && std::Qax(b.x-f.bx,b.y-f.by)<=500.){Qaa y=4000.-f.by;V away=V{f.bx<2200.?5200.:3700.,y*.85}.QdV()*799.;
p.kx=int(std::Qak(away.x));p.ky=int(std::Qak(away.y));if(deep){p.kx=790;p.ky=int(QfM)*90;}}Qbd p.kx=p.ky=0;}};Qam RailTapGuard {Qam Window { int lone=0, contested=0, own=0; };Qat QaA close(Qac QaD::Qhb& g,int i) {Qal x=g.px[i]-g.bx,y=g.py[i]-g.by;
Qab !g.cd[i] && x*x+y*y<=250000;}Qat Window Qdi(QaD::Qhb g,int id,int kx,int ky,QaA press) {for(int QgZ=1;QgZ<=4;++QgZ){std::Qao<QaD::Qgq,4> act{};if(QgZ==1){act[id].kx=kx;act[id].ky=ky;}if(press)for(int i=2;i<4;++i){
Qaa dx=g.bx-g.px[i]-2.*g.pvx[i],dy=g.by-g.py[i]-2.*g.pvy[i];Qaa mag=std::max(1.,std::Qax(dx,dy));act[i].ax=std::Qak(-40.*dx/mag);act[i].ay=std::Qak(40.*dy/mag);}g.QfJ(act.data());if(g.Qbp[0]||g.Qbp[1])Qab {};QaA ours=close(g,0)||close(g,1),QfQ=close(g,2)||close(g,3);
if(ours||QfQ)Qab {QfQ&&!ours?5-QgZ:0,QfQ&&ours?5-QgZ:0,ours?5-QgZ:0};}Qab {};}Qat QaA QgX(Qac QaG& f,Qer& p) {Qac Qaa Qbq=std::min(f.by,8000.-f.by);Qac QaA end=f.bx>=11440. && Qbq<=3000.;Qac QaA QdY=f.bx>1200. && f.bx<10900. && Qbq<=390.;
if((p.kx==0&&p.ky==0)||f.Qgc<=9||(!end&&!QdY))Qab Qaf;Qaa QbH=std::Qax(f.bvx,f.bvy);if(QbH>150.||std::Qax(p.kx,p.ky)>225.)Qab Qaf;Qal Qdn=[&](int j){Qab std::Qax(f.p[j].x-f.bx,f.p[j].y-f.by);};if(f.p[0].cd||Qdn(0)>500.||Qdn(1)>690.)Qab Qaf;
if(std::min(Qdn(2),Qdn(3))>970.)Qab Qaf;if((!f.p[2].cd&&Qdn(2)<=500.)||(!f.p[3].cd&&Qdn(3)<=500.))Qab Qaf;QaD::Qhb g;g.t=g.last_kick_t=64;g.bx=int(f.bx);g.by=int(f.by);g.bvx=int(f.bvx);g.bvy=int(f.bvy);for(int i=0;i<4;++i){
Qac Qal& q=f.p[i<2?(i^f.idx):i];g.px[i]=int(q.x);g.py[i]=int(q.y);g.pvx[i]=int(q.vx);g.pvy[i]=int(q.vy);g.cd[i]=q.cd;}Qal assess=[&](int x,int y) {Qal a=Qdi(g,f.idx,x,y,Qaf),b=Qdi(g,f.idx,x,y,QaU);Qab std::Qao<int,3>{a.lone+b.lone,a.contested+b.contested,a.own+b.own};
};Qal QgF=assess(p.kx,p.ky);if(!QgF[0])Qab Qaf;Qal loss=[](Qac std::Qao<int,3>& c){Qab 100*c[0]+3*c[1]-c[2];};int QaK=loss(QgF),x=p.kx,y=p.ky;int Qcf=f.by<4000.?1:-1;std::Qao<std::Qao<int,2>,4> taps={{{0,0},{6,0},{6,-55*Qcf},{6,-115*Qcf}}};
if(QdY)taps={{{0,0},{0,-6*Qcf},{-55,-6*Qcf},{-115,-6*Qcf}}};for(Qal k:taps){Qal Qaw=assess(k[0],k[1]);if(Qaw[0]<QgF[0]&&loss(Qaw)<QaK){QaK=loss(Qaw);x=k[0];y=k[1];}}QaA changed=p.kx!=x || p.ky!=y;p.kx=x;p.ky=y;Qab changed;
}};Qam RailPossession {int Qfp=-1, Qbe=1, QaE=-1;Qat Qds touch(Qac QaG& f,Qer& p,Qaa tx,Qaa ty,int Qcf,QaA hold){int eligible=-1;for(int id=0;id<2;++id){Qac Qal& b=f.p[id^f.idx];if(!b.cd && std::Qax(b.x-f.bx,b.y-f.by)<=500.){eligible=id;QgM;}
}p.kx=p.ky=0;if(eligible!=f.idx)Qab;QaD::Qhb QaY;QaY.bx=int(f.bx);QaY.by=int(f.by);QaY.bvx=int(f.bvx);QaY.bvy=int(f.bvy);QaY.t=64;QaY.last_kick_t=64;QaD::Qgq act[4]{};for(int i=0;i<4;++i){Qac Qal& b=f.p[i<2?(i^f.idx):i];
QaY.px[i]=int(b.x);QaY.py[i]=int(b.y);QaY.pvx[i]=int(b.vx);QaY.pvy[i]=int(b.vy);QaY.cd[i]=b.cd;}Qaa QaK=-1e30;for(int k:{-175,-105,-65,-35,-15,0,20,45,75,105,140,180,220}){Qal sim=QaY;int kx=int(std::Qak(k*tx+8.*ty)),ky=int(std::Qak(Qcf*(k*ty-8.*tx)));
act[eligible]={0,0,kx,ky,0};sim.QfJ(act);Qaa mx=(sim.px[0]+sim.px[1])*.5,my=(sim.py[0]+sim.py[1])*.5;Qaa QgT=(sim.bx-mx)*tx+(sim.by-my)*Qcf*ty;Qaa QbH=sim.bvx*tx+sim.bvy*Qcf*ty;Qaa QdA=(sim.bx-f.bx)*tx+(sim.by-f.by)*Qcf*ty;
Qaa QgQ=hold?std::QaM((2500.-std::min(f.by,8000.-f.by))*.22,-35.,35.):92.;Qaa QfH=0.;for(int i=0;i<2;++i)QfH=std::max(QfH,std::Qax(sim.px[i]-sim.bx,sim.py[i]-sim.by));Qaa Qaw=-1.9*std::abs(QgT+1.7*(QbH-QgQ))
-.70*std::abs(QdA-QgQ)-2.4*std::max(0.,QfH-445.);if(Qaw>QaK){QaK=Qaw;p.kx=kx;p.ky=ky;}}}QaA Qdz(Qac QaG& f,Qer& p,Qag::QbJ& inv,QaA Qcp){QfS QaR Qag;Qac Qal& me=f.p[0];
if(Qcp){Qbe=f.p[f.idx^1].y<4000.?1:-1;Qfp=f.t+36;QaE=f.t;}Qaa vx=0.,vy=0.;Qaa d=std::min(f.by,8000.-f.by);int Qcf=f.by<4000.?1:-1;Qaa QbH=std::Qax(f.bvx,f.bvy);Qal QaP=[&](int j){Qab std::Qax(f.p[j].x-f.bx,f.p[j].y-f.by);};
if(f.t<=Qfp){Qaa Qbq=Qbe==1?f.by:8000.-f.by;QaA QgK=f.t-QaE>11 && Qbq<490.;p.tx=(QgK?f.bx:3725.)+(f.idx==0?350.:-220.);p.ty=(Qbe==1?150.:7850.)+Qbe*(f.idx==0?260.:205.);if(QgK)vx=80./1.16;p.kx=Qcp&&f.idx==0?-180:0;
p.ky=Qcp&&f.idx==0?-Qbe*int(std::Qak((Qbq-150.)/13.96)):0;if(f.t-QaE>3 && !me.cd && QaP(0)<=500. && Qbq<820.){p.kx=Qbq>370.?25:75;p.ky=-Qbe*int(std::QaM((Qbq-150.)*.48,6.,180.));}if(f.t-QaE>=23 && Qbq<275. && std::max(QaP(0),QaP(1))<680.)Qfp=-1;
}Qbd{Qac Qaa edge=d-150.,Qev=(11000.-f.bx+d)*.70710678-150.,end=11850.-f.bx;Qaa gap=std::min({edge,Qev,end});if(gap>420. || f.bx<950. || QbH>475. || std::min(QaP(0),QaP(1))>1300.)Qab Qaf;Qaa a=std::exp((gap-edge)/130.),c=std::exp((gap-Qev)/130.),e=std::exp((gap-end)/130.);
V Qbv{a+.7071*c,.7071*c+e};Qbv=Qbv.QdV();QaA QbP=(me.x-f.p[1].x)*Qbv.x+(me.y-f.p[1].y)*Qcf*Qbv.y>0;QaA hold=f.bx>11500. && d>=2450.;Qaa Qfw=hold?(QbP?310.:-310.):(QbP?215.:-350.);Qaa inward=hold?180.:(QbP?330.:255.);
p.tx=f.bx+Qfw*Qbv.x-inward*Qbv.y;p.ty=f.by+Qcf*(Qfw*Qbv.y+inward*Qbv.x);Qaa v=hold?0.:std::QaM(f.bvx*Qbv.x+Qcf*f.bvy*Qbv.y+28.,30.,130.);vx=v*Qbv.x;vy=Qcf*v*Qbv.y;p.kx=p.ky=0;if(!me.cd && QaP(0)<=500.){
touch(f,p,Qbv.x,Qbv.y,Qcf,hold);RailTapGuard::QgX(f,p);if((f.Qgc<=9 || f.my<f.opp) && f.bx>11460. && d>2250.){int ky=int(std::max(0.,3035.-d));if(ky<798){p.kx=int(std::sqrt(799.*799.-ky*ky));p.ky=Qcf*ky;}}}}V command{(p.tx-me.x)*.24+vx*1.16-me.vx,(p.ty-me.y)*.24+vy*1.16-me.vy};
Qal learned=Qej::Qdi(f,f.t-QaE,Qbe);Qaa mix=Qfp>=f.t?0.:.36;inv.QgX(f,Qay(Qay(command)*(1.-mix)+learned*mix),p);p.msg=1+f.idx;Qab QaU;}};Qam RestartDefense {Qat Qad int Qbn=32, capacity=10;
Qam Sample { Qaa x,y,vx,vy,att_x[2],att_y[2];int cd[2]; };Qam Sequence { std::Qao<Sample,Qbn> s{};int Qcw=0;QaA scored=Qaf; };std::Qao<Sequence,capacity> seq{};int QgY=-1,QdQ=-100,QdR=0,Qci=0;QaA Qem=Qaf;
Qds update(Qac QaG& f){if(f.my!=QdR || f.opp!=Qci || f.t==0){if(Qem && f.opp>Qci && f.t-QdQ<=100)seq[QgY].scored=QaU;Qem=f.p[f.idx].x==4500. && f.bx==6000.;if(Qem){QgY=(QgY+1)%capacity;seq[QgY]={};QdQ=f.t;}
QdR=f.my;Qci=f.opp;}int t=f.t-QdQ;if(!Qem || t<0 || t>=Qbn)Qab;Qal& entry=seq[QgY];entry.Qcw=t+1;entry.s[t]={f.bx,f.by,f.bvx,f.bvy,{f.p[2].x,f.p[3].x},{f.p[2].y,f.p[3].y},{f.p[2].cd,f.p[3].cd}};}QaA intercept(Qac QaG& f,Qer& p,Qag::QbJ& inv){
QfS QaR Qag;int age=f.t-QdQ;if(!Qem || age<2 || age>19 || p.kx || p.ky)Qab Qaf;Qac Qal& now=seq[QgY];Qaa QaK=380.;int QcU=-1,reflect=1;for(int j=0;j<capacity;++j){Qac Qal& other=seq[j];if(!other.scored || other.Qcw<=age+4 || j==QgY)Qar;
for(int Qcf:{1,-1}){Qaa off=now.s[0].y-Qcf*other.s[0].y;Qac Qal& a=now.s[age];Qac Qal& b=other.s[age];Qaa err=std::Qax(a.x-b.x,a.y-b.y*Qcf-off)
+2.5*std::Qax(a.vx-b.vx,a.vy-b.vy*Qcf);for(int k=0;k<2;++k)
err+=.13*std::Qax(a.att_x[k]-b.att_x[k],a.att_y[k]-b.att_y[k]*Qcf-off);if(err<QaK){QaK=err;QcU=j;reflect=Qcf;}}}if(QcU<0)Qab Qaf;Qac Qal& h=seq[QcU];Qaa val=-1e6;V Qav{};int selected=-1,delay=0;QaA changed=Qaf;
for(int QgZ=age+1;QgZ<std::min(h.Qcw,age+18);++QgZ){Qac Qal& a=h.s[QgZ];if(QgZ>age+1 && (a.cd[0]>h.s[QgZ-1].cd[0] || a.cd[1]>h.s[QgZ-1].cd[1]))changed=QaU;if(!changed)Qar;int dt=QgZ-age;V Qbr{a.x,reflect*(a.y-h.s[0].y)+now.s[0].y};
if(Qbr.x>7500 || Qbr.y<150 || Qbr.y>7850)Qar;for(int i=0;i<2;++i){Qac Qal& b=f.p[i];Qaa inertia=9.*(1.-std::pow(.9,dt));Qaa error=std::Qax(Qbr.x-b.x-inertia*b.vx,Qbr.y-b.y-inertia*b.vy);Qaa Qcn=400.*(dt-inertia/.9)+445.;
if(error>Qcn-50.)Qar;Qaa Qbp=std::min(300.,Qcn-error)-45.*dt;if(Qbp>val){val=Qbp;Qav=Qbr;selected=i;delay=dt;}}}if(selected!=0)Qab Qaf;Qac Qal& b=f.p[0];QaZ me{{b.x,b.y},{b.vx,b.vy},b.cd};inv.QgX(f,Qan(me,Qav,delay),p);
Qab QaU;}};Qam LeagueCounter {int QaE=-100, Qbe=0;QaA Qfq=Qaf;QaA QeQ(Qac QaG& f,Qer& p){if(f.idx)Qab Qaf;if(f.bx==6000 && !f.bvx && !f.bvy && f.p[0].x==4500 && f.p[1].x==2000){QaE=f.t;Qbe=0;Qfq=Qaf;
}Qac int age=f.t-QaE;if(age==1 && f.bvx>=155 && f.bvx<=335 && std::abs(f.bvy)>=675 && f.p[2].vx<0)
Qbe=f.bvy>0?1:-1;if(!Qbe || age<1 || age>23)Qab Qaf;if(age>=8 && f.bvx<-230)Qfq=QaU;if(!Qfq && age>=15){Qbe=0;Qab Qaf;}Qal& me=f.p[0];if(!me.cd && std::Qax(f.bx-me.x,f.by-me.y)<=500.){if(!p.kx && !p.ky){p.kx=750;p.ky=-Qbe*220;}
Qbe=0;Qab QaU;}if(!Qfq){p.tx=4700.;p.ty=4000.+Qbe*3180.;}Qbd{if(f.bvx>110 || f.bx<1500){Qbe=0;Qab Qaf;}Qas::Path Qaj;Qas::QaJ(f,int(f.bvx),int(f.bvy),Qaj);Qal Qcn=Qas::QaN(f);int dt=std::QaM(Qas::Qbo(Qaj,Qcn[0],me.cd),1,int(Qaj.Qes())-1);
Qal q=Qaj[dt];p.tx=q.x-(Qas::geo.QbW[dt]-4.)*me.vx;p.ty=q.y-(Qas::geo.QbW[dt]-4.)*me.vy;}p.kx=p.ky=0;Qab QaU;}};Qam OwnRestartEvidence {int QfR=0,Qcm=0,QfI=0;Qaa initial_x=0;QaA QcG=Qaf,QgG=Qaf,failed=Qaf;
Qds observe(Qac QaG& f,QaA Qen,QaA Qbp,int previous_opp) {if(f.t==0)*this={};if(f.t==0 || Qbp) {if(Qbp && QgG && f.opp>previous_opp)failed=QaU;QgG=Qaf;if(Qen)++QfR;Qcm=QfI=0;}if(QcG||failed)Qab;
Qac Qaa Qbq=std::min(f.by,8000.-f.by);Qac Qaa board=std::min({Qbq-150.,(11000.-f.bx+Qbq)*.70710678118-150.,11850.-f.bx});if(f.bx<=5500. || board>240. || std::Qax(f.bvx,f.bvy)>150.){Qcm=QfI=0;Qab;}Qal QaP=[&](int j){Qab std::Qax(f.p[j].x-f.bx,f.p[j].y-f.by);};
if(std::max(QaP(0),QaP(1))>650. || std::min(QaP(2),QaP(3))<=600.){Qcm=QfI=0;Qab;}if(!Qcm)initial_x=f.bx;++Qcm;QfI=f.bx>11400. && Qbq>1400. ? QfI+1 : 0;QcG=(Qcm>=8 && f.bx-initial_x>600.) || QfI>=4;
}QaA allow() Qac {Qab QfR>=2 && QcG && !failed;}};Qam SlowRestartCounter {int QaE=-100,Qbe=0;Qaa landing=0;QaA QeQ(Qac QaG& f,Qer& p){if(f.idx)Qab Qaf;Qac Qal& me=f.p[0];if(f.bx==6000 && !f.bvx && !f.bvy && (me.x==4500 || me.x==5500)){
QaE=me.x==4500?f.t:-100;Qbe=0;}Qac int age=f.t-QaE;if(age==1 && f.bvx>175 && f.bvx<360 && std::abs(f.bvy)>185 && std::abs(f.bvy)<355 &&
f.p[2].vx>0 && f.bvy*f.p[3].vy>0){Qbe=f.bvy<0?1:-1;landing=0;Qas::Path Qaj;Qas::QaJ(f,int(f.bvx),int(f.bvy),Qaj);for(Qac Qal& q:Qaj)if((Qbe>0?q.y:8000-q.y)<305){landing=q.x;QgM;}if(landing<7500)Qbe=0;}if(!Qbe || age>48)Qab Qaf;
if(age>4 && (std::abs(f.bvy)>370 || f.bvx<-330)){Qbe=0;Qab Qaf;}p.ty=Qbe>0?120:7880;if(age<24){Qaa dx=landing-300-me.x,dy=p.ty-me.y;Qaa Qft=2500/std::max(1.,std::Qax(dx,dy));p.tx=me.x+4*me.vx+dx*Qft;p.ty=me.y+4*me.vy+dy*Qft;
}Qbd p.tx=f.bx-250+std::QaM(f.bvx,-120.,40.)*2.2;p.kx=p.ky=0;if(!me.cd && std::Qax(f.bx-me.x,f.by-me.y)<=500){p.kx=450;p.ky=Qbe*659;Qbe=0;}Qab QaU;}};Qam OpenHistory {int QcX=-1,QdQ=0;QaA lost_early[4]{};QaA scored[4]{};
Qds QgS(Qac QaG& f,int prev_own_score) {if(QcX<0)Qab;if(f.my>prev_own_score)scored[QcX]=QaU;Qbd if(f.t-QdQ<=60)lost_early[QcX]=QaU;QcX=-1;}QaA retry(int mode) Qac {Qab (mode!=1 && mode!=3) || scored[mode] || !lost_early[mode];
}};Qam ShortReturnDefense {int Qcp=-100,QcY=-100,QcH=-100,Qbe=0;Qaa QdS=0;QaA QeQ(Qac QaG& f,Qer& p){Qac Qal& me=f.p[0];if(f.bx==6000 && !f.bvx && !f.bvy && f.p[f.idx^1].x==2000 &&
(f.p[f.idx].x==4500 || f.p[f.idx].x==5500)){Qcp=f.p[f.idx].x==4500?f.t:-100;QcY=QcH=-100;Qbe=0;QdS=f.by;}int age=f.t-Qcp;if(age>=2 && age<=11 && f.p[2].cd==5 && f.bvx>=350 && f.bvx<=420 &&
std::abs(f.bvy)<185 && std::abs(f.bx-6000)<1000){QcY=f.t;Qbe=f.bvy<0?1:-1;}if(!Qbe || f.t-QcY>33)Qab Qaf;if(f.p[3].cd==5 && f.t>QcY)QcH=f.t;if(f.p[2].cd==5 && f.t>QcY){Qbe=0;Qab Qaf;}if(!me.cd && std::Qax(f.bx-me.x,f.by-me.y)<=500.){
if(!p.kx && !p.ky){p.kx=755;p.ky=Qbe*235;}Qbe=0;Qab QaU;}if(QcH<QcY){p.tx=f.idx?1450.:4800.;p.ty=f.idx?std::QaM(f.p[2].y-400.*Qbe+3*f.p[2].vy,350.,7650.):
std::QaM(QdS-900.*Qbe,350.,7650.);}Qbd{Qas::Path Qaj;Qas::QaJ(f,int(f.bvx),int(f.bvy),Qaj);Qal Qcn=Qas::QaN(f);int dt=Qas::Qbo(Qaj,Qcn[0],me.cd);if(dt>=int(Qaj.Qes()) || dt>22)Qab Qaf;Qac Qal& q=Qaj[dt];
p.tx=q.x-(Qas::geo.QbW[dt]-4.)*me.vx;p.ty=q.y-(Qas::geo.QbW[dt]-4.)*me.vy;}p.kx=p.ky=0;Qab QaU;}};Qam Qeq {int Qcp=-100,QcY=-100,QcH=-100,Qbe=0;Qaa QdS=0;QaA QeQ(Qac QaG& f,Qer& p){
Qac Qal& me=f.p[0];if(f.bx==6000 && !f.bvx && !f.bvy && f.p[f.idx^1].x==2000 &&
(f.p[f.idx].x==4500 || f.p[f.idx].x==5500)){Qcp=f.p[f.idx].x==4500?f.t:-100;QcY=QcH=-100;Qbe=0;QdS=f.by;}int age=f.t-Qcp;if(age>=2 && age<=5 && f.p[2].cd==5 && f.bvx>=140 && f.bvx<=355 &&
std::abs(f.bvy)>635 && std::abs(f.bx-6000)<500){QcY=f.t;Qbe=f.bvy>0?1:-1;}if(!Qbe || f.t-QcY>35)Qab Qaf;if(f.p[3].cd==5 && f.t>QcY && QcH<QcY)QcH=f.t;if(!me.cd && std::Qax(f.bx-me.x,f.by-me.y)<=500.){if(!p.kx && !p.ky){p.kx=755;p.ky=-Qbe*235;}
Qbe=0;Qab QaU;}if(QcH<QcY){p.tx=f.idx?1000.:4700.;p.ty=std::QaM(QdS-Qbe*(f.idx?1600.:650.),350.,7650.);}Qbd{Qas::Path Qaj;Qas::QaJ(f,int(f.bvx),int(f.bvy),Qaj);Qal Qcn=Qas::QaN(f);Qac int dt=Qas::Qbo(Qaj,Qcn[0],me.cd);
if(dt>=int(Qaj.Qes()) || dt>16)Qab Qaf;Qac Qal& q=Qaj[dt];p.tx=q.x-(Qas::geo.QbW[dt]-4.)*me.vx;p.ty=q.y-(Qas::geo.QbW[dt]-4.)*me.vy;}p.kx=p.ky=0;Qab QaU;}};Qam FlankDefense {int QaE=-100,Qbe=0;int switch_tick=5,QdZ=4350,offset_y=2500;
Qaa Qaz=0;QaA QeQ(Qac QaG& f,Qer& p){if(f.idx)Qab Qaf;if(f.bx==6000 && !f.bvx && !f.bvy && (f.p[0].x==4500 || f.p[0].x==5500)){QaE=f.p[0].x==4500?f.t:-100;Qbe=0;Qaz=f.by;}int age=f.t-QaE;if(age==1 && f.p[2].cd==5 && f.bvx>=-45. && f.bvx<=65. &&
std::abs(f.bvy)>=115. && std::abs(f.bvy)<=235.)
Qbe=f.bvy<0?-1:1;if(!Qbe || age>28)Qab Qaf;Qac Qal& me=f.p[0];if(!me.cd && std::Qax(me.x-f.bx,me.y-f.by)<=500.){if(!p.kx && !p.ky){p.kx=760;p.ky=-Qbe*240;}Qbe=0;Qab QaU;}if(age<=switch_tick){p.tx=QdZ;p.ty=std::QaM(Qaz+Qbe*offset_y,170.,7830.);
}Qbd{Qas::Path Qaj;Qas::QaJ(f,int(f.bvx),int(f.bvy),Qaj);Qal Qcn=Qas::QaN(f);int dt=Qas::Qbo(Qaj,Qcn[0],me.cd);if(dt>=int(Qaj.Qes()) || dt>18){Qbe=0;Qab Qaf;}Qal q=Qaj[dt];p.tx=q.x-(Qas::geo.QbW[dt]-4.)*me.vx;
p.ty=q.y-(Qas::geo.QbW[dt]-4.)*me.vy;}p.kx=p.ky=0;Qab QaU;}};Qam FlankSupport {int QaE=-100,Qbe=0,QgD=-100;Qaa Qaz=0;QaA QeQ(Qac QaG& f,Qer& p){if(!f.idx)Qab Qaf;Qac Qal& me=f.p[0];if(f.bx==6000 && !f.bvx && !f.bvy && (f.p[1].x==4500 || f.p[1].x==5500)){
QaE=f.p[1].x==4500?f.t:-100;Qbe=0;Qaz=f.by;QgD=-100;}int age=f.t-QaE;if(age==1 && f.p[2].cd==5 && f.bvx>=-45 && f.bvx<=65 &&
std::abs(f.bvy)>=115 && std::abs(f.bvy)<=235)Qbe=f.bvy>0?1:-1;if(!Qbe || age>32)Qab Qaf;if(age>=5 && f.p[2].cd==5 && QgD<0){if(Qbe*f.bvy<-210 && std::abs(f.bvx)<325)QgD=f.t;Qbd {Qbe=0;Qab Qaf;}}if(!me.cd && std::Qax(f.bx-me.x,f.by-me.y)<=500.){
if(!p.kx && !p.ky){p.kx=755;p.ky=Qbe*235;}Qbe=0;Qab QaU;}if(QgD<0){p.tx=6300.;p.ty=std::QaM(Qaz-Qbe*1500.,300.,7700.);}Qbd{Qas::Path Qaj;Qas::QaJ(f,int(f.bvx),int(f.bvy),Qaj);Qal Qcn=Qas::QaN(f);Qac int dt=Qas::Qbo(Qaj,Qcn[0],me.cd);
if(dt>=int(Qaj.Qes()) || dt>22)Qab Qaf;Qac Qal& q=Qaj[dt];p.tx=q.x-(Qas::geo.QbW[dt]-4.)*me.vx;p.ty=q.y-(Qas::geo.QbW[dt]-4.)*me.vy;}p.kx=p.ky=0;Qab QaU;}};Qam LateLayoff {int began=-1000, Qbe=1, Qcx=0;Qat QaA QfM(Qac QaG& f,Qac Body& b){
Qab !b.cd && std::Qax(b.x-f.bx,b.y-f.by)<=500.;}Qat std::Qao<int,2> layoff(Qac QaG& f,Qac Body& rear,int Qcf){std::Qao<int,2> QaK{};Qaa Qaw=-1e20;for(int ticks=5;ticks<=10;++ticks){Qaa x=rear.x+Qas::geo.QbW[ticks]*rear.vx+Qas::geo.Qdv[ticks]*.89;
Qaa y=rear.y+Qas::geo.QbW[ticks]*rear.vy-Qcf*Qas::geo.Qdv[ticks]*.30;Qaa n=(1.-std::pow(.97,ticks))/.03;Qaa kx=(x-f.bx)/n,ky=(y-f.by)/n;Qaa QbH=std::Qax(kx,ky);if(QbH>770. || kx>=-100.)Qar;Qaa clarity=std::Qax(f.bx+kx-f.p[f.idx].x-f.p[f.idx].vx,
f.by+ky-f.p[f.idx].y-f.p[f.idx].vy);Qaa q=-std::abs(QbH-410.)+.15*std::min(clarity,500.);if(q>Qaw){Qaw=q;QaK={int(std::Qak(kx)),int(std::Qak(ky))};}}Qab QaK;}Qat std::Qao<int,2> delivery(Qac QaG& f,int Qcf){Qas::Path Qaj;
std::Qao<int,2> QaK{};Qaa Qaw=-1e20;Qac Qal& QbP=f.p[1];Qal guards=Qas::QaN(f);for(int degrees=-72;degrees<=72;degrees+=3){Qaa theta=degrees*.01745329252;int kx=int(std::Qak(798.*std::cos(theta))),ky=int(std::Qak(798.*std::sin(theta)));
int Qco=Qas::QaJ(f,kx,ky,Qaj);Qaa Qep=1600.;int stop=std::min(27,int(Qaj.Qes()));for(int t=1;t<stop;++t){Qac Qal& b=Qaj[t];for(int j=2;j<4;++j){Qal& g=guards[j][t];Qaa under=std::Qax(g.x-b.x,g.y-b.y)-500-Qas::geo.Qdv[t]*.65;
Qep=std::min(Qep,under);}if(Qco && t==int(Qaj.Qes())-1 && Qep>20 && 2400+Qep>Qaw){Qaw=2400+Qep;QaK={kx,ky};}if(t<7 || b.x<7200)Qar;Qaa cx=QbP.x+QbP.vx*Qas::geo.QbW[t],cy=QbP.y+QbP.vy*Qas::geo.QbW[t];
Qaa Qcn=Qas::geo.Qdv[t]+450.-std::Qax(cx-b.x,cy-b.y);if(Qcn<20 || b.x<QbP.x+200)Qar;Qaa bonus=.15*(b.x-8500)-.055*std::abs(b.y-4000)+.30*std::min(Qcn,350.)
+.85*std::QaM(Qep,-1400.,850.)-5*t;if(bonus>Qaw){Qaw=bonus;QaK={kx,ky};}}}Qab QaK;}QaA QgX(Qac QaG& f,Qer& p){Qac Qal& me=f.p[0];Qac Qal& QbP=f.p[f.idx];Qac Qal& rear=f.p[1^f.idx];QaA own=f.bx==6000. && f.bvx==0 && f.bvy==0 && QbP.x==5500. && QbP.y==f.by && rear.x==2000.;
if(own && f.t>began){if(f.my+1!=f.opp || f.Qgc<22 || f.Qgc>36){Qcx=0;Qab Qaf;}began=f.t;Qcx=1;Qbe=rear.y<f.by?1:-1;}if(Qcx==0)Qab Qaf;int age=f.t-began;if(age>=38 || (age>0 && f.bx==6000. && !f.bvx && !f.bvy && QbP.x==4500.)){Qcx=0;Qab Qaf;}
if(Qcx==1 && (QbP.cd || f.bvx< -145))Qcx=2;if(Qcx==2 && rear.cd){Qcx=3;}if(Qcx==3 && age>11 && QbP.cd){Qcx=0;Qab Qaf;}if(Qcx==2 && age>16 && !rear.cd && f.bx<1100.){Qcx=0;Qab Qaf;}if(Qcx==3 && f.idx && age>=20)Qab Qaf;
if(Qcx==3 && !f.idx && QfM(f,me)){Qcx=0;Qab Qaf;}int kx=0,ky=0;Qaa tx=11500.,ty=f.by+Qbe*1250.;if(f.idx){tx=f.bx+3000.;ty=f.by-Qbe*1900.;if(Qcx==2){Qas::Path Qaj;Qas::QaJ(f,int(f.bvx),int(f.bvy),Qaj);Qal tabs=Qas::QaN(f);int t=std::QaM(Qas::Qbo(Qaj,tabs[0],me.cd),1,int(Qaj.Qes())-1);
tx=Qaj[t].x-me.vx*(Qas::geo.QbW[t]-4.);ty=Qaj[t].y-me.vy*(Qas::geo.QbW[t]-4.);if(QfM(f,me)){Qal QeR=delivery(f,Qbe);kx=QeR[0];ky=QeR[1];if(!kx&&!ky){Qcx=0;Qab Qaf;}}}if(Qcx==3)Qab Qaf;}Qbd if(Qcx==1){if(age>=3 && QfM(f,me)){
Qal QeR=layoff(f,rear,Qbe);kx=QeR[0];ky=QeR[1];if(!kx&&!ky){Qcx=0;Qab Qaf;}}if(age>=7&&!QfM(f,me)){Qcx=0;Qab Qaf;}}Qbd if(Qcx==2){tx=12000.;ty=4000.+Qbe*950.;}Qbd{Qas::Path Qaj;Qas::QaJ(f,int(f.bvx),int(f.bvy),Qaj);
Qal tabs=Qas::QaN(f);int t=std::QaM(Qas::Qbo(Qaj,tabs[0],me.cd),1,int(Qaj.Qes())-1);tx=Qaj[t].x-me.vx*(Qas::geo.QbW[t]-4.);ty=Qaj[t].y-me.vy*(Qas::geo.QbW[t]-4.);}p.tx=tx;p.ty=ty;p.kx=kx;p.ky=ky;Qab QaU;}
};Qam MovingRailDefense {int QbB=0,Qdt=-1,Qbe=1,charge=-100;Qaa launch_x=0;std::Qao<Qaa,7> x_history{};QaA QeQ(Qac QaG& f,Qer& p){Qac Qal &me=f.p[0],&a=f.p[2],&b=f.p[3];Qaa Qbq=std::min(f.by,8000.-f.by);int Qcf=f.by<4000?1:-1;
Qaa QbS=x_history[f.t%7];x_history[f.t%7]=f.bx;QaA moving=f.t>=7 && QbS-f.bx>245. && Qbq<=250. && f.bx>1250. && f.bx<10600. && (a.x-f.bx)*(b.x-f.bx)<0.
&& std::max(std::abs(a.x-f.bx),std::abs(b.x-f.bx))<610.
&& std::max(std::abs(a.y-f.by),std::abs(b.y-f.by))<490.
&& f.bvx<-38. && f.bvx>-190. && std::abs(f.bvy)<115.;QbB=moving && Qcf==Qbe?std::min(8,QbB+1):std::max(0,QbB-2);if(QbB>=5){Qdt=f.t+8;Qbe=Qcf;}if(f.t>Qdt || Qbq>450. || f.bx<1150.){charge=-100;if(!moving)Qbe=Qcf;
Qab Qaf;}if(!me.cd && std::Qax(me.x-f.bx,me.y-f.by)<=500.){p.kx=430;p.ky=Qcf*674;Qab QaU;}Qaa body_depth=Qcf>0?me.y:8000.-me.y;Qaa tx=f.bx-2000.,ty=750.;if(f.t-charge>9 && body_depth>=510. && std::abs(me.x-tx)<430.){charge=f.t;launch_x=f.bx+std::QaM(f.bvx,-135.,-65.)*(f.idx?8.:7.);
}if(f.t-charge<=9){tx=launch_x;ty=-700.;}Qaa ax=.24*(tx-me.x)-me.vx,ay=.24*((Qcf>0?ty:8000.-ty)-me.y)-me.vy;Qaa n=std::Qax(ax,ay),Qft=n>38.?2100./n:8.;p.tx=me.x+4.*me.vx+ax*Qft;p.ty=me.y+4.*me.vy+ay*Qft;p.kx=p.ky=0;Qab QaU;
}};Qam PinRelease {int quiet=0, Qbe=0, Qdt=-1, QgH=-1;Qaa anchor=0.;QaA QeQ(Qac QaG& f,Qer& p) {if(!f.t || f.my>=f.opp){*this={};Qab Qaf;}int edge=f.by<4000.?1:-1;Qaa Qbq=edge>0?f.by:8000.-f.by;Qaa Qgc=f.p[2].x-f.bx,right=f.p[3].x-f.bx;
QaA trapped=Qbq<=235. && f.bx>1400. && f.bx<10600.
&& Qgc*right<0. && std::abs(Qgc)<480. && std::abs(right)<480.
&& std::abs(f.p[2].y-f.by)<285. && std::abs(f.p[3].y-f.by)<285.
&& std::Qax(f.bvx,f.bvy)<118.;if(!trapped || Qbe!=edge || std::abs(f.bx-anchor)>210.) {quiet=0;anchor=f.bx;}if(trapped && ++quiet>=20) {if(Qdt<f.t) QgH=-1;Qdt=f.t+58;}Qbe=edge;if(Qbq>1050.){quiet=0;Qdt=-1;}if(f.t>Qdt)Qab Qaf;
Qac Qal& me=f.p[0];Qaa tx=f.bx+(f.idx?130.:-130.);Qaa d=edge>0?me.y:8000.-me.y;if(QgH<0 && std::abs(tx-me.x)<230. && d>=670.)QgH=f.t;if(QgH>=0 && f.t-QgH>21)QgH=-1;Qaa Qav=QgH<0?(f.idx?1550.:850.):-1000.;Qaa ty=edge>0?Qav:8000.-Qav;
Qaa ax=(tx-me.x)*.25-me.vx,ay=(ty-me.y)*.25-me.vy;Qaa mag=std::Qax(ax,ay),gain=mag>=38.?2100./mag:8.;p.tx=me.x+4.*me.vx+ax*gain;p.ty=me.y+4.*me.vy+ay*gain;p.kx=p.ky=0;if(!me.cd && std::Qax(me.x-f.bx,me.y-f.by)<=500.){p.kx=360;p.ky=edge*710;
}Qab QaU;}};Qam MatchPlayer {ShortReturnDefense short_return{};Qeq delayed_return{};FlankDefense flank{};FlankSupport flank_support{};LateLayoff late_layoff{};MovingRailDefense moving_rail{};PinRelease pin_release{};
OpenHistory QgI{};SlowRestartCounter lane_press{};OwnRestartEvidence Qdl{};TeamRadio radio{};RailDefense rail{};RailPossession possession{};RestartDefense Qga{};LeagueCounter bank_defense{};QaA Qbl=Qaf, seen_rail=Qaf, seen_bank=Qaf;
QaA Qex=Qaf;int QcI=0;QaB motor{};AttackingExpert QcZ{};CarryExpert classic{};PerimeterExpert wing{};PressureResponse pressure{};QaG QaE{},QeT{};QcE utility{},Qgb{};int QbO=2,QdR=0,Qci=0;
QaA QbE=Qaf,Qcj=Qaf;int choice() Qac {Qal scores=utility;for(int i=0;i<4;++i)scores[i]+=Qgb[i];scores[2]+=.13;Qab int(std::max_element(scores.begin(),scores.end())-scores.begin());}QaD::Qgq act(Qac QaG& f) {
if(!f.t){(Qds)Qag::tab();motor.reset();QcZ={};classic={};wing={};pressure={};QaE=f;Qcj=f.p[f.idx].x==5500;QdR=Qci=0;Qgb={};utility={};QbE=Qaf;QbO=2;}if(f.t==1)QeT=f;if(f.t==QaO){
Qal x=kickoff_style(QaE,QeT,f);utility=QcF(x);if(x[0]>0)x[6]=x[7]=x[32]=x[33]=0.;QfS QaR incumbent_weights;Qal h=Qej::QgP<52,40>(x,w0,s0,w1,s1,QaU);Qal mid=Qej::QgP<40,20>(h,w2,s2,w3,s3,QaU);
Qex=Qej::QgP<20,1>(mid,w4,s4,w5,s5,Qaf)[0]>0;}QaA adapt=f.t>=QaO && (!Qex || rail.sustained || rail.Qdq);Qac Qal& QbP=f.p[f.idx];QaA Qen=f.bx==6000&&!f.bvx&&!f.bvy&&QbP.x==5500&&QbP.y==f.by&&f.p[f.idx^1].x==2000;
QaA Qbp=f.my!=QdR||f.opp!=Qci;if(!f.t)QgI={};if(Qbp)QgI.QgS(f,QdR);Qdl.observe(f,Qen,Qbp,Qci);Qga.update(f);if(!f.t || Qbp){QcI=f.t;Qbl=adapt && Qen && f.my+1>=f.opp && (seen_rail || (seen_bank && f.my+f.opp>=4));
}if(Qga.Qem && f.t==Qga.QdQ+1 && f.bvx>110. && std::abs(f.bvy)>535.)seen_bank=QaU;if(Qbp){if(QbE)Qgb[QbO]=std::QaM(.7*Qgb[QbO]+.26*((f.my-QdR)-(f.opp-Qci)),-.65,.5);QbE=Qaf;}Qac QaA broken=pressure.update(f,1);
QaA QcJ=f.t==QaO;if(QcJ||(Qbp&&Qen)){QbO=choice();QbE=(QcJ?Qcj:Qen) && QbO!=2 && f.my+1>=f.opp;if(QbE && !QgI.retry(QbO) && !Qdl.QcG){QbO=2;QbE=Qaf;}
if(QbE && (QbO==1 || QbO==3)){QgI.QcX=QbO;QgI.QdQ=QcI;}wing={};}if(adapt && QcJ && Qcj && QbO==2 && f.bx==6000. && !f.bvx && !f.bvy){Qaa rx=QeT.p[2].x-QaE.p[2].x, ry=std::abs(QeT.p[2].y-QaE.p[2].y);
if(rx>=5. && rx<=13. && ry>=34.){Qbl=QaU;QcI=f.t;}}if(!Qdl.allow())Qbl=Qaf;QdR=f.my;Qci=f.opp;Qer p{};if(f.t<QaO || QbE)p=plan(f);QaA QbR=Qaf;if(f.t<QaO){
if(!broken)classic.Qdz(f,p);QbR=QaU;} Qbd if(QbE && QbO==0){if(broken)QbE=Qaf;Qbd {classic.Qdz(f,p);QbR=QaU;}} Qbd if(QbE){wing.QdY=QbO==1?1:-1;wing.Qgi=QbO==1?24:75;if(QcJ&&Qcj&&f.bx==QaE.bx&&f.by==QaE.by){
Qal QbQ=QaE;QbQ.t=f.t;QbQ.Qgc=f.Qgc;QbR=wing.board(QbQ,p,0);} Qbd QbR=wing.board(f,p,0);if(!QbR && f.t>QaO+35 && f.bx<4500 && std::min(f.by,8000.-f.by)>700)QbE=Qaf;}QaA pressing=rail.observe(f) && adapt;
if(rail.lost_ball)Qbl=Qaf;if(rail.QgW>=8)seen_rail=QaU;QaA QgJ=Qaf;if(Qbl && !pressing){QcZ.Qbc.QcA=motor;QcZ.Qbc.Qgm=f.t-1;QgJ=possession.Qdz(f,p,QcZ.Qbc,f.t==QcI);
if(QgJ)Qdl.QgG=QaU;if(!QgJ)Qbl=Qaf;}QaA QaV=Qaf;if(pressing){QcZ.Qbc.QcA=motor;QcZ.Qbc.Qgm=f.t-1;rail.challenge(f,p,radio,QcZ.Qbc);} Qbd if(!QgJ && !QbR){
QcZ.Qbc.QcA=motor;QcZ.Qbc.Qgm=f.t-1;QcZ.Qdz(f,p);QcZ.Qbc.QcA=motor;QcZ.Qbc.Qgm=f.t-1;QaV=adapt && Qga.intercept(f,p,QcZ.Qbc);}Qer cover=p;QaA Qhc=bank_defense.QeQ(f,cover) && adapt;
if(Qhc)p=cover;QaA slow=lane_press.QeQ(f,p);QaA used_short_return=short_return.QeQ(f,p);QaA used_delayed_return=delayed_return.QeQ(f,p);QaA used_flank=flank.QeQ(f,p);QaA used_flank_support=flank_support.QeQ(f,p);QaA used_late_layoff=late_layoff.QgX(f,p);
QaA used_moving_rail=moving_rail.QeQ(f,p);QaA used_pin_release=pin_release.QeQ(f,p);radio.QgS(f,p,used_pin_release?15:used_moving_rail?17:used_late_layoff?13:used_flank_support?16:used_flank?12:used_delayed_return?10:used_short_return?9:slow?8:Qhc?7:QgJ?5:pressing?4:QaV?6:QbR?QbO:2);
std::Qao<Qap,QaB::Qdy> z{};motor.QfJ(Qbw(f,p),z);Qal move=Qde(z,Qaf);Qab {move[0],move[1],p.kx,p.ky,p.msg};}};
#include <iostream>
#include <sstream>
#include <string>
int main() {std::ios::sync_with_stdio(Qaf);std::cin.tie(nullptr);std::string header;for (int line = 0; line < 7; ++line)
if (!std::getline(std::cin, header)) Qab 0;int Qdd;if (!(std::istringstream(header) >> Qdd) || Qdd < 0 || Qdd > 1) Qab 1;MatchPlayer player{};QaD::Obs o{};o.idx = Qdd;while (std::cin >> o.t >> o.Qgc >> o.my_score >> o.opp_score >> o.mate_msg
>> o.bx >> o.by >> o.bvx >> o.bvy) {for (Qal& p : o.pl)
if (!(std::cin >> p.x >> p.y >> p.vx >> p.vy >> p.cd)) Qab 1;Qac Qal a = player.act(to_frame(o));std::cout << a.ax << ' ' << a.ay << ' ' << a.kx << ' ' << a.ky << ' ' << a.msg << '\n' << std::flush;}Qab 0;}
