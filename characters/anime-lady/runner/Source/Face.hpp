#pragma once
#include "Layers.hpp"
#include <algorithm>
#include <cmath>
#include <ostream>
#include <iomanip>
namespace lady {
constexpr double pi = 3.141592653589793;
inline double unit(double x){ return std::clamp(x,0.,1.); }
inline double ease(double x){ x=unit(x); return x*x*(3-2*x); }
inline double ramp(double t,double a,double b){ return ease((t-a)/(b-a)); }
inline double hold(double t,double a,double b,double fade){
    return ramp(t,a-fade,a)*(1-ramp(t,b,b+fade));
}
struct Pose {
    double lids=0, jaw=0, smile=0, worry=0, gaze=0, tilt=0, wind=1;
    double round=0, surprise=0, lookY=0, nod=0, breath=1;
};
// Ten-second looping performance. All secondary motion uses absolute time.
inline Pose demo(double seconds){
    double t=std::fmod(seconds,10.), a=t*pi/5;
    Pose p;
    for(double at : {1.10, 3.37, 5.07, 5.39, 7.70, 9.13})
        p.lids=std::max(p.lids,hold(t,at,at+.036,.085)*(1-ramp(t,at+.02,at+.24)*.12));
    p.smile=.18+.7*hold(t,1.65,3.19,.62)+.81*hold(t,7.58,8.85,.67);
    p.worry=.91*hold(t,5.2,6.25,.63);
    p.surprise=.88*hold(t,4.28,4.59,.32);
    p.gaze=-.8*hold(t,.38,1.13,.14)+.76*hold(t,3.38,4.73,.13)-.59*hold(t,5.34,6.1,.16);
    p.lookY=.62*hold(t,5.17,6.19,.29)-.3*hold(t,4.06,4.76,.21);
    p.tilt=1.2*std::sin(2*a)-4.1*hold(t,1.4,2.54,.79)+4.7*hold(t,4.03,5.66,.98)-2.8*hold(t,7.42,8.42,.78);
    p.nod=6*hold(t,5.26,6.12,.37)+9*hold(t,7.68,7.76,.28)-3*hold(t,4.23,4.55,.21);
    // Syllable peaks, lengths, mouth opening and rounding.
    constexpr double cues[][4]={{1.48,.17,.68,.3},{1.74,.15,.44,.6},{2.02,.22,.86,.08},
        {2.24,.13,.42,.1},{2.57,.19,.66,.88},{2.84,.18,.4,.13},{3.12,.23,.52,.32},
        {4.34,.36,.44,1},{5.58,.17,.52,.23},{5.82,.20,.8,.64},{6.18,.24,.63,.28},
        {6.42,.16,.42,.9},{6.72,.2,.82,.31},{7,.2,.57,.1},{7.27,.21,.52,.17},
        {8.11,.22,.73,.1},{8.40,.21,.47,.5},{8.66,.21,.44,.06}};
    for(auto& c:cues){
        double f=ease(1-std::abs(t-c[0])/c[1]);
        p.jaw+=c[2]*f; p.round+=c[3]*f;
    }
    return p;
}
namespace detail {
using std::sin;
using std::cos;
using std::ostream;
inline void mirror(ostream& o,int side){
    o<<(side==1?"<g>":"<g transform='translate(800 0) scale(-1 1)'>");
}
inline void eye(ostream& o, const Pose& p, int side){
    mirror(o,side);
    double open=(1-p.lids)*(1-.17*p.smile+.24*p.surprise-.07*p.worry);
    double high=437-95*open-8*p.smile;
    double low=437+9*open-13*p.smile;
    double outer=398-14*open-6*p.smile, inner=402;
    double brow=340-22*p.worry-16*p.surprise+3*p.smile;
    double browMid=291-17*p.surprise+9*p.worry-6*p.smile;
    o<<"<ellipse cx='274' cy='469' rx='70' ry='41' fill='url(#rose)' opacity='"<<.72+.28*p.smile<<"'/>"
     <<"<path fill='#473239' d='M244 340Q268 "<<browMid<<" 358 "<<brow<<" Q284 "<<browMid+32<<" 244 340'/>"
     <<"<path fill='none' stroke='#ae716e' stroke-width='2' opacity='"<<.32+.67*(1-p.lids)
     <<"' d='M245 "<<outer-11<<" Q277 "<<high-5<<" 353 "<<inner-26<<"'/>";
    const char* id=side==1?"leftLid":"rightLid";
    o<<"<defs><path id='shape"<<id<<"' d='M247 "<<outer<<" Q295 "<<high<<" 356 "<<inner
     <<" Q301 "<<low<<" 247 "<<outer<<"Z'/><clipPath id='"<<id<<"'><use href='#shape"<<id<<"'/></clipPath></defs>";
    if(open>.025){
        o<<"<use href='#shape"<<id<<"' fill='#fffcff'/><g clip-path='url(#"<<id<<")'>"
         <<"<g transform='translate("<<side*14*p.gaze<<" "<<p.lookY*11<<")'>"
         <<R"_(<circle cx="301" cy="389" r="31.6" fill="url(#eye)" stroke="#2a2236" stroke-width="2"/>
<ellipse cx="301" cy="390" rx="14" ry="20" fill="#242036"/>
<path fill="#ceeaff" d="M276 396Q299 425 325 397Q306 433 276 396"/>
<circle cx="282" cy="382" r="8" fill="white"/><circle cx="317" cy="401" r="4" fill="white"/>
<circle cx="288" cy="403" r="1.7" fill="#fcfeff"/></g></g>)_";
    }
    o<<"<path fill='#171321' d='M356 "<<inner<<" Q295 "<<high+6<<" 251 "<<outer+6
     <<" L226 "<<outer-13<<" L246 "<<outer-6<<" L235 "<<outer-23<<" L256 "<<outer-9
     <<" Q304 "<<high-13<<" 356 "<<inner<<"'/>"
     <<"<path fill='none' stroke='#573446' stroke-width='2' d='M249 "<<outer+1<<" Q268 "<<.5*(outer+low)+3<<" 287 "<<.38*outer+.46*low+.16*inner<<"'/>"
     <<"<circle cx='265' cy='430' r='2' fill='#734954'/></g>";
}
inline void mouth(ostream& o, const Pose& p){
    double j=p.jaw, r=p.round, w=46+11*p.smile-22*r-4*p.worry;
    double corner=537-10*p.smile+9*p.worry, top=534-9*j, bottom=539+37*j;
    o<<"<g transform='translate(400 0) scale("<<w/46<<" 1)'>"
     <<"<path fill='#dc8487' d='M-47 "<<corner<<" Q-15 "<<top-10<<" 0 "<<top-6
     <<" Q15 "<<top-10<<" 47 "<<corner<<" Q0 "<<bottom+25+21*j<<" -47 "<<corner<<"'/>"
     <<"<defs><path id='opening' d='M-46 "<<corner<<" C-26 "<<top<<" -13 "<<top<<" 0 "<<top
     <<" C13 "<<top<<" 26 "<<top<<" 46 "<<corner<<" C23 "<<bottom<<" -23 "<<bottom<<" -46 "<<corner<<"Z'/>"
     <<"<clipPath id='mouthClip'><use href='#opening'/></clipPath></defs>"
     <<"<use href='#opening' fill='#73273e'/>";
    if(j>.075){
        o<<"<g clip-path='url(#mouthClip)'><ellipse cx='0' cy='"<<bottom-4<<"' rx='29' ry='"<<19*j<<"' fill='#ed8091'/>"
         <<"<path fill='#ffeae2' d='M-36 512H36V"<<top+4*j<<" Q0 "<<top+11*j<<" -36 "<<top+4*j<<"Z'/></g>";
    }
    o<<"<ellipse cx='-5' cy='"<<.25*corner+.75*bottom+7-5*j<<"' rx='11' ry='1.7' fill='#fff3f0'/></g>";
}
inline void headStart(ostream& o,const Pose& p){
    o<<"<g transform='translate(0 "<<p.nod<<") rotate("<<p.tilt<<" 400 555)'>";
}
inline void rear(ostream& o,double a,const Pose& p){
    headStart(o,p);
    for(int s : {1,-1}){
        mirror(o,s);
        double x=s*(p.wind*(41*sin(2*a-.81)+21*sin(3*a+s*.4))+7*p.tilt);
        o<<"<path fill='url(#hair)' stroke='#12111d' stroke-width='3' d='M401 82Q324 23 242 104C125 168 174 390 "
         <<98+.4*x<<" 646 Q"<<73+.6*x<<" 805 "<<x-32<<" 975 Q"<<x+86<<" 836 "<<120+.66*x<<" 697L"<<x+30<<" 1050H401Z'/>"
         <<"<path fill='#45475b' d='M183 390Q"<<157+.35*x<<" 737 "<<78+.8*x<<" 810Q"<<142+.35*x<<" 712 183 390M219 425L"
         <<163+.7*x<<" 776L"<<191+.5*x<<" 699Z'/>"
         <<"<path fill='none' stroke='#202030' stroke-width='2' d='M178 350Q"<<132+.45*x<<" 720 "<<x+12<<" 894'/></g>";
    }
    o<<"</g>";
}
// Tapered strands sampled from root to tip. Head roll is progressively
// countered by gravity. The wind phase lags farther down the strand.
inline void lock(ostream& o,double a,const Pose& p,int s,int strand){
    const double length=(s==1?1045:957)-strand*95;
    auto point=[&](double u,double edge){
        double phase=2*a-3.6*u+s*.31+.44*strand;
        double breeze=p.wind*(69*sin(phase)+28*sin(3*a-5*u+.9*s)+15*sin(5*a-7*u));
        double x=229+23*sin(u*4.1)-201*std::pow(u,3.1)+s*u*u*(breeze+p.tilt*15.1)
                 +s*10*u*sin(2*a-1.2)+strand*(strand==1?56:-44)*u*u;
        double width=strand==0?(7+25*sin(pi*std::pow(u,1.4)))*(1-std::pow(u,6)):1.6*(1-u);
        o<<x+edge*width<<" "<<395+length*u-13*u*u*p.wind*sin(phase)<<" ";
    };
    o<<"<path fill='"<<(strand?"#171622":"url(#hair)")<<"' stroke='#151421' stroke-width='"<<(strand?.6:2.)<<"' d='M";
    for(int k=0;k<=48;k++) point(k/48.,-1);
    for(int k=48;k>=0;k--) point(k/48.,1);
    o<<"Z'/>";
    if(!strand){
        o<<"<path fill='#515367' opacity='.83' d='M";
        for(int i=0;i<=24;i++) point(.13+i*.018,-.6+.49*sin(i*pi/24));
        for(int i=24;i>=0;i--) point(.13+i*.018,-.6);
        o<<"Z'/>";
    }
}
inline void face(ostream& o,double a,const Pose& p){
    headStart(o,p);
    o<<R"_(<use href="#ear"/><use href="#ear" transform="translate(800 0) scale(-1 1)"/>)_";
    double chin=628+8*p.jaw;
    o<<"<path fill='url(#skin)' stroke='#4a313e' stroke-width='3' d='M400 130Q164 125 225 445C238 521 338 600 387 "<<chin
     <<" Q400 "<<chin+6<<" 413 "<<chin<<" C462 600 562 521 575 445Q636 125 400 130Z'/>"<<art::nose<<"<path fill='#171622' d='M395 101H405V204L400 206L395 204Z'/>";
    eye(o,p,1); eye(o,p,-1); mouth(o,p);
    for(int s:{1,-1}){
        mirror(o,s);
        for(int k:{1,2,0})lock(o,a,p,s,k);
        double swing=s*(-p.tilt+3.4*sin(4*a-.35)+p.wind*2.3*sin(3*a+.17*s));
        o<<"<use href='#locks'/><use href='#pendant' transform='rotate("<<swing<<" 214 485)'/></g>";
    }
    o<<"</g>";
}
} // namespace detail
} // namespace lady
