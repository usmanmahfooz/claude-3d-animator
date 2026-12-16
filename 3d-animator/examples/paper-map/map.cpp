// History of Pakistan: layered paper-cut 3D map (style #426 "Dimensional paper animation"
// adapted to cartography), rendered on the cpp-3d-styles C++ stage (MIT).
// Z is up, the sea is the analytic ground plane z=0, land is extruded paper slabs.
// usage: map frames <first> <count> <w> <h>   -> RGB frames (60 fps) on stdout
//        map anchors <w> <h>                  -> per-frame screen positions for labels (stdout, text)
#include "../../engine/stage.hpp"
#include <string>
#include <fstream>
#include <sstream>
#include <map>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
using namespace art;
using std::string;

// ---------- geography ----------
const float K=.25f,CLAT=.906308f,LON0=79,LAT0=22;
V geo(float lon,float lat,float z=0){return V((lon-LON0)*K*CLAT,(lat-LAT0)*K,z);}
struct Region{string id;vector<V> ring;vector<int> tris;V cen;};
struct Line{string id;vector<V> p;};
vector<Region> RG; vector<Line> L,Riv,D;
void load(){
    std::ifstream f("map.txt");string tag;
    while(f>>tag){
        if(tag=="R"){Region r;int n,m;f>>r.id>>n>>m;r.ring.resize(n);
            for(auto&p:r.ring)f>>p.x>>p.y;r.tris.resize(m*3);for(auto&i:r.tris)f>>i;
            double a=0,cx=0,cy=0;
            for(int i=0;i<n;i++){V p=r.ring[i],q=r.ring[(i+1)%n];float c=p.x*q.y-q.x*p.y;a+=c;cx+=(p.x+q.x)*c;cy+=(p.y+q.y)*c;}
            r.cen=V(cx/(3*a),cy/(3*a));RG.push_back(r);}
        else{Line l;int n;if(tag=="D")l.id="D";else f>>l.id;f>>n;l.p.resize(n);for(auto&p:l.p)f>>p.x>>p.y;
            (tag=="L"?L:tag=="V"?Riv:D).push_back(l);}
    }
}
// Kashmir disputed mask (raster over its bounding box)
const int MS=384;float mx0=1e9,my0=1e9,mx1=-1e9,my1=-1e9;vector<uint8_t> mask;
bool inPoly(const vector<V>&p,float x,float y){bool c=false;for(size_t i=0,j=p.size()-1;i<p.size();j=i++)
    if((p[i].y>y)!=(p[j].y>y)&&x<(p[j].x-p[i].x)*(y-p[i].y)/(p[j].y-p[i].y)+p[i].x)c=!c;return c;}
void buildMask(){
    for(auto&l:D)for(auto&p:l.p){mx0=min(mx0,p.x);my0=min(my0,p.y);mx1=max(mx1,p.x);my1=max(my1,p.y);}
    mask.assign(MS*MS,0);
    for(int j=0;j<MS;j++)for(int i=0;i<MS;i++){float x=mix(mx0,mx1,(i+.5f)/MS),y=mix(my0,my1,(j+.5f)/MS);
        for(auto&l:D)if(inPoly(l.p,x,y)){mask[j*MS+i]=1;break;}}
}
float disputed(float x,float y){
    if(x<mx0||x>mx1||y<my0||y>my1)return 0;
    float fx=(x-mx0)/(mx1-mx0)*MS-.5f,fy=(y-my0)/(my1-my0)*MS-.5f;int i=clamp(int(fx),0,MS-2),j=clamp(int(fy),0,MS-2);
    float a=frac(fx),b=frac(fy);
    return mix(mix(mask[j*MS+i],mask[j*MS+i+1],a),mix(mask[(j+1)*MS+i],mask[(j+1)*MS+i+1],a),b);
}

// ---------- timeline (seconds; matched to the voice-over) ----------
inline float pop(float t,float a,float d=.55f){ // springy 0->1
    float x=(t-a)/d; if(x<=0)return 0; if(x>=2.2f)return 1;
    return 1-expf(-4.2f*x)*cosf(5.2f*x);
}
const V SEA=rgb(0x16243B),CTX=rgb(0x485060),PARCH=rgb(0xC9A673),SAND=rgb(0xC99A5E),PKG=rgb(0x1E7A48),
        BDG=rgb(0x13987A),PINK=rgb(0xD47C82),CORE=rgb(0xF1E6D2);
struct St{V col;float h,flip=0;};
St state(const string&id,float t){
    if(id!="PAK"&&id!="IND"&&id!="BGD")return {CTX*(.93f+.12f*noise(id[0],id[1],id[2])),.046f+.018f*noise(id[1],id[2],id[0])};
    float anc=S(2.9f,4.4f,t);                 // modern -> ancient
    float brit=S(30.1f,31.4f,t);              // British India
    float part=S(52.55f,53.25f,t);            // 1947
    St s;
    V modern=id=="PAK"?PKG:id=="BGD"?BDG:SAND;
    s.col=mix(modern,PARCH,anc);
    s.h=.085f;
    if(id=="PAK")s.h+= .17f*pop(t,.15f,.6f)*(1-S(2.7f,3.9f,t));
    s.col=mix(s.col,PINK,brit); s.h+=.09f*brit;
    if(id=="IND"){s.col=mix(s.col,SAND,part);s.h-=.05f*part;}
    else{
        s.col=mix(s.col,PKG,part); s.h+=.15f*pop(t,52.5f,.55f);
        if(id=="PAK")s.h+=.10f*g(t,56.0f,.32f);
        if(id=="BGD")s.h+=.10f*g(t,56.75f,.32f);
        if(id=="BGD"){                        // 1971: the eastern wing turns over and becomes Bangladesh
            float f=S(66.35f,67.55f,t);s.flip=f*tau;
            if(f>.5f)s.col=BDG;
        }
    }
    return s;
}
// camera keys: t, focus x,y (lon/lat), distance, pitch, yaw
struct Key{float t,lon,lat,d,p,y;};
const Key KEYS[]={
 {0,69.8,30.2,7.2,58,-8},{2.6,71.5,28.0,10.5,60,-4},{5.6,77.5,24.5,14.0,63,0},
 {7.6,69.3,28.6,6.2,50,-12},{12.6,69.8,29.4,5.0,46,-18},{13.8,69.8,29.4,5.0,46,-18},
 {17.3,70.5,29.0,9.2,54,-7},{21.6,72.5,27.8,10.5,56,2},{25.8,72.0,28.6,9.5,56,4},
 {29.6,78.5,24.5,13.5,62,0},{35.4,79.0,24.5,13.0,64,4},
 {43.0,74.3,31.5,6.8,50,-6},{48.6,78.8,24.8,14.2,63,0},{52.4,78.8,24.8,13.4,62,0},
 {55.6,77.5,25.2,13.6,60,-3},{59.9,79.5,25.0,14.4,62,2},
 {61.0,74.5,31.0,5.6,48,-10},{62.9,74.5,31.0,5.4,47,-12},{63.6,89.0,23.8,5.8,49,8},{64.6,89.0,23.8,5.8,49,8},
 {65.6,88.6,24.0,7.0,52,10},{69.6,88.6,24.0,6.4,50,12},
 {71.0,69.8,30.2,8.2,56,-6},{73.9,72.5,33.0,6.4,50,-8},{75.4,76.0,35.3,4.6,44,-10},{78.6,75.0,34.5,5.2,46,-12},
 {80.0,69.8,30.4,8.6,57,-4},{83.4,69.8,30.4,9.6,61,3}};
const int NK=sizeof(KEYS)/sizeof(Key);
Key cam(float t){
    int k=0;while(k<NK-2&&t>=KEYS[k+1].t)k++;
    float u=smooth(sat((t-KEYS[k].t)/(KEYS[k+1].t-KEYS[k].t)));
    auto at=[&](int i){return KEYS[clamp(i,0,NK-1)];};
    Key a=at(k-1),b=at(k),c=at(k+1),d=at(k+2);
    auto cr=[&](float A,float B,float C,float D){return spline(A,B,C,D,u);};
    return {t,cr(a.lon,b.lon,c.lon,d.lon),cr(a.lat,b.lat,c.lat,d.lat),cr(a.d,b.d,c.d,d.d),cr(a.p,b.p,c.p,d.p),cr(a.y,b.y,c.y,d.y)};
}
void camera(float t,V&eye,V&focus){
    Key k=cam(t);float p=k.p*pi/180,y=k.y*pi/180;
    // gentle hand-held drift, scaled to distance
    float dr=.012f*k.d;
    focus=geo(k.lon,k.lat,.1f)+V(dr*sn(t*.37f),dr*sn(t*.29f+1),0);
    eye=focus+V(sn(y)*cs(p),-cs(y)*cs(p),sn(p))*k.d;
}
// ---------- props ----------
struct Pin{const char*id;float lon,lat,t0,t1;V col;};
const Pin PINS[]={
 {"mohenjo",68.14,27.33,10.05,17.6,rgb(0xFFC46B)},{"harappa",72.86,30.63,10.9,17.6,rgb(0xFFC46B)},
 {"lahore",74.34,31.55,26.3,29.8,rgb(0xFFC46B)},{"lahore2",74.34,31.55,45.7,49.2,rgb(0xFFE9B0)},
 {"dhaka",90.4,23.8,56.55,60.2,rgb(0xFFE9B0)},{"karachi",67.0,24.86,55.8,60.2,rgb(0xFFE9B0)},
 {"k2",76.51,35.88,74.2,80.0,rgb(0xFFFFFF)},{"islamabad",73.05,33.68,79.6,84,rgb(0xFFE9B0)}};
struct Arc{const char*id;float lo0,la0,lo1,la1,t0,dur,t1,hgt;V col;};
const Arc ARCS[]={
 {"persia",58.5,30.5,68.0,27.5,18.9,1.1,29.8,.9f,rgb(0xFFB45A)},
 {"alexander",66.9,36.7,73.7,32.9,19.9,1.1,29.8,.9f,rgb(0xFFD27A)},
 {"qasim",59.5,23.0,67.4,24.8,22.6,1.3,29.8,.7f,rgb(0x7FE0C0)},
 {"mughal",69.2,34.5,77.2,28.6,26.2,1.2,29.8,.9f,rgb(0xFFC46B)},
 {"km1600",74.3,31.4,90.3,23.9,58.0,1.3,60.1,1.5f,rgb(0xFFFFFF)}};
float slabTop(float lon,float lat,float t){ // height of the subcontinent slab under a point (approx by region test)
    V p=geo(lon,lat);
    for(auto&r:RG){ if(r.id!="PAK"&&r.id!="IND"&&r.id!="BGD")continue;
        if(inPoly(r.ring,p.x,p.y)){St s=state(r.id,t);return s.h;}}
    return .055f;
}
V arcPt(const Arc&a,float u,float t){
    V A=geo(a.lo0,a.la0,slabTop(a.lo0,a.la0,t)+.01f),B=geo(a.lo1,a.la1,slabTop(a.lo1,a.la1,t)+.01f);
    return mix(A,B,u)+V(0,0,a.hgt*4*u*(1-u)*len(B-A)*.35f);
}
// ---------- scene ----------
enum{M_TOP=2,M_WALL=3,M_PIN=4,M_PINHEAD=101,M_RIVER=102,M_ARC=103,M_DOT=104,M_DASH=105};
void addSlab(Stage&s,const Region&r,St st){
    Frame fr; // flip (rotate about the region's own x axis through its centroid)
    V c=r.cen;float lift=st.flip>0?.55f*sn(st.flip*.5f):0;
    auto P=[&](V p,float z){
        V q=p-c;q.z=z;
        if(st.flip>0)q=pitch(q,st.flip); // pitch rotates about x in this stage (y,z plane)
        return V(q.x+c.x,q.y+c.y,q.z+lift);
    };
    int n=r.ring.size();float h=st.h;
    V nz=st.flip>0?unit(pitch(Z,st.flip)):Z;
    // top cap
    int base=s.verts.size();
    for(auto&p:r.ring)s.verts.push_back({P(p,h),nz,st.col,p.x,p.y});
    for(size_t i=0;i<r.tris.size();i+=3)s.tri.push_back({base+r.tris[i],base+r.tris[i+1],base+r.tris[i+2],M_TOP});
    // bottom cap (seen only while flipping): new colour of the eastern wing
    if(st.flip>0){
        int b2=s.verts.size();
        for(auto&p:r.ring)s.verts.push_back({P(p,0),-nz,BDG,p.x,p.y});
        for(size_t i=0;i<r.tris.size();i+=3)s.tri.push_back({b2+r.tris[i],b2+r.tris[i+2],b2+r.tris[i+1],M_TOP});
    }
    // walls: pale paper core
    V wc=mix(CORE,st.col,.18f);
    int wb=s.verts.size();
    for(int i=0;i<=n;i++){
        V p=r.ring[i%n],pn=r.ring[(i+1)%n],pp=r.ring[(i+n-1)%n];
        V tng=unit(pn-pp);V nn=V(tng.y,-tng.x,0); // outward for CCW ring
        if(st.flip>0)nn=pitch(nn,st.flip);
        s.verts.push_back({P(p,0),nn,wc,float(i),0});
        s.verts.push_back({P(p,h),nn,wc,float(i),1});
    }
    for(int i=0;i<n;i++){int a=wb+2*i;s.tri.push_back({a,a+2,a+1,M_WALL});s.tri.push_back({a+1,a+2,a+3,M_WALL});}
}
void tubeLine(Stage&s,const vector<V>&pts,float r,V col,int mat,float prog){
    if(prog<=0||pts.size()<2)return;
    int n=pts.size();int a=max(2,int((n-1)*prog));
    vector<V> sub(pts.begin(),pts.begin()+a);
    if(sub.size()<2)return;
    int m=sub.size()-1;
    s.tube(m,6,mat,col,[&](float u){float f=u*m;int i=min(int(f),m-1);return mix(sub[i],sub[i+1],f-i);},
        [&](float u){return r*S(0,.04f,u)*S(1,.96f,u)+r*.15f;});
}
struct Scene{
    Stage s;float t;V eye,focus,ldir;
    Scene(int w,int h,float t):s(w,h,2,t,'m'),t(t){}
    void build(){
        for(auto&r:RG)addSlab(s,r,state(r.id,t));
        // Indus: draws itself from the mountains to the sea, glows during the Indus Valley beat
        float riv=S(6.9f,9.6f,t)*(1-S(17.2f,17.8f,t));
        if(riv>0){
            float ymax=-1e9,ymin=1e9;for(auto&l:Riv)if(l.id=="Indus")for(auto&p:l.p){ymax=max(ymax,p.y);ymin=min(ymin,p.y);}
            float cut=mix(ymax+.05f,ymin-.05f,riv);
            for(auto&l:Riv){ if(l.id!="Indus"&&l.id!="Chenab"&&l.id!="Sutlej")continue;
                vector<V> pts;
                for(auto&p:l.p){ if(p.y<cut)break; pts.push_back(V(p.x,p.y,slabTop(p.x/(K*CLAT)+LON0,p.y/K+LAT0,t)+.006f));}
                // NE polylines may run either way; draw both orders and keep the one starting north
                if(!l.p.empty()&&l.p.front().y<l.p.back().y){pts.clear();
                    for(int i=l.p.size()-1;i>=0;i--){auto p=l.p[i];if(p.y<cut)break;pts.push_back(V(p.x,p.y,slabTop(p.x/(K*CLAT)+LON0,p.y/K+LAT0,t)+.006f));}}
                tubeLine(s,pts,l.id=="Indus"?.03f:.016f,rgb(0x8FE3FF),M_RIVER,1);
            }
        }
        // 1947 borders draw themselves in red
        float bd=S(52.3f,53.7f,t);
        if(bd>0)for(auto&l:L){
            vector<V> pts;for(auto&p:l.p)pts.push_back(V(p.x,p.y,0));
            float hp=max(state(l.id.substr(0,3),t).h,state("IND",t).h)+.008f;
            for(auto&p:pts)p.z=hp;
            tubeLine(s,pts,.014f,rgb(0xFF4A3D),M_RIVER,bd);
        }
        // pins
        for(auto&p:PINS){
            float a=pop(t,p.t0,.5f)*(1-S(p.t1-.4f,p.t1,t));
            if(a<=.002f)continue;
            float z0=slabTop(p.lon,p.lat,t);V b=geo(p.lon,p.lat,z0);float hh=.36f*a;
            cylinder(s,b,b+V(0,0,hh),.013f,.013f,rgb(0xF5EBDD),M_PIN,8);
            orb(s,b+V(0,0,hh+.035f*a),V(.058f,.058f,.058f)*a,p.col,M_PINHEAD,14);
        }
        // arcs
        for(auto&a:ARCS){
            float pr=S(a.t0,a.t0+a.dur,t),fade=1-S(a.t1-.4f,a.t1,t);
            if(pr<=0||fade<=0)continue;
            int n=48;vector<V> pts;for(int i=0;i<=n;i++)pts.push_back(arcPt(a,i/float(n),t));
            bool dash=string(a.id)=="km1600";
            tubeLine(s,pts,.024f*fade+.003f,a.col,dash?M_DASH:M_ARC,pr);
            V head=arcPt(a,pr,t);
            if(pr<1)orb(s,head,V(.05f,.05f,.05f),a.col,M_PINHEAD,10);
            else orb(s,pts.back(),V(.045f,.045f,.045f)*fade,a.col,M_PINHEAD,10);
        }
        // Mauryan empire: a soft ring spreading from Pataliputra
        float mr=S(21.0f,22.4f,t)*(1-S(25.6f,26.2f,t));
        if(mr>0){V c=geo(85.14f,25.6f,slabTop(85.14f,25.6f,t)+.01f);
            float rr=.15f+1.6f*S(21.0f,23.5f,t);
            s.tube(96,5,M_ARC,rgb(0xFFD27A),[&](float u){return c+V(cs(u*tau)*rr,sn(u*tau)*rr,0);},.012f*mr);
            orb(s,c,V(.05f,.05f,.05f)*mr,rgb(0xFFD27A),M_PINHEAD,10);}
        // 1947 migration: travellers cross the new borders both ways
        float mg=S(60.0f,60.6f,t)*(1-S(64.4f,65.0f,t));
        if(mg>0)for(auto&l:L){
            int n=l.id=="PAKIND"?46:30;
            for(int i=0;i<n;i++){
                const V&b=l.p[int(noise(i,7,l.id.size())*(l.p.size()-1))];
                V nb=l.p[min<int>(l.p.size()-1,int(noise(i,7,l.id.size())*(l.p.size()-1))+1)];
                V tng=unit(nb-b+V(1e-5f,0,0)),nrm=V(-tng.y,tng.x,0);
                float dirn=i%2?1:-1,ph=frac(t*.38f+noise(i,3,l.id.size()));
                float side=(ph*2-1)*dirn*.20f;
                V p=b+nrm*side+tng*(randpm(i,9)*.05f);
                float hz=max(state("PAK",t).h,state("IND",t).h);
                float a=mg*S(0,.12f,ph)*S(1,.88f,ph);
                p.z=hz+.02f+.012f*abs(sn(t*14+i));
                if(a>.01f)orb(s,p,V(.026f,.026f,.026f)*a,i%2?rgb(0xFFE7B8):rgb(0xFFFFFF),M_DOT,8);
            }
        }
    }
    V shade(const Surface&sf,int x,int y){
        float vis=s.visibility(sf.p,.010f);
        V n=sf.n;float key=max(0.f,dot(n,ldir));
        if(sf.mat==1){ // sea: dyed navy paper, printed graticule, soft vignette from the camera focus
            V c=SEA*(.88f+.12f*fb(sf.p.x*3.1f,sf.p.y*3.1f));
            float lon=sf.p.x/(K*CLAT)+LON0,lat=sf.p.y/K+LAT0;
            float dl=min(abs(frac(lon/5)-.0f),abs(frac(lon/5)-1.f))*5*K*CLAT,da=min(abs(frac(lat/5)),abs(frac(lat/5)-1.f))*5*K;
            float line=max(1-S(.004f,.012f,dl),1-S(.004f,.012f,da));
            c=mix(c,rgb(0x30476A),line*.55f);
            float d=len(V(sf.p.x-focus.x,sf.p.y-focus.y,0));
            c*= (.62f+.38f*vis)*(1-.35f*S(2,9,d));
            return c;
        }
        if(sf.mat>=100){ // light: rivers, arcs, pin heads, travellers
            V c=sf.c;
            if(sf.mat==M_DASH){float d=frac(sf.u*6.5f);c*= d<.55f?1.15f:.18f;}
            return c*1.25f+V(30,30,30);
        }
        float amb=.36f+.12f*n.z;
        V base=sf.c;
        if(sf.mat==M_TOP){
            float gr=.6f*fb(sf.u*38,sf.v*38)+.4f*fb(sf.u*9,sf.v*9);
            base=base*(.95f+.07f*gr);
            // Kashmir: hatched as disputed territory
            float dm=disputed(sf.u,sf.v)*S(60.6f,61.6f,t);
            if(dm>0){float st=frac((sf.u+sf.v)*13.f);float band=S(.40f,.46f,st)*S(.80f,.74f,st);
                base=mix(base,rgb(0xF4EFE6),dm*band*.75f);base=mix(base,base*.82f,dm*(1-band)*.4f);}
        }
        V c=base*(amb+.66f*key*vis);
        if(sf.mat==M_WALL){c=base*(.58f+.55f*key*vis+.18f*sf.v);}
        // a thin lit rim on the cut edge
        return c;
    }
    void render(){
        camera(t,eye,focus);
        s.cam=View(s.W,s.H,eye,focus,1.55f,Z);
        ldir=unit(V(-.62f,-.38f,.55f));
        float ext=len(eye-focus)*1.25f+2;
        s.shadows(2600,focus+ldir*40,focus,40/ext);
        s.def=SEA;
        s.develop([&](Surface sf,int x,int y){return shade(sf,x,y);});
        bloom(s,.6f,205,22);
        // grade: lift blacks slightly toward navy, gentle vignette
        for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){
            V&c=s.color[j*s.w+i];float dx=(i-s.w*.5f)/s.w,dy=(j-s.h*.5f)/s.h;
            float v=1-.55f*(dx*dx+dy*dy);c=c*v+V(4,6,10);
        }
    }
};
int main(int argc,char**argv){
#ifdef _WIN32
    _setmode(_fileno(stdout),_O_BINARY);
#endif
    if(argc<2)return 64;
    load();buildMask();
    string c=argv[1];
    if(c=="frames"){
        int first=atoi(argv[2]),count=atoi(argv[3]),w=atoi(argv[4]),h=atoi(argv[5]);
        for(int f=first;f<first+count;f++){Scene sc(w,h,f/60.f);sc.build();sc.render();sc.s.emit();}
        return 0;
    }
    if(c=="anchors"){ // label anchors every 2nd frame, in output pixels
        int w=atoi(argv[2]),h=atoi(argv[3]),N=atoi(argv[4]);
        struct A{const char*id;float lon,lat;};
        const A AN[]={{"PAK",69.3,29.6},{"IND",78.5,22.5},{"BGD",90.2,23.9},{"AFG",66,33.8},{"IRN",59.5,30.5},{"CHN",84,33.5},
            {"indus",70.2,28.2},{"mohenjo",68.14,27.33},{"harappa",72.86,30.63},{"lahore",74.34,31.55},{"delhi",77.2,28.6},
            {"kabul",69.2,34.5},{"patali",85.14,25.6},{"dhaka",90.4,23.8},{"karachi",67.0,24.86},{"k2",76.51,35.88},
            {"kashmir",75.6,34.6},{"punjab",74.6,31.0},{"bengal",88.7,23.6},{"west",68.8,28.8},{"east",90.3,24.2},
            {"persia",59.2,30.2},{"alexander",68.0,36.0},{"qasim",62.5,23.2},{"islamabad",73.05,33.68},{"arabian",64.5,19.0},{"bay",89.0,17.5}};
        printf("{\n");
        for(int f=0;f<N;f+=2){
            float t=f/60.f;V eye,focus;camera(t,eye,focus);View v(w,h,eye,focus,1.55f,Z);
            printf("\"%d\":[",f);bool first=true;
            for(auto&a:AN){float z=slabTop(a.lon,a.lat,t)+.02f;V p=v.screen(geo(a.lon,a.lat,z));
                printf("%s%.1f,%.1f",first?"":",",p.x,p.y);first=false;}
            V m=arcPt(ARCS[4],.5f,t);V p=v.screen(m);printf(",%.1f,%.1f",p.x,p.y);
            printf("]%s\n",f+2<N?",":"");
        }
        printf("}\n");return 0;
    }
    return 64;
}
