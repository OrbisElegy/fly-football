// Unknown and repeatedly banked opponent restarts use the reference motor head.
struct MotorMatchStyle {
    int restart=-100,observed=0,wide=0;
    bool choose(const Frame& f){
        if(!f.t){restart=-100;observed=wide=0;}
        const auto& front=f.p[f.idx];
        if(f.bx==6000. && !f.bvx && !f.bvy && !front.vx && !front.vy &&
           (front.x==4500. || front.x==5500.))restart=front.x==4500.?f.t:-100;
        if(f.t>restart && f.t-restart<=3 && (f.bvx||f.bvy)){
            ++observed;
            if(f.bvx>120. && f.bvx<480. && std::abs(f.bvy)>600.)++wide;
            restart=-100;
        }
        return observed>0 && 3*wide<2*observed;
    }
};
