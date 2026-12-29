#pragma once
#include "RunViews.hpp"
namespace lady::motion {
enum class Action{Idle,Walk,Run,Wave,Wait,Reach,Chase,Film,Side,Back,BackWalk,BackRun,
    Flow,StartWalk,CruiseWalk,WalkToRun,CruiseRun,RunToWalk,WalkToStop,
    RunFront,RunRear,RunLeft,RunRight};
inline bool isRunView(Action a){return a>=Action::RunFront && a<=Action::RunRight;}
inline bool isFlow(Action a){return a>=Action::Flow && a<=Action::WalkToStop;}
struct Window{double from,seconds;};
inline Window window(Action a){
    switch(a){
        case Action::StartWalk: return {0,3};
        case Action::CruiseWalk: return {3,2};
        case Action::WalkToRun: return {5,2};
        case Action::CruiseRun: return {7,2};
        case Action::RunToWalk: return {9,2};
        case Action::WalkToStop: return {13,3};
        default: return {0,16};
    }
}
inline double flowTime(Action a,double t){
    auto clip=window(a);
    return clip.from+std::clamp(t,0.,clip.seconds);
}
inline double travelX(Action a,double t,bool left=false){
    double d=flow::distance(flowTime(a,t))-flow::distance(window(a).from);
    return left?-d:d;
}
inline Pose perform(double t, Pose p={}){
    for(double at:{.68,3.42,5.27,7.72,10.17,11.42,13.42,14.91})
        p.lids=std::max(p.lids,hold(t,at,at+.038,.078));
    p.tilt+=2.4*flow::impulse(t,.43,1.27)-2.1*flow::impulse(t,14.56,15.5);
    p.smile+=.14+.18*hold(t,14.9,15.49,.38);
    return p;
}
constexpr double flowScale=1.51;
inline double duration(Action a){
    if(isRunView(a))return 2;
    if(isFlow(a))return window(a).seconds;
    if(a==Action::Film||a==Action::Chase)return 15;
    return a==Action::Walk||a==Action::Run||a==Action::BackWalk||a==Action::BackRun?2:4;
}
inline void gesture(ostream& o,Action act,double t,Pose p){
    double a=t*pi/2;
    // Arms behind the body on the left, in front on the right.
    o<<art::defs;
    arm(o,{307,458},{217,784},{189+24*sin(a),1108},102+5*sin(a),.32,14*sin(a),true,true);
    // draw() normally emits its own defs; emit them only once.
    std::ostringstream body;draw(body,t,p,false);
    auto svg=body.str();
    o<<svg.substr(svg.find("</defs>")+7);
    bool palm=act==Action::Reach;
    double v=act==Action::Idle?0:hold(t,palm?.7:.52,palm?2.82:2.62,palm?.68:.47);
    double wag=act==Action::Wave?sin(3*a)*22*v:0;
    V elbow={772+65*v,791-45*v};
    double fore=12+v*(palm?101:149)+wag*.36;
    V wrist=elbow+dir(fore)*(320-49*v);
    arm(o,{686,458},elbow,wrist,mix(84,palm?-9:-85,v)+wag,.35*(1-v),36*sin(a-.3));
}
inline void moth(ostream& o,V pos,double t,double size){
    group(o,pos,6*sin(t*7));
    o<<"<g transform='scale("<<size<<")'><circle r='115' fill='url(#ember)'/>";
    for(int s:{1,-1})o<<"<g transform='scale("<<s*(.56+.41*sin(34*t))<<" 1)'><path fill='#ffd685' stroke='#fff5c3' stroke-width='2' d='M0 0Q10 -46 46 -38Q46 -4 11 -1Q37 4 22 19Q6 21 0 0'/><path fill='#fffde3' d='M4 -3Q19 -30 34 -29Z'/></g>";
    o<<"<ellipse rx='3' ry='14' fill='#fffce0'/></g></g>";
}
inline void animate(ostream& o,Action action,double t,Pose p={},bool left=false){
    bool film=action==Action::Film, story=film||action==Action::Chase;
    Action act=story?(t<3.5?Action::Wait:t<7.5?Action::Walk:t<12.5?Action::Run:Action::Reach):action;
    double localT=story?t-(t<3.5?0:t<7.5?3.5:t<12.5?7.5:12.5):t;
    bool run=act==Action::Run,move=run||act==Action::Walk;
    double phase=localT*(run?1.5:1.),scale=move?(run?.595:.673):.72;
    double track=move?localT*Beat{run?Pace::Run:Pace::Walk,localT}.velocity()*2.34*scale:0;
    double x=run?535:528,y=1795-2350*scale;
    double zoom=act==Action::Reach?.81:.81;
    V anchor={act==Action::Reach?392.:398.,129};
    o<<R"_(<svg xmlns="http://www.w3.org/2000/svg" width="1080" height="1920" viewBox="0 0 1080 1920">)_";
    if(film){
        landscape(o,t*pi/5,move?0:.65,track);petals(o,t,0);
        if(move){
            for(double u=-341-std::fmod(track,341.);u<1110;u+=341)
                o<<"<path d='M"<<u<<" 1674v246' stroke='#776c81' stroke-width='6' opacity='.33'/>";
            o<<"<ellipse cx='"<<x<<"' cy='1797' rx='331' ry='27' fill='#141627' opacity='.62'/>";
        }
    }
    if(left)o<<"<g transform='translate(1080 0) scale(-1 1)'>";
    if(isRunView(act)){
        auto view=RunView(int(act)-int(Action::RunFront));
        double center=view==RunView::Right?566:view==RunView::Left?514:540;
        o<<"<g transform='translate("<<center<<" 1776) scale("<<flowScale<<") translate(0 -1004)'>";
        runView(o,view,t,p);
        o<<"</g>";
    }else if(isFlow(act)){
        double time=flowTime(act,t);
        o<<"<g transform='translate(566 1776) scale("<<flowScale<<") translate(0 -1004)'>";
        sidePose(o,{Pace::Flow,time},perform(time,p));
        o<<"</g>";
    }else if(act==Action::Side||act==Action::Back||act==Action::BackWalk||act==Action::BackRun){
        Pace speed=act==Action::BackRun?Pace::Run:act==Action::BackWalk?Pace::Walk:Pace::Rest;
        o<<"<g transform='translate(540 42) scale(1.815)'>";
        if(act==Action::Side)sidePose(o,{speed,t},p,left);
        else backPose(o,{speed,t});
        o<<"</g>";
    }else
    if(move){
        o<<"<g transform='translate("<<x<<" "<<y<<") scale("<<scale<<")'>";
        travel(o,phase,run,p);o<<"</g>";
        if(film)moth(o,{907+72*sin(t*4),508+69*sin(t*4.25)},t,.8);
    }else{
        if(film)o<<"<g transform='translate("<<anchor<<") scale("<<zoom<<") translate(-500 0)'>";
        else o<<"<g transform='translate("<<((act==Action::Reach||act==Action::Wave||act==Action::Wait)?470:540)<<" 60) scale(.75) translate(-500 0)'>";
        gesture(o,act,localT,p);
        if(film){
            if(act==Action::Reach){
                double landing=ramp(localT,0,.94);
                moth(o,{mix(1410,1160,landing),mix(247,566,landing)+47*sin(7*localT)*(1-landing)},t,1.12);
            }else moth(o,{1137+55*sin(t*2.6),269+87*sin(t*3.6)},t,1);
        }
        o<<"</g>";
    }
    if(left)o<<"</g>";
    if(film)petals(o,t,1);
    o<<"</svg>";
}
}





