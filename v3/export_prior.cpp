// Offline-only extractor. Only the eight tensors used by the movement prior
// are exported. The public source's shooting, value and search heads stay here.
#define TRAINING
#include "../meow-ai-arena/soccer-train/bots/gpt-6.2-astra/player.cpp"
#include <fstream>
int main(int argc,char** argv) {
    if(argc!=2)return 2;
    pitch::packed::init();
    std::ofstream out(argv[1],std::ios::binary);
    for(const char* name:{"movement.w1","movement.w2","movement.wp","movement.wr",
                          "movement.b1","movement.b2","movement.bp","movement.br"}) {
        const auto* v=pitch::packed::find(name);
        if(!v)return 2;
        out.write(reinterpret_cast<const char*>(v->data.data()),sizeof(float)*v->data.size());
    }
    return out.good()?0:1;
}
