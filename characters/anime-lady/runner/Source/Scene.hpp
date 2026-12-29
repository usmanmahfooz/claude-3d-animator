#pragma once
#include "Lady.hpp"
namespace lady {
// Moonlit terrace for the preview only. All scenery is drawn as SVG.
inline void landscape(std::ostream& o,double a,double push,double track=0){
    using std::sin;
    o<<R"_(<defs>
<linearGradient id="sky" x2="0" y2="1">
<stop stop-color="#111931"/><stop offset=".27" stop-color="#395481"/><stop offset=".52" stop-color="#90b5cc"/><stop offset=".71" stop-color="#edc6b2"/><stop offset="1" stop-color="#7e8fab"/></linearGradient>
<linearGradient id="lake" x2="0" y2="1"><stop stop-color="#b2c9dc"/><stop offset="1" stop-color="#395775"/></linearGradient>
<linearGradient id="moon" x2=".1" y2="1"><stop stop-color="#fffaf0"/><stop offset="1" stop-color="#f7dfc3"/></linearGradient>
<linearGradient id="wood" x2="0" y2="1"><stop stop-color="#6e4652"/><stop offset=".17" stop-color="#482d42"/><stop offset=".28" stop-color="#2e2138"/><stop offset="1" stop-color="#1c1e34"/></linearGradient>
<linearGradient id="floor" x2="0" y2="1"><stop stop-color="#24263d"/><stop offset="1" stop-color="#4a4860"/></linearGradient>
<linearGradient id="ridge" x2="0" y2="1"><stop stop-color="#334b6b"/><stop offset="1" stop-color="#7c99b4"/></linearGradient>
<radialGradient id="halo"><stop stop-color="#ffeada" stop-opacity=".68"/><stop offset=".34" stop-color="#fff1ee" stop-opacity=".24"/><stop offset="1" stop-color="#ffc9c7" stop-opacity="0"/></radialGradient>
<radialGradient id="fire"><stop stop-color="#fff9cd"/><stop offset=".57" stop-color="#fba358"/><stop offset="1" stop-color="#b13b36"/></radialGradient>
<radialGradient id="ember"><stop stop-color="#ffe6a1" stop-opacity=".67"/><stop offset="1" stop-color="#ff8a48" stop-opacity="0"/></radialGradient>
<g id="plum"><path fill="#edafaf" d="M0 0C-26 -23 20 -29 0 0C11 -32 35 4 0 0C32 4 5 36 0 0C6 34 -33 20 0 0C-28 15 -28 -23 0 0"/><circle r="4" fill="#ffc67d"/></g>
<g id="lamp">
<circle r="157" fill="url(#ember)" opacity=".66"/>
<path fill="#712e36" d="M-3 66V136H4V66Z"/><path d="M0 88V133" stroke="#e78748" stroke-width="3"/>
<path d="M-10 170L-4 121H4L10 170Z" fill="#ae473d"/>
<ellipse rx="59" ry="80" fill="url(#fire)"/>
<path fill="none" stroke="#a34639" stroke-width="2" opacity=".71" d="M-28 -70Q-66 0 -28 70M28 -70Q66 0 28 70M-12 -73Q-24 0 -12 73M12 -73Q24 0 12 73"/>
<path fill="#351f33" stroke="#d8965c" stroke-width="2" d="M-29 -80H29V-68H-29ZM-29 68H29V80H-29Z"/>
<circle cy="94" r="7" fill="#f9c77e"/></g>
</defs><rect width="1080" height="1920" fill="url(#sky)"/>)_";
    for(int i=0;i<102;i++)o<<"<circle fill='#fbf3df' cx='"<<(i*137+9)%1080<<"' cy='"<<(i*i*191+7)%765<<"' r='"<<.7+i%4*.39<<"' opacity='"<<.48+.31*sin(a*3+i)<<"'/>";
    o<<"<g transform='translate("<<-32*push<<" "<<12*push<<")'><circle cx='797' cy='366' r='471' fill='url(#halo)'/><circle cx='797' cy='366' r='143' fill='url(#moon)'/></g>";
    o<<R"_(<path fill="#d1cde1" opacity=".25" d="M0 407L247 427L161 430L494 460L0 448ZM1080 494L711 513L866 515L520 539L1080 534ZM1080 310L889 323L998 326L780 336L1080 329Z"/>
<path fill="#7587a9" d="M0 938L116 865L210 924L303 884L356 895L524 756L594 808L640 793L741 897L941 723L992 776L1080 655V1310H0Z"/>
<path fill="#abbbce" d="M524 756L459 810L494 798L481 819L525 792L555 801ZM941 723L844 807L907 775L896 798L960 745ZM1080 655L1009 756L1063 728L1080 735Z"/>
<path fill="url(#ridge)" d="M0 699L81 775L112 749L257 925L293 916L428 1058L644 906L812 1048L941 945L1080 873V1295H0Z"/>
<path fill="#d3d5e4" opacity=".38" d="M0 985L632 1070L0 1016ZM1080 990L586 1107L1080 1049Z"/>
<path fill="#35496a" d="M0 994Q118 1037 261 1170L349 1198L564 1136L689 1167L869 1121L1080 974V1309H0Z"/>
<rect y="1280" width="1080" height="640" fill="url(#lake)"/>)_";
    for(int i=0;i<60;i++)
        o<<"<path stroke='#ffe5c5' stroke-width='3' opacity='.47' d='M"<<800+sin(i*77.)*(52+i*2.6)+sin(i+2*a)*17<<" "<<1280+i*6<<"h"<<12+i%11*5<<"'/>";
    double move=1200*push;
    o<<"<g transform='translate(0 "<<move<<")'>";
    o<<R"_(<rect y="1674" width="1080" height="246" fill="url(#floor)"/>
<g stroke="#181c32" fill="none" stroke-width="4"><path d="M0 1725H1080M0 1832H1080"/></g>
<path fill="url(#wood)" d="M0 1412H1080V1468H0ZM0 1584H1080V1630H0Z"/>
<path fill="none" stroke="#e3a878" stroke-width="4" d="M0 1412H1080M0 1584H1080"/>)_";
    for(int i=-1;i<=11;i++)o<<"<path fill='none' stroke='#50475b' stroke-width='11' opacity='.76' d='M"<<i*120-std::fmod(track*.52,120.)<<" 1466v120m0 -60l60 -53l60 53l-60 53Z'/>";
    for(double x=-740-std::fmod(track*.52,740.);x<1180;x+=740)o<<"<g transform='translate("<<x<<" 1370)'><rect x='-36' width='72' height='316' fill='#282337'/><rect x='-47' y='-8' width='94' height='24' fill='#895051'/><path fill='#d29868' d='M-33 -13Q-33 -50 0 -67Q33 -50 33 -13Z'/></g>";
    o<<"</g>";
    // Foreground flowering bough and two swinging paper lanterns.
    o<<"<g transform='translate("<<-62*push<<" "<<-27*push<<")'>";
    o<<R"_(<path fill="#201e36" d="M-8 23Q148 160 300 141L490 71L376 136L529 153L336 154Q210 195 107 153L212 236L67 162L-7 146Z"/>
<path fill="none" stroke="#241f32" stroke-width="6" d="M44 107Q139 66 256 73L312 39M263 148Q340 239 444 199M240 165L275 246M128 167L136 238"/></g>)_";
    for(int i=0;i<62;i++){
        double x=(i*179)%488, y=138+39*sin(i*3.74)+40*cos(i*1.17);
        if(i%4==0){ x=42+(i*137)%230; y=72+16*sin(i); }
        o<<"<use href='#plum' transform='translate("<<x-62*push<<" "<<y-27*push<<") scale("<<.33+.083*(i%8)<<") rotate("<<i*137<<")'/>";
    }
    for(int i=0;i<2;i++){
        double x=i?999+48*push:127-62*push,y=i?590:408;
        o<<"<g transform='translate("<<x<<" 0) rotate("<<1.3*sin(2*a+i)<<")'><path stroke='#37253a' stroke-width='4' d='M0 0V"<<y<<"'/>"
         <<"<use href='#lamp' transform='translate(0 "<<y<<") scale("<<(i?.84:1.07)<<")'/></g>";
    }
}
inline void petals(std::ostream& o,double t,int pass){
    double a=t*pi/5;
    for(int i=0;i<34;i++){
        if((i%5==0)!=bool(pass))continue;
        double f=std::fmod(t*.1+i*.61803399,1.);
        double y=2160*f-120;
        double x=std::fmod(1400+(i*173)%1400+490*f+84*sin(a*2+i),1400.)-160;
        double alpha=pass?.81:.68;
        if(pass)alpha*=std::max(ramp(std::abs(x-540),220,330),ramp(y,900,1170));
        o<<"<path fill='"<<(i%2?"#ffd4cf":"#eda6b6")<<"' opacity='"<<alpha
         <<"' transform='translate("<<x<<" "<<y<<") rotate("<<i*17+360*f+40*sin(a*3+i)<<") scale("
         <<(pass?1.42:.38+i%4*.11)<<" "<<(.2+.63*std::abs(sin(i+4*a)))<<")' d='M-14 2Q-7 -14 13 -5L10 0L16 1Q1 13 -14 2'/>";
    }
}
inline void showcase(std::ostream& o,double t,Pose p){
    double u=std::fmod(t,10.);
    double push=hold(u,3.56,7.74,2.05);
    double h=2540*std::pow(.247,push);
    Camera c{500, 190+h*(.398-.24*push), h};
    o<<R"_(<svg xmlns="http://www.w3.org/2000/svg" width="1080" height="1920" viewBox="0 0 1080 1920">)_";
    landscape(o,t*pi/5,push);
    petals(o,t,0);
    frame(o,t,p,c);
    petals(o,t,1);
    o<<"</svg>";
}
}


