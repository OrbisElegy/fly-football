struct OpenHistory {
    int carry_mode=-1,started=0;
    bool lost_early[4]{};
    bool scored[4]{};

    void finish(const Frame& f,int prev_own_score) {
        if(carry_mode<0)return;
        if(f.my>prev_own_score)scored[carry_mode]=true;
        else if(f.t-started<=60)lost_early[carry_mode]=true;
        carry_mode=-1;
    }

    bool retry(int mode) const {
        return (mode!=1 && mode!=3) || scored[mode] || !lost_early[mode];
    }
};

struct MatchPlayer {
    OpenHistory opening{};
    SlowRestartCounter lane_press{};
    OwnRestartEvidence own_restart{};
    TeamRadio radio{};
    RailDefense rail{};
    RailPossession possession{};
    RestartDefense restarts{};
    LeagueCounter bank_defense{};
    bool use_possession=false, seen_rail=false, seen_bank=false;
    bool keep_incumbent=false;
    int restart_time=0;
    MotorCircuit motor{};
    AttackingExpert attack{};
    CarryExpert classic{};
    PerimeterExpert wing{};
    PressureResponse pressure{};
    Frame start{},first{};
    ExpertValues utility{},evidence{};
    int active=2,last_my=0,last_opp=0;
    bool carrying=false,initial_owner=false;

    int choice() const {
        auto scores=utility;
        for(int i=0;i<4;++i)scores[i]+=evidence[i];
        scores[2]+=.13;
        return int(std::max_element(scores.begin(),scores.end())-scores.begin());
    }
    soccer::Action act(const Frame& f) {
        if(!f.t){
            motor.reset();attack={};classic={};wing={};pressure={};
            start=f;initial_owner=f.p[f.idx].x==5500;
            last_my=last_opp=0;evidence={};utility={};carrying=false;active=2;
        }
        if(f.t==1)first=f;
        if(f.t==FLY_SCOUT_TICKS){
            auto x=kickoff_style(start,first,f);
            utility=competition_values(x);
            if(x[0]>0)x[6]=x[7]=x[32]=x[33]=0.;
            using namespace incumbent_weights;
            auto h=WallMotion::layer<52,40>(x,w0,s0,w1,s1,true);
            auto mid=WallMotion::layer<40,20>(h,w2,s2,w3,s3,true);
            keep_incumbent=WallMotion::layer<20,1>(mid,w4,s4,w5,s5,false)[0]>0;
        }
        bool adapt=f.t>=FLY_SCOUT_TICKS && (!keep_incumbent || rail.sustained || rail.diagonal_restart);
        const auto& front=f.p[f.idx];
        bool own_kick=f.bx==6000&&!f.bvx&&!f.bvy&&front.x==5500&&front.y==f.by&&f.p[f.idx^1].x==2000;
        bool score=f.my!=last_my||f.opp!=last_opp;
        if(!f.t)opening={};
        if(score)opening.finish(f,last_my);
        own_restart.observe(f,own_kick,score,last_opp);
        restarts.update(f);
        if(!f.t || score){
            restart_time=f.t;
            use_possession=adapt && own_kick && f.my+1>=f.opp && (seen_rail || (seen_bank && f.my+f.opp>=4));
        }
        if(restarts.tracking && f.t==restarts.started+1 && f.bvx>110. && std::abs(f.bvy)>535.)seen_bank=true;
        if(score){
            if(carrying)evidence[active]=std::clamp(.7*evidence[active]+.26*((f.my-last_my)-(f.opp-last_opp)),-.65,.5);
            carrying=false;
        }
        const bool broken=pressure.update(f,1);
        bool first_choice=f.t==FLY_SCOUT_TICKS;
        if(first_choice||(score&&own_kick)){
            active=choice();
            carrying=(first_choice?initial_owner:own_kick) && active!=2 && f.my+1>=f.opp;
            if(carrying && !opening.retry(active) && !own_restart.demonstrated){active=2;carrying=false;}
            if(carrying && (active==1 || active==3)){opening.carry_mode=active;opening.started=restart_time;}
            wing={};
        }
        if(adapt && first_choice && initial_owner && active==2 && f.bx==6000. && !f.bvx && !f.bvy){
            double rx=first.p[2].x-start.p[2].x, ry=std::abs(first.p[2].y-start.p[2].y);
            if(rx>=5. && rx<=13. && ry>=34.){use_possession=true;restart_time=f.t;}
        }
        if(!own_restart.allow())use_possession=false;
        last_my=f.my;last_opp=f.opp;
        auto p=plan(f);
        bool planned=false;
        if(f.t<FLY_SCOUT_TICKS){
            if(!broken)classic.adjust(f,p);
            planned=true;
        } else if(carrying && active==0){
            if(broken)carrying=false;
            else {classic.adjust(f,p);planned=true;}
        } else if(carrying){
            wing.sideline=active==1?1:-1;wing.rail_push=active==1?24:75;
            if(first_choice&&initial_owner&&f.bx==start.bx&&f.by==start.by){
                auto kickoff=start;kickoff.t=f.t;kickoff.left=f.left;
                planned=wing.board(kickoff,p,0);
            } else planned=wing.board(f,p,0);
            if(!planned && f.t>FLY_SCOUT_TICKS+35 && f.bx<4500 && std::min(f.by,8000.-f.by)>700)carrying=false;
        }
        bool pressing=rail.observe(f) && adapt;
        if(rail.lost_ball)use_possession=false;
        if(rail.paired>=8)seen_rail=true;
        bool holding=false;
        if(use_possession && !pressing){
            attack.motor_inv.shadow=motor;
            attack.motor_inv.last_t=f.t-1;
            holding=possession.adjust(f,p,attack.motor_inv,f.t==restart_time);
            if(holding)own_restart.attempted=true;
            if(!holding)use_possession=false;
        }
        bool anticipated=false;
        if(pressing){
            attack.motor_inv.shadow=motor;
            attack.motor_inv.last_t=f.t-1;
            rail.challenge(f,p,radio,attack.motor_inv);
        } else if(!holding && !planned){
            attack.motor_inv.shadow=motor;
            attack.motor_inv.last_t=f.t-1;
            attack.adjust(f,p);
            attack.motor_inv.shadow=motor;
            attack.motor_inv.last_t=f.t-1;
            anticipated=adapt && restarts.intercept(f,p,attack.motor_inv);
        }
        Plan cover=p;
        bool bank=bank_defense.route(f,cover) && adapt;
        if(bank)p=cover;
        bool slow=lane_press.route(f,p);
        radio.finish(f,p,slow?8:bank?7:holding?5:pressing?4:anticipated?6:planned?active:2);
        std::array<float,MotorCircuit::WIDTH> z{};
        motor.step(motor_sensors(f,p),z);auto move=motor_readout(z,false);
        return {move[0],move[1],p.kx,p.ky,p.msg};
    }
};
