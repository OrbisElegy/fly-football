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
