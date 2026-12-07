struct ProbeBatch {
    using F4 = float __attribute__((vector_size(16)));
    static F4 four(float value) { return F4{value,value,value,value}; }
    const MotorCircuit& shadow;
    std::array<float,fly::kCells> drive, base_rate;

    explicit ProbeBatch(const MotorCircuit& circuit): shadow(circuit) {
        const auto& p=fly::params();
        for(int c=0;c<fly::kCells;++c){
            drive[c]=p.bias[c]+0.56f*circuit.current[c];
            base_rate[c]=circuit.rate[c]+0.9f*(std::tanh(drive[c])-circuit.rate[c]);
        }
    }
    static F4 activate(F4 x,float previous) {
        F4 new_rate{};
        for(int lane=0;lane<4;++lane)
            new_rate[lane]=previous+0.9f*(std::tanh(x[lane])-previous);
        return new_rate;
    }
    void predict(const Frame& f,const std::array<V,24>& targets,int start,int size,int result[4][2]) const {
        const auto& p=fly::params();
        const auto& graph=fly::graph();
        F4 x[16]{},rate[fly::kCells],curr[fly::kCells]{},feat[80]{};
        for(int lane=0;lane<4;++lane){
            auto target=targets[std::min(start+lane,size-1)];
            auto sensors=motor_sensors(f,Plan{target.x,target.y,0,0,0});
            for(int c=0;c<16;++c)x[c][lane]=sensors[c];
        }
        for(int c=0;c<fly::kCells;++c)rate[c]=four(base_rate[c]);
        for(int c=0;c<8;++c)rate[c]=activate(four(drive[c])+1.25f*x[c],shadow.rate[c]);
        for(int i=0;i<fly::kProjected;++i){
            F4 delta{};
            for(int c=0;c<16;++c)delta+=x[c]*p.projection[i][c];
            int j=p.projected[i];
            rate[j]=activate(four(drive[j])+1.5f*delta,shadow.rate[j]);
        }
        for(int c=0;c<fly::kCells;++c){
            const F4 r=rate[c];
            for(int e=graph.offset[c];e<graph.offset[c+1];++e){
                const auto edge=graph.synapse[e];
                curr[edge.target]+=r*float(edge.count);
            }
        }
        for(int c=0;c<fly::kCells;++c){
            F4 v=curr[c]*p.gain[c];
            if(c<16)feat[c]=v;
            else feat[16+(c-16)/8]+=0.125f*v;
            feat[78]+=v/float(fly::kCells);
            F4 absolute;
            for(int lane=0;lane<4;++lane)absolute[lane]=std::abs(v[lane]);
            feat[79]+=absolute/float(fly::kCells);
        }
        using namespace motor_weights;
        const float* w=weights().data();
        const float* matrix=w+2*width;
        const float* bias=matrix+hidden*width;
        const float* head=bias+hidden;
        for(int i=0;i<width;++i)feat[i]=(feat[i]-w[i])*w[width+i];
        F4 ax=four(head[2*hidden]),ay=four(head[2*hidden+1]);
        for(int j=0;j<hidden;++j){
            F4 h=four(bias[j]);
            for(int i=0;i<width;++i)h+=feat[i]*matrix[j*width+i];
            for(int lane=0;lane<4;++lane)h[lane]=std::max(0.0f,h[lane]);
            ax+=h*head[j];ay+=h*head[hidden+j];
        }
        for(int lane=0;lane<4;++lane){
            result[lane][0]=int(std::lround(40.f*std::clamp(ax[lane],-1.f,1.f)));
            result[lane][1]=int(std::lround(40.f*std::clamp(ay[lane],-1.f,1.f)));
        }
    }
};
