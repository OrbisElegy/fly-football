struct WallMotion {
    template<int N,int M>
    static std::array<float,M> layer(const std::array<float,N>& x,const signed char* weights,
            float scale,const signed char* bias,float bias_scale,bool relu){
        std::array<float,M> z{};
        for(int i=0;i<M;++i){
            float sum=0.;
            for(int j=0;j<N;++j)sum+=weights[N*i+j]*x[j];
            float y=sum*scale+bias[i]*bias_scale;
            z[i]=relu?std::max(0.f,y):y;
        }
        return z;
    }
    static attacking_expert_ns::V predict(const Frame& f,int age,int sign){
        double depth=sign==1?f.by:8000.-f.by;
        std::array<float,26>x{};
        x[0]=std::clamp(age,0,32)/32.f;x[1]=f.bx/6000.-1.;
        x[2]=(depth-150.)/2300.;x[3]=f.bvx/300.;x[4]=f.bvy*sign/300.;x[5]=f.idx;
        int n=6;
        for(const auto& b:f.p){
            x[n++]=std::clamp((b.x-f.bx)/1300.,-4.,4.);
            x[n++]=std::clamp((b.y-f.by)*sign/1300.,-4.,4.);
            x[n++]=b.vx/350.;x[n++]=b.vy*sign/350.;x[n++]=b.cd/5.;
        }
        using namespace rail_weights;
        auto h=layer<26,56>(x,w0,s0,w1,s1,true);
        auto h2=layer<56,40>(h,w2,s2,w3,s3,true);
        auto action=layer<40,2>(h2,w4,s4,w5,s5,false);
        return attacking_expert_ns::clamp_acc({40.*action[0],40.*sign*action[1]});
    }
};
