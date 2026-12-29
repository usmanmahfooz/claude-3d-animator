#include "Film.hpp"
#include <fstream>
#include <iostream>
#include <filesystem>
#include <sstream>
#include <iomanip>
using namespace lady::motion;

#include "Instances.hpp"
void sheet(std::ostream& o, double time){
    Pace speed=time<2?Pace::Rest:time<5?Pace::Walk:Pace::Run;
    double t=time-(speed==Pace::Run?5:speed==Pace::Walk?2:0);
    Beat beat{speed,t};
    double size=speed==Pace::Rest?.993:speed==Pace::Walk?.938:.817;
    o<<R"_(<svg xmlns="http://www.w3.org/2000/svg" width="1920" height="1080" viewBox="0 0 1920 1080">
<defs>
<linearGradient id="paper" x2="0" y2="1"><stop stop-color="#d5dfe6"/><stop offset=".65" stop-color="#f2efeb"/><stop offset="1" stop-color="#c3d0d9"/></linearGradient>
<radialGradient id="shade"><stop stop-color="#223350" stop-opacity=".29"/><stop offset="1" stop-color="#586478" stop-opacity="0"/></radialGradient>
</defs>
<rect width="1920" height="1080" fill="url(#paper)"/>)_";
    for(int i=0;i<3;i++){
        double x=340+620*i;
        o<<"<circle cx='"<<x<<"' cy='318' r='258' fill='#faf3e9' opacity='.68'/>";
        o<<"<circle cx='"<<x<<"' cy='318' r='268' fill='none' stroke='#fff5e7' stroke-width='2'/>";
        o<<"<ellipse cx='"<<x<<"' cy='1023' rx='221' ry='29' fill='url(#shade)'/>";
        std::ostringstream part;
        part<<std::fixed<<std::setprecision(3);
        lady::Pose p;
        p.lids=std::max(lady::hold(time,1.37,1.41,.08),lady::hold(time,4.08,4.13,.08));
        if(i==1)backPose(part,beat);
        else sidePose(part,beat,p,i==0);
        o<<"<g transform='translate("<<x<<" 1023) scale("<<(i?size:-size)<<" "<<size<<") translate(0 -1004)'>"
         <<instance(part.str(),"figure"+std::to_string(i)+"-")<<"</g>";
    }
    o<<"</svg>";
}
int main(int argc,char** argv){
    double fps=argc>2?std::stod(argv[2]):60;
    std::string dir=argc>1?argv[1]:"sheets";
    std::filesystem::create_directories(dir);
    for(int i=0;i<9*fps;i++){
        std::ostringstream path;
        path<<dir<<"/"<<std::setw(6)<<std::setfill('0')<<i<<".svg";
        std::ofstream o(path.str());
        sheet(o,i/fps);
        if(!o.flush())return 1;
    }
}
