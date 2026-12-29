#include "Film.hpp"
#include <iostream>
using namespace lady::motion;
int main() {
    for(Pace pace : {Pace::Walk, Pace::Run}) {
        double drift=0, penetration=0, stretch=0, repeat=0;
        for(int i=0;i<10000;++i) {
            double phase=i/10000.;
            Beat b{pace,phase/Beat{pace,0}.hz()};
            for(double side : {0.,.5}) {
                double q=frac(phase+side);
                Step s=footfall(b,q);
                V ground=s.foot-pivot(s.roll);
                if(q<=b.support()) {
                    V expected={(b.sprint()?116.:179.)-b.stride()*q,0};
                    drift=std::max(drift,length(ground-expected));
                }
                penetration=std::max(penetration,ground.y);
                stretch=std::max({stretch,std::abs(length(s.hip-s.knee)-264.),std::abs(length(s.knee-s.foot)-257.)});
                Step next=footfall({pace,b.t+2.},phase+side+2*b.hz());
                repeat=std::max({repeat,length(s.foot-next.foot),length(s.knee-next.knee),std::abs(s.roll-next.roll)});
                if(!std::isfinite(s.roll+ground.y+ground.x+s.knee.x+s.knee.y))return 2;
            }
        }
        std::cout<<(pace==Pace::Run?"Run":"Walk")<<" pivot drift "<<drift<<", penetration "<<penetration
                 <<", segment error "<<stretch<<", loop error "<<repeat<<"\n";
        if(std::max({drift,penetration,stretch,repeat})>1e-7)return 1;
    }
}
