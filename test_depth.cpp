// Tiny regression scene using the same rasterizer as the full movie.
#define WW 640
#define main render_cli
#include "film.cpp"
#undef main
int main(){
 Film f;
 f.zoom=1;f.roll=f.dx=f.dy=0;f.trackDepth=true;
 auto triangle=[&](double z,int tone){
   f.tri(f.proj({-220,-140,z}),f.proj({220,-140,z}),f.proj({0,150,z}),tone);
 };
 int mid=H/2*W+W/2;
 triangle(170,80);triangle(-90,231);triangle(400,13);
 assert(f.pix[mid]==231 && f.material[mid]==231);
 assert(abs(f.depthMap[mid]-1./1160)<1.e-8);
 f.line(f.proj({-120,0,180}),f.proj({120,0,180}),12,104);
 assert(f.pix[mid]==231);
 f.line(f.proj({120,0,-270}),f.proj({-120,0,-270}),12,72);
 assert(f.pix[mid]==72);
 // Compare a sloping triangle against the projection of a flat glyph.
 std::fill(f.depthMap.begin(),f.depthMap.end(),0.f);
 f.tri(f.proj({-350,-130,-305}),f.proj({350,-130,305}),f.proj({0,260,0}),155);
 float plane=f.proj({0,0,0}).z;
 assert(f.depthMap[mid+50]>0);
 assert(f.depthMap[mid-50]>plane);
 assert(f.depthMap[mid+50]<plane);
 cout<<"Depth ordering OK"<<endl;
}
