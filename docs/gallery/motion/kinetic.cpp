#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <array>
#include <cstdint>
#include <limits>
#ifdef _OPENMP
#include <omp.h>
#endif
struct V{float x,y,z;V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}V operator*(float s)const{return{x*s,y*s,z*s};}V operator/(float s)const{return *this*(1/s);}};
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;} V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};} V unit(V a){return a/std::max(1e-8f,std::sqrt(dot(a,a)));} V mult(V a,V b){return{a.x*b.x,a.y*b.y,a.z*b.z};} float cl(float x,float lo=0,float hi=1){return std::clamp(x,lo,hi);} 
constexpr float PI=3.14159265358979323846f;
V center(float t){float r=1.24f+.47f*std::cos(3*t);return{r*std::cos(2*t),r*std::sin(2*t),.49f*std::sin(3*t)};}
struct Vertex{V p,n;}; struct Screen{float x,y,z,iz;V p,n;}; 
struct Tri{int a,b,c;}; std::vector<Vertex> mesh;std::vector<Tri> tris;
// Three polished, interlaced ribbon strands swept along a torus-knot spine.
void make(){
 const int N=300,M=36;
 for(int strand=0;strand<3;strand++){
  int offset=mesh.size();float phase=2*PI*strand/3;
  for(int i=0;i<N;i++){
   float t=2*PI*i/N;V c=center(t),tangent=unit(center(t+.001f)-center(t-.001f)),u=unit(cross(tangent,{0,0,1})),v=cross(tangent,u);
   float theta=4*t+phase;V radial=u*std::cos(theta)+v*std::sin(theta),side=u*(-std::sin(theta))+v*std::cos(theta);
   V spine=c+radial*.20f;
   for(int j=0;j<M;j++){
    float a=2*PI*j/M;float ca=std::cos(a),sa=std::sin(a);
    V n=unit(radial*(ca/.085f)+side*(sa/.135f));
    mesh.push_back({spine+radial*(.085f*ca)+side*(.135f*sa),n});
   }
  }
  // Differentiate the actual swept surface so twist and curvature shade correctly.
  for(int i=0;i<N;i++)for(int j=0;j<M;j++){
   int index=offset+i*M+j;
   V longitudinal=mesh[offset+((i+1)%N)*M+j].p-mesh[offset+((i+N-1)%N)*M+j].p;
   V angular=mesh[offset+i*M+(j+1)%M].p-mesh[offset+i*M+(j+M-1)%M].p;
   V n=unit(cross(longitudinal,angular));if(dot(n,mesh[index].n)<0)n=n*(-1.f);mesh[index].n=n;
  }
  for(int i=0;i<N;i++)for(int j=0;j<M;j++){int a=offset+i*M+j,b=offset+i*M+(j+1)%M,c=offset+((i+1)%N)*M+(j+1)%M,d=offset+((i+1)%N)*M+j;tris.push_back({a,b,c});tris.push_back({a,c,d});}
 }
}
struct Rotation{float cx,sx,cy,sy,cz,sz; V operator()(V p)const{float x=p.x,y=p.y*cx-p.z*sx,z=p.y*sx+p.z*cx;float X=x*cy+z*sy,Z=-x*sy+z*cy;x=X;z=Z;return{x*cz-y*sz,x*sz+y*cz,z};}};
V filmic(V c){auto f=[](float x){return cl((x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f));};return{f(c.x),f(c.y),f(c.z)};}
float softbox(V r,V d,float tight,float broad){float x=std::max(0.f,dot(r,unit(d)));return std::pow(x,tight)*.84f+std::pow(x,broad)*.16f;}
V shade(V p,V n){n=unit(n);V view=unit(V{0,0,6.2f}-p);float nv=std::max(.02f,dot(n,view));V R=n*(2*nv)-view;
 // HDR studio environment: broad softbox, two long editorial rim lights, low fill.
 float key=softbox(R,{-1,-1.4f,1.1f},15,3);float rim=softbox(R,{1.5f,-.3f,.4f},40,7);float bounce=softbox(R,{-.3f,1.2f,-.2f},8,2);
 float strip=std::exp(-std::pow((R.y+.58f)*8.0f,2))*cl((R.z+.38f)*1.8f);
 float cool=std::exp(-std::pow((R.x-.75f)*7.f,2))*cl((R.z+.45f)*1.5f);
 V env=V{.07f,.068f,.063f}+V{4.4f,4.0f,3.35f}*key+V{4.8f,4.5f,4.f}*rim+V{.8f,.45f,.22f}*bounce+V{2.7f,2.6f,2.4f}*strip+V{.85f,1.15f,1.45f}*cool;
 V f0={.93f,.77f,.57f};float fres=std::pow(1-nv,5);V F=f0+(V{1,1,1}-f0)*fres;
 float diff=cl(dot(n,unit({-1,-1,1})));V col=mult(F,env)+V{.045f,.021f,.012f}*(.25f+diff);
 // Microtexture is understated, model-space stable; no random per-frame flicker.
 float brush=.975f+.025f*std::sin(145*p.z+21*p.x)*std::sin(54*p.y+14*p.z);return filmic(col*brush*.78f);
}
float edge(const Screen&a,const Screen&b,float x,float y){return (x-a.x)*(b.y-a.y)-(y-a.y)*(b.x-a.x);}
void rgb(std::vector<unsigned char>&buf,int idx,V c){auto cv=[](float v){return (unsigned char)std::round(255*std::pow(cl(v),1/2.2f));};buf[3*idx]=cv(c.x);buf[3*idx+1]=cv(c.y);buf[3*idx+2]=cv(c.z);}
V srgb(float r,float g,float b){return{std::pow(r/255,2.2f),std::pow(g/255,2.2f),std::pow(b/255,2.2f)};}
void line(std::vector<unsigned char>&buf,int W,int H,float x0,float y0,float x1,float y1,V color,float opacity){float dx=x1-x0,dy=y1-y0;int N=std::max(2,(int)std::ceil(std::max(std::abs(dx),std::abs(dy))));for(int i=0;i<=N;i++){float t=float(i)/N;int x=std::lround(x0+dx*t),y=std::lround(y0+dy*t);if(x<0||y<0||x>=W||y>=H)continue;int o=3*(y*W+x);for(int c=0;c<3;c++){float v=c==0?color.x:c==1?color.y:color.z;buf[o+c]=(unsigned char)cl(buf[o+c]*(1-opacity)+v*opacity,0,255);}}}
int main(int argc,char**argv){
 int W=argc>1?std::atoi(argv[1]):640,H=argc>2?std::atoi(argv[2]):448,frames=argc>3?std::atoi(argv[3]):120;if(W<32||H<32||frames<1)return 2;make();
 std::vector<unsigned char> bg(W*H*3),buf(W*H*3);std::vector<float> depth(W*H);std::vector<Screen> verts(mesh.size());
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){float X=(x-W*.5f)/(W*.68f),Y=(y-H*.5f)/(H*.72f),v=std::exp(-3.2f*(X*X+Y*Y));float grid=(x%26==0||y%26==0)?2.1f:0;V c={float(10+16*v+grid*.2f),float(10+14*v+grid*.2f),float(10+12*v+grid*.2f)};int o=3*(y*W+x);bg[o]=c.x;bg[o+1]=c.y;bg[o+2]=c.z;}
 for(int frame=0;frame<frames;frame++){
  buf=bg;std::fill(depth.begin(),depth.end(),-1e9);float phase=2*PI*frame/frames;float ax=.35f+.24f*std::cos(phase),ay=.63f+.53f*std::sin(phase),az=-.14f+.12f*std::sin(phase+.8f);
  Rotation rot={std::cos(ax),std::sin(ax),std::cos(ay),std::sin(ay),std::cos(az),std::sin(az)};
  const float focal=H*1.43f,cx=W*.5f,cy=H*.5f;
  auto project=[&](V p){float iz=1/(6.2f-p.z);return V{cx+p.x*focal*iz,cy+p.y*focal*iz,p.z};};
  // Orbital construction paths are an intentional silent motion-graphics layer.
  for(int k=0;k<3;k++){float radius=2.15f+k*.24f,tilt=.24f+k*.46f,angle=.22f+k*.65f+.18f*std::sin(phase+k);V prev{};for(int i=0;i<=160;i++){float u=2*PI*i/160;V q={radius*std::cos(u),radius*std::sin(u)*std::cos(tilt),radius*std::sin(u)*std::sin(tilt)};V p=project({q.x*std::cos(angle)-q.y*std::sin(angle),q.x*std::sin(angle)+q.y*std::cos(angle),q.z});if(i)line(buf,W,H,prev.x,prev.y,p.x,p.y,k==1?V{191,147,115}:V{133,154,171},k==1?.18f:.095f);prev=p;}}
  for(size_t i=0;i<mesh.size();i++){V p=rot(mesh[i].p),n=rot(mesh[i].n);V s=project(p);verts[i]={s.x,s.y,p.z,1/(6.2f-p.z),p,n};}
  for(const Tri&t:tris){const Screen&a=verts[t.a],&b=verts[t.b],&c=verts[t.c];float A=edge(a,b,c.x,c.y);if(std::abs(A)<1e-7f)continue;int x0=std::max(0,(int)std::floor(std::min({a.x,b.x,c.x}))),x1=std::min(W-1,(int)std::ceil(std::max({a.x,b.x,c.x})));int y0=std::max(0,(int)std::floor(std::min({a.y,b.y,c.y}))),y1=std::min(H-1,(int)std::ceil(std::max({a.y,b.y,c.y})));
   for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){float w0=edge(b,c,x+.5f,y+.5f)/A,w1=edge(c,a,x+.5f,y+.5f)/A,w2=1-w0-w1;if(std::min({w0,w1,w2})<-.001f)continue;float z=w0*a.iz+w1*b.iz+w2*c.iz;int pos=y*W+x;if(z<=depth[pos])continue;depth[pos]=z;float k0=w0*a.iz/z,k1=w1*b.iz/z,k2=w2*c.iz/z;V p=a.p*k0+b.p*k1+c.p*k2,n=a.n*k0+b.n*k1+c.n*k2;rgb(buf,pos,shade(p,n));}
  }
  if(std::fwrite(buf.data(),1,buf.size(),stdout)!=buf.size())return 1;
 }
 return 0;
}
