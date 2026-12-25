struct Key{double t;int shape,color;double size,angle;};
vector<Key> keys;
vector<double> words[400];
void Film::render(double T){
 t=T;seed=int(48*t)*849;beat=(t-20.193)/B;phase=frac(beat);kick=0;
 idx=-1;while(idx+1<score.size()&&score[idx+1].t<=t)idx++;
 has=idx>=0&&score[idx].s!="-";soft=t>=149.48&&t<163.68;
 int n=0;while(keys[n+1].t<=t)n++;
 Key a=keys[n],b=keys[n+1];
 age=t-a.t;len=b.t-a.t;u=age/len;
 double e=smooth(u),g=smooth(smooth(u));
 double flow=mix(e,g,.2+.6*rand1(n+84));
 for(int i=0;i<7;i++){
  int col=0;
  for(int bit:{0,8,16})col|=int(mix((palettes[a.color][i]>>bit)&255,(palettes[b.color][i]>>bit)&255,e))<<bit;
  grade[i]=col;
 }
 env=2;obj=0;shot=0;sh={};pal=0;invert=false;impulse=0;rush=0;
 double impulseTime=1e4;
 for(auto k:keys)impulseTime=min(impulseTime,abs(k.t-t));
 double accent=exp(-sq(impulseTime/.184));
 zoom=mix(a.size,b.size,e)+.035*sin(t*1.63)+.045*accent;
 roll=mix(a.angle,b.angle,e)*pi/180+.092*t;
 dx=88*sin(t*.74)+39*cos(t*1.41);dy=49*cos(t*.89);
 fill_n(depthMap.begin(),N,0.f);skybox();
 // Same 24 ribs and vertex addresses from start to end.
 auto shape=[&](int mode,double h,double q,double w,double i){
  double s=sin(q*pi),r=105+491*q;
  switch(mode){
   case 0:return P{r,w*42*s,16*sin(6*h+t)};
   case 1:return P{48+530*q,w*77*s,135*sin(pi*q+.8*t+i*.75)};
   case 2:return P{170+570*q,w*64*(1-abs(q*2-1)),(q-.5)*630+112*cos(3*h+t)};
   case 3:return P{315+116*q,w*(28+34*q),1450-2150*q}.rz(q*2.47);
   case 4:return P{350+185*sin(3*h+q*4+t),w*43*s,420*cos(h*2+q*3-t)}.rz(q*1.09);
   case 5:return P{280+q*291+55*cos(4*h+t),w*41*s,246*sin(2*h+q*6+t)}.rz(q*1.82);
   default:return P{439+46*s,w*19,930-1470*q}.rz(.22*s);
  }
 };
 double pitch=.42*sin(t*.83),yaw=.49*cos(t*.57);
 auto space=[&](P p){return proj(p.ry(yaw).rx(pitch));};
 trackDepth=true;
 for(int i=0;i<24;i++){
  double h=i*tau/24+t*.184;
  double f=mix(flow,smooth(u+.106*sin(i*.52)*sin(pi*u)),.51);
  auto point=[&](double q,double w){
   return space((shape(a.shape,h,q,w,i)*(1-f)+shape(b.shape,h,q,w,i)*f).rz(h));
  };
  P l=point(0,-1),m=point(0,0),r=point(0,1);
  for(int j=1;j<=32;j++){
   double q=j/32.;
   P L=point(q,-1),M=point(q,0),R=point(q,1);
   double shine=pow(.5+.5*cos(h*3+t*1.9+q*5),9);
   int tone=82+42*sin(h*4+q*4+t)+121*shine;
   poly({l,m,M,L},tone);poly({m,r,R,M},tone/3+14);
   line(l,L,1.7,145+94*shine);line(r,R,1.1,99);
   line(m,M,1.3,157+85*shine);
   l=L;m=M;r=R;
  }
 }
 trackDepth=false;
 // Spun filaments trace the moving silhouette and open into a double helix.
 for(int k=0;k<3;k++){
  P prev;
  for(int j=0;j<=440;j++){
   double h=tau*j/440.;
   double ripple=sin(h*3+t+k*.29);
   P p=space(P{478.+k*18+47*ripple,0,115*sin(2*h+t+k*.21)}.rz(h));
   if(j)line(prev,p,k==1?2.1:.95,k==1?223:142);
   if(j%110==0&&k==1)flare(p,36,250,h+roll);
   prev=p;
  }
 }
 for(int i=0;i<190;i++){
   double z=frac(rand1(i)+t*(.026+.03*rand1(i+420)));
   P p=proj(polar(i*2.4+.045*t,230+rand1(i+42)*1350)+P{0,0,1500-2280*z});
   double r=sin(pi*z)*rand1(i*19);
   if(i%12==0)flare(p,23*r,233,t*.57);else disc(p,2.4*r,205);
 }
 // Restore the original glass dial as the radial ribs flatten.
 double glass=0;
 for(auto k:keys)if(k.shape==0)
   glass=max(glass,smooth((1.54-abs(t-k.t))/.85));
 if(t<3.32)glass=1;
 if(glass>0){
   auto base=pix;
   dial();
   for(int j=0;j<N;j++){
     pix[j]=round(mix(base[j],pix[j],glass));
     if(glass>.01)depthMap[j]=0;
   }
 }
 shafts();
 double text=0;
 for(int j=max(0,idx-1);j<=min(idx+1,int(score.size())-2);j++)if(score[j].s!="-")
  text=max(text,smooth((t-score[j].t+.35)/.48)*smooth((score[j+1].t+.35-t)/.48));
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   int k=y*W+x;
   double rr=sq((x-W*.5)/(.46*W))+sq((y-H*.5)/(.49*H));
   pix[k]*=1.-.66*text*(1-smooth((rr-.22)/1.17));
   if(rr<.68||depthMap[k]<.0012)depthMap[k]=0;
 }
 if(has){if(t>=122.38&&t<123.09){idx--;type();idx++;}type();}
 post();
}
