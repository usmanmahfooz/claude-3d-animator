#pragma once
#include "Tempo.hpp"
// Kinematics in the 1024-unit drawing plane. Positive Y points down.
// Time is in seconds. One phase is a complete left/right stride.
namespace lady::motion {
enum class Pace { Rest, Walk, Run, Flow };
struct Beat {
    Pace pace;
    double t;
    bool flowing()const{return pace==Pace::Flow;}
    double runMix()const{return flowing()?flow::fast(t):double(sprint());}
    double activity()const{return flowing()?flow::load(t):double(!still());}
    bool still()const{return pace==Pace::Rest;}
    bool sprint()const{return pace==Pace::Run;}
    double hz()const{return still()?.25:sprint()?1.5:1.;}
    double phase()const{return flowing()?flow::phase(t):t*hz();}
    double z()const{return 2*pi*phase();}
    double support()const{return sprint()?.365:.615;}
    double stride()const{return sprint()?1096.:674.;}
    double velocity()const{return flowing()?flow::speed(t):still()?0:stride()*hz();}
    double roll()const{return still()?0:sin(z()+.38);}
    // Walk is an inverted pendulum. Run compresses under load and has
    // a short ballistic interval between toe-off and the next contact.
    double bob()const{
        if(flowing()){
            double p=phase();
            return flow::settle(t)+activity()*mix(Beat{Pace::Walk,p}.bob(),Beat{Pace::Run,p/1.5}.bob(),runMix());
        }
        if(still())return 1.45*sin(z());
        if(!sprint())return 10.7*cos(2*z()-.72)+.88*cos(4*z()-.4);
        const double q=frac(phase()*2)*.5, end=support(), flight=.5-end;
        const double g=5930./(hz()*hz()), v=.5*g*flight;
        if(q>end) return -11+v*(q-.5)+.5*g*(q-.5)*(q-.5);
        double f=q/end;
        return -11+v*end*f*(1-f)+11.2*std::pow(sin(pi*f),2)*(1+.24*cos(pi*f));
    }
    double lean()const{
        if(flowing())return flow::pitch(t)+activity()*mix(Beat{Pace::Walk,phase()}.lean(),
            Beat{Pace::Run,phase()/1.5}.lean(),runMix());
        return still()?0:sprint()?8.3+.84*sin(2*z()-.92)+.21*cos(z()):2.4+.56*sin(2*z()-.52);
    }
    double pelvicX()const{return activity()*mix(2.3,3.8,runMix())*sin(2*z()+.5)
        +(flowing()?(-5*flow::impulse(t,.54,1.02)+7*flow::impulse(t,14.25,14.86)):0);}
    double sway()const{return still()?0:(sprint()?8.5:15)*sin(z()+.37);}
};
struct Step{V knee,foot; double roll; V hip;};
struct Knot{double phase,value,slope;};
// Cubic keys use velocities measured in distance per complete stride.
inline double curve(double q,std::initializer_list<Knot> ks){
    auto k=ks.begin();
    for(auto j=k+1;j!=ks.end();k=j++){
        if(q<=j->phase){
            double h=j->phase-k->phase,u=unit((q-k->phase)/h);
            return mix(k->value,j->value,ease(u))+h*u*(1-u)*((1-u)*k->slope-u*j->slope);
        }
    }
    return k->value;
}
inline V pivot(double degrees){
    const double r=degrees*pi/180, radius=degrees<0?-29:80;
    return {radius*(1-cos(r))+35*sin(r),1004-radius*sin(r)-35*cos(r)};
}
inline Step solveLeg(V hip,V foot,double a){
    V axis=foot-hip;
    constexpr double thigh=264, shin=257;
    double distance=length(axis);
    double along=(thigh*thigh-shin*shin+distance*distance)/(2*distance);
    double height=std::sqrt(std::max(0.,thigh*thigh-along*along));
    V knee=hip+normal(axis)*along+perp(normal(axis))*height;
    return {knee,foot,a,hip};
}
inline Step flowStep(Beat,double);
inline Step footfall(Beat b,double phase){
    if(b.flowing())return flowStep(b,phase);
    const bool run=b.sprint();
    const double q=frac(phase),d=b.support(),stride=b.stride(),strike=run?116:179;
    const double landAngle=run?-5:-16, pushAngle=run?42:46;
    const V start=pivot(landAngle)+V{strike,0};
    const V leave=pivot(pushAngle)+V{strike-stride*d,0};
    double a;
    V foot;
    if(q<=d){
        // The active pivot (heel or toe) is stationary in world space.
        a=landAngle*(1-ease(q/(run?.068:.127)))+pushAngle*ramp(q,run?.179:.427,d);
        foot=pivot(a)+V{strike-stride*q,0};
    }else if(run){
        foot.x=curve(q,{{d,leave.x,-stride},{.444,-281,0},{.58,-182,1260},{.731,19,1380},{.894,180,0},{1,start.x,-stride}});
        foot.y=curve(q,{{d,leave.y,0},{.405,898,-980},{.557,728,0},{.714,802,790},{.891,935,382},{1,start.y,0}});
        a=curve(q,{{d,pushAngle,0},{.5,70,0},{.676,38,-217},{.871,-9,0},{1,landAngle,0}});
    }else{
        foot.x=curve(q,{{d,leave.x,-stride},{.647,-208,0},{.764,-66,1840},{.866,107,1400},{.96,184,0},{1,start.x,-stride}});
        foot.y=curve(q,{{d,leave.y,0},{.682,890,0},{.804,923,379},{.894,943,6},{1,start.y,0}});
        a=curve(q,{{d,pushAngle,0},{.661,52,0},{.78,13,-369},{.922,-19,0},{1,landAngle,0}});
    }
    // Axial rotation advances the swinging hip and retracts the stance hip.
    V hip={b.pelvicX()+(run?11:14)*cos(2*pi*q+.39),(run?486:465)+b.bob()+2.3*sin(2*pi*q)};
    return solveLeg(hip,foot,a);
}
}


#include "Footsteps.hpp"
