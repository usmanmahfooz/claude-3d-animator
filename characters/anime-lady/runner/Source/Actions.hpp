#pragma once
#include "Scene.hpp"
#include <array>
namespace lady {
namespace motion {
using std::sin; using std::cos; using std::ostream;
struct V{double x,y;};
inline V operator+(V a,V b){return {a.x+b.x,a.y+b.y};}
inline V operator-(V a,V b){return {a.x-b.x,a.y-b.y};}
inline V operator*(V a,double s){return {a.x*s,a.y*s};}
inline ostream& operator<<(ostream& o,V v){return o<<v.x<<" "<<v.y<<" ";}
inline V perp(V d){return {d.y,-d.x};}
inline V dir(double degrees){double u=degrees*pi/180;return {sin(u),cos(u)};}
inline double length(V d){return std::hypot(d.x,d.y);}
inline V normal(V d){return d*(1/std::max(.001,length(d)));}
inline double frac(double t){return t-std::floor(t);}
inline double mix(double a,double b,double u){return a+(b-a)*u;}
inline void group(ostream& o,V v,double r=0){o<<"<g transform='translate("<<v<<") rotate("<<r<<")'>";}
inline V local(V a,V axis,double u,double v){return a+axis*u+perp(axis)*v;}
// Local hand points along +x. Individual fingertips spread and curl around the palm.
inline void hand(ostream& o,V w,double angle,double curl,double spread,bool flip){
    group(o,w,angle);
    o<<"<g transform='scale(1 "<<(flip?-1:1)<<")' stroke='#7f4d58' stroke-width='3.2' stroke-linejoin='round' fill='url(#skin)'>";
    const double sizes[]={61,78,86,78};
    for(int i=0;i<4;i++){
        double y=31-i*21, l=sizes[i]*(1-.81*curl),dy=(1.5-i)*13*spread+curl*19;
        o<<"<path d='M59 "<<y-13<<" Q"<<77+l*.46<<" "<<y-13+dy*.3<<" "<<75+l<<" "<<y-9+dy
         <<" q18 9 0 19 L69 "<<y+12<<"Z'/>";
    }
    o<<"<path d='M-38 -35Q18 -37 46 -44L76 -41Q91 -25 87 4L80 41Q46 55 7 38L-36 34Z'/>"
      <<"<path stroke='none' fill='#f9dfd6' d='M46 -41L88 -40L81 39L53 44Z'/>"
      <<"<path d='M8 -33Q41 -55 63 "<<-72+curl*49<<" Q81 "<<-82+curl*57<<" 87 "<<-64+curl*52
      <<" L66 "<<-33+curl*44<<" Q53 -14 32 -9'/>"
      <<"<path fill='none' stroke='#dfa8a5' d='M49 11Q62 9 69 25'/></g></g>";
}
// The sleeve hangs under both bones. Its loose corner follows the wrist with a delay.
inline void arm(ostream& o,V shoulder,V elbow,V wrist,double palm,double curl,double wave,bool far=false,bool flip=false){
    V a=normal(elbow-shoulder),b=normal(wrist-elbow);
    V n=perp(a),m=perp(b);
    V tip=elbow+V{-72+wave,361+.12*wave};
    if(far)o<<"<g opacity='1'>";
    o<<"<path fill='url(#cloud)' stroke='#303955' stroke-width='4' d='M"<<shoulder+n*106
     <<" C"<<shoulder+n*111-a*158<<shoulder-n*116-a*149<<shoulder-n*108
     <<" Q"<<elbow-n*143<<tip<<" Q"<<elbow+n*156<<shoulder+n*106<<"Z'/>"
     <<"<path fill='#597ba3' opacity='.55' d='M"<<shoulder-a*48<<" Q"<<elbow-n*106<<tip<<" L"<<elbow+n*30<<"Z'/>";
    hand(o,wrist,palm,curl,1-curl,flip);
    V u=wrist-b*18+m*83,v=wrist-b*18-m*83;
    V top=u,bot=v;
    o<<"<path fill='url(#cloud)' stroke='#303955' stroke-width='4' d='M"<<top<<" Q"<<elbow+V{-12,-98}<<elbow+V{-92,-41}
     <<" Q"<<elbow+V{-149+wave*.4,128}<<tip<<" Q"<<elbow+V{79,222}<<bot<<"Z'/>"
     <<"<path fill='#5f83a8' opacity='.56' d='M"<<top-b*24<<" Q"<<elbow+V{14,128}<<elbow+V{-111,68}
     <<" Q"<<elbow+V{0,187}<<top-b*24<<" M"<<bot<<" Q"<<elbow+V{-52,263}<<tip<<" L"<<elbow+V{115,150}<<"Z'/>"
     <<"<path fill='#eaf4ff' stroke='#32405b' stroke-width='4' d='M"<<u<<'L'<<v<<'L'<<v-b*60<<'L'<<u-b*60<<"Z'/>"
     <<"<path stroke='#6386a8' stroke-width='6' d='M"<<u-b*46<<" L"<<v-b*46<<"'/>";
    if(far)o<<"</g>";
}
} // motion
} // lady
#include "Profiles.hpp"
