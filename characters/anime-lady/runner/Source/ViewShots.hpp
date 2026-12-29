// Included by track.cpp after the landscape drawing functions.
inline void projectedRunner(std::ostream& o,RunView view,double time,double x,
                            double y,double size,int number=0){
    using namespace lady::motion;
    bool profile=view==RunView::Left||view==RunView::Right;
    Beat b{Pace::Run,time};
    o<<"<g transform='translate("<<x<<" "<<y<<") scale("<<size<<") translate(0 -1004)'>";
    o<<"<ellipse fill='url(#contact)' opacity='.34' cy='1004' rx='"<<(profile?305:207)<<"' ry='23'/>";
    for(int leg:{0,1}){
        Step f=footfall(b,b.phase()+leg*.5);
        double h=std::max(0.,pivot(f.roll).y-f.foot.y);
        double sx=profile?(view==RunView::Left?-1:1)*(f.foot.x+23):(view==RunView::Rear?1:-1)*(leg?-29:29);
        o<<"<ellipse fill='url(#contact)' opacity='"<<.94*std::exp(-h/40)
         <<"' cx='"<<sx<<"' cy='1004' rx='"<<(profile?94:52)+.2*h<<"' ry='11'/>";
    }
    std::ostringstream part;
    part<<std::fixed<<std::setprecision(4);
    lady::Pose p; p.smile=.12;
    runView(part,view,time,p);
    o<<instance(part.str(),"run"+std::to_string(number)+"-")<<"</g>";
}
inline void lineup(std::ostream& o,double t){
    o<<R"_(<svg xmlns="http://www.w3.org/2000/svg" width="1920" height="1080" viewBox="0 0 1920 1080">
<defs>
<linearGradient id="air" x2=".1" y2="1"><stop stop-color="#bbcedf"/><stop offset=".42" stop-color="#e5e9ea"/><stop offset=".77" stop-color="#f8ecdf"/><stop offset=".95" stop-color="#cdd4dc"/><stop offset="1" stop-color="#bbc6d3"/></linearGradient>
<radialGradient id="contact"><stop stop-color="#1c233c"/><stop offset="1" stop-color="#37405a" stop-opacity="0"/></radialGradient>
</defs>
<rect width="1920" height="1080" fill="url(#air)"/>
<circle cx="960" cy="388" r="315" fill="#fff4dd" opacity=".58"/>
<path d="M0 749Q155 730 249 773Q479 820 684 763T1164 779Q1419 854 1920 710V850H0Z" fill="#acbdc9" opacity=".24"/>
<path d="M0 787Q346 837 681 788T1187 816Q1540 778 1920 790V857H0Z" fill="#91a3b4" opacity=".19"/>
<path d="M0 858H1920M0 872H1920" stroke="#f9f2e9" stroke-width="3"/>)_";
    projectedRunner(o,RunView::Left,t,259,988,.87,0);
    projectedRunner(o,RunView::Front,t,765,988,.87,1);
    projectedRunner(o,RunView::Rear,t,1155,988,.87,2);
    projectedRunner(o,RunView::Right,t,1661,988,.87,3);
    o<<"</svg>";
}
// A pier seen along its length. The camera moves more slowly than the
// runner. Its speed also determines the apparent motion of the joints.
inline void pier(std::ostream& o,bool rear,double t){
    double travel=(rear?1:-1)*1110*t;
    lake(o,(rear?1140.:360.)+.029*travel,t);
    o<<R"_(<rect y="906" width="1920" height="174" fill="#a0b4bf"/>
<path d="M-235 1080L873 751H1047L2155 1080Z" fill="url(#shore)"/>
<path d="M-219 1080L873 751H1047L2139 1080M-114 1080L879 751M2034 1080L1041 751" stroke="#fff2de" stroke-width="4" fill="none"/>
<path d="M394 1080L916 751M1526 1080L1004 751" stroke="#8a8182" stroke-width="2" opacity=".51"/>)_";
    for(int j=60;j>=-10;j--){
        double depth=3680+j*530.-travel;
        if(depth<2240)continue;
        double u=3340/depth;
        double y=725+256*u,half=862*u;
        o<<"<path d='M"<<960-half<<" "<<y<<"h"<<2*half
         <<"' stroke='#867c83' stroke-width='"<<2.9*u<<"' opacity='.56'/>";
        if(j%3==0)for(double side:{-1.,1.}){
            o<<"<g transform='translate("<<960+side*half<<" "<<y<<") scale("<<u<<")'>"
             <<R"_(<path fill="#4a5366" d="M-26 0V-156H26V0Z"/><path fill="#374252" d="M-26 0V-156H-8V0Z"/>
<path fill="#ede1cc" d="M-31 -153V-165L0 -174L31 -165V-153Z"/>
<path fill="#c8b3a5" d="M-30 -141H30V-131H-30Z"/></g>)_";
        }
    }
    double scale=3340/(rear?3590+534*t:4658-534*t);
    projectedRunner(o,rear?RunView::Rear:RunView::Front,t,960,725+256*scale,scale);
    o<<"</svg>";
}
inline void viewsShot(std::ostream& o,double t){
    if(t<4){lineup(o,t);return;}
    double local=std::fmod(t,2.);
    if(t<6|| (t>=8&&t<10)){pier(o,t>=8,local);return;}
    bool left=t>=10;
    double scale=.895, speed=Beat{Pace::Run,0}.velocity()*scale;
    double offset=(speed-375)*local;
    double camera=left?4190-offset:offset;
    lake(o,camera,local);
    pavement(o,camera);
    double x=582+375*local;
    projectedRunner(o,left?RunView::Left:RunView::Right,local,left?1920-x:x,975,scale);
    o<<"</svg>";
}
