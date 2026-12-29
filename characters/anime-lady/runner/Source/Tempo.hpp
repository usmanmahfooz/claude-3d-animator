#pragma once
// Distances use the same unscaled profile coordinates as Stride.hpp.
// Cadence and speed have separate integrals. Neither resets at a cut.
namespace lady::motion::flow {
inline double integral(double t,double a,double b){
    double u=unit((t-a)/(b-a));
    return (b-a)*u*u*u*(1-.5*u)+std::max(0.,t-b);
}
inline double moving(double t){return ramp(t,.91,1.99)-ramp(t,13.60,14.65);}
inline double fast(double t){return ramp(t,5.5,6.5)-ramp(t,9.5,10.5);}
inline double extra(double t){return integral(t,5.5,6.5)-integral(t,9.5,10.5);}
inline double speed(double t){return 674*moving(t)+970*fast(t);}
inline double distance(double t){
    return 674*(integral(t,.91,1.99)-integral(t,13.60,14.65))+970*extra(t);
}
inline double phase(double t){return t+.5*extra(t);}
inline double load(double t){return ramp(t,.96,1.97)-ramp(t,13.69,14.68);}
inline double impulse(double t,double a,double b){
    double u=unit((t-a)/(b-a));
    return 16*u*u*(1-u)*(1-u);
}
inline double pitch(double t){
    return 3.9*impulse(t,.63,1.94)+4.3*impulse(t,5.01,6.52)
        -4.6*impulse(t,9.12,10.86)-4.0*impulse(t,13.34,14.59)
        +1.2*impulse(t,14.34,15.21);
}
inline double settle(double t){
    return 10.2*hold(t,9.98,10.42,.29)+7.7*impulse(t,.64,1.34)+5.4*impulse(t,14.14,14.84)
        -1.3*impulse(t,14.65,15.37)+(1-load(t))*1.35*sin(pi*t*.875);
}
// A damped response to forward acceleration. Return to the periodic
// solution at clip handles, so arbitrary numbers of cruise cycles can fit.
inline double inertia(double t){
    struct Response{
        std::array<double,3841> v{};
        Response(){
            double velocity=0;
            for(int i=1;i<=3840;i++){
                double time=i/240.;
                double acceleration=(speed(time)-speed(time-1./240))*240;
                velocity+=(.031*acceleration-94*v[i-1]-11*velocity)/240;
                v[i]=v[i-1]+velocity/240;
            }
        }
    };
    static const Response r;
    double x=std::clamp(t*240.,0.,3839.99);
    int i=int(x);
    double gate=hold(t,.9,2.48,.42)+hold(t,5.37,6.68,.23)
              +hold(t,9.37,10.68,.23)+hold(t,13.59,15.65,.32);
    return mix(r.v[i],r.v[i+1],x-i)*gate;
}
}


