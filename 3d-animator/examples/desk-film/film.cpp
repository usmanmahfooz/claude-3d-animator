// film.cpp - the 3D film that plays on the laptop screen.
// Usage: film frames <first> <count> <w> <h>   -> raw RGB24 frames on stdout
// Z is up. The desk top is the analytic ground plane z = 0.
#include "../../engine/stage.hpp"
#include <string>
#include <fstream>
#include <sstream>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif
using namespace art;
using std::string;

// ───────── assets ─────────
struct Tex{int w=0,h=0;vector<float> d;
  float at(float u,float v)const{ if(!w)return 0; float x=clamp(u,0.f,1.f)*(w-1),y=clamp(v,0.f,1.f)*(h-1);
    int i=min(int(x),w-2),j=min(int(y),h-2);float fx=x-i,fy=y-j;
    return mix(mix(d[j*w+i],d[j*w+i+1],fx),mix(d[(j+1)*w+i],d[(j+1)*w+i+1],fx),fy);} };
Tex pgm(const char* f){ Tex t; std::ifstream in(f,std::ios::binary); string m; int mx; in>>m>>t.w>>t.h>>mx; in.get();
  vector<unsigned char> b(t.w*t.h); in.read((char*)b.data(),b.size()); t.d.resize(b.size()); for(size_t i=0;i<b.size();i++)t.d[i]=b[i]/255.f; return t; }
Tex ATLAS, HCODE, HCTA;
vector<string> SRC;   // this program's own source, shown on the code panel

// glyph coverage for character c at cell-local (fx,fy) in [0,1]
float glyph(char c,float fx,float fy){ if(c<33||c>126)return 0; int i=c-32; return ATLAS.at((i+.08f+fx*.84f)/95.f,fy); }
// text block: rows of strings over a surface uv in [0,1]^2
float textAt(const vector<string>& L,float u,float v,int cols,int rows,float* row=nullptr){
  if(u<0||v<0||u>=1||v>=1)return 0; int cx=int(u*cols),cy=int(v*rows); if(row)*row=cy;
  if(cy>=(int)L.size()||cx>=(int)L[cy].size())return 0; return glyph(L[cy][cx],u*cols-cx,v*rows-cy); }

// ───────── timeline (seconds) ─────────
float T; int SHOT; float SH0,SH1,SHT;    // current shot, its span and local 0..1
const float CUT[]={0,1.35f,2.55f,4.40f,4.75f,6.30f,7.05f,9.65f,10.75f,11.60f,12.55f,13.60f,14.35f,15.65f,16.45f,99};
enum{S_DESK,S_NOT,S_CODE,S_OFF,S_FLATCRT,S_FLATDESK,S_SKILL,S_CAM,S_LIGHT,S_MOTION,S_SOUND,S_LOC,S_PANEL,S_TERM,S_CTA};
bool flatLook(){return SHOT==S_FLATCRT||SHOT==S_FLATDESK;}
float wireAmt(){ // quick flashes to the white technical drawing
  auto f=[&](float a,float b){return window(a,a+.04f,b-.06f,b,T);};
  return max(max(f(10.30f,10.56f),f(12.10f,12.36f)),max(f(14.20f,14.34f),f(19.55f,19.84f)));
}
// typed text helper: show first n chars, n grows from time a at cps chars/sec
string typed(const string& s,float a,float cps){ int n=int(pos(T-a)*cps); return s.substr(0,min<int>(n,s.size())); }

// ───────── lights ─────────
V L=unit(V(-.78f,-.22f,.58f));           // toward the sun (window on the left wall)
V U=unit(cross(L,Y));
float lightOn=1;                         // sweep for the "with my skill" shot
float blinds(V p){ float s=dot(p,U)/.085f; float f=frac(s); return S(.0f,.16f,f)*S(.60f,.44f,f); }
float windowMask(V p){ float t=(-1.15f-p.x)/L.x; V q=p+L*t;
  float m=S(-.75f,-.35f,q.y)*S(1.25f,.85f,q.y)*S(.30f,.55f,q.z)*S(1.45f,1.15f,q.z);
  return m*S(.12f,-.12f,q.y-(lightOn*3.4f-1.3f)); }

// ───────── scene contents for this frame ─────────
vector<string> TERM, PAPER, PANEL; int PANELHI=-1; float PANELSCROLL=0;
string LIGHTTEXT;
V MUG(-.05f,.30f,0), CRT(.36f,.46f,0), PAPERP(-.30f,.02f,0), POT(-.30f,.62f,0);
const float PAPA=.28f; // paper rotation

void buildText(){
  PAPER={"# 3d-animator","you are the whole crew.","","## camera","- one lens. one eased move.","- 180 deg shutter, soft blur","- end on a slow push.","","## light","- one warm key. no fill.","- blinds cut it to stripes.","","## motion","- ease(.2,.8,.2,1) on cuts","","## sound","- the score is code too."};
  TERM.clear();
  const string hdr="3d-animator     src/shot.cpp";
  if(SHOT<=S_OFF){ TERM={hdr,"",typed("cam = shotAt(t)",1.45f,22),typed("cam.roll = rollAt(t)",2.15f,24),typed("renderAt(t, 60)",2.95f,24),typed("// same t, same frame",3.55f,28)}; }
  else if(flatLook()){ TERM={"CLAUDE - NO SKILL","",typed("> turn my desk",4.85f,20),typed("  into a 3D film",5.55f,20)}; }
  else if(SHOT==S_LOC){ TERM={hdr,"",typed("> film my desk, golden hour",13.62f,40),typed("shot.push(0.8, 0.64)",13.9f,40),typed("sun.blinds(32)",14.05f,40),typed("score.key(\"D\")",14.18f,40)}; }
  else if(SHOT>=S_TERM){ TERM={hdr,"",typed("> turn my desk into a 3D film",15.68f,46),typed("cam = shotAt(t)",16.0f,40),typed("sun = blinds(t)",16.15f,40),typed("renderAt(t, 60)",16.3f,40)}; }
  else TERM={hdr,"","> turn my desk into a 3D film","cam = shotAt(t)","sun = blinds(t)","renderAt(t, 60)"};
  // blinking cursor on the last non-empty line
  if(fmodf(T,.9f)<.55f && TERM.size()>2){ auto& l=TERM.back(); l+="\x7f"; }
  LIGHTTEXT="sun.through(\"blinds\")";
  if(SHOT==S_PANEL){ PANELSCROLL=SHT*60; int first=int(PANELSCROLL); PANEL.clear();
    for(int i=0;i<36;i++){ int k=(first+i)%SRC.size(); char b[16]; snprintf(b,16,"%4d  ",k+1); PANEL.push_back(string(b)+SRC[k]); }
    PANELHI=7; }
}

// heightfield text (standing letters, extruded toward -y of the frame)
void heightText(Stage&s,const Tex& m,Frame f,float W,float depth,V col,int mat,int nx){
  int ny=int(nx*float(m.h)/m.w); float Hh=W*m.h/m.w;
  int base=s.verts.size(); vector<float> hh((nx+1)*(ny+1));
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++)hh[j*(nx+1)+i]=depth*S(.3f,.62f,m.at(float(i)/nx,float(j)/ny));
  auto P=[&](int i,int j){return V((float(i)/nx-.5f)*W,-hh[j*(nx+1)+i],(1-float(j)/ny)*Hh);};
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
    V dx=P(min(i+1,nx),j)-P(max(i-1,0),j),dz=P(i,max(j-1,0))-P(i,min(j+1,ny));
    V n=unit(cross(dz,dx)); s.verts.push_back({s.F(f(P(i,j))),unit(s.F.dir(f.dir(n))),col,float(i)/nx,float(j)/ny}); }
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
    int k=j*(nx+1)+i; float mx=max(max(hh[k],hh[k+1]),max(hh[k+nx+1],hh[k+nx+2])); if(mx<1e-5f)continue;
    int l=base+k; s.tri.push_back({l,l+1,l+nx+1,mat}); s.tri.push_back({l+1,l+nx+2,l+nx+1,mat}); }
}
// flat quad with uv in [0,1]
void quad(Stage&s,V o,V ux,V uy,V col,int mat,int n=1){ s.grid(n,n,mat,[&](float u,float v){return Point(o+ux*u+uy*v,col,u,v);}); }

void scene(Stage&s){
  V wall=rgb(0x000000);
  // room
  // walls as fine grids: the rasteriser drops triangles that reach behind the camera, so keep them small
  s.grid(48,20,2,[&](float u,float v){return Point(V(-1.16f+4.2f*u,1.0f,2.4f*v),wall,u,v);});
  s.grid(30,20,2,[&](float u,float v){return Point(V(1.7f,-3.f+4.0f*u,2.4f*v),wall,u,v);});
  s.grid(48,20,102,[&](float u,float v){return Point(V(-1.16f,-3.f+4.0f*u,2.4f*v),wall,u,v);});   // left wall: light is procedural
  quad(s,V(-1.152f,-.45f,1.60f),V(0,1.25f,0),V(0,0,-1.42f),wall,120,6);  // bright window behind the blinds
  // blinds in the left-wall window (visible in the light shot)
  for(int i=0;i<25;i++){ float z=.22f+i*.054f; for(int k=0;k<4;k++) box(s,V(-1.13f,-.45f+.156f*(2*k+1),z),V(.012f,.156f,.006f),wall,115); }
  // CRT: base unit, monitor, screen, keyboard
  { Frame f=pose(CRT,0,0,-.32f); Local l(s,f);
    box(s,V(0,0,.055f),V(.23f,.21f,.055f),wall,3);
    box(s,V(-.16f,-.212f,.06f),V(.05f,.002f,.006f),wall,4);           // floppy slot
    box(s,V(0,.01f,.11f+.17f),V(.19f,.17f,.17f),wall,3);
    box(s,V(0,-.161f,.28f),V(.165f,.006f,.135f),wall,4);                // bezel
    s.grid(10,8,5,[&](float u,float v){ float b=.006f*(1-sq(2*u-1))*(1-sq(2*v-1));
      return Point(V(-.135f+.27f*u,-.168f-b,.385f-.2f*v),wall,u,v);});   // bulged glass
    // keyboard
    box(s,V(-.02f,-.36f,.016f),V(.24f,.075f,.016f),wall,3);
    for(int r=0;r<4;r++)for(int c=0;c<14;c++) box(s,V(-.235f+c*.0335f+r*.006f,-.405f+r*.03f,.036f),V(.0135f,.012f,.006f),wall,6);
  }
  // paper with notes
  { Frame f=pose(PAPERP,0,0,PAPA); Local l(s,f); quad(s,V(-.105f,.148f,.0015f),V(.21f,0,0),V(0,-.297f,0),wall,7,2); }
  // mug + coffee + handle
  { Local l(s,pose(MUG));
    lathe(s,V(),.105f,[](float v){return .045f*(1-.04f*v);},wall,8,28,6);
    lathe(s,V(0,0,.004f),.098f,[](float v){return .040f;},wall,8,28,4);
    s.grid(16,2,9,[&](float u,float v){return Point(V(.040f*v*cs(tau*u),.040f*v*sn(tau*u),.088f),wall,u,v);},true);
    cord(s,[&](float u){float a=-1.3f+2.6f*u;return V(.045f+.03f*cs(a),0,.055f+.03f*sn(a));},.007f,.007f,wall,8,14,7);
  }
  // plant: pot + spiky leaves
  { Local l(s,pose(POT));
    lathe(s,V(),.11f,[](float v){return .055f+.012f*v;},wall,10,22,4);
    s.grid(14,2,19,[&](float u,float v){return Point(V(.064f*v*cs(tau*u),.064f*v*sn(tau*u),.10f),wall,u,v);},true);
    R r{77};
    for(int k=0;k<11;k++){ float a=tau*k/11+r(-.3f,.3f),tilt=r(.15f,.5f),hgt=r(.28f,.48f),w=r(.010f,.016f);
      V d(cs(a),sn(a),0); V side(-sn(a),cs(a),0);
      s.grid(1,10,11,[&](float u,float v){ V c=d*(sn(v*1.2f)*tilt*hgt*.8f)+V(0,0,.09f+v*hgt); float ww=w*(1-v)*(1-v*.2f);
        return Point(c+side*((u-.5f)*2*ww)+d*(.004f*sn(u*pi)),wall,u,v);}); }
  }
  // shot-specific props
  if(SHOT==S_CAM){ Frame f=pose(V(-.05f,-.10f,.11f),0,0,.35f); Local l(s,f);
    box(s,V(0,.16f,0),V(.085f,.10f,.09f),wall,12);
    Local r(s,pose(V(0,.07f,0),0,pi,0)); // lathe axis Y -> toward camera (-y)
    lathe(s,V(),.15f,[](float v){ float r=.05f; if(v>.25f&&v<.55f)r=.058f+.003f*(fmodf(v*120,1)<.5f); if(v>.62f&&v<.8f)r=.061f; if(v>.8f)r=.066f; return r;},wall,13,48,40);
    s.grid(24,4,14,[&](float u,float v){return Point(V(.060f*v*cs(tau*u),.142f-.02f*(1-v*v),.060f*v*sn(tau*u)),wall,u,v);},true);
  }
  if(SHOT==S_SOUND){ for(int i=0;i<64;i++){ float x=-.55f+i*.024f; float a=.5f+.5f*sn(i*.37f+T*9)*sn(i*.11f-T*3.1f);
      float h=.01f+.20f*a*a*S(0,.5f,SHT*1.6f-i*.008f); box(s,V(x,-.12f,h*.5f),V(.005f,.005f,h*.5f),wall,16); } }
  if(SHOT==S_MOTION){ // the camera path, drawn as a glowing arc
    float grow=S(0,.7f,SHT);
    cord(s,[&](float u){u*=grow; return V(-.55f+u*.95f,-.25f+u*.4f,.08f+.42f*sn(u*pi*.9f));},.0028f,.0028f,wall,101,90,6); }
  if(SHOT==S_CODE) heightText(s,HCODE,pose(V(-.32f,-.06f,0),0,0,.25f),.36f,.035f*S(0,.35f,SHT),wall,17,300);
  if(SHOT==S_CTA){ float up=S(0,.5f,(T-16.45f)); Frame f=pose(V(-.02f,-.58f,0)); heightText(s,HCTA,f,.62f,.04f*up,wall,17,680); }
  if(SHOT==S_PANEL){ Frame f=pose(V(.05f,.2f,.25f),0,-.12f,-.45f); Local l(s,f);
    quad(s,V(-.5f,0,.34f),V(1,0,0),V(0,0,-.68f),wall,118,1); }
}

// ───────── shading ─────────
struct Shade{V c; V n; float d; int m;};
Stage* ST;
V woodTone(V p){ float g=fb(p.x*3.2f,p.y*42)*.5f+.5f; float r=.5f+.5f*sn(p.y*160+fb(p.x*2,p.y*8)*6);
  return mix(V(.17f,.085f,.045f),V(.30f,.16f,.08f),g*.6f+r*.25f); }
V albedo(const Surface& s){
  switch(s.mat){
    case 1: return woodTone(s.p);
    case 2: case 102: return V(.30f,.22f,.16f)*(.92f+.08f*fb(s.p.x*9,s.p.z*9));
    case 3: return V(.60f,.50f,.36f);
    case 4: case 5: return V(.06f,.055f,.05f);
    case 6: return V(.54f,.46f,.34f);
    case 7: return V(.82f,.74f,.60f);
    case 8: return V(.78f,.74f,.68f);
    case 9: return V(.05f,.025f,.012f);
    case 10: return V(.42f,.20f,.10f);
    case 19: return V(.08f,.05f,.03f);
    case 11: return V(.10f,.22f,.07f)*(.8f+.4f*s.v);
    case 12: return V(.05f,.05f,.055f);
    case 13: return V(.035f,.035f,.04f)*(1+.6f*(fmodf(s.u*900,1)<.5f));
    case 14: return V(.01f,.012f,.02f);
    case 115: return V(.62f,.56f,.48f);
    case 16: return V(.75f,.68f,.58f);
    case 17: return V(.92f,.74f,.52f);
    default: return V(.5f,.5f,.5f);
  }
}
V flatAlbedo(const Surface& s){
  switch(s.mat){
    case 1: return V(.52f,.34f,.18f);
    case 2: case 102: return V(.60f,.60f,.62f);
    case 3: case 6: return V(.80f,.76f,.64f);
    case 4: return V(.6f,.58f,.52f);
    case 7: return V(.96f,.96f,.95f);
    case 8: return V(.97f,.97f,.97f);
    case 9: return V(.08f,.05f,.03f);
    case 10: return V(.55f,.30f,.15f);
    case 19: return V(.2f,.13f,.08f);
    case 11: return V(.18f,.55f,.12f);
    default: return V(.7f,.7f,.7f);
  }
}
V screenEmit(const Surface& s){ // CRT terminal: header bar, glowing text, scanlines
  float u=s.u,v=s.v; V bg(.012f,.016f,.013f);
  float vig=S(0,.08f,u)*S(1,.92f,u)*S(0,.08f,v)*S(1,.92f,v);
  float row=-1; float t=textAt(TERM,(u-.06f)/.9f,(v-.05f)/.9f,30,11,&row);
  V ink(1.6f,1.62f,1.5f);
  V c=bg+ink*t;
  if(row==0&&u>.05f&&u<.95f){ c=V(.62f,.62f,.58f)*(1-t*.85f); }      // header bar, dark text
  if(row==0&&u>.88f&&u<.93f&&v>.08f&&v<.11f) c=V(.9f,.25f,.15f);
  float cur=0; // cursor block is char 127 -> draw as block
  { int cx=int((u-.06f)/.9f*30),cy=int((v-.05f)/.9f*11); if(cy>=0&&cy<(int)TERM.size()&&cx>=0&&cx<(int)TERM[cy].size()&&TERM[cy][cx]=='\x7f')cur=1; }
  c+=ink*cur*.8f;
  c*=.85f+.15f*sn(v*700); c=c*vig+V(.02f,.025f,.02f)*vig;
  if(SHOT==S_OFF){ float k=S(4.40f,4.62f,T); float band=g(v,.5f,.5f*(1-k)+.004f); c=c*(1-k)+V(1.4f,1.4f,1.3f)*band*(1-S(4.6f,4.72f,T)); }
  return c;
}
V panelEmit(const Surface& s){
  float row=-1; float t=textAt(PANEL,(s.u-.02f)/.96f,s.v,74,36,&row);
  V c=V(.01f,.01f,.012f)+V(.85f,.85f,.82f)*t;
  if(row==PANELHI){ c=V(.75f,.16f,.10f)+V(1,1,1)*t; }
  float edge=max(g(s.u,0,.004f),max(g(s.u,1,.004f),max(g(s.v,0,.006f),g(s.v,1,.006f))));
  return c+V(.4f,.4f,.4f)*edge;
}
Shade shade(const Surface& s){
  Shade o; o.n=s.n; o.m=s.mat; o.d=len(s.p-ST->cam.f.p);
  if(s.mat==1 && o.d>8){ o.c=V(); return o; }
  if(getenv("DBG")){ uint32_t h=mix32(s.mat*977+1); o.c=V((h&255)/255.f,((h>>8)&255)/255.f,((h>>16)&255)/255.f); return o; }
  if(flatLook()){
    V a=flatAlbedo(s); float ndl=max(0.f,dot(s.n,unit(V(.3f,-.5f,.8f))));
    o.c=a*(.58f+.42f*ndl); if(s.mat==5)o.c=screenEmit(s)*.75f+V(.05f,.05f,.05f); return o; }
  V a=albedo(s);
  float vis=ST->visibility(s.p+s.n*.002f);
  float st=blinds(s.p)*windowMask(s.p);
  if(SHOT==S_LIGHT && (s.mat==2)){ // the code line written in light on the wall
    V q=s.p; float u=(q.x+1.13f)/.50f, v=(.86f-q.z)/.075f; float cu=cs(-.32f),su=sn(-.32f);
    float uu=.5f+(u-.5f)*cu-(v-.5f)*su*.17f, vv=.5f+(v-.5f)*cu+(u-.5f)*su*5.9f;
    st=max(st*.35f, textAt({LIGHTTEXT},uu,vv,21,1)*S(0,.4f,SHT)*1.2f); vis=1; }
  float ndl=max(0.f,dot(s.n,L));
  V sun=V(1.0f,.70f,.42f)*2.5f;
  V amb=V(.06f,.045f,.035f)*(.55f+.45f*max(0.f,s.n.z)); if(s.mat==2)amb*=1.6f; if(s.mat==17)amb*=2.6f;
  if(SHOT>=S_CAM) amb*=1.15f;
  V hv=unit(L+s.view); float shin=s.mat==1?40:(s.mat==14?400:(s.mat==12||s.mat==13?120:60));
  float ks=s.mat==14?2.5f:(s.mat==1?.12f:(s.mat==8?.5f:(s.mat==12||s.mat==13?.6f:.15f)));
  float spec=powf(max(0.f,dot(s.n,hv)),shin)*ks*(shin+8)/50;
  o.c=a*(amb+sun*ndl*vis*st)+sun*spec*vis*st;
  if(s.mat==5) o.c=o.c*.3f+screenEmit(s);
  if(s.mat==17){ V K=unit(V(-.45f,-.75f,.55f)); o.c+=a*V(1.f,.74f,.48f)*1.5f*max(0.f,dot(s.n,K))*(.3f+.7f*blinds(s.p+V(0,.3f,0))); }
  if(s.mat==7){ float tx=textAt(PAPER,(s.u-.08f)/.86f,(s.v-.06f)/.9f,30,22); o.c=mix(o.c,o.c*.12f,tx); }
  if(s.mat==118) o.c=panelEmit(s);
  if(s.mat==101) o.c=V(2.2f,2.1f,1.9f);
  if(s.mat==120) o.c=V(1.1f,.8f,.5f)*(.6f+.4f*s.v);
  if(s.mat==12||s.mat==13){ float rim=powf(1-max(0.f,dot(s.n,s.view)),3); o.c+=V(.5f,.38f,.26f)*rim*.6f + a*V(.6f,.45f,.3f)*max(0.f,dot(s.n,unit(V(.6f,-.7f,.4f)))); }
  if(s.mat==14){ float gl=g(s.u-.25f,0,.06f)*g(s.v-.6f,0,.25f); o.c+=V(3.5f,2.6f,1.6f)*gl*S(9.7f,10.0f,T); }
  if(s.mat==115) o.c=a*(amb*1.5f+sun*.22f*(.3f+.7f*max(0.f,s.n.z)));
  return o;
}

// ───────── camera per shot ─────────
struct Cam{V e,f;float lens;};
Cam camFor(){
  float k=smooth(SHT);
  auto C=[&](V e0,V f0,V e1,V f1,float l0,float l1,float ease=1){float q=mix(SHT,k,ease);return Cam{mix(e0,e1,q),mix(f0,f1,q),mix(l0,l1,q)};};
  switch(SHOT){
    case S_DESK:    return C(V(.55f,-.95f,.82f),V(-.10f,.12f,.03f),V(.42f,-.78f,.70f),V(-.14f,.14f,.03f),1.25f,1.32f);
    case S_NOT:     return C(V(-.30f,-.62f,.38f),V(.30f,.38f,.27f),V(-.22f,-.55f,.36f),V(.32f,.40f,.27f),1.5f,1.58f);
    case S_CODE:  { float p=S(.35f,1,SHT); return Cam{mix(V(-.42f,-.60f,.30f),V(.17f,-.06f,.30f),p),mix(V(.16f,.36f,.25f),V(.38f,.46f,.27f),p),mix(1.45f,1.85f,p)}; }
    case S_OFF:     return Cam{V(.17f,-.06f,.30f),V(.38f,.46f,.27f),1.9f};
    case S_FLATCRT: return C(V(.02f,-.70f,.36f),V(.20f,.40f,.24f),V(.06f,-.62f,.35f),V(.22f,.40f,.24f),1.30f,1.36f);
    case S_FLATDESK:return C(V(.25f,-.80f,.95f),V(-.12f,.05f,0),V(.20f,-.72f,.90f),V(-.12f,.08f,0),1.25f,1.3f);
    case S_SKILL: { float p=S(.55f,1,SHT); return Cam{mix(mix(V(.55f,-.95f,.82f),V(.45f,-.82f,.72f),SHT),V(-.22f,-.16f,.26f),p),mix(V(-.10f,.12f,.03f),PAPERP+V(.01f,.03f,0),p),mix(1.25f,1.6f,p)}; }
    case S_CAM:     return C(V(.26f,-.52f,.20f),V(-.04f,-.12f,.11f),V(.20f,-.44f,.17f),V(-.05f,-.13f,.11f),1.45f,1.65f);
    case S_LIGHT:   return C(V(-.40f,-.22f,.56f),V(-1.15f,.70f,.70f),V(-.34f,-.16f,.56f),V(-1.15f,.78f,.71f),1.05f,1.1f);
    case S_MOTION:  return C(V(-.78f,-.85f,.55f),V(.15f,.30f,.18f),V(-.60f,-.95f,.50f),V(.20f,.32f,.18f),1.25f,1.3f);
    case S_SOUND:   return C(V(-.85f,-.42f,.09f),V(.20f,.10f,.10f),V(-.75f,-.45f,.10f),V(.25f,.10f,.10f),1.05f,1.1f);
    case S_LOC:     return C(V(-.05f,-.55f,.33f),V(.34f,.42f,.27f),V(.0f,-.48f,.32f),V(.35f,.44f,.27f),1.4f,1.5f);
    case S_PANEL:   return C(V(-.10f,-.82f,.38f),V(.10f,.15f,.25f),V(.12f,-.75f,.36f),V(.15f,.18f,.24f),1.2f,1.3f);
    case S_TERM:    return C(V(.05f,-.30f,.31f),V(.40f,.47f,.27f),V(.09f,-.22f,.31f),V(.40f,.47f,.27f),1.5f,1.6f);
    default:      { float p=S(16.45f,18.6f,T); return Cam{mix(V(.12f,-1.55f,.44f),V(.0f,-1.38f,.34f),p),mix(V(-.02f,-.55f,.15f),V(-.02f,-.55f,.15f),p),1.55f}; }
  }
}

// ───────── frame ─────────
void frame(int fi,int w,int h,vector<uint8_t>& out){
  T=fi/60.f; SHOT=0; while(T>=CUT[SHOT+1])SHOT++; SH0=CUT[SHOT];SH1=min(CUT[SHOT+1],21.6f); SHT=sat((T-SH0)/(SH1-SH0));
  lightOn = SHOT==S_SKILL? S(.0f,.22f,SHT) : 1;
  buildText();
  const int ss=2; Stage s(w,h,ss,T,'c'); ST=&s;
  Cam c=camFor(); V jit(n2(T*.7f,3.1f),n2(T*.6f,7.7f),n2(T*.5f,1.3f)); c.e+=jit*.004f;
  s.cam=View(s.W,s.H,c.e,c.f,c.lens,Z);
  scene(s);
  V center(.05f,.25f,.15f); s.shadows(2048,center+L*5.5f,center,2.2f);
  s.raster<true>(); s.raster<false>();
  int W=s.W,H=s.H; float wa=wireAmt(); bool flat=flatLook();
  vector<V> col(W*H); vector<V> nrm(W*H); vector<float> dep(W*H); vector<int> mt(W*H);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){ auto& d=s.hits[y*W+x]; Surface sf;
    if(d.t>=0) sf=s.surface(d);
    else{ V ray=s.cam.f.x*(x+.5f-s.cam.w2)+s.cam.f.y*(s.cam.h2-y-.5f)-s.cam.f.z*s.cam.lens;
      if(ray.z>=0){col[y*W+x]=V();nrm[y*W+x]=Z;dep[y*W+x]=99;mt[y*W+x]=0;continue;}
      V at=s.cam.f.p-ray*(s.cam.f.p.z/ray.z); sf=Surface{at,Z,{},-unit(ray),at.x,at.y,1}; }
    Shade o=shade(sf); col[y*W+x]=o.c; nrm[y*W+x]=o.n; dep[y*W+x]=o.d; mt[y*W+x]=o.m; }
  // downsample
  vector<V> img(w*h); vector<float> pd(w*h,99);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){ int l=(y/ss)*w+x/ss; img[l]+=col[y*W+x]*(1.f/(ss*ss)); pd[l]=min(pd[l],dep[y*W+x]); }
  if(!flat){
    // steam over the mug
    V eye=s.cam.f.p;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
      V dir=unit(s.cam.f.x*((x+.5f)*ss-s.cam.w2)+s.cam.f.y*(s.cam.h2-(y+.5f)*ss)-s.cam.f.z*s.cam.lens);
      // closest approach to the vertical axis through the mug
      V a=MUG+V(0,0,.10f); V w0=eye-a; float b=dot(dir,Z),dd=dot(dir,w0),e=dot(Z,w0); float den=1-b*b; if(den<1e-4f)continue;
      float tr=(b*e-dd)/den, ta=(e-b*dd)/den; if(ta<0||ta>.30f||tr<0||tr>pd[y*w+x])continue;
      V pr=eye+dir*tr; V ax=a+Z*ta+V(.012f*sn(ta*22-T*1.7f),.008f*sn(ta*17+T*1.3f),0);
      float dist=len(pr-ax); float wd=.008f+.03f*ta;
      float dens=expf(-sq(dist/wd))*S(0,.04f,ta)*S(.30f,.12f,ta)*(.45f+.55f*fb(ta*14-T*1.2f,dist*60+T*.3f));
      img[y*w+x]+=V(.55f,.45f,.36f)*dens*.22f; }
    // bloom
    vector<V> br(img); for(auto& c:br){ float l=lum(c); c*=S(.9f,2.2f,l); }
    auto b1=s.blur(br,max(1,w/90),2), b2=s.blur(br,max(1,w/28),2);
    for(int i=0;i<w*h;i++) img[i]+=b1[i]*.35f+b2[i]*.25f;
  }
  // wireframe drawing
  if(wa>0){
    vector<float> ink(w*h,0);
    for(int y=1;y<H-1;y++)for(int x=1;x<W-1;x++){ int i=y*W+x; float e=0;
      for(int k:{i+1,i+W}){ if(mt[k]!=mt[i])e=1; if(dot(nrm[k],nrm[i])<.86f)e=1; if(abs(dep[k]-dep[i])>.02f*dep[i])e=1; }
      ink[(y/ss)*w+x/ss]+=e*(1.f/(ss*ss)); }
    for(int i=0;i<w*h;i++){ float k=min(1.f,ink[i]*1.6f); V paper(.93f,.93f,.91f); V wire=paper*(1-k)+V(.08f,.08f,.08f)*k;
      V lin=V(powf(wire.x,2.2f),powf(wire.y,2.2f),powf(wire.z,2.2f));
      img[i]=mix(img[i],lin*1.0f,wa); }
  }
  // whip blur at the end of the code-panel shot
  float whip=SHOT==S_PANEL?S(.78f,1,SHT):0;
  if(SHOT==S_PANEL && SHT>.0f){ /* slight panel motion blur */ }
  if(whip>0){ int r=int(whip*w*.06f)+1; vector<V> o(img);
    for(int y=0;y<h;y++){ V acc; for(int x=-r;x<=r;x++)acc+=img[y*w+clamp(x,0,w-1)];
      for(int x=0;x<w;x++){ o[y*w+x]=acc/(2*r+1); acc+=img[y*w+min(x+r+1,w-1)]-img[y*w+max(0,x-r)]; } }
    img=o; }
  // tone + grade + vignette + grain
  out.resize(w*h*3);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){ int i=y*w+x; V c=img[i];
    if(!flat && wa<.99f){
      float vx=(x-w*.5f)/(w*.5f),vy=(y-h*.5f)/(h*.5f); float vg=1-.38f*S(.35f,1.25f,sqrt(vx*vx*.8f+vy*vy*1.1f));
      c*=vg*(1-wa)+wa;
      c=V(1-expf(-c.x*1.25f),1-expf(-c.y*1.25f),1-expf(-c.z*1.25f));
      c=V(c.x*1.02f,c.y*.99f,c.z*.93f);
    } else if(!flat){ c=V(min(1.f,c.x),min(1.f,c.y),min(1.f,c.z)); }
    else c=V(min(1.f,c.x),min(1.f,c.y),min(1.f,c.z));
    float gr=flat?0:(noise(x,y,fi)-.5f)*.018f;
    for(int k=0;k<3;k++){ float v=powf(max(0.f,(&c.x)[k]),1/2.2f)+gr; out[i*3+k]=uint8_t(clamp(v*255+.5f,0.f,255.f)); }
  }
}

int main(int argc,char**argv){
#ifdef _WIN32
  _setmode(_fileno(stdout),_O_BINARY);
#endif
  ATLAS=pgm("atlas.pgm"); HCODE=pgm("code3d.pgm"); HCTA=pgm("cta3d.pgm");
  { std::ifstream f("film.cpp"); string l; while(std::getline(f,l)){ string a; for(char ch:l)a+=(ch>=32&&ch<127)?ch:' '; SRC.push_back(a); } }
  string mode=argc>1?argv[1]:"frames";
  if(mode=="lines"){ printf("%d\n",(int)SRC.size()); return 0; }
  int first=atoi(argv[2]),count=atoi(argv[3]),w=atoi(argv[4]),h=atoi(argv[5]);
  vector<uint8_t> out;
  for(int f=first;f<first+count;f++){ frame(f,w,h,out); fwrite(out.data(),1,out.size(),stdout); }
}
