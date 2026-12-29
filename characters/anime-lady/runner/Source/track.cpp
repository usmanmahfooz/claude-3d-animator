#include "Film.hpp"
#include "Instances.hpp"
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
using namespace lady::motion;

void lake(std::ostream& o,double camera,double t){
    o<<R"_(<svg xmlns="http://www.w3.org/2000/svg" width="1920" height="1080" viewBox="0 0 1920 1080">
<defs>
<linearGradient id="dawn" x2="0" y2="1"><stop stop-color="#6982a3"/><stop offset=".43" stop-color="#e7ccc3"/><stop offset=".8" stop-color="#fff0ca"/></linearGradient>
<linearGradient id="shore" x2="0" y2="1"><stop stop-color="#a9989e"/><stop offset=".22" stop-color="#f1dfca"/><stop offset="1" stop-color="#aca4af"/></linearGradient>
<linearGradient id="water" x2="0" y2="1"><stop stop-color="#8598ae"/><stop offset=".58" stop-color="#cbd4d3"/><stop offset="1" stop-color="#dcb99e"/></linearGradient>
<radialGradient id="sunlight"><stop stop-color="#fff6c8" stop-opacity=".97"/><stop offset=".38" stop-color="#ffefc3" stop-opacity=".38"/><stop offset="1" stop-color="#ffdcab" stop-opacity="0"/></radialGradient>
<radialGradient id="contact"><stop stop-color="#242137" stop-opacity=".94"/><stop offset="1" stop-color="#41344c" stop-opacity="0"/></radialGradient>
<g id="rush" stroke-linecap="round">
<path d="M0 0Q-2 -42 -31 -61M5 -5Q5 -45 36 -55M5 0Q16 -26 12 -90M0 0L-44 -29" fill="none" stroke="#5f6477" stroke-width="3"/>
<path d="M0 0Q-46 -95 -49 -90L-28 -12L-62 -40L-21 -1ZM2 1L54 -57L16 -8L7 -47Z" fill="#67707a"/>
<path d="M12 -83L9 -112M-26 -57L-43 -75" stroke="#b48677" stroke-width="6"/></g>
</defs><rect width="1920" height="1080" fill="url(#dawn)"/>)_";
    double sun=1495-camera*.009;
    o<<"<g transform='translate("<<sun<<" 300)'><circle r='427' fill='url(#sunlight)'/><circle r='117' fill='#fff4d5'/></g>";
    for(int i=0;i<10;i++){
        double x=-610+std::fmod(i*632.+2910-camera*.02,2800.);
        o<<"<path transform='translate("<<x<<" "<<100+i*53<<") scale("<<.47+.12*(i%6)<<" 1)' fill='#fff1df' opacity='.28' d='M0 0 Q170 -16 280 -5L550 0L227 6L322 12L35 9L140 4Z'/>";
    }
    for(int layer=0;layer<4;layer++){
        const char* colors[]={"#b6abb2","#989ba9","#788ca1","#637c90"};
        o<<"<path fill='"<<colors[layer]<<"' d='M-100 745";
        for(int k=-10;k<193;k++){
            double wx=22*k, x=wx-camera*(.028+layer*.039),u=wx*.0059+layer*42;
            double y=470+74*layer+(107-14*layer)*sin(u)+34*sin(2.7*u+.8)+12*cos(5.3*u)+6*sin(8.2*u);
            o<<"L"<<x<<" "<<std::min(y,749.);
        }
        o<<"V795H-100Z'/>";
    }
    o<<"<rect y='734' width='1920' height='185' fill='url(#water)'/>";
    for(int j=0;j<76;j++){
        double x=std::fmod(6265+j*391.-camera*(.18+.002*j),2090.)-130;
        o<<"<path stroke='#faf2e6' stroke-width='"<<1+j%3<<"' opacity='.49' d='M"<<x<<" "<<740+2*j<<"h"<<32+j%6*24<<"'/>";
    }
    for(int i=0;i<24;i++)
        o<<"<ellipse fill='#ffecc7' opacity='.63' cx='"<<sun+47*sin(i*6.7+t*.4)<<"' cy='"<<739+6*i<<"' rx='"<<37+i*2<<"' ry='2'/>";
}
void pavement(std::ostream& o,double camera){
    for(int j=0;j<73;j++){
        double x=std::fmod(10240.+j*853.-camera*.65,2300.)-200;
        o<<"<use href='#rush' opacity='.66' transform='translate("<<x<<" 915) scale("<<.27+.66*std::pow(.5+.5*sin(j*53.),3)<<")'/>";
    }
    o<<R"_(<rect y="908" width="1920" height="172" fill="url(#shore)"/>
<path stroke="#fff3db" stroke-width="4" d="M0 925H1920M0 1041H1920"/>
<path stroke="#897e87" stroke-width="3" d="M0 921H1920M0 1037H1920"/>)_";
    // Long stone paving joints intersect the foot plane at y=975.
    for(double x=-450-std::fmod(camera,364.);x<2360;x+=364){
        double d=(x-960)*.13;
        o<<"<path stroke='#887e89' opacity='.57' stroke-width='3' d='M"<<x-d<<" 924L"<<x<<" 975L"<<x+d*1.22<<" 1037'/>";
        o<<"<path stroke='#fff5dd' opacity='.62' stroke-width='4' d='M"<<x-d+4<<" 924L"<<x+4<<" 975L"<<x+4+d*1.22<<" 1037'/>";
    }
}
#include "ViewShots.hpp"
// A level tracking shot. The same displacement drives the set and the
// planted foot. Only distant layers use a smaller parallax factor.
void shot(std::ostream& o, bool running, double t, bool journey=false){
    Beat b{running?Pace::Run:Pace::Walk,t};
    double zoom=running?.898:.918;
    const double distance=b.velocity()*t*zoom;
    double follow=running?.954:.901;
    double cx=(running?690:775)+(1-follow)*distance;
    double camera=follow*distance;
    if(journey){
        b={Pace::Flow,t};
        zoom=.902;
        double travel=flow::distance(t)*zoom;
        double lead=(flow::distance(t)-flow::distance(t-.19))*zoom;
        cx=520+.064*travel+.57*lead;
        camera=travel-(cx-520);
    }
    lake(o,camera,t);
    pavement(o,camera);
    o<<"<g transform='translate("<<cx<<" 975) scale("<<zoom<<") translate(0 -1004)'>";
    o<<"<ellipse fill='url(#contact)' opacity='.28' cx='-38' cy='1003' rx='335' ry='26'/>";
    for(double off:{0.,.5}){
        Step foot=footfall(b,b.phase()+off);
        double h=std::max(0.,pivot(foot.roll).y-foot.foot.y);
        o<<"<ellipse cx='"<<foot.foot.x+24<<"' cy='1004' fill='url(#contact)' opacity='"<<.89*std::exp(-h/41)<<"' rx='"<<90+h*.3<<"' ry='"<<9+h*.16<<"'/>";
    }
    lady::Pose pose;
    pose.lids=std::max(lady::hold(t,1.42,1.46,.077),lady::hold(t,3.91,3.94,.072));
    pose.smile=.12;
    if(journey)pose=perform(t);
    sidePose(o,b,pose);
    o<<"</g></svg>";
}
int main(int argc,char**argv){
    int fps=argc>2?std::stoi(argv[2]):60;
    if(fps<1||fps>120)return 1;
    std::filesystem::path dir=argc>1?argv[1]:"tracking";
    std::filesystem::create_directories(dir);
    bool journey=argc>3&&std::string(argv[3])=="journey";
    bool views=argc>3&&std::string(argv[3])=="views";
    for(int i=0;i<(views?12:journey?16:10)*fps;i++){
        std::ostringstream n;
        n<<std::setw(6)<<std::setfill('0')<<i<<".svg";
        std::ofstream o(dir/n.str());
        o<<std::fixed<<std::setprecision(4);
        if(views)viewsShot(o,double(i)/fps);
        else if(journey)shot(o,false,double(i)/fps,true);
        else shot(o,i<6*fps,double(i)/fps-(i<6*fps?0:6));
        if(!o.flush())return 1;
    }
}
