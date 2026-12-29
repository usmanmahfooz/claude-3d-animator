#pragma once
#include "Actions.hpp"

namespace lady::motion {
enum class RunView { Front, Rear, Left, Right };
namespace running {
// The camera looks along the direction of travel. The anatomical right
// leg appears on screen left in front view and screen right from behind.
inline void shoes(ostream& o,Beat b,bool rear){
    for(int side:{-1,1}){
        bool right=(side==1)==rear;
        Step f=footfall(b,b.phase()+(right?0:.5));
        double clear=std::max(0.,pivot(f.roll).y-f.foot.y);
        double recovery=unit(clear/220), heel=unit(f.roll/63);
        double depth=(rear?-1:1)*f.foot.x;
        double x=side*(29+16*recovery+4*heel);
        double y=1004-.87*clear;
        double scale=1+.00032*depth;
        o<<"<g transform='translate("<<x<<" "<<y<<") scale("<<side*scale<<" "<<scale<<")'>";
        double shin=-8-12*recovery;
        o<<"<path fill='#2a3d5a' stroke='#1a2841' stroke-width='1.7' d='M-19 -10L"
         <<shin-32<<" -243L"<<shin+35<<" -243L19 -13Z'/>";
        o<<"<g transform='rotate("<<-8*recovery<<") scale(1 "<<1+.86*heel<<")'>";
        o<<R"_(<path d="M-21 -68Q0 -63 22 -68L20 -20H-20Z" fill="#acc2dc"/>
<path fill="url(#blue)" stroke="#111e33" stroke-width="2" d="M-21 -39Q-3 -32 21 -39C22 -31 38 -20 31 -5Q14 5 -23 -3Q-31 -11 -21 -39Z"/>
<path fill="none" stroke="#728ead" stroke-width="2" d="M-24 -9Q4 -4 32 -11"/>)_";
        if(rear){
            o<<"<path fill='#131e33' d='M-24 -5Q-22 "<<-6-34*heel<<" 3 "<<-6-34*heel
             <<"Q29 "<<-6-34*heel<<" 30 -5Q6 4 -24 -5'/>";
        }else o<<"<path fill='#7185a2' opacity='.69' d='M-16 -19Q-8 -30 18 -23Q2 -23 -16 -19'/>";
        o<<"</g></g>";
    }
}
// The embroidered skirt follows the delayed thigh swing. Each pleat
// ends on the same edge as the hem and trim, even during flight.
inline void robe(ostream& o,Beat b,bool rear,double sway){
    double z=b.z(), sign=rear?1:-1;
    Step right=footfall(b,b.phase()-.117),left=footfall(b,b.phase()+.383);
    double bias=sign*(right.knee.x-left.knee.x)/305.;
    double lag=sign*15*sin(z-1.45);
    double width=181+9*sin(2*z-.76);
    auto edge=[&](double u){
        double v=u*2-1, wave=sin(6*pi*u+.43*sin(z)*v);
        return V{lag+width*v+4*sin(2*z+7*u),
            (rear?864.:843.)+.42*b.bob()-31*v*v+8*wave*wave
            -28*bias*v+8*sin(2*z-1.8+5*u)+6*sin(z+5*u)};
    };
    auto waist=[&](double u){return V{sway+131*(u-.5),300+b.bob()};};
    auto bend=[&](double u){return V{(2*u-1)*94+10*bias+5*sin(z-2*u),662+16*bias*(2*u-1)};};
    o<<"<defs><path id='flare' d='M"<<waist(0)<<"Q"<<bend(0)<<edge(0);
    for(int i=1;i<=90;i++)o<<"L"<<edge(i/90.);
    o<<"Q"<<bend(1)<<waist(1)<<"Z'/><clipPath id='fluted'><use href='#flare'/></clipPath></defs>"
     <<"<use href='#flare' fill='url(#blue)' stroke='#152239' stroke-width='2.4'/><g clip-path='url(#fluted)'>";
    for(int i=1;i<12;i++){
        double u=i/12.,w=.025+.008*sin(i+z);
        o<<"<path fill='#0d182e' opacity='.52' d='M"<<waist(u)
         <<"Q"<<bend(u)<<edge(u)+V{0,5}<<"L"<<edge(u-w)+V{0,5}<<"Q"<<bend(u-w*.81)<<waist(u)<<"Z'/>"
         <<"<path fill='#829ab9' opacity='.16' d='M"<<waist(u)
         <<"Q"<<bend(u)<<edge(u)+V{0,4}<<"L"<<edge(u+.014)+V{0,4}<<"Q"<<bend(u+.017)<<waist(u)<<"Z'/>";
    }
    o<<"<path stroke='#9ebad3' stroke-width='2.5' fill='none' d='M";
    for(int i=0;i<=90;i++)o<<edge(i/90.)+V{0,-21};
    o<<"'/>";
    for(int i=0;i<11;i++){
        double u=.112+.0776*i;
        o<<"<use href='#flower' transform='translate("<<edge(u)+V{0,-57}<<") scale(.16) rotate("<<45+7*sin(z+4*u)<<")'/>";
    }
    o<<"</g>";
}
// A flexed elbow changes its projected length as the hand comes
// towards the camera. Each sleeve corner trails the wrist independently.
inline void armView(ostream& o,Beat b,int side,bool rear){
    double z=b.z()+(((side==1)==rear)?0:pi);
    double swing=-cos(z+.31), reach=(1+swing)*.5;
    double near=rear?1-reach:reach;
    double lift=sin(z+.17);
    V shoulder={77+5*near,195-9*swing};
    V elbow={118+12*lift-9*swing,299+25*lift+15*near};
    V cuff={116-72*reach+9*lift,338-107*reach+15*lift};
    V tip={123+16*sin(z-.82)+16*near,531-68*reach+29*sin(z-.43)};
    o<<"<g transform='scale("<<side<<" 1)'>";
    o<<"<path fill='url(#mist)' stroke='#344563' stroke-width='1.6' d='M"<<shoulder+V{-32,9}
     <<"Q"<<shoulder+V{-5,-68}<<shoulder+V{44,-4}<<"Q"<<elbow+V{61,0}<<tip
     <<"Q"<<tip+V{-92,-27}<<shoulder+V{-32,9}<<"Z'/>"
     <<"<path fill='#6585a8' opacity='.54' d='M"<<shoulder+V{25,7}<<"Q"<<elbow+V{-28,-49}<<tip
     <<"L"<<elbow+V{-50,17}<<"Z'/>";
    if(!rear){
        double k=.87+.25*reach;
        o<<"<g transform='translate("<<cuff<<") rotate("<<-8-19*reach<<") scale("<<k<<")'>"
         <<R"_(<path fill="url(#skin)" stroke="#8c555d" stroke-width="1.3" d="M-11 18L-14 3Q-28 -14 -18 -23Q-14 -33 -3 -33Q7 -42 13 -32Q25 -32 23 -16L18 -4L10 19Z"/>
<path fill="#ffdcd1" stroke="#a46568" stroke-width="1" d="M-15 -18Q-9 -30 4 -23L11 -13Q8 -6 -2 -15L-8 -11"/>
<path fill="none" stroke="#b77e7b" stroke-width=".95" d="M-6 -31L-4 -26M4 -35L7 -27M14 -30L17 -23M-15 2Q-8 6 6 1M-11 -10Q-2 -5 10 -7M-8 -4Q-4 0 7 -2"/>)_"
         <<"</g>";
        group(o,cuff,-6-21*reach);
        o<<"<path fill='#f5f9ff' stroke='#394864' stroke-width='1.4' d='M-24 2L22 0L22 28H-25Z'/></g>";
        V a=cuff+V{-21,19+8*reach},d=cuff+V{23,13-12*reach};
        o<<"<path fill='url(#cloud)' stroke='#344463' stroke-width='1.5' d='M"<<a<<"L"<<d
         <<"C"<<d+V{21+39*reach,12-9*reach}<<tip+V{50,-103}<<tip+V{13,-11}<<"Q"<<tip+V{7,-2}<<tip
         <<"Q"<<tip+V{-85,-39}<<a<<"Z'/>"
         <<"<path fill='#6488ad' opacity='.59' d='M"<<a+V{7,17}<<"Q"<<(tip+d)*.5+V{-3,8}<<d+V{11,27}
         <<"Q"<<(tip+d)*.5+V{-6,34}<<a+V{7,17}<<"M"<<tip<<"L"<<tip+V{-21,-28}<<"L"<<tip+V{-24,-78}<<"Z'/>";
    }else{
        o<<"<path fill='#829ebf' opacity='.63' d='M"<<shoulder+V{39,22}<<"Q"<<elbow+V{36,40}<<tip
         <<"Q"<<elbow+V{28,75}<<shoulder+V{39,22}<<"M"<<elbow+V{-39,2}<<"Q"<<tip+V{-15,-47}<<elbow+V{16,22}
         <<"Q"<<tip+V{-6,-26}<<elbow+V{-39,2}<<"Z'/>";
    }
    o<<"</g>";
}
inline void straight(ostream& o,Beat b,bool rear,Pose p){
    inks(o);
    double z=b.z(),bob=b.bob(),sway=(rear?1:-1)*b.sway();
    shoes(o,b,rear);
    robe(o,b,rear,sway);
    group(o,{sway,bob});
    if(rear){
        o<<R"_(<path fill="url(#mist)" stroke="#364863" d="M-87 179Q0 139 87 179L63 316H-63Z"/>
<path fill="url(#blue)" stroke="#111f35" d="M-67 265Q0 277 67 265V326Q0 339 -67 326Z"/>
<path fill="none" stroke="#91a9c1" stroke-width="3" d="M-67 280Q0 292 67 280M-67 316Q0 328 67 316"/>)_";
        for(int i:{-1,1})armView(o,b,i,true);
        rearHead(o,b,sway,bob,1.75);
    }else{
        p.tilt+=1.65*sin(z-.5); p.nod+=-1.05*bob;
        p.wind*=1.04;
        o<<"<g transform='translate("<<-88-.27*sway<<" 0) scale(.22 .216)'>";
        detail::rear(o,z,p);
        o<<"</g>";
        double twist=2.6*cos(z+.23);
        o<<"<g transform='rotate("<<twist<<" 0 290) translate(-215 0) scale(.43)'>"
         <<"<g transform='translate(300 0) scale(.5)'>";
        lapels(o);
        o<<"</g>"<<art::belt<<"</g>";
        o<<"<g transform='translate("<<-88-.27*sway<<" 0) scale(.22 .216)'>";
        detail::face(o,z,p);
        o<<"</g>";
        for(int i:{-1,1})armView(o,b,i,false);
    }
    o<<"</g>";
}
} // namespace running

// Draw one figure in the enclosing SVG. Root x=0, ground y=1004.
inline void runView(ostream& o,RunView view,double t,Pose p={}){
    double time=2*frac(t*.5);
    p.lids=std::max(p.lids,hold(time,1.12,1.153,.071));
    Beat b{Pace::Run,time};
    if(view==RunView::Front || view==RunView::Rear){
        running::straight(o,b,view==RunView::Rear,p);
    }else{
        bool left=view==RunView::Left;
        if(left){
            o<<"<g transform='scale(-1 1)'>";
            b.t+=.5/b.hz(); // opposite leg nearest the camera
        }
        sidePose(o,b,p,left);
        if(left)o<<"</g>";
    }
}
} // namespace lady::motion
