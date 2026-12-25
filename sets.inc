// Set 7: the horizon is a plane mirror with displacement from a travelling wave field.
int Film::waterline() const {
 return int(H*(.735+.025*sin(t*.94)+.016*cos(t*1.33)));
}
void Film::shore(){
 const double y0=(waterline()-H*.5)/K;
 double x0=dx*1.12,yc=y0-247+66*cos(t*.84),r=143*zoom;
 // High clouds scatter the sun, distant ridges cut its lower edge.
 for(int j=0;j<waterline();j+=2){
   double y=(j-H*.5)/K;
   int row=(int(y*1.14+t*11)+4096)&2047;
   for(int i=0;i<W;i+=2){
    double x=(i-W*.5)/K;
    int col=int(x*.86+4096-t*26)&2047;
    double cloud=sky[row*2048+col]-123;
    double haze=116*exp(-sq((y-y0)/174));
    double d=sq(x-x0)+sq(y-yc);
    int l=clamp(int(19+cloud*.36+haze+162/(1+d/(r*r*1.9))),2,246);
    if(d<r*r)l=clamp(int(248+cloud*.1),195,255);
    int id=j*W+i;
    pix[id]=pix[id+1]=pix[id+W]=pix[id+W+1]=l;
   }
 }
 P sun{x0,yc};
 for(double f:{1.07,1.11,1.44})circle(sun,r*f,1.24,201);
 flare(sun+polar(t*.57,r*1.11),64,252,.17);
 for(int k=0;k<4;k++){
  P prev,foot;
  for(int i=-201;i<=201;i++){
   double x=i*4.,q=x+age*(12+13*k)+k*960+dx*.31;
   double sum=0;
   for(int octave=0;octave<6;octave++){
    double phase=q*(1<<octave)/239;
    int n=floor(phase);
    sum+=mix(rand1(n),rand1(n+1),frac(phase))*pow(.58,octave);
   }
   double height=(.2+sq((x-x0)/833))*(55+76*sum)*(1-k*.142);
   P ridge{x,y0-height-24*(3-k)},ground{x,y0+3};
   if(i!=-201){poly({prev,ridge,ground,foot},91-25*k);line(prev,ridge,.99,166-31*k);}
   prev=ridge;foot=ground;
  }
 }
 for(int j=0;j<100;j++){
  double x=-880+1760*frac(rand1(j+9)+t*.011),p=frac(rand1(j+555)+t*.053);
  double y=y0-708*p;
  if(j%12==0)flare({x,y},19*sin(pi*p),237,.16*t);
  else disc({x,y},2*sin(pi*p),171);
 }
 // Two small silhouettes follow crossing paths above the ridges.
 for(int j=0;j<2;j++){
   double q=age*.54+pi*j;
   P p{565*sin(q),-217+65*cos(2*q+.6*j),125+157*sin(q)};
   moth(p,47+20*j,.32*cos(q),.15+.92*sq(sin(t*5+j)));
 }
}
void Film::reflection(){
 const int water=waterline();
 for(int j=water;j<H;j++){
  double d=(j-water)*1./(H-water);
  double v=sin(34*sqrt(d)+t*2)*3+d*rand1(j)*15;
  int row=clamp(water-1-int((j-water)*1.57+v*K),0,water-1);
  int n=(int(5000+d*468-29*t)&2047)*2048;
  int wobble=int(K*(sin(116*d+6*t)*6+v*2.8));
  for(int i=0;i<W;i++){
    int flow=sky[n+((int(3127+i*.55/K+t*39))&2047)]-126;
    int x=clamp(i+wobble+int(flow*K*(.041+d*.23)),0,W-1);
    double glint=flow>72?(.45+d*.27)*(flow-72):0.;
    pix[j*W+i]=clamp(int(10+pix[row*W+x]*(.69-.37*d)+glint),2,245);
  }
 }
 line({-800,(water-H*.5)/K},{800,(water-H*.5)/K},1,216);
}

// Set 8: ascending stone flights turn around a narrow shaft of light.
void Film::stairs(){
 double fly=age*1.46+u*u*2.7,spin=fly*.48;
 auto step=[&](double i,double r,double y){
   double a=(i-fly)*.204+spin;
   return proj(P{r*cos(a),349-(i-fly)*42+y,270+r*sin(a)}.rx(-.13));
 };
 for(int h=0;h<9;h++){
   double z=2820-314*h+310*frac(fly);
   auto q=[&](double x,double y){return proj(P{x,y,z}.rz((8-h+frac(fly))*.074));};
   double w=202+34*h,top=-430-36*h;
   if(h==0)poly({q(-w,top),q(w,top),q(w,490),q(-w,490)},251);
   for(int d:{-1,1}){
     line(q(w*d,top),q(w*d,900),h==0?9:2,219-11*h);
     line(q(w*d,top),q(0,top),h==0?11:2,219-11*h);
     flare(q(w*d,top),15+2*h,223,roll);
   }
 }
 trackDepth=true;
 for(int d=0;d<2;d++){
  spin+=pi;
  for(int j=-10;j<=34;j++){
   double i=j+floor(fly),end=i+.96;
   int c=clamp(int(128+91*sin((i-fly)*.204+spin)),28,233);
   auto a=step(i,359,0),b=step(i,720,0),e=step(end,720,0),f=step(end,359,0);
   tri(a,b,e,c);tri(a,e,f,c);
   poly({a,f,step(end,359,46),step(i,359,46)},24);
   poly({a,b,step(i,720,46),step(i,359,46)},c/3);
   line(a,b,1.8,254);line(a,f,1.25,205);
   if(j%2==0){
     auto p=step(i,710,-152);
     line(b,p,3,142);line(p,step(i+2,710,-152),2.5,243);
     flare(p,21,243,roll);
   }
  }
 }
 trackDepth=false;
}

// All dial geometry shares a plane and a physical spindle. Move the whole
// dial beside the words without moving the camera used to lay out text.
P Film::dialPoint(double angle,double radius) {
 const double pitch=.29*sin(t*.77),yaw=.38*cos(t*.81);
 const P local=polar(angle,440*radius).ry(yaw).rx(pitch);
 const double side=(sh.t==139.40||sh.t==171.77)?-1.:1.;
 const P slide=has?P{side*(410+44*sin(t*.85)),42*cos(t*.7)}:P{};
 return proj(local)+slide;
}
void Film::dial(){
 auto at=[&](double a,double r){return dialPoint(a,r);};
 const double light=t*.62;
 const P pin=at(0,0);
 auto ring=[&](double r,double w,int c){
   P prev=at(0,r);
   for(int j=1;j<=180;j++){P q=at(tau*j/180,r);line(prev,q,w*zoom,c);prev=q;}
 };
 auto cap=[&](double r,int c){
   P prev=at(0,r);
   for(int j=1;j<=72;j++){P q=at(tau*j/72,r);tri(pin,prev,q,c);prev=q;}
 };
 // Fixed chapter ring and twelve panes, lit by a travelling highlight.
 for(int i=0;i<240;i++){
   double b=i*tau/240,e=(i+1)*tau/240;
   int l=47+17*cos(12*b)+14*cos(b-light);
   poly({pin,at(b,.915),at(e,.915)},l);
   poly({at(b,.915),at(e,.915),at(e,1.16),at(b,1.16)},13);
 }
 for(int i=0;i<12;i++){
   double a=i*tau/12;
   auto petal=[&](int j,double side){
     double q=j/32.;
     return at(a+side*.191*sin(q*pi),.14+.735*q);
   };
   for(int k=0;k<32;k++)for(int d:{-1,1}){
     auto h=petal(k,d),n=petal(k+1,d);
     int l=75+22*d+22*cos(2*a-light+k*.06);
     poly({h,n,petal(k+1,0),petal(k,0)},l);
     line(h,n,1.7*zoom,154);
   }
   line(at(a,.14),at(a,.875),2*zoom,22);
 }
 for(int i=0;i<60;i++){
   double b=i*tau/60;
   line(at(b,i%5?1.035:.958),at(b,1.106),zoom*(i%5?2.4:7.),i%5?172:249);
   if(i%15==0)flare(at(b,1.106),21*zoom,245,roll+b);
 }
 ring(.147,2,180);ring(.914,4,213);ring(1.146,4,235);ring(1.174,1.5,164);
 // A beat advances the long hand, and the short hand is geared to it.
 double p=frac(beat),ticks=floor(beat)+.31*p+.69*(1-pow(1-p,4));
 double longAngle=tau*ticks/15-.38;
 for(int i=0;i<2;i++){
   double theta=i?longAngle/12-2.53:longAngle;
   double half=i?.040:.024,head=i?.617:.992;
   auto hand=[&](double x,double y){return at(theta+atan2(y,x),hypot(x,y));};
   P tip=hand(head,0),back=hand(-.128,0);
   P left=hand(.21,-half),right=hand(.21,half);
   tri(left,tip,back,252);tri(right,tip,back,184);
   for(P v:{left,right}){line(v,tip,3*zoom,6);line(v,back,3*zoom,6);}
   line(back,tip,1.65*zoom,242);
 }
 cap(.084,8);ring(.074,2.6,236);cap(.043,204);cap(.023,24);
}

// Set 10: looking down the urban canyon. Parapets pass the camera at different depths.
void Film::fall(){
 double shift=t>=116.75&&t<121.87?(t-116.75)*1.73:u*4.2;
 for(int j=13;j>=-1;j--){
  double v=j-frac(shift),z=v*492+175;
  int layer=j+floor(shift);
  for(int k=0;k<4;k++){
   double angle=k*pi*.5+.087*v;
   auto q=[&](double x,double y,double dz=0.){return proj(P{x,y,z+dz}.rz(angle));};
   double y=376+158*rand1(layer*4+k),x=213*sin(k*3+layer*7);
   int base=clamp(int(13+6*v),8,119);
   poly({q(x-369,y),q(x+369,y),q(x+369,y,470),q(x-369,y,470)},base+26);
   for(int a=-7;a<=7;a++)for(int b=0;b<7;b++){
     double l=x+a*49;
     int col=rand1(layer*319+k*127+a*37+b)>.78?211:base;
     line(q(l-14,y,b*61+30),q(l+14,y,b*61+30),max(.9,6700/(1250+z)),col);
   }
   poly({q(x-369,y),q(x+369,y),q(x+369,y+570),q(x-369,y+570)},base);
   line(q(x-369,y),q(x+369,y),1.8,225);
   for(int n=0;n<5;n++){
     double xx=x+rand1(n+77*k+layer*104)*550-270;
     poly({q(xx,y+33),q(xx+51,y+33),q(xx+51,y+114),q(xx,y+114)},base+12);
     line(q(xx,y+33),q(xx+51,y+33),1.35,135);
   }
  }
 }
}

// Brief match wipes straddle selected cuts. Both sides are evaluated from song time.
void Film::cut(){
 for(double hit:{12.04,33.73,60.87,76.01,95.746,123.70,149.82,163.68,178.68,201.48}){
  double dt=t-hit;
  if(dt<-.163||dt>.164)continue;
  double q=dt/.164,f=pow(1.-abs(q),2);
  if(hit==76.01||hit==149.82||hit==201.48){
    for(int k=0;k<16;k++){
      double y=1160*q+104*sin(.7*k+t*12);
      double w=6+18*rand1(k);
      line({-1000,y+4*k},{1000,y-8*k},w,k%3?205:249);
    }
  }else if(hit==60.87||hit==163.68||hit==12.04){
    double a=hit==12.04?.5:-.4;
    for(int j:{-1,1}){
     auto p=[&](double x,double y){return P{x,y*j}.rz(a+.27*q);};
     double y=920*pow(abs(q),1.42);
     poly({p(-1220,y),p(1220,y),p(1220,1400),p(-1220,1400)},7);
     line(p(-1220,y),p(1220,y),3.,231);
     line(p(-1220,y+11),p(1220,y+11),1.6,161);
    }
  }else{
    for(int k=0;k<7;k++){
      double x=q*1950+(k-3)*217;
      auto p=[&](double X,double Y){return P{X,Y}.rz(-.51+q*.12);};
      double w=(.34+.58*f)*(k%2?96:115);
      poly({p(x-w,-1100),p(x+w,-1100),p(x+w,1100),p(x-w,1100)},k%3?9:175);
      line(p(x+w,-1100),p(x+w,1100),3.6,232);
    }
  }
 }
}
