#pragma once
namespace lady::motion {
namespace flow {
// One entry per heel strike. The first two entries are the planted
// feet in the opening pose. The last two remain planted at the end.
struct Contact { double x,release,heel,toe; };
inline const Contact& landing(int index){
    static const auto steps=[]{
        std::array<Contact,33> a{};
        a[0]={-21,1.085,0,22};
        a[1]={25,1.615,0,27};
        for(int j=2;j<31;++j){
            double p=(j+1)*.5,lo=0,hi=16;
            for(int k=0;k<46;k++){
                double t=(lo+hi)*.5;
                if(phase(t)<p)lo=t;else hi=t;
            }
            double r=fast(hi),stance=fast(hi+.15);
            a[j]={distance(hi)+mix(179,116,r),p+mix(.615,.365,stance),
                  mix(-16,-5,r),mix(46,42,stance)};
        }
        a[2].x-=46; a[2].heel=-11;
        a[30].x-=21; a[30].toe=31;
        a[31]={distance(16)+25,100,-12,0};
        a[32]={distance(16)-21,100,-4,0};
        return a;
    }();
    return steps[index];
}
struct ContactPose {V foot; double roll; bool planted; double anchor;};
inline ContactPose sample(Beat b,double shifted){
    // The far foot starts half a cycle ahead of the near foot.
    int side=shifted-b.phase()>.25;
    double p=b.phase();
    int index=std::clamp(int(std::floor(shifted))*2-side-1,1-side,31+side);
    const auto& a=landing(index);
    double from=(index+1)*.5, x=a.x-distance(b.t);
    if(p<=a.release){
        double angle=a.heel*(1-ramp(p,from,from+mix(.127,.068,unit((.615-a.release+from)*4))))
                    +a.toe*ramp(p,a.release-(index<2?.132:.187),a.release);
        return {pivot(angle)+V{x,0},angle,true,a.x};
    }
    const auto& next=landing(index+2);
    double u=unit((p-a.release)/(from+1-a.release));
    double r=unit((.615-a.release+from)*4);
    if(index<2)r=0;
    // Reuse the two steady-state recovery arcs, parameterized by swing
    // progress. Reconstruct horizontal travel between fixed world anchors.
    auto swing=[&](Pace mode){
        Beat ref{mode,0};
        double q=mix(ref.support(),1.,u);
        Step s=footfall(ref,q);
        V base=pivot(s.roll);
        double advance=(s.foot.x-base.x-(ref.sprint()?116:179))/ref.stride()+q;
        return std::array<double,3>{advance,base.y-s.foot.y,s.roll};
    };
    auto w=swing(Pace::Walk),v=swing(Pace::Run);
    double advance=mix(w[0],v[0],r), lift=mix(w[1],v[1],r);
    double scale=unit((next.x-a.x)/590.);
    double roll=mix(w[2],v[2],r)*scale+
        (a.toe-scale*mix(46,42,r))*(1-ease(u))+
        (next.heel-scale*mix(-16,-5,r))*ease(u);
    if(index<2||index>=30){
        advance=ease(u);
        lift*=.53+.47*scale;
    }
    return {pivot(roll)+V{x+advance*(next.x-a.x),-lift},roll,false,0};
}
}
inline Step flowStep(Beat b,double phase){
    auto contact=flow::sample(b,phase);
    double q=frac(phase),r=b.runMix(),strength=b.activity();
    V hip{b.pelvicX()+strength*mix(14,11,r)*cos(2*pi*q+.39),
          mix(459,mix(465,486,r),strength)+b.bob()+strength*2.3*sin(2*pi*q)};
    return solveLeg(hip,contact.foot,contact.roll);
}
}

