#pragma once
namespace lady::motion {
// A damped chain simulated for several cycles before sampling. Positions
// live in the tracking camera's coordinates so that the tips can lag the
// shoulder. Wind is the air velocity relative to the translating runner.
struct HairCycle {
    static constexpr int pieces=24, frames=240;
    using Chain=std::array<V,pieces+1>;
    Chain path[frames];
    explicit HairCycle(Pace pace){
        Beat b{pace,0};
        double dt=1/(frames*b.hz()), seg=408./pieces;
        auto pin=[&](){return V{b.pelvicX()+5.7*b.lean(),.77*b.bob()};};
        V root=pin();
        Chain cur{},prev{};
        for(int k=0;k<=pieces;k++)cur[k]=prev[k]=root+dir(b.sprint()?-47:-18)*(seg*k);
        for(int tick=0;tick<frames*10;tick++){
            b.t=tick*dt;
            root=pin();
            cur[0]=root;
            for(int i=1;i<=pieces;i++){
                double u=double(i)/pieces;
                V velocity=(cur[i]-prev[i])*(1/dt);
                V air={-b.velocity()-velocity.x,-velocity.y};
                // Quadratic drag, plus gravity and bending stiffness.
                V force=air*((b.sprint()?.0031:.004)*length(air)*(1.2-.55*u))+V{0,5810};
                V next=cur[i]+velocity*(dt*std::exp(-3*dt))+force*(dt*dt);
                prev[i]=cur[i];cur[i]=next;
            }
            for(int pass=0;pass<11;pass++){
                for(int i=1;i<pieces;i++)
                    cur[i]=cur[i]+(cur[i-1]+cur[i+1]-cur[i]*2)*.053;
                for(int i=1;i<=pieces;i++){
                    V v=cur[i]-cur[i-1], correction=v-normal(v)*seg;
                    if(i>1)cur[i-1]=cur[i-1]+correction*.48;
                    cur[i]=cur[i]-correction*(i>1?.52:1.);
                }
            }
            // Record tangents, then reconstruct the ribbon at constant length.
            if(tick>=frames*9){
                Chain& out=path[tick%frames];
                for(int k=1;k<=pieces;k++)out[k]=normal(cur[k]-cur[k-1]);
                out[0]=out[1];
            }
        }
    }
    double angle(double phase,int j)const{
        double time=frac(phase)*frames;
        int i=int(time)%frames,k=j/2;
        auto sample=[&](int f){return (path[f][k]+path[f][(j+1)/2])*.5;};
        V d=sample(i)*(1-frac(time))+sample((i+1)%frames)*frac(time);
        return std::atan2(-d.x,d.y);
    }
};
inline const HairCycle& cycle(bool run){
    if(run){static const HairCycle fast(Pace::Run);return fast;}
    static const HairCycle slow(Pace::Walk);return slow;
}
} // namespace
