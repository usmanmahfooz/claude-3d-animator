#pragma once
#include "Face.hpp"
#include <sstream>
namespace lady {
inline void lapels(std::ostream& o){
    o<<art::neck;
    // Continuous lapels extend from the neck to behind the sash.
    o<<R"_(<g stroke="#343348" stroke-width="2">
<path fill="url(#silk)" d="M319 658L93 743Q-41 793 -76 1015L94 1372H706L876 1015Q841 793 707 743L481 658L400 838Z"/>
<path fill="#637da1" opacity=".46" stroke="none" d="M-32 995L73 822L51 953L131 891L64 974L201 1093L44 1045L99 1240M127 732L286 717L375 951ZM832 995L727 822L749 953L669 891L736 974L599 1093L756 1045L701 1240M673 732L514 717L425 951Z"/>
<path fill="#2d4265" d="M223 697L291 678L396 930L369 975ZM577 697L509 678L249 1290H317Z"/>
<path fill="none" stroke="#acc6dc" stroke-width="4" d="M237 696L367 971M563 696L307 1280"/>
</g>
<g stroke="#61627b" stroke-width="2">
<path fill="#fffafa" d="M316 614L263 682L390 970L436 899Q319 702 316 614"/>
<path fill="#d6ddea" d="M484 614L537 682L277 1280H162Q481 702 484 614"/>
<path fill="#fffafa" d="M484 614L504 645Q472 782 211 1280H162Q481 702 484 614"/>
</g><path fill="#969bb5" opacity=".4" d="M292 674L397 802L380 829Z"/>)_";
}
// Character-only vector content. Origin is upper left, canvas 1000 x 2400.
// Use one draw() per SVG document so the gradient and clip IDs stay unique.
inline void draw(std::ostream& o,double seconds,Pose p,bool folded=true){
    using std::sin;
    p.lids=unit(p.lids); p.smile=unit(p.smile); p.jaw=unit(p.jaw);
    p.worry=unit(p.worry); p.round=unit(p.round); p.surprise=unit(p.surprise);
    double a=seconds*pi/5;
    double lift=p.breath*(4.5*sin(3*a)+1.25*sin(6*a-.3));
    double sway=p.breath*(5.4*sin(a)+3*sin(2*a-.2));
    o<<art::defs<<art::shoe<<"<g transform='translate(1000 0) scale(-1 1)'>"<<art::shoe<<"</g>";
    // Back hair is behind the chest. The shoulder line rises with each breath.
    o<<"<g transform='translate("<<300+sway<<" "<<-lift<<") scale(.5)'>";
    detail::rear(o,a,p);
    o<<"</g>";
    if(folded)for(int s:{1,-1}){
        double angle=s*(-.64*p.wind*sin(2*a-1.6+s*.4))+.34*sin(3*a)*p.breath;
        o<<"<g transform='translate("<<sway<<" "<<-lift<<") "<<(s==1?"":"translate(1000 0) scale(-1 1)")
         <<" rotate("<<angle<<" 310 430)'>"<<art::sleeveBack<<"</g>";
    }
    // Keep the shoes planted while the skirt follows the waist.
    o<<"<g transform='matrix(1 0 "<<-sway/1580<<" 1 "<<sway*2280/1580<<" 0)'>"<<art::skirt;
    for(int i=-5;i<=5;i++)o<<"<use href='#flower' transform='translate("<<500+55*i<<" "<<2168-i*i*3<<") scale(.36) rotate(45)'/>";
    o<<"</g><g transform='translate("<<sway<<" 0)'>";
    o<<"<g transform='translate(300 "<<-lift*1.55<<") scale(.5 "<<.5+lift/1600<<")'>";
    lapels(o);
    o<<"</g>";
    o<<art::belt;
    if(folded)o<<"<g transform='translate(0 "<<-lift*.5<<") rotate("<<p.breath*.36*sin(3*a-.46)<<" 500 533)'>"<<art::arms<<"</g>";
    o<<"<g transform='translate(300 "<<-lift<<") scale(.5)'>";
    detail::face(o,a,p);
    o<<"</g></g>";
}
struct Camera { double x=500,y=1200,height=2540; };
inline void frame(std::ostream& o,double seconds,Pose p,Camera c={}){
    o<<"<g transform='translate(540 960) scale("<<1920./c.height<<") translate("<<-c.x<<" "<<-c.y<<")'>";
    draw(o,seconds,p);
    o<<"</g>";
}
// Reusable transparent vertical frame. Rasterize at any 9:16 resolution.
inline void render(std::ostream& o,double t, Pose p, Camera c={}){
    o<<R"_(<svg xmlns="http://www.w3.org/2000/svg" width="1080" height="1920" viewBox="0 0 1080 1920">)_";
    frame(o,t,p,c);
    o<<"</svg>";
}
}

