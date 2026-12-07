// The gate picks one team tactic for each possession. A player who leaves a
// wall carry uses the same live motor state to evaluate open-play movement.
struct MatchPlayer {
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
        if(f.t==FLY_SCOUT_TICKS)utility=competition_values(kickoff_style(start,first,f));
        const auto& front=f.p[f.idx];
        bool own_kick=f.bx==6000&&!f.bvx&&!f.bvy&&front.x==5500&&front.y==f.by&&f.p[f.idx^1].x==2000;
        bool score=f.my!=last_my||f.opp!=last_opp;
        if(score){
            if(carrying)evidence[active]=std::clamp(.7*evidence[active]+.26*((f.my-last_my)-(f.opp-last_opp)),-.65,.5);
            carrying=false;
        }
        const bool broken=pressure.update(f,1);
        bool first_choice=f.t==FLY_SCOUT_TICKS;
        if(first_choice||(score&&own_kick)){
            active=choice();
            carrying=(first_choice?initial_owner:own_kick) && active!=2 && f.my+1>=f.opp;
            wing={};
        }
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
        if(!planned){
            attack.motor_inv.shadow=motor;
            attack.motor_inv.last_t=f.t-1;
            attack.adjust(f,p);
        }
        std::array<float,MotorCircuit::WIDTH> z{};
        motor.step(motor_sensors(f,p),z);auto move=motor_readout(z,false);
        return {move[0],move[1],p.kx,p.ky,p.msg};
    }
};
