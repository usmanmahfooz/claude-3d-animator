#include "Film.hpp"
#include <iostream>
#include <sstream>
using namespace lady::motion;
std::string frame(Action a,double t){
    std::ostringstream o;
    o<<std::fixed<<std::setprecision(4);
    animate(o,a,t);
    return o.str();
}
int main(){
    for(Action a:{Action::RunFront,Action::RunRear,Action::RunLeft,Action::RunRight}){
        auto start=frame(a,0);
        if(duration(a)!=2 || start!=frame(a,2) || start==frame(a,.175))return 1;
        for(int i=0;i<120;i++){
            auto s=frame(a,i/60.);
            if(s.find("nan")!=std::string::npos || s.find("inf")!=std::string::npos ||
               s.find("</svg>")==std::string::npos)return 2;
        }
    }
    std::cout<<"Four 2-second cycles passed. Checked 480 poses and exact endpoint matches.\n";
}
