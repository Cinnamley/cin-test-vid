// Check the finished raster, including the dark bearing, along both projected
// hand axes. No MP3, glyphs or generated sky are required.
#define WW 640
#define main render_cli
#include "film.cpp"
#undef main

int main(){
 Film f;
 ifstream input("camera.txt");
 Shot a;
 while(input>>a.t>>a.env>>a.obj>>a.pal>>a.roll>>a.endroll>>a.zoom>>a.z2>>a.dx>>a.dy)
   shots.push_back(a);
 assert(!shots.empty());
 int frames=0,paths=0;
 for(size_t i=0;i+1<shots.size();++i){
   f.sh=shots[i];
   if(f.sh.env!=9)continue;
   f.has=(f.sh.t>=54.9 && f.sh.t<=82.87)||(f.sh.t>=125.68 && f.sh.t<=171.77);
   for(int frame=ceil(f.sh.t*60);frame/60.<shots[i+1].t;frame++){
     ++frames;
     f.t=frame/60.;
     f.beat=(f.t-20.193)/B;
     double u=(f.t-f.sh.t)/(shots[i+1].t-f.sh.t);
     double v=.68*u+.32*smooth(u);
     f.zoom=mix(f.sh.zoom,f.sh.z2,v);
     f.roll=mix(f.sh.roll,f.sh.endroll,v)*pi/180;
     f.dx=f.sh.dx*(1-v);
     f.dy=f.sh.dy*(1-v);
     fill(f.pix.begin(),f.pix.end(),0);
     f.dial();
     P pin=f.dialPoint(0,0);
     auto pixel=[&](P p){
       int x=lround(W*.5+K*p.x),y=lround(H*.5+K*p.y);
       assert(x>=0&&x<W&&y>=0&&y<H);
       return f.pix[y*W+x];
     };
     assert(pixel(pin)==24);
     double phase=frac(f.beat);
     double longAngle=tau*(floor(f.beat)+phase*.31+.69*(1-pow(1-phase,4)))/15-.38;
     double shortAngle=longAngle/12-2.53;
     if(abs(remainder(longAngle-shortAngle,tau))<.34)continue;
     for(double theta:{longAngle,shortAngle}){
       P tip=f.dialPoint(theta,.6);
       P tail=f.dialPoint(theta,-.128);
       P b=tip-pin,c=tail-pin;
       assert(abs(b.x*c.y-b.y*c.x)<1e-6 && b.x*c.x+b.y*c.y<0);
       int lit=0;
       for(int k=0;k<16;k++)lit+=pixel(f.dialPoint(theta,.18+.012*k))>145;
       assert(lit>=12);
       ++paths;
     }
   }
 }
 assert(frames>1800&&paths>3000);
 cout<<frames<<" clock frames, "<<paths<<" distinct hand paths passed"<<endl;
}
