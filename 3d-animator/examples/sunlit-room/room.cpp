// room.cpp - the sunlit desk with the laptop (outer shot, 9:16). Static camera.
// Usage: room frames <first> <count> <w> <h>   -> raw RGB24 frames on stdout
//        room corners <w> <h>                  -> screen corner pixels (tl tr br bl)
#include "../../engine/stage.hpp"
#include <string>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif
using namespace art;
using std::string;

float T;
const bool SHOW_MUG=false;   // a speckled mug at the right edge; off for the 9:16 framing
V L=unit(V(-.70f,-.35f,.62f));                       // sun from the left window
V U1=unit(cross(L,Z)), U2=unit(cross(L,U1));
float dapple(V p){ // leaf-filtered sunlight, drifting slowly
  float a=dot(p,U1)*7.f+.05f*sn(T*.6f), b=dot(p,U2)*7.f+.04f*sn(T*.45f+1);
  float n=fb(a,b)+.35f*fb(a*2.3f+T*.08f,b*2.3f);
  float band=S(-.55f,-.25f,dot(p,U1))*S(.65f,.25f,dot(p,U1));
  return S(.02f,.22f,n)*band; }

// laptop geometry (metres). Lid hinge along x at y=HY, z=BH
const float BW=.152f, BD=.108f, BH=.011f, HY=.098f, LIDA=.21f;  // lid tilt back (rad)
const float SW=.143f, SHh=.0895f;                                // half screen size
V lidFrame(float x,float y){ // x across, y up the lid from hinge
  return V(x, HY+sn(LIDA)*y, BH+cs(LIDA)*y); }
V screenPt(float u,float v){ return lidFrame((u*2-1)*SW, .012f+ (1-v)*2*SHh) + V(0,-.0042f,0); }

void scene(Stage&s){
  V c{};
  // wall
  s.grid(30,30,2,[&](float u,float v){return Point(V(-1.2f+2.4f*u,.55f,-.02f+1.6f*v),c,u,v);});
  // laptop base
  box(s,V(0,-.01f,BH*.5f),V(BW,BD,BH*.5f),c,3);
  box(s,V(0,-.06f,BH+.0004f),V(.06f,.035f,.0003f),c,4);           // trackpad
  // lid back + bezel + screen
  { V o=lidFrame(0,0); Frame f{o,X,unit(lidFrame(0,1)-o),unit(cross(X,unit(lidFrame(0,1)-o)))};
    Local l(s,f);
    box(s,V(0,.096f,-.0016f),V(BW,.096f,.0026f),c,3);               // lid shell
  }
  s.grid(8,8,4,[&](float u,float v){ V p=lidFrame((u*2-1)*(BW-.001f),.002f+v*.189f)+V(0,-.0040f,0); return Point(p,c,u,v);}); // bezel
  s.grid(8,8,5,[&](float u,float v){ return Point(screenPt(u,v)+V(0,-.0003f,0),c,u,v);});    // glass
  // mug on the right, speckled ceramic
  if(SHOW_MUG){ Local l(s,pose(V(.186f,.07f,0)));
    lathe(s,V(),.098f,[](float v){return .043f*(1+.03f*v);},c,8,40,6);
    lathe(s,V(0,0,.004f),.092f,[](float v){return .039f;},c,8,40,4);
    s.grid(20,2,9,[&](float u,float v){return Point(V(.039f*v*cs(tau*u),.039f*v*sn(tau*u),.078f),c,u,v);},true);
    cord(s,[&](float u){float a=-1.3f+2.6f*u;return V(.044f+.028f*cs(a),.0f,.052f+.03f*sn(a));},.0065f,.0065f,c,8,16,8);
  }
  // pothos on the left: stems from a pot behind the laptop, heart-shaped leaves
  { R r{11};
    for(int k=0;k<34;k++){
      float z=r(.03f,.42f), x=-.215f+r(-.05f,.05f)+.03f*sn(z*9), y=.26f+r(-.10f,.08f);
      float yawa=r(-.9f,.6f)+(x<-.30f?-.3f:.3f), tilt=r(.3f,1.1f), sz=r(.035f,.06f);
      V base(x,y,z);
      V dirv=unit(V(sn(yawa)*.6f+.25f,-cs(yawa)*.6f,.6f*tilt-.2f));
      V side=unit(cross(dirv,Z)); V nrm=unit(cross(side,dirv));
      float var=r();
      s.grid(6,10,11,[&](float u,float v){
        float w=sz*.62f*sn(pi*powf(v,.75f))*(1+.25f*(1-v)); float xx=(u*2-1)*w;
        float cup=-.25f*sq(u*2-1)*w - .1f*sn(v*pi)*sz;
        V p=base+dirv*(v*sz*1.25f)+side*xx+nrm*cup;
        return Point(p,V(var,0,0),u,v);});
    }
  }
}

V woodTone(V p){ float g=fb(p.x*2.6f,p.y*36)*.5f+.5f; float ring=.5f+.5f*sn(p.y*120+fb(p.x*1.5f,p.y*6)*7);
  return mix(V(.42f,.20f,.08f),V(.62f,.34f,.15f),g*.55f+ring*.3f); }
Stage* ST;
V shade(const Surface& s){
  V a; float ks=.05f,shin=30;
  switch(s.mat){
    case 1: a=woodTone(s.p); ks=.25f; shin=60; break;
    case 2: a=V(.86f,.70f,.57f)*(.96f+.04f*fb(s.p.x*20,s.p.z*20)); break;
    case 3: a=V(.20f,.205f,.215f); ks=.5f; shin=50; break;
    case 4: a=V(.012f,.012f,.013f); ks=.3f; shin=200; break;
    case 5: a=V(.003f,.003f,.004f); break;
    case 8: { float sp=fb(s.u*90,s.v*60); a=V(.80f,.72f,.62f); if(sp>.45f)a=V(.30f,.22f,.16f); if(s.v>.96f)a=V(.35f,.22f,.13f); ks=.35f; shin=80; break; }
    case 9: a=V(.06f,.03f,.015f); ks=.6f; shin=200; break;
    case 11:{ float var=s.c.x; V g1(.10f,.26f,.05f),g2(.55f,.52f,.16f); float st=S(.1f,.5f,fb(s.u*3+var*9,s.v*8)); a=mix(g1,g2,st*(.3f+.6f*var)); ks=.3f; shin=40; break; }
    default: a=V(.5f,.5f,.5f);
  }
  float vis=ST->visibility(s.p+s.n*.0015f);
  float sunm=dapple(s.p);
  float ndl=max(0.f,dot(s.n,L));
  V sun=V(1.0f,.72f,.45f)*3.4f;
  V amb=V(.30f,.22f,.17f)*(.55f+.45f*max(0.f,s.n.z))+V(.10f,.07f,.05f);
  if(s.mat==11){ float tr=max(0.f,-dot(s.n,L))*.5f; amb+=V(.3f,.4f,.08f)*tr*vis*sunm; }
  V hv=unit(L+s.view); float spec=powf(max(0.f,dot(s.n,hv)),shin)*ks*(shin+8)/40;
  V c=a*(amb+sun*ndl*vis*sunm)+sun*spec*vis*sunm*.6f;
  if(s.mat==5){ // dark glass: faint reflection of the warm room, stronger at grazing
    float fr=.04f+.2f*powf(1-max(0.f,dot(s.n,s.view)),4);
    c=V(.30f,.22f,.16f)*fr*(.6f+.4f*fb(s.u*2,s.v*2)); }
  return c;
}

View camera(int W,int H){ V eye(0,-.80f,.14f), foc(0,.10f,.085f); return View(W,H,eye,foc,2.50f,Z); }

void frame(int fi,int w,int h,vector<uint8_t>& out){
  T=fi/60.f; const int ss=2; Stage s(w,h,ss,T,'c'); ST=&s;
  s.cam=camera(s.W,s.H); scene(s);
  V center(0,.15f,.15f); s.shadows(2048,center+L*3.f,center,1.6f);
  s.raster<true>(); s.raster<false>();
  int W=s.W,H=s.H; vector<V> img(w*h); vector<float> dep(w*h,0);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){ auto& d=s.hits[y*W+x]; Surface sf;
    if(d.t>=0) sf=s.surface(d);
    else{ V ray=s.cam.f.x*(x+.5f-s.cam.w2)+s.cam.f.y*(s.cam.h2-y-.5f)-s.cam.f.z*s.cam.lens;
      if(ray.z>=0){continue;} V at=s.cam.f.p-ray*(s.cam.f.p.z/ray.z); sf=Surface{at,Z,{},-unit(ray),at.x,at.y,1}; }
    int l=(y/ss)*w+x/ss; img[l]+=shade(sf)*(1.f/(ss*ss)); dep[l]+=len(sf.p-s.cam.f.p)*(1.f/(ss*ss)); }
  // depth of field: focus on the laptop screen
  auto b1=s.blur(img,max(1,w/260),2), b2=s.blur(img,max(1,w/110),2), b3=s.blur(img,max(1,w/55),2);
  vector<V> o(w*h);
  for(int i=0;i<w*h;i++){ float coc=abs(1/max(.05f,dep[i])-1/.80f)*1.15f; coc=min(coc,3.f);
    V c= coc<1? mix(img[i],b1[i],coc) : coc<2? mix(b1[i],b2[i],coc-1) : mix(b2[i],b3[i],coc-2); o[i]=c; }
  // bloom + tone + warm grade + grain
  vector<V> br(o); for(auto& c:br) c*=S(.85f,2.f,lum(c)); auto bb=s.blur(br,max(1,w/40),2);
  out.resize(w*h*3);
  for(int i=0;i<w*h;i++){ V c=o[i]+bb[i]*.3f;
    c=V(1-expf(-c.x*1.1f),1-expf(-c.y*1.1f),1-expf(-c.z*1.1f)); c=V(c.x*1.02f,c.y,c.z*.95f);
    float gr=(noise(i%w,i/w,fi)-.5f)*.012f;
    for(int k=0;k<3;k++){ float v=powf(max(0.f,(&c.x)[k]),1/2.2f)+gr; out[i*3+k]=uint8_t(clamp(v*255+.5f,0.f,255.f)); } }
}

int main(int argc,char**argv){
#ifdef _WIN32
  _setmode(_fileno(stdout),_O_BINARY);
#endif
  string mode=argv[1];
  if(mode=="corners"){ int w=atoi(argv[2]),h=atoi(argv[3]); View v=camera(w,h);
    for(auto uv:{V(0,0,0),V(1,0,0),V(1,1,0),V(0,1,0)}){ V p=v.screen(screenPt(uv.x,uv.y)); printf("%.2f %.2f ",p.x,p.y);} printf("\n"); return 0; }
  int first=atoi(argv[2]),count=atoi(argv[3]),w=atoi(argv[4]),h=atoi(argv[5]);
  vector<uint8_t> out;
  for(int f=first;f<first+count;f++){ frame(f,w,h,out); fwrite(out.data(),1,out.size(),stdout); }
}
