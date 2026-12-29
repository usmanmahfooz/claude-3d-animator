#pragma once
#include "Film.hpp"
#include <vector>
#include <stdexcept>
namespace lady::motion {
// A cut is made only at a matching stance and cadence. A cruise clip may
// be repeated or omitted. Time past the last clip holds its end pose.
struct Playback {
    Action action;
    double localSeconds, worldX, speed;
    bool left;
    void cutout(std::ostream& out,Pose p={})const{
        animate(out,action,localSeconds,p,left);
    }
    // Use in an existing SVG in the unscaled profile coordinates.
    // The starting root is x=0. Feet meet the pavement at y=1004.
    void scene(std::ostream& out,Pose p={})const{
        double t=flowTime(action,localSeconds);
        out<<"<g transform='translate("<<worldX<<" 0) scale("<<(left?-1:1)<<" 1)'>";
        sidePose(out,{Pace::Flow,t},perform(t,p));
        out<<"</g>";
    }
};
class Sequence {
    struct Part {Action act; double time,x;};
    std::vector<Part> parts;
    double seconds=0,travel=0;
    Pace state=Pace::Rest;
public:
    double length()const{return seconds;}
    Sequence& add(Action a,int count=1){
        if(count<0)throw std::invalid_argument("Negative repeat count");
        Pace start,end;
        switch(a){
            case Action::Flow:start=end=Pace::Rest;break;
            case Action::StartWalk:start=Pace::Rest;end=Pace::Walk;break;
            case Action::CruiseWalk:start=end=Pace::Walk;break;
            case Action::WalkToRun:start=Pace::Walk;end=Pace::Run;break;
            case Action::CruiseRun:start=end=Pace::Run;break;
            case Action::RunToWalk:start=Pace::Run;end=Pace::Walk;break;
            case Action::WalkToStop:start=Pace::Walk;end=Pace::Rest;break;
            default:throw std::invalid_argument("Use the Flow set for matched transitions");
        }
        if(count==0)return *this;
        if((!parts.empty() && start!=state)||(count>1&&start!=end))
            throw std::invalid_argument("Incompatible transition");
        for(int i=0;i<count;i++){
            parts.push_back({a,seconds,travel});
            seconds+=duration(a);
            travel+=travelX(a,duration(a));
        }
        state=end;
        return *this;
    }
    Playback at(double t,bool left=false)const{
        if(parts.empty())throw std::logic_error("Empty sequence");
        t=std::clamp(t,0.,seconds);
        auto i=std::upper_bound(parts.begin(),parts.end(),t,[](double x,const Part& p){return x<p.time;});
        const auto& part=*std::prev(i);
        double dt=t-part.time,sign=left?-1:1;
        return {part.act,dt,sign*(part.x+travelX(part.act,dt)),
                sign*flow::speed(flowTime(part.act,dt)),left};
    }
};
}
