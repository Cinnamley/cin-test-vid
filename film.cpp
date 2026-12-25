#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
using U=unsigned char;
const double pi=M_PI, tau=2*pi,B=60./140;
#ifndef WW
#define WW 1920
#endif
const int W=WW,H=W*9/16,N=W*H;
const double K=W/1600.;
double sat(double a){return min(1.,max(a,0.));}
double frac(double x){return x-floor(x);}
double sq(double x){return x*x;}
double smooth(double x){x=sat(x);return x*x*(3-2*x);}
double mix(double a,double b,double u){return a+(b-a)*u;}
unsigned hash1(unsigned x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
double rand1(int i){return hash1(i+323)/4294967296.;}
struct P{
 double x=0,y=0,z=0;
 P operator+(P a)const{return{x+a.x,y+a.y,z+a.z};}
 P operator-(P a)const{return{x-a.x,y-a.y,z-a.z};}
 P operator*(double v)const{return{x*v,y*v,z*v};}
 P rz(double a)const{return{x*cos(a)-y*sin(a),y*cos(a)+x*sin(a),z};}
 P ry(double a)const{return{x*cos(a)+z*sin(a),y,z*cos(a)-x*sin(a)};}
 P rx(double a)const{return{x,y*cos(a)-z*sin(a),z*cos(a)+y*sin(a)};}
};
P polar(double a,double r){return {cos(a)*r,sin(a)*r};}
struct Font{int w,h,x,y,adv,cap;vector<U>d;};
Font F[4][128]; U sky[2048*2048];
struct Cue{double t;string s;int style;double dur;};vector<Cue> score;
struct Shot{double t;int env,obj,pal;double roll,endroll,zoom,z2,dx,dy;};vector<Shot> shots;
int palettes[][7]={
 {0x030307,0x160e17,0x5b0919,0xc5121d,0xff3521,0xffab76,0xfff6e7},
 {0x020408,0x0a1122,0x112c5f,0x1c59c8,0x4b97ff,0x9bdeff,0xf8fcff},
 {0x050508,0x131318,0x2f2d34,0x646064,0xada7a5,0xe6e1da,0xfffcf4},
 {0x030409,0x13102d,0x342177,0x6832dd,0xb081ff,0xead0ff,0xfff7f3},
 {0x010509,0x05191f,0x053542,0x127c8d,0x43ccd0,0xa3f3e9,0xfffef4},
 {0x08060b,0x2a1219,0x632021,0xa64937,0xf19954,0xffda96,0xfff9ea},
 {0x080408,0x12081b,0x430939,0xa51150,0xf53165,0xffabb1,0xfff6ef}
};
struct Film{
 vector<U>pix=vector<U>(N),rgb=vector<U>(N*3),bloom=vector<U>(N/64);
 double t,beat,u,age,len,roll,zoom,dx,dy,hit,kick,rush,phase,soft,flip,impulse;
 int idx,env,obj,pal,shot,seed;bool invert,has;
 Shot sh;
 // Larger inverse distance wins. Screen-space ornaments have z=0.
 vector<float> depthMap=vector<float>(N);
 vector<U> material=vector<U>(N);
 bool trackDepth=false;
 P proj(P p){
   double inv=1./max(55.,1250+p.z);
   P q=(p*(1250*zoom*inv)).rz(roll)+P{dx,dy};
   q.z=inv;
   return q;
 }
 void shore();
 int waterline() const;
 void reflection();
 P dialPoint(double angle,double radius);
 void dial();
 void stairs();
 void fall();
 void cut();
 void veil();
 void shafts();
 void poly(initializer_list<P> pts,int c){fill(pts.begin(),pts.size(),c);}
 void fill(const P* pts,int n,int c){
  double x[260],y[260];double top=H,btm=0;
  for(int i=0;i<n;i++){x[i]=W*.5+K*pts[i].x;y[i]=H*.5+K*pts[i].y;top=min(top,y[i]);btm=max(btm,y[i]);}
  // Inverse depth is affine over each projected triangle.
  bool test=trackDepth&&n>=3;
  double zx=0,zy=0;
  if(test){
   double ax=x[1]-x[0],ay=y[1]-y[0],bx=x[2]-x[0],by=y[2]-y[0];
   double det=ax*by-ay*bx;
   if(abs(det)<1e-7)return;
   double za=pts[1].z-pts[0].z,zb=pts[2].z-pts[0].z;
   zx=(za*by-zb*ay)/det;zy=(zb*ax-za*bx)/det;
  }
  int l=max(0,(int)ceil(top)),r=min(H,(int)ceil(btm));
  if(l>=r)return;
  struct E{double a,m;int e;}; E edges[260];int ne=0;
  for(int i=0;i<n;i++){
   int a=i,b=(i+1)%n;if(y[a]>y[b])swap(a,b);
   if(y[a]>=r||y[b]<=l||y[b]==y[a])continue;
   double m=(x[b]-x[a])/(y[b]-y[a]);
   int s=max(l,(int)ceil(y[a])),e=min(r,(int)ceil(y[b]));
   if(e<=s)continue;
   edges[ne++]={x[a]+(s-y[a])*m,m,e};
   starts[ne-1]=s;
  }
  for(int j=l;j<r;j++){
   double a=1e6,b=-1e6;
   for(int k=0;k<ne;k++)if(j>=starts[k]&&j<edges[k].e){double v=edges[k].a;a=min(a,v);b=max(b,v);edges[k].a+=edges[k].m;}
   int x0=max(0,(int)ceil(a)),x1=min(W,(int)ceil(b));
   if(test){
    double inv=pts[0].z+zy*(j-y[0])+zx*(x0-x[0]);
    for(int k=x0;k<x1;k++,inv+=zx){
     int index=j*W+k;
     if(inv+1e-8>=depthMap[index]){
      depthMap[index]=inv;material[index]=c;pix[index]=c;
     }
    }
   }else if(x1>x0)memset(&pix[j*W+x0],c,x1-x0);
  }
 }
 int starts[260];
 void line(P a,P b,double w,int c){
  double x=a.x*K+W*.5,y=a.y*K+H*.5,X=b.x*K+W*.5,Y=b.y*K+H*.5;
  if((x<-w*2&&X<-w*2)||(y<-w*2&&Y<-w*2)||(x>W+w*2&&X>W+w*2)||(y>H+w*2&&Y>H+w*2))return;
  bool rev=abs(X-x)<abs(Y-y);if(rev)swap(x,y),swap(X,Y);
  if(x>X)swap(x,X),swap(y,Y),swap(a,b);
  double m=(Y-y)/max(.001,X-x),hw=w*K*.5*sqrt(1+m*m);
  int st=rev?W:1,step=rev?1:W,M=rev?W:H;
  int end=min(rev?H:W,int(X+1));
  for(int i=max(0,int(x));i<end;i++){
   double q=y+(i-x)*m;
   int j0=max(0,int(q-hw+.5)),j1=min(M,int(q+hw+1.5));
   U *row=pix.data()+st*i;
   for(int j=j0;j<j1;j++){int alpha=int(256*min({1.,q+hw+.5-j,j+.5+hw-q}));if(alpha>0){if(trackDepth){
     float z=mix(a.z,b.z,sat((i-x)/max(.001,X-x)));
     int ix=i*st+j*step;
     if(z+2e-6<depthMap[ix])continue;
     if(alpha>90){depthMap[ix]=z;material[ix]=c;}
    }
    U &v=row[j*step];v+=((c-v)*alpha)>>8;}}
  }
 }
 void tri(P a,P b,P d,int c){poly({a,b,d},c);}
 void disc(P a,double r,int c){
  double X=a.x*K+W*.5,Y=a.y*K+H*.5,R=r*K;
  for(int j=max(0,int(Y-R+1));j<min(H,int(Y+R));j++){
   double s=sqrt(max(0.,R*R-sq(j-Y)));int L=max(0,int(X-s)),R1=min(W,int(X+s+1));if(L<R1)memset(&pix[j*W+L],c,R1-L);
  }
 }
 void flare(P a,double r,int c,double ang=0){
  for(int i=0;i<4;i++){auto b=polar(ang+i*pi/2,r);P h=b.rz(pi/2)*.054;tri(a+h,a+b*(i%2?1.:.67),a-h,c);tri(a+h*2,a+b*.23,a-h*2,c);}
  disc(a,r*.078,c);
 }
 void circle(P a,double r,double w,int c){
  int n=clamp(int(sqrt(abs(r))*8),28,224);
  P p=a+polar(0,r);for(int i=1;i<=n;i++){P q=a+polar(tau*i/n,r);line(p,q,w,c);p=q;}
 }
 void drama();void skybox();void city();void church();void orbit(P,double,double,double,double,int);void moth(P,double,double,double);void swarms();void debris();void type();void post();void render(double);
};
#include "sets.inc"

void Film::skybox(){
 double A=roll*.45,cs=cos(A),sn=sin(A),z=1.1+zoom*.24;
 double cx=dx*.61+((shot%3)-1)*100,cy=dy*.6-45;
 double R=(env==3?378:247)*z*(.91+.15*u+.05*kick);
 bool sun=env!=1&&env!=4&&env!=8&&env!=9;
 const int Q=4;
 int field[H/Q+2][W/Q+2];
 for(int i=0;i<=H/Q;i++)for(int j=0;j<=W/Q;j++){
  double x=(j*Q-W*.5)/K-cx,y=(i*Q-H*.5)/K-cy;
  double p=(cs*x+sn*y)/z,q=(cs*y-sn*x)/z;
  int sx=int(13000+p+t*26+shot*183),sy=int(11000+q*1.7-t*18+shot*463);
  int cloud=sky[(sx&2047)+((sy&2047)<<11)]-125;
  cloud+=int(sky[((int(p*2-t*55))&2047)+((int(q*4+shot*88))&2047)*2048]-128)*.34;
  double d=sqrt(x*x+y*y)/R;
  double l=env==4?18+90/(1+d*d*6):env==1?35+111/(1+d*d*2):env==5?117+88/(1+d*d):32+103/(1+sq((d-1)*2.6))+14*kick;
  l+=cloud*(env==4?.18:.44)+((env==2||env==0)?q*.08:0);
  if(sun&&d<1)l=(env==5||env==3||env==6)?19+cloud*.14+22*d*d:213+cloud*.28+q*.08;
  if(sun)l+=50/(1+sq(55*(d-1)));
  field[i][j]=clamp(int(l),3,246);
 }
 for(int i=0;i<H;i++){
  U*row=&pix[i*W];int y=i%Q;auto a=field[i/Q],b=field[i/Q+1];int l=a[0]*(Q-y)+b[0]*y;
  for(int j=0;j<W/Q;j++){int r=a[j+1]*(Q-y)+b[j+1]*y;
   for(int k=0;k<Q;k++)*row++=(l*(Q-k)+r*k)/16;l=r;}
 }
 if(sun){
  P o{cx,cy};circle(o,R,2,245);circle(o,R+8*z,.85,203);
  if(env==3||env==6||env==5){
   for(int i=0;i<270;i++){
    double a=i*tau/270+t*.051,sz=rand1(i+303); P d=polar(a,R);
    line(o+d*1.03,o+d*(1.05+.56*pow(sz,6)),i%9==0?2.7:.75,i%9==0?248:182);
   }
   flare(o+polar(-.9+t*.48,R),108+45*kick,255,roll);
  }
 }
}
void Film::city(){
 double a=(shot%2?1:-1)*(.18-.36*u),drift=(u-.5)*520;
 for(int i=65;i>=0;i--){
  int id=i+shot*87;double v=rand1(id),z=i*85-560-475*u,w=75+rand1(id+3)*164;
  double x=(i%2?1:-1)*(360+rand1(id+7)*1560)+drift*.5;
  double y=305-850*v+drift*(env==6?1.4:.55)+.1*z;
  double s=env==6&&i%3==1?-1:1;
  if(abs(x)<560)y=max(y,170.+200*v);
  auto p=[&](double l,double h,double d=0.){return proj(P{x+l,(y+h)*s,z+d}.ry(a));};
  int f=6+i*1.22;
  if((p(-w,0).x>1050&&p(w,0).x>1050)||(p(w,0).x<-1050&&p(-w,0).x<-1050))continue;
  double side=x<0?w:-w;
  poly({p(-w,0),p(w,0),p(w,3500),p(-w,3500)},f);
  poly({p(side,0),p(side,0,2*w),p(side,3500,2*w),p(side,3500)},f+24);
  line(p(side,0),p(side,3500),1.7,f+65);
  line(p(-w,0),p(w,0),1.6,f+75);
  for(int j=0;j<6;j++){
   double X=(rand1(id*21+j)*2-1)*w,h=rand1(id*66+j)*185;
   line(p(X,0),p(X,-h),j%3==0?4:1,f);
   if(j==1)disc(p(X,-h),2.1,237);
  }
  double step=w/4;
  for(int j=1;j<36;j++){
   double h=j*step;auto mid=p(0,h);if(h>800&&abs(mid.y)>680)break;
   for(int k=-3;k<=3;k++){
    double v=rand1(j*9+k+id*405);if(v<.42)continue;
    line(p(k*step,h),p((k+.68)*step,h),max(.65,step*62/(1250+z)),v>.929?207:f+26);
   }
   if(i<25)line(p(side,h,2.),p(side,h,2*w),1,f+9);
  }
 }
}
void Film::church(){
 double travel=(shot%2?1:-1)*(u*2.6+1.25*u*u),xshift=sin(u*3.2+shot)*175;
 for(int j=11;j>=-1;j--){
  double z=740*(j-frac(travel)),twist=(j-frac(travel))*(env==4?.21:.028);
  auto p=[&](double x,double y,double off=0.){return proj(P{x+xshift,y+60,z+off}.rz(twist));};
  int col=clamp(j*9+6,4,124);
  for(int d:{-1,1}){
   for(int h=0;h<4;h++){
    double rad=550+38*h;
    int shade=h==0?col+57:col+5*h;
    poly({p(d*rad,900),p(d*rad,-165),p(d*(rad+38),-165),p(d*(rad+38),900)},shade);
    line(p(d*rad,900),p(d*rad,-165),2,h==0?224:col+66);
    P last=p(d*rad,-165),edge=p(d*(rad+38),-165);
    for(int k=1;k<=18;k++){
     double a=k/18.,cs=1-a*a,sy=1.22*a-.22*a*a;
     P q=p(d*rad*cs,-165-rad*sy),e=p(d*(rad+38)*cs,-165-(rad+38)*sy);
     poly({last,q,e,edge},shade);line(last,q,1.5,h==0?221:col+48);last=q;edge=e;
    }
   }
   for(double v:{-179.,-156.,326.,376.}){
    poly({p(506*d,v),p(743*d,v),p(743*d,v+18),p(506*d,v+18)},col+36);
    line(p(506*d,v),p(743*d,v),2.4,col+121);
   }
   for(int m=0;m<3;m++){
    double x=(569+m*50)*d;tri(p(x-16,-174),p(x+16,-174),p(x,-400-160*(m%2)),col);
   }
   for(int h=0;h<3;h++)line(p(510*d,410+h*23),p(0,410+h*23),2,col+68);
   if(j>0)flare(p(d*530,-165),55*zoom*1250/(1250+z),243,roll);
  }
 }
}
void Film::orbit(P o,double r,double a,double yaw,double pitch,int kind){
 auto p=[&](double b,double rad,double h=0.){return proj(o+(polar(b+a,r*rad)+P{0,0,h*r}).ry(yaw).rx(pitch));};
 int n=192;
 for(int i=0;i<n;i++){
  double b=tau*i/n,e=tau*(i+1)/n;
  double sp=sin(6*b+4*a)*.52+cos(13*b-3*a)*.37+.4*sin(2*b+pitch);
  int c=clamp(int(122+132*sp),16,245);
  poly({p(b,.9,.08),p(e,.9,.08),p(e,.9,-.04),p(b,.9,-.04)},255-c);
  poly({p(b,.9,-.04),p(e,.9,-.04),p(e,1),p(b,1)},c);
  line(p(b,1),p(e,1),2.1,249);line(p(b,.94),p(e,.94),1.6,18);
  line(p(b,1.046),p(e,1.046),1.2,194);line(p(b,.81),p(e,.81),1.15,212);
  line(p(b,.84),p(b,i%8?.86:.9),i%4?.9:2,230);
  if(i%8==0&&kind!=2){
   double l=i%48?1.22:1.66;
   auto tip=p(b,l),mid=p(b,1.09,-.12);
   tri(p(b-.075,1),tip,mid,235);tri(p(b+.075,1),tip,mid,39);
   tri(p(b-.075,1),p(b+.075,1),mid,137);line(p(b+.075,1),tip,1,211);
   if(i%48==0)flare(tip,36*zoom,251,roll);
  }
  if(i%12==0&&kind==1){
   bool metal=trackDepth;trackDepth=false;
   for(int k=0;k<2;k++){
    P old=p(b,.82);for(int q=1;q<=16;q++){
     double f=q/16.;auto next=p(b+(k?1:-1)*(.196*f+.06*sin(f*pi)),.82-.39*sin(f*pi*.5));
     line(old,next,q%3==0?3.8:2,174);old=next;
    }
   }
   line(p(b,.78),p(b,.24),1.8,217);trackDepth=metal;
  }
 }
}
void Film::moth(P center,double size,double tilt,double flap){
 double yaw=.4*sin(t*2.7)+.14;
 for(int side:{-1,1}){
  auto p=[&](double x,double y,double depth=0.){return proj(center+P{x*side,y,depth}.ry(side*flap+yaw).rx(.18*sin(t*2)).rz(tilt)*size);};
  auto vein=[&](double angle,double radius,double at,double bend=0.){
   double a=angle+bend*sin(at*pi);
   return p(.013+cos(a)*radius*at, .03+sin(a)*radius*at,.075*sin(at*pi));
  };
  // elongated swallowtail lobes
  vector<pair<double,double>> out={{-1.39,.19},{-1.31,.31},{-1.15,.5},{-1.02,.67},{-.92,.82},{-.84,.95},{-.78,1.06},{-.72,1.18},{-.66,1.29},{-.58,1.13},{-.5,1.01},{-.39,.94},{-.27,.89},{-.16,.82},{-.07,.74},{.01,.65},{.08,.54},{.16,.66},{.29,.65},{.43,.62},{.57,.61},{.68,.57},{.76,.6},{.83,.78},{.89,1.06},{.94,.65},{1.01,.49},{1.16,.5},{1.30,.39},{1.45,.32}};
  for(int i=1;i<(int)out.size();i++){
   auto [a,r]=out[i-1];auto[b,s]=out[i];P v=vein(a,r,1),w=vein(b,s,1);
   tri(p(0,.03),v,w,6);line(v,w,max(1.,.006*size),205);
   double m=(a+b)/2,h=(r+s)/2;
   int c=clamp(int(126+82*sin(i*.54+tilt*2)+42*flap),46,229);
   auto seg=[&](double u,double v,int c){
    poly({vein(a*.94+m*.06,r,u),vein(b*.94+m*.06,s,u),vein(b*.87+m*.13,s,v),vein(a*.87+m*.13,r,v)},c);
   };
   seg(.13,.48,c/2);seg(.48,.68,c);seg(.68,.735,224);seg(.825,.915,i%3==0?250:c);
   line(vein(m,h,.26),vein(m,h,.65),max(.65,size*.003),228);
   line(vein(a,r,.03),v,max(.85,size*.007),7);
   if(i%2==0)disc(vein(m,h,.95),size*.007,239);
  }
  for(double a:{-.48,.45}){
   auto q=vein(a,a<0?.84:.54,.57);double r=size*(a<0?.074:.05)*zoom*1250/max(300.,1250+center.z);
   disc(q,r,10);circle(q,r,.95,248);flare(q,r*.75,254,tilt+.3);
  }
  poly({p(0,-.13),p(.04,-.035),p(.023,.22),p(0,.37)},11);line(p(.023,.17),p(.01,-.11),1.7,196);
  P q=p(0,-.09);for(int i=1;i<=15;i++){double k=i/15.;P w=p(k*k*.19,-.09-k*.33);line(q,w,max(1.,size*.009),15);q=w;}disc(q,size*.011,248);
 }
}
void Film::swarms(){
 for(int i=0;i<(has?3:6);i++){
  double f=frac(rand1(i*8)+t*.13),v=(i%2?1:-1);
  P p{v*(320+rand1(i+56)*790)+150*sin(t+i),680-1460*f,900-1480*f};
  moth(p,21+38*rand1(i+1),v*(.1+sin(i+t*2.7)*.53),.13+.98*sin(t*10+i));
 }
}
void Film::debris(){
 for(int i=0;i<(has?95:197);i++){
  double a=rand1(i*10+shot)*tau+t*.085,d=frac(rand1(i*33)+age*(.24+rand1(i)*.28)*(soft?.4:1));
  double r=72+1120*sq(d);P o=polar(a,r).rz(roll)+P{dx*.46,dy*.46};
  double s=.3+sq(d)*rand1(i+118)*3;
  if(i%47==0)flare(o,s*12,238,roll+a*.2);
  else if(i%8==0&&r>260){
   auto v=polar(a+t*2.84+i,7*s+11*s*rush);tri(o+v,o+v.rz(1.65)*.37,o-v,i%3?5:208);
   line(o+v,o-v,1,176);
  }else line(o,o+polar(a,s*(1.3+13*rush)),s*.7,i%3?206:22);
 }
}
void Film::drama(){
 // Passing blade, then the two edges cross in perspective.
 if((t>=33.73&&t<35.73)||(t>=41.23&&t<44.30)||(t>=104.73&&t<106.34)){
  double start=t<40?33.73:t<100?41.23:104.73,span=t<40?2:t<100?3.07:1.61;
  double k=(t-start)/span;
  for(int d:{-1,1}){
   double b=d*(.49+1.27*(k-.5))+roll*.44;
   auto p=[&](double x,double y){return proj(P{x+1600*(k-.5),y+d*(192+240*sin(pi*k)),-49}.rz(b));};
   tri(p(-1200,-44),p(1140,0),p(-1200,0),233);
   tri(p(-1200,44),p(1140,0),p(-1200,0),60);
   line(p(-1200,44),p(1140,0),3,247);
   line(p(-1200,-69),p(1140,0),1.2,216);
   flare(p(830-1390*k,0),103+kick*72,255,b);
  }
 }
 trackDepth=true;
 for(double start:{74.33,136.03,163.68})if(t>=start&&t<start+2.43){
  double k=(t-start)/2.43,g=smooth((k-.48)*1.93);
  for(int i=-9;i<=9;i++){
   double a=i*.229+k*.83-1.71;
   auto p=[&](double y,double x){return proj(P{770*sin(a)+x*.46+(a>0?1:-1)*g*1040,y,240-435*cos(a)}.rz(-.29+.57*k+g*i*.065));};
   poly({p(-1200,-14),p(-1200,14),p(1200,14),p(1200,-14)},12);
   line(p(-1200,8),p(1200,8),2,156);line(p(-1200,14),p(1200,14),2,244);
   flare(p(-450+875*frac(i*.41+k),14),32,252,roll);
  }
 }
 for(double start:{60.87,122.38,150.85})if(t>=start&&t<start+2.33){
  double k=(t-start)/2.33;
  for(int d:{1,-1})for(int j=0;j<9;j++){
   P last;
   for(int i=0;i<=120;i++){
    double x=i*18-1080.,a=x*.007-7*k+j*.22;
    P p=proj(P{x,d*(256+14*j+83*sin(a)+32*sin(2.3*a)+260*pow(k,6)),85*cos(a)}.rz(roll*.38));
    if(i)line(last,p,j==4?4:1.25,j%2?119:222);
    last=p;
   }
  }
 }
 trackDepth=false;
 if((t>=108.24&&t<109.72)||(t>=113.09&&t<116.75)||(t>=185.19&&t<188.62)){
  double dt=t<110?t-108.24:t<118?t-113.09:t-185.19;
  for(int i=0;i<20;i++){
   double k=frac(dt*.37+rand1(i+67)),d=i%2?1:-1;
   auto p=[&](double x,double y){
    return proj(P{d*(230+rand1(i)*640),840-1680*k,360-k*700}+P{x,y,0}.rz(d*(i+.9*dt)).ry(.9*sin(i+dt*3)));
   };
   for(int j=0;j<21;j++){
    double a=j/21.,x=sin(pi*a)*38;
    line(p(0,130-a*257),p(-x,110-a*276),7,7);
    line(p(0,130-a*257),p(x,110-a*276),5,(j%5)?174:59);
   }
   line(p(0,170),p(0,-160),2,242);
  }
 }
 // Shatter across the cut into the next shot.
 if(rush>.22&&!soft&&(sh.t==41.23||sh.t==95.746||sh.t==177.06)){
  double q=pow(u,6);
  for(int i=0;i<16;i++){
   double a=tau*(i+.2*sin(i*7))/16+q*.61;
   auto p=[&](double r,double b){return polar(a+b,r*(1.45-1.2*q));};
   tri(p(470,0),p(1900,.04),p(1900,.25),10);
   line(p(470,0),p(1900,.25),2,211);
  }
 }
}

void Film::type(){
 if(!has)return;
 Cue& c=score[idx]; double dur=c.dur,el=t-c.t,s=el/dur;
 int st=c.style;double dir=idx%2?1:-1;
 auto pos=c.s.find('|');bool dbl=pos!=string::npos;
 bool duet=c.t>121.8&&c.t<122.4;
 double f=(s-.45),vel=dir*(soft?.52:1),extend=min(1.,dur*1.5);
 if(c.t==163.68)dir=-dir;double angle=(st==1?-.14:st==8?.083:st==4?-.075:st==5?.08:st==9?-.11:0)+f*.135*vel;
 double yaw=(st==4?-.33:st==5?.33:.0)+f*.33*vel;
 double sx=st==4?-171:st==5?171:0;
 double sy=st==10?149:st==9?50:st==6?0:20*sin(idx);
 double sc=.951+.151*f*vel+.027*kick;
 if(abs(c.t-163.68)<.002)sy-=37; if(duet){sc*=.62;sy+=c.t<122?-190:178;sx*=.5;angle*=.49;}
 double maxw=(st==4||st==5?961:st==10?1080:st==7?980:1190);
 double h=st==6?392:st==10?165:st==7?187:dbl?265:340;
 double peak=.39+.035*(idx%5),travel=s<peak?(s/peak-1):((s-peak)/(1-peak));
 angle+=.061*travel*vel;
 double enter=pow(sat(1-el/min(.26,dur*.30)),3);
 double out=pow(sat(1-(dur-el)/min(.18,dur*.22)),3);
 double drift=(out-enter)*vel;
 int motion=(idx+st*3)%5;
 if(st==6)motion=0;
 if(soft&&st!=6)motion=3;
 bool hook=c.s.find("wanted|")!=string::npos;
 bool edge=env==10||env==8;
 bool count=st==6&&t>=69.59;
 bool rap=(t>=33.73&&t<60.87)||(t>=103.17&&t<121.87);
 if(hook){
   // Each pair answers the previous phrase from the other side of the scene.
   double hand=c.s.back()==','?-1.:1.;
   motion=t<90?3:t<147?2:4;
   sx=hand*(soft?130.:214.);
   yaw=-hand*.29+travel*.2;
   angle=hand*(soft?.025:.107)-.07*travel;

 }
 if(edge){motion=1;yaw=.33*sin(roll)+.23*travel;sy+=54*travel;angle=-.057*cos(roll);}
 if(count){
   int position=c.s[0]=='o'||c.s[0]=='O'?-1:c.s.find("two")!=string::npos?0:1;
   sx=position*(soft?167:244);
   sy+=position*(soft?24:-38);
   yaw=position*.29;motion=0;
 }
 if(env==9){
   const double side=(sh.t==139.40||sh.t==171.77)?-1.:1.;
   sx=-side*305;sy*=.5;sc*=.87;angle*=.42;yaw*=.47;motion=3;
 }
 if(env==7){sy=st==10?-41:-83;sc*=st==10?.88:.86;angle*=.48;motion=3;}
 if(rap&&c.t>=116.75&&c.t<121.87){
   motion=1;angle=.12*sin(roll);yaw=.37*cos(roll);
   sy+=58*travel;
 }
 if(t>=58.22&&t<59.56){sy-=32;sx=149*(c.t-58.65)*3;motion=0;angle=(c.t-58.65)*.46;}
 if(motion==0)sc*=1+enter*.75+.65*out;
 if(motion==1)sy+=drift*290;
 if(motion==2)yaw+=drift*.89;
 if(motion==3)sx+=drift*470;
 if(motion==4)sc*=1-.75*enter+.45*out,angle+=drift*.38;
 sx+=vel*f*153;sy+=f*63*dir;
 if(!duet&&st!=6&&st!=10){sx+=33*sin(travel*1.92+idx);sy+=26*travel*vel;}
 if(st==6){sc*=.98-.08*travel;angle+=.11*travel;}
 // Place the phrase on a curved surface in the same camera space as the set.
 // Counter-roll and compensate part of the dolly in the reading zone.
 const bool tunnel=env==1||env==4, cityView=env==0||env==6;
 const double cam=atan2(sin(roll),cos(roll));
 const double tilt=duet?.01:.112*sin(cam)+.043*sin(2*cam);
 const double depth=duet?0:560*enter-375*out-86*travel;
 const double rootZ=1250*(pow(zoom,.81)-1)+depth*zoom;
 const double bendAxis=env==7?.025:cityView||edge?.036:tunnel?.12:.19;
 const double arc=(duet?0:bendAxis)*(idx%2?1:-1);
 const double pitch=duet?0:.145*cos(t*.93)+.27*(enter-out);
 const double aim=duet?0:env==7?.12*travel:.24*sin(t*.94+sh.t*.47)+.24*travel;
 const bool wideTilt=st==6||st==8||c.s=="sweater|sleeves"||c.s=="We lived in|a cage,";
 const bool threaded=!cityView&&(obj==1||obj==4||obj==6||obj==8||st==6);
 const double size=(wideTilt?.887:1.)*sc*(duet?.99:st==10?.94:.914)*clamp(pow(zoom,-.1),.91,1.1);
 if(!duet&&st!=10)sy-=dbl?34:15;
 const P baseAnchor=P{sx*.79-dx*(duet?.96:.76),sy-dy*(duet?.98:.79),0}.rz(-roll);
 double lineZ=0;
 auto world=[&](double x,double y,double back=0.){
   double bow=x*x/660.;
   P local=P{x,y+arc*(bow-152),lineZ+back+bow*(tunnel?.17:.25)}
       .ry(yaw*.57+aim).rx(pitch).rz(angle*.67+tilt-roll);
   P point=baseAnchor+P{0,0,rootZ}+local*size;
   // Dolly towards the lens through the legible portion while preserving framing.
   double pull=duet?.31:abs(c.t-136.03)<.001?.279:env==8?.41:env==9?.27:st==10?.43:obj==6?.37:obj==1?.21:obj==8?.29:.139;
   double focus=1.-pull*(1.-pow(travel,4));
   return (point+P{0,0,1250})*focus-P{0,0,1250};
 };
 auto xyz=[&](double x,double y){return proj(world(x,y));};
 for(int row=0;row<1+dbl;row++){
  bool sub=dbl&&!row;
  lineZ=duet?0:sub?88+45*travel:18-19*travel;
  string txt=sub?c.s.substr(0,pos):dbl?c.s.substr(pos+1):c.s;
  int ft=sub?(st==9||st==2||st==7?3:2):(st==2||st==7?1:0);
  if(ft!=1&&ft!=3)for(char &ch:txt)if(ch>='a'&&ch<='z')ch-=32;
  double Ht=sub?(st==9||st==2||st==7?98:68):h;
  double base=sub?-h*.5+((st==7||st==2||st==9)?3:31):dbl?h*.5+85:h*.5;
  if(ft==1)base-=12;
  if(sub&&txt.size()>15)Ht=82;
  double cap=F[ft]['H'].cap,track=sub&&ft==2?(txt.size()>14?16:33):ft==0?10:ft==3?5:6;
  double span=-track;
  for(char ch:txt)span+=F[ft][(int)ch].adv+track;
  double ys=Ht/cap,xs=min(ys*(ft==0?(st==6?1.33:1.25):1),maxw*(sub?.94:1)/span);
  if(ft==1)ys=min(ys,xs*1.34);
  if(sub)ys=min(ys,xs*1.51);
  if(ft==0)ys=min(ys,xs*1.68);
  if(!sub)base-=(Ht-cap*ys)*.80;else base-=13;
  if(sub)base+=max(0.,(h-190)*.17)*(c.s.size()>28);
  if(!sub&&txt.find(char(127))!=string::npos)base+=34;
  if(!sub&&ft==1)base+=21;
  double progression=el/dur;
  double x0=-span*xs*.5;
  if(sub)base-=18;
  if(threaded&&!sub&&st!=10&&!duet){
    // An orbit threaded through the type, with its far half behind the face.
    double radius=span*xs*.5+98;
    for(int j=0;j<88;j++){
      auto point=[&](int n){
        double a=n*pi/88;
        return proj(world(-radius*cos(a),base-ys*cap*.5-128*sin(a),231*sin(a)));
      };
      line(point(j),point(j+1),1.6,j%8==0?225:145);
    }
  }
  if(dbl&&!duet){x0+=(sub?-1:1)*vel*travel*27;base+=travel*(sub?16:-11);}
  if(!sub&&st!=7&&st!=10&&!hook&&cityView&&idx%3!=0){
    double x=span*.5*xs;
    for(double d:{-1.,1.}){
     double a=base-ys*cap-.5*max(0.,h-ys*cap)*.16;
     double l=(1-.87*abs(travel))*min(122.,x*.48);
     line(xyz(d*(x+27),a),xyz(d*(x+27),a+l),2.4,219);
     line(xyz(d*(x+27),a),xyz(d*(x+27-l),a),2.4,219);
     flare(xyz(d*(x+27),a+l),16+11*kick,244,angle);
    }
  }
  if((sub&&!rap&&!edge&&!hook)||(st==10&&!dbl)||(!dbl&&(st==7||st==2))){
    for(int d:{-1,1}){
     double yy=base-ys*cap*.49,x=span*.5*xs+38;
     auto p=xyz(d*x,yy);
     flare(p,24+10*sin(pi*sat(s)),240,angle);
     line(xyz(d*(x+19),yy),xyz(d*(x+70+68*(1-s)),yy),1.6,229);
    }
  }
  if(!sub&&(st==1||st==9||st==5||st==10)&&!edge&&!hook&&env!=9){
   double y=base+18,xx=span*xs*.5;
   tri(xyz(-xx-26,y+8),xyz(xx+25,y-10),xyz(xx*.48,y+6),202);
   line(xyz(-xx+15,y+14),xyz(xx*.76,y+4),1.7,243);
  }
  for(int i=0;i<(int)txt.size();i++){
   Font& g=F[ft][(int)txt[i]];
   double x=x0+g.adv*xs*.5;x0+=xs*(g.adv+track);if(txt[i]==' ')continue;
   double fidx=(i+.5)/txt.size(),delay=dir>0?fidx:1-fidx;
   if(rap||env==7)delay=fidx;
   if(hook)delay=abs(2*fidx-1);
   if(edge)delay=1-fidx;
   double v=sat((el-delay*min(.118,dur*.135))/min(.135,dur*.19));
   double q=sat((dur-el-(1-delay)*min(.072,dur*.09))/min(.099,dur*.14));
   double ap=1-sq(1-v),end=1-sq(1-q),opacity=sat(1.38*ap*end);
   if(opacity<.03)continue;
   double y=base-ys*cap*.5;
   double jmp=(1-ap)-(1-end);
   if(st==8||st==9)y+=sin(i*2+t*4)*ys*cap*.029;
   if(env==7)y+=ys*cap*(jmp*.49+.071*sin(fidx*5+el*3.6));
   else if(edge)y+=jmp*ys*cap*(1.23-fidx);
   else if(rap)y+=jmp*ys*cap*(sub?-.59:.59);
   else if(hook)y+=jmp*ys*cap*(.52+sin(pi*fidx));
   else y+=jmp*ys*cap*(motion==1?.21:.66)*(i%2?1:-1);
   double bend=sin(pi*(fidx-progression))*vel;
   y+=bend*(sub?5:14);
   double wr=1-(1-ap*end)*.54,hr=1+.38*abs(jmp);
   double extra=.033*bend+(st==8?.061*sin(i*3+t*4):0)+jmp*.15;
   auto center=xyz(x,y);
   auto rear=proj(world(x,y,36));
   double lit=sin((x/510.+progression*2.6+roll)*pi);
   double edgeGlow=sat(1.-abs(lit)*3.);
   P X=(xyz(x+1,y)-center).rz(extra)*(xs*wr*K),Y=(xyz(x,y+1)-center).rz(extra)*(ys*hr*K);
   if(st==1||st==9||st==6)Y=Y-X*(.11*ys/xs);
   double det=X.x*Y.y-X.y*Y.x;
   if(abs(det)<.0001)continue;
   double mx=K*center.x+W*.5,my=K*center.y+H*.5;
   double gx=g.adv*.5-g.x,gy=-cap*.5-g.y;
   double l=mx-X.x*gx-Y.x*gy,top=my-X.y*gx-Y.y*gy;
   double ex=X.x*g.w,ey=X.y*g.w,fx=Y.x*g.h,fy=Y.y*g.h;
   int x1=max(0,int(l+min(0.,ex)+min(0.,fx))),x2=min(W,int(l+max(0.,ex)+max(0.,fx)+1));
   int y1=max(0,int(top+min(0.,ey)+min(0.,fy))),y2=min(H,int(top+max(0.,ey)+max(0.,fy)+1));
   double dzdx=(X.z*Y.y-Y.z*X.y)*K/det;
   double dzdy=(Y.z*X.x-X.z*Y.x)*K/det;
   int du=int(65536*Y.y/det),dv=int(-65536*X.y/det);
   bool outline=st==3&&!sub;
   // Extrude along the projected local normal. The light travels over the bevel.
   if(!sub&&ft==0&&opacity>.35){
     for(int slice=4;slice>=1;slice--){
       int ox=lround((rear.x-center.x)*K*slice/4.);
       int oy=lround((rear.y-center.y)*K*slice/4.);
       int tone=slice==4?int(161+55*lit):slice==1?88:27;
       for(int py=max(y1,-oy);py<min(y2,H-oy);py+=2){
         int left=max(x1,-ox),right=min(x2,W-ox);
         int tx=int(65536*(gx+((left-mx)*Y.y-(py-my)*Y.x)/det));
         int ty=int(65536*(gy+((py-my)*X.x-(left-mx)*X.y)/det));
         for(int px=left;px<right;px++,tx+=du,ty+=dv){
           int xx=tx>>16,yy=ty>>16;
           if(unsigned(xx)>=unsigned(g.w)||unsigned(yy)>=unsigned(g.h)||g.d[xx+yy*g.w]<82)continue;
           int at=(py+oy)*W+px+ox;
           if(depthMap[at]<rear.z)pix[at]=tone;
           if(py+oy+1<H&&depthMap[at+W]<rear.z)pix[at+W]=tone;
         }
       }
     }
   }
   double fade=min(1.,sqrt(abs(det)));
   for(int py=y1;py<y2;py++){
    int tx=int(65536*(gx+((x1-mx)*Y.y-(py-my)*Y.x)/det)),ty=int(65536*(gy+((py-my)*X.x-(x1-mx)*X.y)/det));
    for(int px=x1;px<x2;px++,tx+=du,ty+=dv){
     int xx=tx>>16,yy=ty>>16;if(unsigned(xx)>=unsigned(g.w)||unsigned(yy)>=unsigned(g.h))continue;
     int a=g.d[xx+yy*g.w];if(a<30)continue;
     float letterZ=center.z+(px-mx)*dzdx+(py-my)*dzdy;
     int pixel=py*W+px;
     if(depthMap[pixel]>letterZ){
       pix[pixel]=material[pixel];
       continue;
     }
     int face=251;
     if(outline&&a>154)face=21;
     else if(a<120)face=a<67&&!sub&&st!=7?139:4;
     else if(a<128)face=51;
     else if(!sub&&st!=7&&st!=2){
      int ink=sky[((px+shot*193)&2047)+2048*((py+idx*64)&2047)];
      face=clamp(261-(yy*28/g.h)-max(0,ink-174)/2,188,255);
      face=clamp(int(face-20+16*lit+42*edgeGlow+16*cos(yy*.032+roll)),154,255);
      if(a<149)face=a<137?252:131;
      if(rap&&ink>222&&hash1(px+py*W+idx*33)%11<2)face=54;
     }
     if(!outline&&a>=130&&st!=7){
      double dist=abs(progression*1.68-.33-(px*1./W-.17*(py*1./H-.5)));
      if(dist<.18)face=clamp(face-int((.18-dist)*248),148,255);
     }
     // Contact shadow falls away from the upper-left key light.
     if(px>11&&py>8&&depthMap[pixel-8*W-11]>letterZ)face=face*69/100;
     int alpha=int(min(1.,(a-30)*.075)*opacity*256);
     auto& dest=pix[py*W+px];dest+=((face-dest)*alpha)>>8;
    }
   }
  }
  if(threaded&&!sub&&!duet&&st!=10){
    double radius=span*xs*.5+98;
    auto front=[&](double a){
      return proj(world(radius*cos(a),base-ys*cap*.5+(ys*cap*.59+29)*sin(a),-184*sin(a)));
    };
    for(int j=0;j<100;j++){
      double a=j*pi/100;
      line(front(a),front(a+pi/100),1.3+sin(a),j%12?194:242);
    }
    auto spark=front(pi*(.5+.47*travel*dir));
    flare(spark,32+18*kick,255,roll);
    for(int d:{-1,1}){
      auto a=front(pi*(.5+d*.42));
      disc(a,6,247);circle(a,12,1,212);
    }
  }
 }
}
// Faceted shards and a twisted metal band occupy both sides of the lyric plane.
void Film::veil(){
 double speed=soft?.36:1.;
 double a=age*speed+shot*1.71;
 if(env==0||env==6||obj==3||(obj==7&&env!=7)){
  for(int n=0;n<(has?5:8);n++){
   double p=frac(rand1(shot*21+n)+age*speed*.27);
   double side=n%2?1:-1;
   double x=side*(231+rand1(n+shot*13)*565)+104*sin(a*1.7+n);
   P center{x,(p-.5)*1660,460*cos(p*pi+1.1*n)-60};
   double r=22+rand1(shot+n*61)*40;
   auto q=[&](double x,double y,double z){
    return proj(center+P{x,y,z}.ry(n+a*2.14).rz(.64*side+.5*sin(a+n))*r);
   };
   auto tip=q(0,-2.36,0),base=q(0,1.72,0);
   for(int j=0;j<5;j++){
    double b=tau*j/5,e=tau*(j+1)/5;
    P l=q(.52*cos(b),0,.52*sin(b)),h=q(.52*cos(e),0,.52*sin(e));
    tri(tip,l,h,clamp(int(105+98*cos(b+2.14*a+n)),7,236));
    tri(base,h,l,clamp(int(92-81*cos(b+2.14*a+n)),9,219));
    line(l,tip,j==0?2:1,231);line(l,h,1.35,247);
   }
  }
 }
 if((env==1||env==2||env==4)&&obj==0&&!soft){
  auto vertex=[&](double b,double k){
   double twist=b*3+a*2.7;
   double r=527+16*k*cos(twist);
   return proj(P{r*cos(b),r *.54*sin(b)+16*k*sin(twist),380*sin(b+a)+103*cos(b*2+a)}
     .rz(.34*sin(a*.82)));
  };
  for(int j=0;j<180;j++){
   double b=j*tau/180,e=(j+1)*tau/180;
   auto l=vertex(b,-1),h=vertex(b,1),m=vertex(e,-1),n=vertex(e,1);
   int c=clamp(int(102+97*sin(6*b+4*a)),15,211);
   tri(l,h,m,c);tri(h,m,n,c);
   line(l,m,2,243);line(h,n,1.4,34);
  }
 }
}
// Integrate bright regions towards the source at one eighth resolution.
void Film::shafts(){
 const int w=W/8,h=H/8;
 vector<float> source(w*h),rays(w*h);
 double x0=w*(.5+dx/1600+.21*cos(t*.91+shot));
 double y0=h*(.43+dy/900-.27*sin(t*.64+shot));
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int k=j*8*W+i*8;
  source[j*w+i]=max(0,(pix[k]+pix[k+4]+pix[k+W*4]+pix[k+W*4+4])/4-136);
 }
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  double sum=0;
  for(int n=0;n<19;n++){
   double f=.024*n;
   int x=clamp(int(mix(i,x0,f)),0,w-1),y=clamp(int(mix(j,y0,f)),0,h-1);
   sum+=source[y*w+x]*(1-f);
  }
  rays[j*w+i]=min(57.,sum*(.035+.009*kick));
 }
 for(int j=0;j<H;j++){
  int y=min(j/8,h-1),y1=min(y+1,h-1);
  auto at=[&](int x){return mix(rays[y*w+x],rays[y1*w+x],(j%8)*.125);};
  double l=at(0);
  for(int i=0;i<w;i++){
   double r=at(min(w-1,i+1));
   for(int k=0;k<8;k++){
    U &v=pix[j*W+i*8+k];
    v+=int(mix(l,r,k*.125)*(255-v)/255.);
   }
   l=r;
  }
 }
}

void Film::post(){
 int w=W/8,h=H/8;vector<int> v(w*h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int q=0;for(int y=0;y<8;y+=2)for(int x=0;x<8;x+=2)q+=max(0,pix[(j*8+y)*W+i*8+x]-170);
  v[j*w+i]=q;
 }
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int a=0;for(int k=-4;k<=4;k++)a+=v[j*w+clamp(i+k,0,w-1)]*(5-abs(k));
  bloom[j*w+i]=a/400;
 }
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int a=0;for(int k=-4;k<=4;k++)a+=bloom[clamp(j+k,0,h-1)*w+i]*(5-abs(k));
  v[j*w+i]=a*(soft?.047:.029);
 }
 // Expose the analogue clock and the lake on different colour curves.
 // Keep the last stop neutral so that type and specular light stay legible.
 const int tide[7]={0x020712,0x0A1632,0x103F63,0x147D8F,0x55DAD5,0xFFE3B0,0xFFF9F2};
 const int sunrise[7]={0x070813,0x17132E,0x512444,0xAE3C48,0xFD8456,0xFFDC93,0xFFFFEC};
 const int sapphire[7]={0x03040F,0x141143,0x252BA4,0x4739DA,0xBC6CE8,0xF6BD91,0xFFFCF3};
 const int ice[7]={0x010314,0x0B1649,0x123F97,0x098CCA,0x66CFE6,0xC0F5FF,0xFFFDF4};
 const int night[7]={0x060611,0x160F24,0x580B26,0xAB1428,0xFF4842,0xFFB378,0xFFFFED};
 const int* colors=palettes[pal];
 if(env==7)colors=pal==5?sunrise:pal==4?tide:pal==1?ice:colors;
 if(env==9&&pal==3)colors=sapphire;
 if(env==10&&pal==0)colors=night;
 if(t>163.67&&pal==5)colors=sunrise;
 const int *from=env==7&&sh.t==156.42?tide:colors;
 double dissolve=smooth(age/1.17);
 auto stop=[&](int i,int bits){
   return mix((from[i]>>bits)&255,(colors[i]>>bits)&255,dissolve);
 };
 int lut[512][3];
 for(int i=-128;i<384;i++){
  double p=clamp(i*6./255,0.,5.9999);int a=p;for(int k=0;k<3;k++){
   int n=(2-k)*8;lut[i+128][k]=int(mix(stop(a,n),stop(a+1,n),p-a));
  }
 }
 if(rush>.065&&!soft){
   vector<U> orig=pix;
   int amount=min(140,int(rush*123));
   int a=1+int(12*rush);
   for(int j=0;j<H;j++){
    int b=(j-H/2)*a/440;
    for(int i=0;i<W;i++){
     int x=(i-W/2)*a/440;
     int q=j*W+i,f=b*W+x;
     pix[q]+=((orig[q-f]+orig[q-2*f]+orig[q-3*f]-3*pix[q])*amount)>>10;
    }
   }
  }
  // Horizontal lens streaks over bright features.
  for(int j=0;j<h;j++){
    int sum=0;
    for(int i=0;i<w;i++){
      sum=(sum*15)/16+max(0,int(bloom[j*w+i])-33);
      v[j*w+i]+=sum/43;
    }
  }
  for(int j=0;j<h;j++){
    double scatter=0;
    for(int i=w-1;i>=0;i--){
      scatter=.936*scatter+max(0,int(bloom[j*w+i])-26);
      v[j*w+i]+=int(scatter*.037);
    }
  }
  double tear=((t>=7.45&&t<12)||(t>147.47&&t<149.82)||(t>205.7))?1:.0;
 double fault=env==7||env==9?0.:tear*.092+impulse*(has?.077:.25);
 double val=1.;if(t>212.8)val=sat((213.216-t)*2.404);
 int ab=round((.44+1.2*kick+fault*7)*K);
 vector<int> vig(W);for(int i=0;i<W;i++)vig[i]=int(30*sq((i-W*.5)/(W*.5)));
 for(int j=0;j<H;j++){
  auto row=&pix[j*W];
  int off=0;
  if(fault>.06){
   double k=rand1((j/15)+seed);if(k>.91)off=int((k-.955)*W*2.2*fault);
   off+=int((rand1(j/3+seed)-.5)*fault*9);
  }
  int yv=18*sq((j-H*.5)/(H*.5))+int(tear*11*(j%3==0));
  auto out=&rgb[j*W*3];int b=min(h-1,j/8)*w;
  unsigned rng=hash1(j+seed*123);
  for(int i=0;i<W;i++){
   rng=rng*1664525+1013904223;
   int x=clamp(i+off,0,W-1);
   int n=(int(rng>>27)-16)*(tear?.61:.32);
   int lum=row[x],r=row[clamp(x-ab,0,W-1)],bl=row[clamp(x+ab,0,W-1)];
   if(invert)lum=255-lum,r=255-r,bl=255-bl;
   int d=128+n+min(81,v[b+min(w-1,i/8)])-((vig[i]+yv)*(296-lum)>>8)+int(impulse*18);
   *out++=lut[d+((r+lum)>>1)][0]*val;
   *out++=lut[d+lum][1]*val;
   *out++=lut[d+((bl+lum)>>1)][2]*val;
  }
 }
}
void Film::render(double T){
 t=T;seed=int(t*48)*849;beat=(t-20.193)/B;phase=frac(beat+.007);kick=exp(-phase*7);
 shot=0;while(shot+1<shots.size()&&shots[shot+1].t<=t)shot++;
 sh=shots[shot];env=sh.env;obj=sh.obj;pal=sh.pal;age=t-sh.t;len=shots[shot+1].t-sh.t;u=age/len;
 idx=-1;while(idx+1<score.size()&&score[idx+1].t<=t)idx++;
 has=idx>=0&&score[idx].s!="-";soft=t>=147.45&&t<163.55;
 if(t<11.95||soft||env==7)kick*=.24;
 impulse=exp(-age*15)*(soft?.22:1);
 rush=pow(u,7)+impulse*.35;
 double z=.52*u+.36*(1-pow(1-u,3))+.12*pow(u,6);
 roll=mix(sh.roll,sh.endroll,z)*pi/180+sin(u*pi)*.038;
 zoom=mix(sh.zoom,sh.z2,z)*(1+.035*kick+.06*impulse);
 dx=sh.dx*(1-u*1.5)+sin(t*1.52)*30;dy=sh.dy*(1-u*1.7)+cos(t*2.07)*24;
 if(env==9){
   double move=.68*u+.32*smooth(u);
   roll=mix(sh.roll,sh.endroll,move)*pi/180;
   zoom=mix(sh.zoom,sh.z2,move);
   dx=sh.dx*(1.-move);dy=sh.dy*(1.-move);
   rush*=.25;
 }else if(sh.t>=7.45&&sh.t<178.68&&env!=7){
   if(sh.t!=121.87)roll*=.74;
   rush*=.62;dx*=.78;dy*=.78;
 }
 if(env==7){
   dx=sh.dx*(1-u*1.5)+sin(t*.73)*15;dy=0;
   zoom=mix(sh.zoom,sh.z2,.76*u+.24*smooth(u));
   roll=0;
 }
 if(t>=116.75&&t<121.87){
   double p=(t-116.75)/5.12;
   roll=(10+260*(p*.74+.26*p*p))*pi/180;
   dx=115*cos(roll);dy=87*sin(roll);
 }
 invert=(age<.052&&(sh.t==20.19||sh.t==58.65||sh.t==95.746||sh.t==163.68||sh.t==205.76));
 std::fill(depthMap.begin(),depthMap.end(),0.f);
 if(env==7){
   // Rays sample the full canvas before the reflection is composited.
   std::fill(pix.begin()+waterline()*W,pix.end(),0);
   shore();
 }
 else{
  skybox();
  if(env==0||env==6)city();
  if(env==1||env==4)church();
  if(env==8)stairs();
  if(env==9)dial();
  if(env==10)fall();
 }
 P at={0,0,0};double a=age*(soft?.4:1.24)+shot*1.43;
 trackDepth=true;
 if(obj==1||obj==4||obj==6||obj==8){
  double rad=obj==8?391:obj==4?331:290;
  double ratio=(obj==4||obj==8?.39:.93);
  orbit(at,rad,a*.48,sin(a)*ratio,cos(a*.68)*ratio,obj==1?1:0);
  if(obj==6||obj==8)orbit(at,rad*1.23,-a*.63,cos(a*.84)*1.29,1.18*sin(a),2);
 }
 trackDepth=false;
 if(obj==3||obj==7||obj==8)swarms();
 if(obj==5){
  trackDepth=true;
  for(int j=4;j>=0;j--)orbit(P{0,0,j*467.-560*u},382,-a*.4+j*.27,sin(a)*.25,.21*cos(a+j),j%3?2:0);
 }
 trackDepth=false;
 if(obj==2||obj==3||obj==4||obj==7||obj==8){
   double r=obj==2?497:obj==3?329:obj==4?246:obj==7?211:311;
   double depth=120*(.5-u);
   P cp{obj==7?(shot%2?360.:-360.)*(1.3-u):0.,obj==7?253-499*u:cos(2*a)*37,depth};
   moth(cp,r,(-.23+.49*u)*(shot%2?1:-1),.11+.98*sq(sin((soft?1.7:3.665)*t+1.1))+.06*kick);
 }
 if(env!=9&&((t>=178.68&&t<185.19)||(t>=91.76&&t<94.1)||(t>=27.05&&t<30.48))){
   double clock=t-178.35;
   double speed=(t<94.1?12:18);
   double r=clock*speed;
   double spin=clock*.85+(t>=178.68?1.1:shot*1.1);
   double fracture=t>=178.68?smooth((t-182.62)/2.57):0;
   auto key=[&](double k,double h,double d,int id){
    double v=k-r,z=46*v-950;
    double a=v*.053+spin;
    double x=cos(a)*(630+h),y=sin(a)*(385+h)+60;
    double split=fracture*(.42+.95*rand1(id));
    double fan=fracture*2.63*sin(id*5.3);
    P pt=P{x*(1+split),y*(1+split),z+d+split*374}.rz(.33*roll+fan);
    return (pt*(1050/(1250+pt.z)))+P{dx*.32,dy*.42};
   };
   for(int i=112;i>=1;i--){
    int id=i+floor(r);
    double k=id,q=id+.94;
    int pitch=(id%7+7)%7;
    double act=exp(-sq((i-11-27*frac(beat*1.5))/2.1));
    int face=215-i*1.16+31*act;
    auto p=[&](double a,double b,double z=0.){return key(a,b-act*36,z,id);};
    poly({p(k,-116),p(q,-116),p(q,135),p(k,135)},face);
    poly({p(k,-116),p(k,135),p(k,135,-12),p(k,-116,-12)},26);
    line(p(k,-116),p(q,-116),1.6,239);
    if(pitch!=2&&pitch!=6){
     poly({p(q-.27,-16,-21),p(q+.34,-16,-21),p(q+.34,135,-21),p(q-.27,135,-21)},9);
     line(p(q-.27,-16,-21),p(q-.27,135,-21),1.1,98);
    }
    if(i%7==0&&act>.48)flare(p(k,-116),46,253,roll);
    if(fracture<.42)for(int h:{-173,164,197})line(key(k,h,0,id),key(k+1,h,0,id),1.3,182);
   }
 }
 drama();if(env!=7&&env!=10&&env!=9&&env!=8)debris();
 trackDepth=true;
 veil();
 trackDepth=false;
 shafts();
 if(has){
  double cx=score[idx].style==4?-.29:score[idx].style==5?.29:0;
  for(int j=0;j<H;j++){
   int yy=int((j-H*.5)*650./H);U* r=&pix[j*W];
   for(int i=0;i<W;i++){
    int xx=int((i-W*(.5+cx*.5))*494./W);
    int l=clamp(167-((xx*xx+yy*yy)>>9),0,165);
    if(env==9){
      double side=(sh.t==139.40||sh.t==171.77)?-1.:1.;
      l=214-166*smooth(.45+side*(i*1./W-.5)*2.36);
    }
    int at=j*W+i;
    if(depthMap[at]>0){
     // Preserve contrast on opaque surfaces as they approach the lens.
     double light=sat((depthMap[at]*1250-0.75)*1.8);
     r[i]=material[at]*(.69+.31*light);
    }else r[i]=r[i]*(256-l)>>8;
   }
  }
  if(t>=122.38&&t<123.09){idx--;type();idx++;}
  type();
 }
 if(env==7)reflection();
 cut();
 post();
}
int main(int argc,char**argv){
 ifstream file("glyph",ios::binary);for(auto& font:F)for(int j=32;j<128;j++){
  Font& g=font[j];file.read((char*)&g,24);g.d.resize(g.w*g.h);file.read((char*)g.d.data(),g.d.size());
 }
 ifstream("sky",ios::binary).read((char*)sky,sizeof sky);
 ifstream cues("lyrics.txt");Cue c;while(cues>>c.t>>c.style){getline(cues,c.s);c.s=c.s.substr(1);
 for(const string h:{string("å"),string("Å")}){auto at=c.s.find(h);if(at!=string::npos)c.s.replace(at,2,string(1,char(127)));}score.push_back(c);}
 for(int j=0;j+1<score.size();j++){score[j].dur=score[j+1].t-score[j].t;if(abs(score[j].t-121.87)<.001)score[j].dur=1.22;assert(score[j].dur>0);}
 ifstream scenes("camera.txt");Shot a;while(scenes>>a.t>>a.env>>a.obj>>a.pal>>a.roll>>a.endroll>>a.zoom>>a.z2>>a.dx>>a.dy)shots.push_back(a);
 for(int i=1;i<shots.size();i++)assert(shots[i].t>shots[i-1].t);
 int fps=atoi(argv[1]),start=atoi(argv[2]),end=atoi(argv[3]),threads=atoi(argv[4]);
 vector<Film> pool(threads);double t0=omp_get_wtime();
 for(int i=start;i<end;i+=threads){
  #pragma omp parallel for num_threads(threads)
  for(int j=0;j<threads;j++)if(i+j<end)pool[j].render((i+j)*1./fps);
  for(int j=0;j<threads&&i+j<end;j++)fwrite(pool[j].rgb.data(),3,N,stdout);
  if((i-start)%(threads*20)==0)fprintf(stderr,"%d %.2f fps\n",i,(i-start+threads)/(omp_get_wtime()-t0));
 }
 return 0;
}
