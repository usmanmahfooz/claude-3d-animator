#include "Sequence.hpp"
#include <iostream>
using namespace lady::motion;
int main(){
    Sequence seq;
    seq.add(Action::StartWalk).add(Action::CruiseWalk).add(Action::WalkToRun)
       .add(Action::CruiseRun).add(Action::RunToWalk).add(Action::CruiseWalk)
       .add(Action::WalkToStop);
    double drift=0,ground=0,stretch=0,error=0,join=0;
    for(int j=0;j<=160000;++j){
        double t=j/10000.;
        Beat b{Pace::Flow,t};
        Playback cur=seq.at(t);
        error=std::max({error,std::abs(cur.worldX-flow::distance(t)),std::abs(cur.speed-flow::speed(t)),
                        std::abs(cur.worldX+seq.at(t,true).worldX)});
        for(double side:{0.,.5}){
            Step s=footfall(b,b.phase()+side);
            auto contact=flow::sample(b,b.phase()+side);
            V base=s.foot-pivot(s.roll);
            if(contact.planted)
                drift=std::max(drift,length(base+V{cur.worldX-contact.anchor,0}));
            ground=std::max(ground,base.y);
            stretch=std::max({stretch,std::abs(length(s.hip-s.knee)-264.),std::abs(length(s.knee-s.foot)-257.)});
            if(!std::isfinite(s.knee.y+s.knee.x+base.x+base.y+s.roll))return 2;
            Beat other{Pace::Flow,flowTime(cur.action,cur.localSeconds)};
            auto rhs=footfall(other,other.phase()+side);
            join=std::max({join,length(s.foot-rhs.foot),length(s.knee-rhs.knee),std::abs(s.roll-rhs.roll)});
        }
    }
    for(auto a:{Action::CruiseWalk,Action::CruiseRun,Action::Flow}){
        Beat l{Pace::Flow,flowTime(a,0)},r{Pace::Flow,flowTime(a,duration(a))};
        for(double side:{0.,.5}){
            Step x=footfall(l,l.phase()+side),y=footfall(r,r.phase()+side);
            join=std::max({join,length(x.foot-y.foot),length(x.knee-y.knee),std::abs(x.roll-y.roll)});
        }
    }
    std::cout<<"Support drift "<<drift<<", ground penetration "<<ground<<", leg error "<<stretch
             <<", sequence displacement error "<<error<<", pose error "<<join<<"\n";
    if(std::max({drift,ground,stretch,error,join})>1e-6)return 1;
    Sequence shortTake;
    shortTake.add(Action::StartWalk).add(Action::WalkToRun).add(Action::RunToWalk).add(Action::WalkToStop);
    if(shortTake.length()!=10 || shortTake.at(10).speed!=0)return 3;
    try{shortTake.add(Action::CruiseRun);return 4;}catch(const std::invalid_argument&){}
}
