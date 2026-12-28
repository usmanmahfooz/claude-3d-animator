// Lady Motion: single-file C++17 build, assembled from the exact supplied source.
// The embedded SVG paths, palette, performance timing and camera are unchanged.


// ---- Layers.hpp ----
// Vector layers from Lady.png. Body units are 1000 x 2400. Portrait units are twice as fine.
namespace lady::art {
inline constexpr char defs[] = R"ART(
<defs>
<linearGradient id="blue"><stop stop-color="#152239"/><stop offset=".34" stop-color="#40577b"/><stop offset=".68" stop-color="#243956"/><stop offset="1" stop-color="#10172b"/></linearGradient>
<linearGradient id="cloud" x2=".9" y2=".5"><stop stop-color="#809bc0"/><stop offset=".38" stop-color="#e0f1ff"/><stop offset=".7" stop-color="#b6d2eb"/><stop offset="1" stop-color="#708bad"/></linearGradient>
<g id="flower" fill="#b8daef">
<path d="M0 0Q-31 -44 0 -52Q31 -44 0 0M0 0Q44 -31 52 0Q44 31 0 0M0 0Q31 44 0 52Q-31 44 0 0M0 0Q-44 31 -52 0Q-44 -31 0 0"/>
<circle r="8" fill="#ffe1ac"/></g>
<linearGradient id="hair" x2=".18" y2="1"><stop stop-color="#393946"/><stop offset=".45" stop-color="#13131f"/><stop offset="1" stop-color="#292c43"/></linearGradient>
<linearGradient id="skin" x2="0" y2="1"><stop stop-color="#e9b9b6"/><stop offset=".38" stop-color="#fff1eb"/><stop offset="1" stop-color="#f6dad7"/></linearGradient>
<linearGradient id="eye" x2="0" y2="1"><stop stop-color="#151528"/><stop offset=".55" stop-color="#555574"/><stop offset="1" stop-color="#bacde5"/></linearGradient>
<linearGradient id="silk" x2=".9" y2=".4"><stop stop-color="#7797bd"/><stop offset=".45" stop-color="#dcefff"/><stop offset="1" stop-color="#91afce"/></linearGradient>
<radialGradient id="pearl" cx=".32" cy=".23" r=".8"><stop stop-color="white"/><stop offset=".5" stop-color="#bdd1e8"/><stop offset=".85" stop-color="#686985"/><stop offset="1" stop-color="#e1f6ff"/></radialGradient>
<radialGradient id="rose"><stop stop-color="#ed858e" stop-opacity=".34"/><stop offset="1" stop-color="#ed858e" stop-opacity="0"/></radialGradient>
<g id="ear">
<path fill="#edc2bf" stroke="#573944" stroke-width="2" d="M224 401C155 345 193 525 241 494Z"/>
<path fill="#bf8588" d="M212 458Q176 393 212 420L202 422Z"/>
</g>
<g id="locks">
<path fill="url(#hair)" stroke="#171421" stroke-width="3" d="M400 104C352 21 210 91 181 194Q134 370 224 412L234 410C344 380 312 187 400 206"/>
<path fill="#11111a" d="M400 205C306 168 355 452 182 380Q278 396 313 252Q343 148 400 205"/>
<path fill="#60606e" opacity=".68" d="M188 302Q182 198 258 147L236 181L280 152L252 185L305 151L269 203L283 194L231 265L239 232L211 271L214 247Z"/>
<path fill="#9894a1" opacity=".55" d="M199 245L219 206L211 228L263 181L237 214L244 213Z"/>
<path fill="none" stroke="#11111b" stroke-width="2" d="M399 168Q342 72 263 158M393 182Q339 119 293 221T171 351M352 213Q308 429 188 388"/>
</g>
<g id="pendant"><g stroke="#5a576d" stroke-width="1.6" fill="url(#pearl)">
<path d="M214 485V571M209 513L214 533L219 513"/>
<circle cx="214" cy="486" r="7"/><circle cx="214" cy="508" r="11"/>
<circle cx="214" cy="539" r="4"/>
<path d="M214 551C175 614 253 614 214 551Z"/>
</g>
<path fill="white" d="M210 568Q201 590 210 589Z"/>
</g></defs>
)ART";
inline constexpr char shoe[] = R"ART(
<g stroke="#26334c" stroke-width="2"><path fill="url(#blue)" d="M465 2199L455 2338Q394 2374 306 2347Q281 2305 396 2260L403 2198Z"/>
</g>
)ART";
inline constexpr char sleeveBack[] = R"ART(
<g stroke="#26334c" stroke-width="2"><path fill="url(#cloud)" d="M315 391Q247 405 238 528C210 816 88 1134 161 1462Q234 1548 380 1368L405 686L340 455Z"/>
<path fill="#536f98" opacity=".45" stroke="none" d="M259 569Q214 941 173 1022L263 880L163 1181L270 1007L212 1391L354 979Z"/>
</g>
)ART";
inline constexpr char skirt[] = R"ART(
<path fill="url(#blue)" stroke="#111a2d" stroke-width="3" d="M363 697Q281 928 267 1488Q229 2045 83 2235Q167 2293 273 2269Q354 2315 484 2284Q593 2323 717 2274Q857 2302 933 2238Q764 1977 731 1463Q700 909 637 697Z"/>
<g fill="#0d182c" opacity=".53">
<path d="M392 737Q312 2040 156 2259L251 2210L273 2269Q258 2163 392 737M447 739Q386 2085 335 2288L417 2216ZM509 770L484 2284L540 2254ZM596 750Q602 1952 717 2274L682 2116ZM614 797Q742 2105 844 2270L778 2112Z"/></g>
<path fill="none" stroke="#8cacc5" stroke-width="5" d="M116 2186Q193 2225 279 2219Q377 2252 482 2230Q612 2267 711 2222Q823 2240 902 2193"/>
)ART";
inline constexpr char belt[] = R"ART(
<path fill="url(#blue)" stroke="#15243c" stroke-width="3" d="M340 614Q500 650 660 614L646 747Q500 778 354 747Z"/>
<path fill="none" stroke="#7e9bb9" stroke-width="7" d="M350 649Q500 691 650 649M355 727Q500 756 645 727"/>
<use href="#flower" transform="translate(500 695) scale(.65) rotate(45)"/>
)ART";
inline constexpr char arms[] = R"ART(
<g stroke="#374361" stroke-width="2">
<path fill="url(#cloud)" d="M736 510Q771 667 810 833Q862 1140 619 1264Q542 1110 447 892L476 785Q693 871 736 510"/>
<path fill="#617c9e" d="M482 784Q566 875 619 1264Q479 1141 448 892Z"/>
<path fill="#f6dbd7" stroke="#915f67" d="M532 820L444 785Q400 768 352 807L322 840Q322 853 357 835L403 819L513 877Z"/>
<path fill="url(#cloud)" d="M265 508Q236 699 188 874Q137 1172 368 1313Q497 1121 561 886L515 805Q288 868 265 508"/>
<path fill="#587394" d="M515 805Q455 883 368 1313Q495 1204 561 886Z"/>
<path fill="#fce5df" stroke="#915f67" d="M487 854Q561 805 591 817L670 848Q684 861 655 857L610 843L670 870Q679 882 651 878L606 861L652 888Q656 899 634 894L581 877L611 902Q612 915 587 905L524 884L484 892Z"/>
<path fill="#e7f4ff" d="M477 828L506 814L536 908L497 938Z"/>
</g>
<path fill="#6584a7" opacity=".46" d="M242 714Q272 843 447 839Q287 880 242 714M190 940Q256 1058 401 947Q278 1098 190 940M236 1132L367 1225L291 1198ZM760 720Q732 810 614 802Q714 842 760 720M793 904Q710 1048 599 982Q713 1084 793 904"/>
)ART";
inline constexpr char neck[] = R"ART(
<path fill="url(#skin)" d="M321 513L315 677L400 847L485 677L479 513Z"/>
<path fill="#bc8189" opacity=".55" d="M318 550L316 644L421 701L481 605L482 543Z"/>
)ART";
inline constexpr char nose[] = R"ART(
<path fill="#d89491" opacity=".48" d="M215 425Q314 435 356 237Q401 210 444 237Q486 435 585 425L565 209L400 154L235 209Z"/>
<path fill="#cf9191" d="M398 447L389 481L402 489L395 480Z"/>
<path fill="#fff" d="M403 461L407 480L401 476Z"/>
)ART";
}


// ---- Face.hpp ----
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


// ---- Lady.hpp ----
#include <sstream>
namespace lady {
// Character-only vector content. Origin is upper left, canvas 1000 x 2400.
// Use one draw() per SVG document so the gradient and clip IDs stay unique.
inline void draw(std::ostream& o,double seconds,Pose p){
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
    for(int s:{1,-1}){
        double angle=s*(-.64*p.wind*sin(2*a-1.6+s*.4))+.34*sin(3*a)*p.breath;
        o<<"<g transform='translate("<<sway<<" "<<-lift<<") "<<(s==1?"":"translate(1000 0) scale(-1 1)")
         <<" rotate("<<angle<<" 310 430)'>"<<art::sleeveBack<<"</g>";
    }
    // Keep the shoes planted while the skirt follows the waist.
    o<<"<g transform='matrix(1 0 "<<-sway/1580<<" 1 "<<sway*2280/1580<<" 0)'>"<<art::skirt;
    for(int i=-5;i<=5;i++)o<<"<use href='#flower' transform='translate("<<500+55*i<<" "<<2168-i*i*3<<") scale(.36) rotate(45)'/>";
    o<<"</g><g transform='translate("<<sway<<" 0)'>";
    o<<"<g transform='translate(300 "<<-lift*1.55<<") scale(.5 "<<.5+lift/1600<<")'>";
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
</g><path fill="#969bb5" opacity=".4" d="M292 674L397 802L380 829Z"/></g>)_";
    o<<art::belt;
    o<<"<g transform='translate(0 "<<-lift*.5<<") rotate("<<p.breath*.36*sin(3*a-.46)<<" 500 533)'>"<<art::arms<<"</g>";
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


// ---- Scene.hpp ----
namespace lady {
// Moonlit terrace for the preview only. All scenery is drawn as SVG.
inline void landscape(std::ostream& o,double a,double push){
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
<g stroke="#181c32" fill="none" stroke-width="4"><path d="M0 1725H1080M0 1832H1080M307 1674L28 1920M773 1674L1052 1920M540 1674V1920"/></g>
<path fill="url(#wood)" d="M0 1412H1080V1468H0ZM0 1584H1080V1630H0Z"/>
<path fill="none" stroke="#e3a878" stroke-width="4" d="M0 1412H1080M0 1584H1080"/>)_";
    for(int i=0;i<=9;i++)o<<"<path fill='none' stroke='#302439' stroke-width='14' d='M"<<i*120<<" 1466v120m0 -60l60 -53l60 53l-60 53Z'/>";
    for(int x:{84,996})o<<"<g transform='translate("<<x<<" 1370)'><rect x='-36' width='72' height='316' fill='#282337'/><rect x='-47' y='-8' width='94' height='24' fill='#895051'/><path fill='#d29868' d='M-33 -13Q-33 -50 0 -67Q33 -50 33 -13Z'/></g>";
    o<<"<ellipse cx='540' cy='1829' rx='350' ry='36' fill='#13192b' opacity='.65'/></g>";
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


// ---- main.cpp ----
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <cstdint>
#include <stdexcept>

// RMS envelope on mono 16 kHz signed little-endian PCM. This estimates jaw
// opening, not phonemes. A robust peak prevents a single pop from muting speech.
std::vector<double> envelope(const std::string& path,int fps){
    std::ifstream f(path,std::ios::binary);
    if(!f)throw std::runtime_error("Cannot read PCM input");
    std::vector<double> levels;
    int n=0;
    while(f){
        double sum=0;
        int count=0;
        int next=int((levels.size()+1)*16000/fps);
        while(n<next){
            int lo=f.get(), hi=f.get();
            if(hi<0)break;
            double x=(lo+256*(hi<128?hi:hi-256))/32768.;
            sum+=x*x; ++n; ++count;
        }
        if(count)levels.push_back(std::sqrt(sum/count));
    }
    if(levels.empty())throw std::runtime_error("Empty audio input");
    auto sorted=levels;
    std::sort(sorted.begin(),sorted.end());
    double ref=std::max(.0005,sorted[sorted.size()*96/100]);
    double last=0;
    for(double& v:levels){
        double target=std::pow(lady::unit((v/ref-.065)/.98),.64);
        last=v=last+(target-last)*(1-std::exp(-1./(fps*(target>last?.019:.046))));
    }
    return levels;
}
int main(int argc,char** argv) try {
    const std::string dir=argc>1?argv[1]:"frames", mode=argc>2?argv[2]:"alpha";
    int fps=argc>3?std::stoi(argv[3]):30;
    if(fps<1||fps>120)throw std::runtime_error("Choose 1 to 120 fps");
    if(mode!="alpha" && mode!="scene" && mode!="portrait" && mode!="idle")
        throw std::runtime_error("Use alpha, scene, portrait or idle");
    std::vector<double> voice;
    if(argc>4)voice=envelope(argv[4],fps);
    int count=voice.empty()?fps*10:int(voice.size());
    std::filesystem::create_directories(dir);
    for(int i=0;i<count;++i){
        double t=double(i)/fps;
        auto p=lady::demo(t);
        if(!voice.empty()){
            p.jaw=voice[i];
            p.round=p.jaw*(.36+.29*std::sin(15*t));
        }
        if(mode=="idle"){p.jaw=0;p.round=0;}
        std::ostringstream name;
        name<<dir<<'/'<<std::setfill('0')<<std::setw(6)<<i<<".svg";
        std::ofstream o(name.str());
        o.exceptions(std::ios::badbit|std::ios::failbit);
        o<<std::fixed<<std::setprecision(5);
        if(mode=="scene")lady::showcase(o,t,p);
        else lady::render(o,t,p,mode=="portrait"?lady::Camera{500,294,655}:lady::Camera{});
        o.close();
    }
    std::cout<<count<<" frames written to "<<dir<<'\n';
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
