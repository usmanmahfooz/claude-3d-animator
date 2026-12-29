#include "Sequence.hpp"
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
    using namespace lady;
    using namespace motion;
    std::string dir=argc>1?argv[1]:"frames", mode=argc>2?argv[2]:"walk";
    int fps=argc>3?std::stoi(argv[3]):60;
    if(fps<1||fps>120) throw std::runtime_error("Use 1 to 120 fps.");
    bool left=argc>5&&std::string(argv[5])=="1";
    std::array<std::string,23> names={"idle","walk","run","wave","wait","reach","chase","film","side","back","backwalk","backrun","flow","startwalk","cruisewalk","walktorun","cruiserun","runtowalk","walktostop","runfront","runrear","runleft","runright"};
    auto parse=[&](const std::string& name){
        auto it=std::find(names.begin(),names.end(),name);
        if(it==names.end())throw std::runtime_error("Unknown action: "+name);
        return Action(it-names.begin());
    };
    Sequence route;
    bool custom=mode=="sequence";
    Action action=custom?Action::Flow:parse(mode);
    if(custom){
        if(argc<7)throw std::runtime_error("Specify actions after the direction flag.");
        for(int i=6;i<argc;i++)route.add(parse(argv[i]));
    }else if(isFlow(action))route.add(action);
    std::vector<double> voice;
    if(argc>4&&std::string(argv[4])!="-")voice=envelope(argv[4],fps);
    bool story=mode=="film"||mode=="chase";
    int count=voice.empty()||story||isFlow(action)?int(duration(action)*fps):int(voice.size());
    if(custom)count=int(route.length()*fps);
    std::filesystem::create_directories(dir);
    if(isFlow(action)){
        std::ofstream csv(std::filesystem::path(dir)/"travel.csv");
        csv.exceptions(std::ios::badbit|std::ios::failbit);
        csv<<"frame,seconds,x_720px,velocity_720px_per_second\n"<<std::fixed<<std::setprecision(6);
        for(int i=0;i<=count;i++){
            auto state=route.at(double(i)/fps,left);
            double scale=flowScale*720/1080;
            csv<<i<<","<<double(i)/fps<<","<<state.worldX*scale<<","<<state.speed*scale<<"\n";
        }
    }
    for(int i=0;i<count;++i){
        double t=double(i)/fps;
        Pose p;
        p.jaw=i<int(voice.size())?voice[i]*.88:0;
        p.round=p.jaw*(.36+.31*std::sin(15*t));
        p.smile=.3;
        if(isRunView(action))p.smile=.12;
        else if(isFlow(action))p.smile=0;
        else if(story){
            for(double b:{1.14,3.15,4.76,6.98,8.39,10.66,12.54,13.94})
                p.lids=std::max(p.lids,hold(t,b,b+.04,.085));
            p.gaze=.81*hold(t,1.76,3.41,.16)+.8*hold(t,12.51,14.75,.3);
            p.lookY=.58*hold(t,13.15,14.84,.37);
            p.smile=.17+.69*hold(t,1.9,3.45,.5)+.64*hold(t,12.87,14.8,.35);
            p.tilt=-3.6*hold(t,1.48,2.88,.58)+4.1*hold(t,12.95,14.6,.54);
            p.surprise=.86*hold(t,.48,.94,.27);
        }else{
            double q=std::fmod(t,duration(action));
            p.lids=hold(q,1.08,1.12,.09);p.smile=.58;
            p.tilt=2.4*std::sin(q*pi*.5);
        }
        std::ostringstream name;
        name<<dir<<'/'<<std::setfill('0')<<std::setw(6)<<i<<".svg";
        std::ofstream o(name.str());
        o.exceptions(std::ios::badbit|std::ios::failbit);
        o<<std::fixed<<std::setprecision(4);
        if(custom)route.at(t,left).cutout(o,p);
        else animate(o,action,t,p,left);
    }
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}

