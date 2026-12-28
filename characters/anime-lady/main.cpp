#include "Scene.hpp"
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
