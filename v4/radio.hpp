#include <cstdio>

struct TeamRadio {
    int last=-2, my=-1, opp=-1, confirmed=-1, renewed=-20;
    int offer=-1, accepted=-1, sent=0, tx=0;
    int old_tactic=-1, old_role=-1, old_my=-1, old_opp=-1, logged=0;

    // Both roles take effect on phase 3, after offer, acknowledgement and commit.
    // The team's two copies share no memory. The copy behind MSG receives one tick later.
    int role(const Frame& f, bool specialist, int nominated) {
        if(!specialist || last!=f.t-1 || my!=f.my || opp!=f.opp || f.t-renewed>16)
            confirmed=-1;
        if(last!=f.t-1 || my!=f.my || opp!=f.opp || !specialist)
            offer=accepted=-1;
        last=specialist?f.t:-2;
        my=f.my; opp=f.opp; tx=0;
        if(!specialist)return nominated;
        int phase=f.t%8;
        if(phase==0 && f.idx==0) {
            offer=nominated;
            tx=64+offer;
        } else if(phase==1 && f.idx==1) {
            accepted=(f.msg==64 || f.msg==65)?f.msg-64:-1;
            if(accepted>=0)tx=66+accepted;
        } else if(phase==2 && f.idx==0 && offer>=0 && f.msg==66+offer) {
            tx=68+offer;
        } else if(phase==3) {
            int agreed=f.idx==0?offer:accepted;
            if(agreed>=0 && (f.idx==0?sent:f.msg)==68+agreed) {
                confirmed=agreed;
                renewed=f.t;
            }
            offer=accepted=-1;
        }
        return confirmed<0?nominated:confirmed;
    }

    void finish(const Frame& f, Plan& p, int tactic) {
        if(last==f.t && tx && p.msg<=2)p.msg=tx;
        sent=p.msg;
        int lead=last==f.t?confirmed:-1;
        const char* event=f.t==0?"start":(f.my!=old_my || f.opp!=old_opp)?"score":
            tactic!=old_tactic?"tactic":lead!=old_role?"role":f.left==1?"end":nullptr;
        if(event && (logged<28 || f.left==1)){
            ++logged;
            std::fprintf(stderr,"t=%d p=%d %s mode=%d lead=%d score=%d-%d rx=%d tx=%d\n",
                f.t,f.idx,event,tactic,lead,f.my,f.opp,f.msg,p.msg);
        }
        old_tactic=tactic; old_role=lead; old_my=f.my; old_opp=f.opp;
    }
};
