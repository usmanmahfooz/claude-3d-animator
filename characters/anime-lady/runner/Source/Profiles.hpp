#pragma once
// The uploaded turnaround is 1536 x 1024. Coordinates here are measured
// from the right figure's x=1230 axis or the back figure's x=768 axis.
#include "Stride.hpp"
#include "Silk.hpp"
namespace lady::motion {
inline void inks(ostream& o){
 o<<art::defs<<R"_(<defs>
 <linearGradient id="ink"><stop stop-color="#161624"/><stop offset=".42" stop-color="#242436"/><stop offset=".86" stop-color="#202031"/><stop offset="1" stop-color="#111321"/></linearGradient>
 <linearGradient id="hind" x2="0" y2="1"><stop stop-color="#28283a"/><stop offset=".5" stop-color="#202033"/><stop offset="1" stop-color="#1f1f30" stop-opacity="0"/></linearGradient>
 <linearGradient id="wave" x2=".1" y2="1"><stop stop-color="#202035"/><stop offset=".56" stop-color="#45445e"/><stop offset="1" stop-color="#202133"/></linearGradient>
 <radialGradient id="crown" cx=".32" cy=".15" r=".92"><stop stop-color="#323145"/><stop offset=".55" stop-color="#202031"/><stop offset=".87" stop-color="#171725"/><stop offset=".95" stop-color="#26263a"/><stop offset="1" stop-color="#141421"/></radialGradient>
 <linearGradient id="porcelain" x2=".8" y2=".55"><stop stop-color="#cf9f9d"/><stop offset=".52" stop-color="#f8d9d2"/><stop offset="1" stop-color="#fff2ef"/></linearGradient>
 <linearGradient id="mist" x2=".76" y2=".68"><stop stop-color="#7790b4"/><stop offset=".36" stop-color="#c3d8f5"/><stop offset=".8" stop-color="#b5cdeb"/><stop offset="1" stop-color="#98b0d4"/></linearGradient>
 <linearGradient id="fold" x2=".93" y2=".32"><stop stop-color="#7089af"/><stop offset=".45" stop-color="#bed4f0"/><stop offset="1" stop-color="#95afd2"/></linearGradient>
 <linearGradient id="night"><stop stop-color="#19263f"/><stop offset=".37" stop-color="#3f567c"/><stop offset=".72" stop-color="#304464"/><stop offset="1" stop-color="#1a2944"/></linearGradient>
 <linearGradient id="iris" x2="0" y2="1"><stop stop-color="#16162b"/><stop offset=".55" stop-color="#546587"/><stop offset="1" stop-color="#bcd9f5"/></linearGradient>
 <g id="blossom" fill="#bcddf4"><path d="M0 0C-9 -4 -5 -9 0 -2C4 -10 10 -5 2 0C10 4 4 10 0 2C-5 10 -8 4 0 0Z"/><circle r="1.15" fill="#fff2c9"/></g>
 </defs>)_";
}
// Follow an arc of fixed length. The tangent at each sample has a lag
// proportional to arc length, so a footfall reaches the ends last.
inline void cascade(ostream& o,Beat b,bool rear,double trail=1){
    const double z=b.z(), power=b.still()?.008:mix(.096,.176,b.runMix());
    for(int layer=0;layer<5;layer++){
        V center[49],across[49];
        center[0]=rear?V{0,65}:V{-35,61};
        double len=(rear?436:413)-layer*(b.still()?3:5.5);
        for(int j=0;j<=48;j++){
            double u=j/48.,lag=4.8*u+.37*layer;
            double angle;
            if(b.still()) angle=(rear?0:.135-.26*ease((u-.57)/.48))+.008*sin(2*z-lag);
            else if(rear){
                angle=trail*u*((b.sprint()?.102:.087)*sin(z-2.45*u+layer*.08)+.032*sin(2*z-3.6*u));
            }else{
                double sample=b.phase()-.009*layer*u;
                double a=cycle(b.sprint()).angle(sample,j);
                if(b.flowing()){
                    double delayed=b.t-.23*u;
                    double r=flow::fast(delayed),m=flow::moving(delayed);
                    double atRest=.139-.23*ease((u-.56)/.51)+.012*sin(3*delayed-lag);
                    double wind=mix(a,cycle(true).angle(sample,j),r);
                    double dynamic=mix(.16+.12*r,wind+.135*(1-u)-.11*u,ease(u/.29));
                    dynamic+=mix(.096,.176,r)*u*(.67*sin(2*z-lag)+.47*sin(z-2.4*u+layer*.25)
                        +u*(.94*sin(2*z-5.4*u+.46*layer)+.42*sin(4*z-8*u+.78*layer)));
                    angle=mix(atRest,dynamic,m)+(.25+.69*u)*flow::inertia(b.t-.08*u);
                }else{
                double root=.16+(b.sprint()?.12:0);
                angle=mix(root,a+.135*(1-u)-.11*u,ease(u/.29));
                angle+=power*u*(.67*sin(2*z-lag)+.47*sin(z-2.4*u+layer*.25));
                angle+=power*u*u*(.94*sin(2*z-5.4*u+.46*layer)+.42*sin(4*z-8*u+.78*layer));
                }
            }
            if(j)center[j]=center[j-1]+V{-sin(angle),cos(angle)}*(len/48);
            double w=rear?49+21*sin(pi*u)*u*1.8:36+17*sin(pi*u);
            w*=std::pow(std::max(0.,1-std::pow(u,4.2)),.69);
            across[j]=V{cos(angle),sin(angle)}*w;
        }
        auto pt=[&](int i,double offset){return center[i]+across[i]*offset;};
        auto slice=[&](double l,double r,const char* color,double alpha,int lo=0,int hi=48){
            o<<"<path fill='"<<color<<"' opacity='"<<alpha<<"' d='M";
            for(int j=lo;j<=hi;j++)o<<pt(j,l);
            for(int j=hi;j>=lo;j--)o<<pt(j,r);
            o<<"Z'/>";
        };
        if(layer==0)slice(-1,1,"url(#ink)",1);
        else{
            double x=(layer-2.5)*.43;
            slice(x-.25,x+.25,layer%2?"#29293c":"#1c1c2c",.88);
            slice(x-.26,x-.222,"#101221",.68);
            slice(x+.07,x+.092,"#66617b",.29,9,44);
            int i=rear?22:12;
            i+=layer%2*2;
            o<<"<path fill='url(#wave)' opacity='.83' d='M"<<pt(i-5,x-.16)
             <<" L"<<pt(i+1,x-.02)<<pt(i-2,x+.02)<<pt(i+2,x+.10)<<pt(i-7,x+.15)
             <<pt(i+7,x+.14)<<pt(i+4,x+.04)<<pt(i+10,x+.03)<<pt(i+3,x-.1)<<pt(i+6,x-.14)<<"Z'/>";
        }
        if(layer==1||layer==4){
            double s=layer==1?-1:1;
            o<<"<path fill='none' stroke='#171827' stroke-width='1.3' d='M";
            for(int i=8;i<=46;i++)o<<pt(i,s*(.94+.13*sin(i*.18+z)*sin(pi*(i-8)/38)));
            o<<"'/>";
        }
    }
}
inline void sideHead(ostream& o,Beat b,Pose p){
 double z=b.z(), lift=unit(p.jaw), eyes=(1-unit(p.lids))*(1+.09*p.surprise);
 // Actual cheek, bridge, lip and chin silhouette, in reference coordinates.
 o<<"<g transform='translate(-1230 0)'>"
   <<R"_(<path fill="url(#porcelain)" stroke="#754f59" stroke-width=".82" d="M1190 84L1254 41Q1274 57 1269 82C1267 91 1272 98 1281.4 104.8Q1284 106.8 1278 109.4L1276.4 115L1273.5 118.7L1275 121.1L1272.1 124Q1272.9 126 1269.6 129.5L1268 137.1Q1267.4 141.8 1260.5 140.1L1232 132L1210 121Z"/>
<path fill="#d4918f" opacity=".38" d="M1220 101Q1247 100 1262 63L1269 79Q1268 51 1256 42L1213 60Z"/>
<path fill="#d4a3a1" d="M1270 108L1278 109L1273 110Z"/>
<ellipse fill="url(#rose)" cx="1254" cy="103" rx="15" ry="8"/>
<circle cx="1250.5" cy="99.3" r=".54" fill="#805465"/>)_";
 o<<"<path fill='#4a323d' d='M1240 77Q1253 "<<69-4*p.worry<<" 1266 "<<79-3*p.surprise<<"Q1251 73 1240 78'/>";
 double up=94-15*eyes,down=94+5*eyes;
 o<<"<defs><clipPath id='lid'><path d='M1248 88Q1257 "<<up<<" 1267 93Q1258 "<<down<<" 1248 88Z'/></clipPath></defs>"
   <<"<g clip-path='url(#lid)'><rect x='1246' y='79' width='24' height='22' fill='#fffdfb'/>"
   <<"<g transform='translate("<<1.2*p.gaze<<" "<<p.lookY<<")'>"
   <<R"_(<ellipse cx="1260" cy="89.4" rx="4.5" ry="7.5" fill="url(#iris)" stroke="#23233b" stroke-width=".6"/>
<ellipse cx="1260.5" cy="89" rx="2.35" ry="5" fill="#151326"/>
<circle cx="1258.3" cy="87.1" r="1.32" fill="white"/><circle cx="1262" cy="93.8" r=".84" fill="white"/></g></g>)_"
   <<"<path fill='#20162a' d='M1267 93Q1257 "<<up<<" 1249 89L1243 85L1248 86L1245 82Q1250 85 1252 85Q1260 "<<up-4<<" 1267 93'/>"
   <<"<path fill='none' stroke='#aa7879' stroke-width='.6' d='M1249 83Q1255 "<<up-4<<" 1266 86M1250 91L1255 94'/>";
 double corner=121-p.smile*1.9+p.worry;
 o<<"<path fill='#c16e78' d='M1261 "<<corner<<"Q1270 117.8 1275 120Q1271 "<<126+lift*7<<" 1261 "<<corner<<"'/>"
   <<"<path fill='#692838' d='M1261 "<<corner<<"Q1271 "<<120-lift*4<<" 1274 120Q1272 "<<122+lift*9<<" 1261 "<<corner<<"'/>";
 if(lift>.24)o<<"<path fill='#fff1e6' d='M1265 120L1274 119.7L1272 120.9Z'/>";
 o<<R"_(<path fill="url(#crown)" stroke="#151421" stroke-width="1.1" d="M1159 76C1157 31 1184 12 1213 16Q1240 16 1260 32C1277 32 1292 60 1279 82L1271 89Q1280 62 1267 50Q1253 84 1231 94Q1184 104 1159 76Z"/>
<path fill="#141522" d="M1161 72Q1205 113 1253 71Q1244 96 1218 98Q1184 101 1161 72"/>
<path fill="#4c4b62" opacity=".81" d="M1169 42L1188 26L1182 35L1201 28L1193 35L1213 41L1201 40L1215 48L1195 42L1199 47L1181 37L1176 42L1179 36Z"/>
<path fill="#56546b" opacity=".67" d="M1210 60L1234 40L1230 47L1246 39L1241 46L1253 44L1238 57L1241 51L1219 61L1226 53Z"/>
<path fill="none" stroke="#161627" stroke-width=".95" d="M1162 58Q1192 88 1243 64M1180 85Q1229 97 1261 50M1260 32Q1284 52 1273 78"/>
<path fill="#f3ceca" stroke="#ac777a" stroke-width=".8" d="M1226 98Q1203 87 1209 102C1213 112 1221 121 1226 110Z"/>
<path fill="#ac7478" d="M1214 105Q1207 91 1222 101L1217 103L1221 110L1214 99Z"/>)_";
 double d=b.still()?3:b.sprint()?83:25,s=d*(.26*sin(z*2-1.4)-1);
 if(b.flowing()){
     d=3+22*flow::moving(b.t-.084)+58*flow::fast(b.t-.084);
     s=d*(.26*sin(z*2-1.4)-1)-36*flow::inertia(b.t);
 }
 o<<"<path fill='url(#ink)' stroke='#181725' stroke-width='.9' d='M1223 93C1225 177 "<<1261+s*.26<<" 217 "<<1247+s<<" 281Q"<<1273+s*.67<<" 237 1247 190Q1231 154 1235 91Z'/>"
   <<"<path stroke='#49485e' fill='none' stroke-width='1.5' d='M1226 115Q1228 161 1246 213T"<<1247+s<<" 269'/>"
   <<"<g transform='rotate("<<1+b.activity()*(3+9*b.runMix()+4*sin(2*z-.73))+(b.flowing()?14*flow::inertia(b.t):double(b.still())*sin(2*z-.73))<<" 1219 115) translate(1219 115) scale(.229) translate(-214 -485)'><use href='#pendant'/></g></g>";
}
inline void bodice(ostream& o){
 o<<R"_(<path fill="url(#porcelain)" stroke="#754f59" d="M-29 94L11 108L14 170L-36 185Z"/>
<path fill="#be8386" opacity=".44" d="M-13 121L12 136L12 150L-14 140Z"/>
<path fill="url(#mist)" stroke="#303952" stroke-width="1.3" d="M-33 160Q-70 166 -62 262L-54 352L60 344C58 313 80 275 52 222L11 159Z"/>
<path fill="#293957" d="M-37 164Q63 202 43 299L56 299Q67 212 -20 160Z"/>
<path fill="#fcf7f5" stroke="#585974" stroke-width=".8" d="M-33 150Q71 207 58 284L64 281Q76 205 -32 141Z"/>
<path fill="#42577a" d="M-31 153L-34 165Q23 180 45 223Q12 177 -29 154"/>
<path fill="url(#night)" stroke="#142038" stroke-width="1.3" d="M-60 277Q-10 285 66 279L63 346Q0 354 -59 345Z"/>
<path fill="none" stroke="#91add0" stroke-width="2.6" d="M-59 292Q-3 297 65 294M-57 325Q-8 330 64 324"/>
<use href="#blossom" transform="translate(60 306) scale(1.18 2.1)"/>)_";
}
inline void folded(ostream& o,bool left){
 o<<R"_(<path fill="url(#fold)" stroke="#33405b" d="M36 340Q110 335 101 425Q99 546 64 564L24 369Z"/>
<path fill="url(#mist)" stroke="#303850" stroke-width="1.5" d="M-48 303Q-104 491 -93 600Q-54 668 2 606L61 432Z"/>
<path fill="#6d8cb5" opacity=".6" d="M-61 404L-46 552L-54 497L-15 580L-57 395Z"/>
<path fill="#fff7f5" stroke="#394760" d="M64 344Q95 339 98 383L80 399Z"/>
<path fill="url(#mist)" stroke="#34415e" stroke-width="1.35" d="M-56 211Q-46 145 -6 186C20 231 20 324 70 351Q95 361 79 430Q62 521 39 545Q-77 448 -56 211Z"/>
<path fill="#7896bf" opacity=".68" d="M-51 229Q-23 390 66 354Q13 374 -9 332Q38 386 79 367Q-6 376 -23 229L-12 288Z"/>
<path fill="#829cc0" d="M-24 398Q14 452 82 386Q29 472 -24 398M-43 223L-31 310L-29 274Z"/>
)_";
 if(left)o<<R"_(<path fill="#fff7f5" stroke="#36445c" stroke-width="1.3" d="M91 383Q102 343 61 343L69 364Z"/>
<path fill="url(#porcelain)" stroke="#995e64" stroke-width="1.1" d="M85 357Q68 347 57 356L35 369Q30 377 39 374L54 367L32 382Q29 387 36 385L57 376L38 388Q34 395 44 391L62 383L53 390Q49 397 60 393L79 384L88 369Z"/>
<path fill="none" stroke="#d69290" d="M82 360Q71 355 65 357"/>)_";
 else o<<R"_(<path fill="#f4d8d1" stroke="#a46b6e" d="M61 347Q87 342 91 360L100 382Q101 391 96 384L86 366L88 372L94 390Q92 396 89 389L80 368Q72 362 64 365Q58 362 58 358L72 353L61 352Z"/>)_";
}



inline void leg(ostream& o,Step a,bool far){
    V hip=a.hip,k=a.knee,f=a.foot;
    V u=normal(k-hip),v=normal(f-k),n=perp(u),m=perp(v);
    auto color=far?"#243656":"#435a80";
    o<<"<g fill='"<<color<<"' stroke='#253451' stroke-width='1.2'>"
     <<"<path d='M"<<hip-n*51<<"L"<<k-n*34<<"Q"<<k+u*52<<k+n*36<<"L"<<hip+n*52<<"Z'/>"
     <<"<path d='M"<<k-m*34<<"Q"<<k-v*63<<k+m*35<<"Q"<<k+v*92+m*46<<f+m*20<<"L"<<f-m*22<<"Q"<<k+v*93-m*54<<k-m*34<<"Z'/></g>"
     <<"<path fill='#b2c5df' d='M"<<f-v*60-m*24<<"L"<<f-v*60+m*24<<"L"<<f+m*21<<"L"<<f-m*22<<"Z'/>";
    group(o,a.foot,a.roll);
    o<<R"_(<path fill="url(#night)" stroke="#101829" stroke-width="1.5" d="M-29 -12Q-11 3 21 -9Q48 10 73 10Q89 12 80 34H-29Q-35 24 -29 -12Z"/>
<path fill="none" stroke="#8092ae" stroke-width="2.3" d="M-29 29H62L81 26"/>
<path fill="#5e7696" d="M24 0L56 13L31 12Z"/></g>)_";
}
// The robe tracks a smoothed outer envelope of the two legs. Drape
// below the knee retains its own velocity instead of copying the ankle.
inline double softmax(double a,double b,double width){
    return (a+b+std::hypot(a-b,width))*.5;
}
struct Cloth{
    V rear{},front{},knee{};
    explicit Cloth(Beat b){
        double total=0;
        for(int i=0;i<18;i++){
            double delay=i*.012;
            Beat q{b.pace,b.t-delay};
            Step l=footfall(q,q.phase()),r=footfall(q,q.phase()+.5);
            double w=(i+1)*std::exp(-i/2.9);
            double x=softmax(l.knee.x,r.knee.x,34);
            double y=mix(l.knee.y,r.knee.y,ramp(r.knee.x-l.knee.x,-70,70));
            double toe=softmax(l.foot.x,r.foot.x,80);
            double trail=softmax(-l.foot.x,-r.foot.x,66);
            double rise=softmax(969-l.foot.y,969-r.foot.y,34);
            double k=q.runMix();
            rear=rear+V{-150-63*k-.41*trail,912-109*k-.37*rise+q.bob()*.26}*w;
            front=front+V{79+.54*toe+.29*x,923-82*k+.24*q.bob()+10*sin(2*q.z()-.72)}*w;
            knee=knee+V{x+51,y}*w;total+=w;
        }
        rear=rear*(1/total);front=front*(1/total);knee=knee*(1/total);
    }
};
inline void skirt(ostream& o,Beat b,bool rear,Step s={},Step f={}){
    double z=b.z(),bob=b.bob(),sway=rear?(b.still()?1:b.sway())*.64:0;
    double w=rear?183:146, shift=rear?0:-9;
    V a={-60+sway,326+bob},d={63+sway,326+bob};
    V tail={shift-w,960},toe={shift+w,960},bend={79,684};
    bool travel=!rear&&!b.still();
    if(travel){
        double x=b.pelvicX()+b.lean()*1.9;
        a.x+=x;d.x+=x;
        Cloth silk(b);
        tail=silk.rear;toe=silk.front;bend=silk.knee;
        double leading=softmax(s.knee.x,f.knee.x,40);
        bend.x=softmax(bend.x-15,leading+28,16);
        bend.y=mix(bend.y,mix(s.knee.y,f.knee.y,ramp(f.knee.x-s.knee.x,-66,66)),.67);
        toe.x=softmax(toe.x,softmax(s.foot.x,f.foot.x,32)*.74+40,15);
        toe.x=softmax(toe.x,bend.x-22,18);
        toe.y-=14*b.runMix()*cos(2*z-2.1);
        tail.x=-softmax(-tail.x,softmax(-s.foot.x,-f.foot.x,12)+29,24);
        tail.y-=17*b.runMix();
        if(b.flowing()){
            // The weight of the folds follows the knees. At braking the
            // skirt briefly carries on ahead of the hips.
            double m=flow::load(b.t-.105),drag=flow::inertia(b.t-.052);
            double drift=-57*drag+2.9*(1-m)*sin(3*b.t);
            tail=V{-149,957}*(1-m)+tail*m+V{drift,-16*drag*drag};
            toe=V{143,957}*(1-m)+toe*m+V{drift,-13*drag*drag};
            bend=V{112,690}*(1-m)+bend*m+V{drift*.58,0};
        }
    }
    auto hem=[&](double u){
        V q=tail*(1-u)+toe*u;
        q.y+=sin(pi*u)*(20+(travel?13:0));
        if(!b.still()){
            q.y+=b.activity()*(4*sin(u*4*pi-2*z)+3*cos(2*z));
            if(rear){q.x+=14*sin(z-.88); q.y-= (b.sprint()?63:26)*(1+.29*cos(z-.66)*(2*u-1))-.34*bob;}
        }
        return q;
    };
    if(travel){
        // Only the area below the hem can expose the legs. Continue the
        // opening at the edges so shoes can swing clear of the skirt.
        o<<"<defs><clipPath id='underHem'><path d='M-490 1080L-490 "<<hem(0).y-4;
        for(int i=0;i<=44;i++)o<<"L"<<hem(i/44.)+V{0,-3};
        o<<"L490 "<<hem(1).y-4<<"L490 1080Z'/></clipPath></defs><g clip-path='url(#underHem)'>";
        leg(o,f,true);leg(o,s,false);o<<"</g>";
    }
    o<<"<defs><clipPath id='skirtMask'><path d='M"<<a<<"C"<<V{-93+sway,573}<<V{tail.x*.81,tail.y-94}<<hem(0);
    for(int i=1;i<=44;i++)o<<"L"<<hem(i/44.);
    if(travel)o<<"C"<<toe+V{1,-79}<<bend+V{18,72}<<bend<<"C"<<bend+V{-29,-106}<<V{96,509}<<d;
    else o<<"C"<<V{toe.x*.5,819}<<V{84+sway,533}<<d;
    o<<"Z'/></clipPath></defs><g clip-path='url(#skirtMask)'><rect x='-440' y='260' width='850' height='800' fill='url(#night)'/>";
    for(int i=1;i<10;i++){
        double u=i*.1;
        V root=a*(1-u)+d*u, low=hem(u);
        V mid={(travel?bend.x*u*.77+12*b.activity()*sin(2*z-1.7+u):low.x*.31)+sway,719};
        o<<"<path fill='"<<(i%2?"#131f39":"#7891ae")<<"' opacity='"<<(i%2?.45:.15)<<"' d='M"<<root
         <<"Q"<<mid<<low+V{0,6}<<"L"<<hem(u-.069)+V{0,6}<<"Q"<<mid+V{7,0}<<root<<"Z'/>";
    }
    o<<"<path stroke='#91afd2' stroke-width='1.6' fill='none' d='M";
    for(int i=0;i<=50;i++)o<<hem(i/50.)+V{0,-22};
    o<<"'/>";
    int n=rear?10:8;
    for(int i=0;i<n;i++){
        double u=.125+.75*i/(n-1);
        o<<"<use href='#blossom' transform='translate("<<hem(u)+V{travel?14.:0.,-58}<<") rotate("<<11*sin(5*u)<<")'/>";
    }
    o<<"</g>";
}
inline void sleeve(ostream& o,Beat b,int side){
    // Upper arm and forearm counter-swing. Cloth hangs below the elbow,
    // with a delayed swing of the unsupported silk corner.
    double z=b.z(),r=b.runMix(),mvt=b.activity();
    // A running arm begins to reverse just before the opposite foot lands.
    double h=-side*cos(z+.36)*mvt,delay=-side*cos(z+.04)*mvt;
    double carry=b.flowing()?flow::inertia(b.t):0;
    V s={-9+h*(9+6*r),211+side*2*sin(z)*mvt};
    double shoulder=-8-11*r+(19+12*r)*h+1.65*mvt*sin(2*z-.4)-6*carry+(1-mvt)*(4+side*3.7);
    V e=s+dir(shoulder)*151;
    double fore=14+64*r+(15+20*r)*delay+5*r*h-3*r*cos(2*z)-5*(1-mvt)-9*carry;
    V axis=dir(fore),w=e+axis*133;
    V n=perp(normal(e-s)),m=perp(axis);
    double trail=-side*cos(z-.53)*mvt;
    V flap=e+V{-16-39*r+23*(trail-h)+9*mvt*sin(2*z-1.2)-32*carry,184-17*r+5*mvt*sin(2*z-.6)};
    V outer=w+m*31,inner=w-m*31;
    V join=e+n*39,back=e-n*47;
    group(o,w,91-fore-4*delay);
    if(b.flowing()){
        double curl=.23+.69*r+.12*(1-mvt);
        // Keep the thumb fixed and fold each finger around the palm.
        o<<"<g transform='scale(.435 .445)'>";
        hand(o,{4,0},0,curl,.27-.18*r,false);
        o<<"</g>";
    }else if(b.sprint())o<<R"_(<path fill="url(#porcelain)" stroke="#88545a" d="M-14 -13L8 -16Q29 -31 35 -17Q47 -14 44 2L36 17Q27 24 10 15L-10 12Z"/>
<path fill="#f6d5ca" stroke="#965b59" d="M14 -10Q32 -26 40 -13L30 -1Q25 5 22 0L24 -6"/>
<path stroke="#ad7375" fill="none" d="M35 0L42 4M32 6L39 10M29 12L35 16"/>)_";
    else o<<R"_(<path fill="url(#porcelain)" stroke="#8d595e" stroke-width="1.2" d="M-8 -12L15 -12L34 -22Q41 -23 39 -17L31 -10L64 -8Q71 -5 65 -2L38 -2L67 2Q71 6 65 8L35 6L60 11Q65 16 58 16L33 13L50 19Q52 24 45 23L14 15L-10 13Z"/>)_";
    o<<"</g><path stroke='#344261' stroke-width='1.5' fill='"<<(side<0?"url(#fold)":"url(#mist)")<<"' d='M"
     <<s-n*44<<"C"<<s-n*50-normal(e-s)*55<<s+n*43-normal(e-s)*57<<s+n*42
     <<"C"<<join<<outer-axis*92<<outer<<"L"<<inner<<"Q"<<e+V{65,153}<<flap
     <<"C"<<flap+V{-18,-32}<<back+V{-45,36}<<back<<"Q"<<(back+s-n*44)*.5-n*6<<s-n*44<<"Z'/>"
     <<"<path fill='#627fa7' opacity='.52' d='M"<<s-n*24<<"Q"<<e-n*42<<outer-axis*27
     <<"Q"<<e-n*21<<s-n*24<<"M"<<back+V{-3,27}<<"Q"<<e+V{-20,108}<<inner
     <<"Q"<<e+V{-29,137}<<back+V{-3,27}<<"Z'/>"
     <<"<path fill='#f7f5f5' stroke='#415370' stroke-width='1.5' d='M"<<outer<<"L"<<inner<<"L"<<inner-axis*14<<"L"<<outer-axis*14<<"Z'/>"
     <<"<path stroke='#80a0c3' stroke-width='2' d='M"<<outer-axis*10<<"L"<<inner-axis*10<<"'/>";
}
inline void sidePose(ostream& o,Beat b,Pose p,bool left=false){
    inks(o);
    double h=b.bob(),lean=b.lean();
    auto upper=[&](){group(o,{b.pelvicX(),h});o<<"<g transform='rotate("<<lean<<" 0 433)'>";};
    auto head=[&](){o<<"<g transform='translate(0 "<<-.24*h<<") rotate("<<-lean*.73+.29*b.activity()*sin(2*b.z()-.86)+p.tilt*.12<<" 0 133)'>";};
    upper();head();cascade(o,b,false);o<<"</g>";
    if(!b.still())sleeve(o,b,-1);
    o<<"</g></g>";
    Step l{},r{};
    if(!b.still()){
        l=footfall(b,b.phase());r=footfall(b,b.phase()+.5);

    }else{
        o<<R"_(<path fill="url(#night)" stroke="#152137" d="M-20 958L25 958L31 979Q94 986 79 1001Q43 1009 -19 1002Z"/>)_";
    }
    skirt(o,b,false,l,r);
    upper();bodice(o);
    if(b.still())folded(o,left);
    head();sideHead(o,b,p);o<<"</g>";
    if(!b.still())sleeve(o,b,1);
    o<<"</g></g>";
}
inline void rearHead(ostream& o,Beat b,double sway,double bob,double trail=1){
    double z=b.z();
    group(o,{-.32*sway,-.24*bob});
    double foreshorten=b.still()?1:b.sprint()?.75+.048*cos(2*z-1.7):.974+.012*cos(2*z);
    o<<"<g transform='translate(0 86) scale(1 "<<foreshorten<<") translate(0 -86)'>";
    cascade(o,b,true,trail);o<<"</g>";
    o<<R"_(<path fill="url(#hind)" d="M-49 150C-47 134 -66 21 -10 16Q0 14 10 16C66 21 47 134 49 150Z"/>)_";
    for(int s:{-1,1})o<<"<g transform='scale("<<s<<" 1)'><path fill='#515067' opacity='.73' d='M11 36L17 46L19 39L23 46L28 32L30 40L37 33L43 52L38 47L39 64L32 51L31 75L25 55L22 62L18 50L14 58Z'/></g>";
    o<<"</g>";
}
inline void backPose(ostream& o,Beat b){
    inks(o);
    double z=b.z(),bob=b.bob(),sway=b.still()?0:b.sway();
    for(int s:{-1,1}){
        Step leg=footfall(b,b.phase()+(s==1?0.:.5));
        double lift=b.still()?0:std::max(0.,pivot(leg.roll).y-leg.foot.y);
        double rock=b.still()?0:leg.roll;
        double x=s*(b.still()?43.:b.sprint()?21.:32.)+.21*sway+.13*s*lift;
        group(o,{x,1004-.57*lift});
        o<<"<path fill='#435b7a' d='M-25 -21L"<<-33+.45*sway<<" -174L"<<31+.45*sway<<" -174L24 -19Z'/>"
         <<"<g transform='scale(1 "<<1+rock*.012<<")'><path fill='url(#night)' stroke='#19243b' d='M-26 -33Q0 -43 26 -33L27 -6Q0 4 -27 -5Z'/>"
         <<"<path fill='#15223a' d='M-22 -7Q0 -3 22 -7L18 "<<-8-41*unit(rock/58.)<<"Q0 "<<-15-42*unit(rock/58.)<<" -18 "<<-8-41*unit(rock/58.)<<"Z'/></g></g>";
    }
    skirt(o,b,true);
    group(o,{sway,bob});
    o<<R"_(<path fill="url(#mist)" stroke="#25334c" d="M-91 193Q0 139 91 193L70 346H-70Z"/>
<path fill="url(#night)" d="M-81 279Q0 291 81 279V350H-81Z"/>)_";
    for(int i:{-1,1}){
        double ang=b.still()?0:(b.sprint()?4:2.9)*cos(z+.24)*i;
        double shorten=b.still()?1:1-(b.sprint()?.255:.091)*(.64+.36*i*cos(z+.1));
        o<<"<g transform='scale("<<i<<" 1) rotate("<<ang<<" 72 203) translate(0 190) scale(1 "<<shorten<<") translate(0 -190)'>"
        <<R"_(<path fill="url(#mist)" stroke="#36435e" stroke-width="1.2" d="M49 175C104 173 102 216 119 296C146 416 188 611 126 625Q91 635 39 477L26 271Z"/>
<path fill="#748eb4" opacity=".72" d="M95 221Q79 324 49 328Q72 328 95 221M110 302Q94 378 65 391Q100 380 110 302M132 399Q115 488 52 466Q114 505 132 399M67 497L125 578Q91 560 67 497Z"/>
<path fill="url(#pearl)" d="M50 92L52 124Q57 140 49 136L51 125Z"/></g>)_";
    }
    rearHead(o,b,sway,bob);
    o<<"</g>";
}
inline void travel(ostream& o,double phase,bool run,Pose p){
    o<<"<g transform='scale(2.34)'>";
    sidePose(o,{run?Pace::Run:Pace::Walk,phase/(run?1.5:1.)},p);
    o<<"</g>";
}
} // namespace lady::motion


