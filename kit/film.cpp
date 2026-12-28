#include<bits/stdc++.h>
using namespace std;
using F=float;
const int W=960,H=540,N=W*H;
const F pi=M_PI;
struct V{F x=0,y=0,z=0;
V operator+(V v)const{return {x+v.x,y+v.y,z+v.z};}
V operator-(V v)const{return {x-v.x,y-v.y,z-v.z};}
V operator*(F k)const{return {x*k,y*k,z*k};}
V cross(V v){return {y*v.z-z*v.y,z*v.x-x*v.z,x*v.y-y*v.x};}
F dot(V v){return x*v.x+y*v.y+z*v.z;}
V unit(){return *this*(1/sqrtf(dot(*this)+1e-12f));}};
V X{1},Y{0,1},Z{0,0,1};
struct Mat{V o={},x=X,y=Y,z=Z;
V d(V v){return x*v.x+y*v.y+z*v.z;}
V operator()(V v){return o+d(v);}
Mat mv(V v){return {(*this)(v),x,y,z};}
Mat sc(F f){return {o,x*f,y*f,z*f};}
Mat rz(F a){F c=cosf(a),s=sinf(a);return {o,x*c+y*s,y*c-x*s,z};}
Mat ry(F a){F c=cosf(a),s=sinf(a);return {o,x*c-z*s,y,z*c+x*s};}
Mat rx(F a){F c=cosf(a),s=sinf(a);return {o,x,y*c+z*s,z*c-y*s};}
}cam;
F scale,depth[N];unsigned char rgb[N*3];
struct P{F x,y,z,l;};
P proj(V v,F l){v=cam(v);F s=scale*14/(14-v.z);return {480+v.x*s,270-v.y*s,v.z,l};}
F light(V n){return .815f+.27f*max(-.72f,n.dot({-.5,.74,.46}))+.125f*powf(max(0.f,n.dot({-.32,.52,.79})),18)+.115f*max(0.f,-n.z);}
void tri(P a,P b,P c,int col){
 F A=b.x-a.x,B=c.x-a.x,C=b.y-a.y,D=c.y-a.y,det=A*D-B*C;
 if(fabs(det)<.01)return;
 int x0=max(0,(int)ceilf(min({a.x,b.x,c.x}))),x1=min(W-1,int(max({a.x,b.x,c.x}))),y0=max(0,(int)ceilf(min({a.y,b.y,c.y}))),y1=min(H-1,int(max({a.y,b.y,c.y})));
 if(x1<x0||y1<y0)return;
 A/=det;B/=det;C/=det;D/=det;
 int r=col>>16,g=col>>8&255,bb=col&255;
 for(int y=y0;y<=y1;y++){
 F u=D*(x0-a.x)-B*(y-a.y),v=A*(y-a.y)-C*(x0-a.x);
 for(int x=x0;x<=x1;x++,u+=D,v-=C){
 if(u<-.0001||v<-.0001||u+v>1.0001)continue;
 int j=y*W+x;F z=a.z+u*(b.z-a.z)+v*(c.z-a.z);
 if(z<=depth[j])continue;depth[j]=z;F l=a.l+u*(b.l-a.l)+v*(c.l-a.l);
 rgb[j*3]=min(255,int(r*l));rgb[j*3+1]=min(255,int(g*l));rgb[j*3+2]=min(255,int(bb*l));}}
}
void quad(P a,P b,P c,P d,int k){tri(a,b,c,k);tri(a,c,d,k);}
void box(Mat m,V p,V r,int k){
 m=m.mv(p);V a[]={m.x*r.x,m.y*r.y,m.z*r.z};
 for(int i=0;i<3;i++)for(int s:{1,-1}){V b=a[(i+1)%3],c=a[(i+2)%3],o=m.o+a[i]*s;F l=light((a[i]*s).unit());
 quad(proj(o-b-c,l),proj(o+b-c,l),proj(o+b+c,l),proj(o-b+c,l),k);}}
void ball(Mat m,V p,V r,int k,int n=12,F taper=0){
 m=m.mv(p);P q[2][50];
 for(int j=0;j<=n/2;j++){F t=pi*(2.f*j/n-.5),y=sinf(t),f=cosf(t),w=f*(1+taper*y);auto a=q[j%2],b=q[1-j%2];
 for(int i=0;i<=n;i++){F h=i*(2*pi/n),x=cosf(h),z=sinf(h);V normal=m.d({x*f/r.x,(y-taper*f*f)/r.y,z*f/r.z}).unit();
 a[i]=proj(m({x*w*r.x,y*r.y,z*w*r.z}),light(normal));if(i&&j)quad(a[i-1],a[i],b[i],b[i-1],k);}}}
Mat along(Mat m,V p,V q){
 V y=(q-p).unit(),x=y.cross(fabs(y.z)>.92?X:Z).unit();
 return {m((p+q)*.5),m.d(x),m.d(y),m.d(x.cross(y))};}
void rod(Mat m,V p,V q,F r,int k,F end=-1,int n=10){
 Mat a=along(m,p,q);if(end<0)end=r;P b,c;for(int i=0;i<=n;i++){F h=i*2*pi/n;V v=a.x*cosf(h)+a.z*sinf(h);F l=light(v.unit());
 P d=proj(m(p)+v*r,l),e=proj(m(q)+v*end,l);
 if(i){quad(b,c,e,d,k);tri(proj(m(q),1.05),c,e,k);tri(proj(m(p),.73),b,d,k);}b=d;c=e;}}
int ink=0x341e37,white=0xfff8fc,gold=0xffbc43,skin=0xffdac0,navy=0x282448,red=0xde2543;
int hair[]={0xe9e5f5,0xcbb9f3,0x9c3230,0x602042},suit[]={0xe12640,0x353053,0x224fbc,0xec52b0},bow[]={0xb21530,0x18b6b1,0xff6498,0x8b46cd},iris[]={0xce3177,0x8653c6,0x198be8,0xaf49d6};
void ribbon(Mat m,int k,F s){for(int a:{-1,1}){ball(m.rz(.18*a),{a*s*.8f,0,0},{s,s*.76f,s*.48f},k);box(m.rz(.34*a),{0,-s*.82f,0},{s*.3f,s*.85f,s*.14f},k);}ball(m,{0,0,s*.43f},{s*.5f,s*.5f,s*.3f},gold);}
F timef,u,t,dur,amp,roundness,stress;int id,who,scene,mode;
void head(Mat m,int k,int mood,F talk,F glance,F wig){
 int h=hair[k];F lng=k<2?.71:.28;
 ball(m,{0,.065,-.12},{.768,.734,.683},h,32);
 for(int s:{-1,1}){
 Mat side=m.mv({s*.604f,.135,-.19}).rz(.16*s+.085*wig);
 ball(side,{0,-lng*.75f,-.08},{.25,lng+.23f,.403},h,20,.32);
 Mat ear=m.mv({s*.434f,.655,-.07}).rz(-s*(.31+.1*wig+(mood==2?.58:0)));
 ball(ear,{0,.17,0},{.141,.378,.105},h,16,-.54);
 ball(ear,{0,.21,.061},{.095,.272,.068},k<2?0xa48aba:0x551933,16,-.42);
 if(s==-1&&k!=0)ribbon(ear.mv({0,.022,.128}).rz(.33),bow[k],.101);
 if(!k) {rod(m,{s*.63f,0,0},{s*.8f,0,0},.186,0x874835);rod(m,{s*.79f,0,0},{s*.82f,0,0},.143,gold);}
 }
 if(k==1)ribbon(m.mv({-.58,.49,.29}),bow[k],.12);if(!k){Mat hat=m.mv({0,.695,.03}).rz(-.09);rod(hat,{},Y*.263,.292,0x6e392b,.336,28);rod(hat,Y*.21,Y*.237,.337,gold,.337,28);box(hat.mv({0,.13,.337}).rz(.785),{},{.077,.077,.02},gold);}
 if(k==2)ribbon(m.mv({-.52,.53,.25}).rz(.34),0x386adb,.12);if(k==2)ball(m.mv({-.35,.41,-.47}).rz(-.47+.23*wig),{0,-.47,-.16},{.38,.91,.32},h,20,.27);
 ball(m,{0,-.05,.041},{.696,.612,.647},skin,36);
 for(int j=-3;j<=3;j++){
 F x=j*.164f,y=.52-.023*j*j;
 Mat b=m.mv({x,y,.407f-.016f*j*j}).rz(k==0?0:k==1?.57:k==3?-.37:.43);
 ball(b,{},{.185f,k==0?.317f:.409f,.218f},(k==3&&(j==-1||j==0))||(k==2&&j==1)?white:h,20,.27);
 }
 for(int s:{-1,1}){
 Mat e=m.mv({.268f*s,-.128,.625}).ry(.41*s).rx(.11);
 ball(e,{.123f*s,-.121,-.018},{.094,.037,.023},0xfa998c);
 F slope=s*(mood==1?.39:mood==2?-.29:mood==3?.05:.13);
 Mat brow=e.mv({0,mood==3?.252f:.206f,-.013}).rz(slope);
 rod(brow,{-.107,0,0},{.098,.008,.007},.017,k<2?0x725571:ink,.013);
 bool shut=fmod(timef+.45*k,3.43)<.115||mood==4||(mood==5&&s<0);
 if(shut){rod(e,{-.11,-.01,.02},{0,.046,.04},.021,ink);rod(e,{0,.046,.04},{.11,-.01,.02},.021,ink);continue;}
 F f=mood==3?1.13:1;
 ball(e,{},{.132,.157f*f,.037},ink,24);ball(e,{0,-.009,.007},{.124,.148f*f,.038},white,24);
 Mat eye=e.mv({glance*.037f,0,.038});
 if(mood==3)ball(eye,{},{.043,.061,.019},ink);
 else{ball(eye,{},{.099,.14,.03},ink,20);ball(eye,{0,-.043,.013},{.09,.097,.03},iris[k],20);ball(eye,{0,.025,.024},{.066,.094,.024},ink,16);
 ball(eye,{-.045,.071,.047},{.034,.044,.013},white);ball(eye,{.041,-.074,.045},{.016,.016,.01},white);}
 rod(e,{-.105f*s,.109,.014},{.16f*s,.14,.016},.024,ink,.013);
 }
 Mat a=m.mv({0,-.338,.618}).rx(.49);
 if(talk<.085){F l=mood==2||mood==1?-.036:.039;for(int s:{-1,1})rod(a,{0,-l*.4f,.016},{s*.092f,l*.6f,.01},.013,ink,.01);}
 else{F w=.101+.068*talk-.046*roundness,b=.022+.111*talk;
 ball(a,{},{w,b,.029},ink,24);ball(a,{0,-.002,.009},{w*.886f,b*.86f,.027},0x7c1a38,24);
 ball(a,{0,-b*.46f,.029},{w*.63f,b*.31f,.014},0xff728c,16);
 if(roundness<.62)ball(a,{0,b*.53f,.031},{w*.65f,b*.18f,.012},white,16);}
}
void bell(Mat m,bool full){
 rod(m,{0,-.04,0},{0,.32,0},.043,0x773748);ball(m,{0,-.045,0},{.063,.064,.065},gold);
 rod(m,{0,.28,0},{0,.52,0},.221,gold,.08,24);rod(m,Y*.267,Y*.305,.23,0xffda65,.23,24);
 if(full)ball(m,Y*.25,{.068,.067,.065},0x482032);}
void ticket(Mat m){for(int i=0;i<3;i++){Mat b=m.rz(.32*(i-1)).mv({0,.16,i*.018f});box(b,{},{.14,.24,.01},0xffdd82);box(b,{0,.14,.012},{.14,.04,.01},red);for(int a=0;a<3;a++)box(b,{0,-.038f*a,.013},{.087,.009,.01},ink);}}
int holder;bool sprint; V passPos;
F ease(F x){x=clamp(x,0.f,1.f);return x*x*(3-2*x);}
bool one(initializer_list<int> l){return find(l.begin(),l.end(),id)!=l.end();}
void actor(Mat root,int k,F dir,int pose,int mood,F speed,bool active){
 F clock=timef*3+k,ph=sinf(clock),run=sin(timef*(speed>.65?17:9)+k*2),beat=sin(pi*u),jump=0;
 F q=ease(u*4),br=sin(clock*1.45),em=active?stress:0;
 F l=.18,r=.2,el=.21,er=.24,tilt=.02*ph,lean=.03*br,twist=.06*ph,down=0,spread=.16;
 F f=.65+.35*sin(u*pi*2-.7);
 switch(pose){
 case 0:l=1.22+f;el=.84;r=.65;er=1.9;tilt=-.18;break;
 case 1:l=r=.74;el=er=2;spread=.31;lean=-.1;break;
 case 2:l=r=1.2+.35*f;el=er=.89;tilt=.18*br;break;
 case 3:l=.15;el=2.84;tilt=.26;lean=.17;break;
 case 4:r=2.56+.44*br;er=.45;l=1;el=1.98;tilt=-.12;break;
 case 5:l=r=.29;el=er=2.55;lean=.21;down=.1;break;
 case 6:l=2.6;r=2.85;el=er=.23;jump=.45*max(0.f,sinf(2*pi*u));spread=.49;break;
 case 7:l=.95;r=.14;el=1.03;er=.2;tilt=.36;lean=.19;break;
 case 8:l=r=.1;el=er=.09;lean=.46;down=.26;break;
 case 9:l=1.2;r=1.3;el=er=.26;lean=-.19;tilt=.08;break;
 case 10:l=.35;el=2.7;r=1.91;er=.45;tilt=-.22;break;
 case 11:l=.08;el=1.32;r=.14;er=1.55;twist=.2*br;lean=.23;break;
 case 12:l=r=2.88;el=er=.17;down=.19*f;tilt=.25*br;break;
 case 13:r=.8;er=1.8;l=.07;el=2.22;lean=.1;tilt=-.21;break;
 case 14:r=2.9;l=.18;er=.52;lean=.24;tilt=-.27;spread=.34;break;
 case 15:l=.52;r=.53;el=er=.44;down=.38*f;lean=.3;spread=.62;break;
 case 16:l=1.36;r=1.42;el=er=.6;twist=sin(6*u)*.46;tilt=-.11;break;
 case 17:l=r=.04;el=er=2.18;lean=-.09;break;
 case 18:l=.13;r=1.41;el=.14;er=.28;lean=.09;tilt=.31;break;
 case 19:l=1.52+.48*br;el=1.46;r=1.1;er=1.47;lean=-.3;jump=.2*beat;break;
 }
 F mix=.58+.42*ease(u*6);
 if(!active)mix*=.79;
 l*=mix;r*=mix;el*=mix;er*=mix;
 if(speed){lean=.37*speed;twist=.24*run;down=.12*speed;tilt=.075*run;jump=.208*speed*run*run;}
 F bob=.032*ph+.046*em;
 Mat hip=root.mv({0,.86f+jump-down+bob,0});
 Mat body=hip.rz(.05*br+tilt*.36).rx(lean).ry(twist);
 int h=hair[k],c=suit[k],b=bow[k];
 Mat tail=hip.mv({0,.03,-.23}).rx(.7+.53*speed+.13*br).rz(.32*ph);
 ball(tail,{0,-.43,0},{.14,.54,.147},h,16,.29);
 for(int s:{-1,1}){
 F sw=run*s*speed;
 Mat thigh=hip.mv({s*.129f,0,0}).rz(s*(spread+down*.36)).rx(sw*.99-down*1.74);
 V knee={0,-.36,0};rod(thigh,{},knee,.117,k==1?navy:white,.099);
 Mat calf=thigh.mv(knee).rx(down*2.98+max(0.f,sw)*.88+speed*.39);
 ball(calf,{},{.108,.112,.11},k==1?navy:white);
 rod(calf,{0,0,0},{0,-.334,0},.108,k==1?navy:white,.094);
 rod(calf,{0,-.164,0},{0,-.204,0},.113,b);
 Mat foot=calf.mv({0,-.33,0}).rx(-.3*sw);ball(foot,{0,-.032,.049},{.134,.11,.207},c);
 ball(foot,{0,-.096,.05},{.134,.058,.213},navy);
 box(foot,{0,.02,.165},{.083,.024,.018},gold);
 }
 rod(body,Y*(-.16),Y*.11,.475,c,.28,28);rod(body,Y*(-.166),Y*(-.119),.489,k==1?gold:white,.47,28);
 rod(body,Y*(-.11),Y*.18,.448,k==0?red:white,.261,24);
 for(int j=0;j<18;j++){Mat p=body.ry(j*pi/9);rod(p,{0,-.139,.461},{0,.112,.28},.02,k==0?gold:c,.008);}
 ball(body,{0,.331,0},{.34,.455,.242},c,24);
 if(k)ball(body,{0,.365,.136},{.206,.37,.135},white,16);
 rod(body,Y*.082,Y*.155,.327,navy,.314,24);
 box(body,{0,.11,.312},{.066,.041,.016},gold);
 for(int j=0;j<3;j++)for(int s:{-1,1})ball(body,{.137f*s,.233f+j*.088f,.226},{.028,.03,.03},gold);
 ribbon(body.mv({0,.556,.276}),b,.103);
 Mat neck=body.mv({0,1.225,0}).ry(dir*.18+sin(clock*.77)*.125+(active?.087*sin(u*5):0)).rz(tilt+.048*br).rx(-lean*.62+.052*ph+.109*em);
 head(neck,k,mood,active?amp:0,dir,.59*br+.49*run*speed);
 for(int s:{-1,1}){
 F ang=(s<0?l:r)+.065*br+.15*em,bend=s<0?el:er;
 bool carry=k==holder&&s==(k==2?1:-1);
 if(speed){ang=.25; bend=1.24;}
 if(carry){ang=1.25+.12*ph;bend=.79;if(one({19,21,23,34,45,92,93,94}))ang+=.65*br;}
 bool pass=one({32,33,34,57,58,59})&&s==dir;
 if(pass){
 F q=id==32?ease(u):id==57?ease(u):1;
 F transfer=(id==32||id==57)?0:(id==33||id==58)?ease(u):1;
 F lift=id==34?ease(u*2.15):0;
 F reach=id==59?1-ease(u):q;
 F xp=(id>=57?.19f:-.19f)*(1-2*transfer);
 F yp=1.16+.1*sin(timef*4);
 if(id==34){yp+=.49*lift;xp+=.16*ease((u-.51)*2.4);yp-=.77*ease((u-.51)*2.4);}
 V end={xp-dir*(.115f+.39f*(1-reach)),yp,.51};
 if(id==34&&k==2)end.x-=.51*ease((u-.51)*2.4);
 if(id==59&&k==1)end.x+=.68*(1-reach);
 Mat world; V shoulder=body({.27f*s,.49,.04});
 V joint=(shoulder+end)*.5+V{0,-.14,.06};
 ball(world,shoulder,{.141,.152,.15},k==2?gold:c);
 rod(world,shoulder,joint,.128,white,.112);
 ball(world,joint,{.114,.114,.114},white);
 rod(world,joint,end,.109,k==1?navy:white,.13);
 rod(world,joint*.23+end*.77,end,.145,b);
 ball(world,end,{.15,.151,.15},k==3?skin:white);
 if(k==2)bell(world.mv({xp,yp+.014f,1.08}).rz(id==34?-.94*lift*sin(13*u):.05*br),true);
 continue;}
 Mat arm=body.mv({.282f*s,.507,0}).rz(s*ang).rx(speed?(-.99*run*s*speed+.49):-.26-.22*f);
 ball(arm,{},{.154,.162,.163},k==2?gold:c);V ep={0,-.315,0};
 rod(arm,{},ep,.14,k==0?skin:white,.11);
 Mat fore=arm.mv(ep).rz(s*bend*.48).rx(-bend*.81);
 ball(fore,{},{.119,.123,.122},white);rod(fore,{},{0,-.29,0},.113,k==1?navy:white,.145);
 rod(fore,{0,-.204,0},{0,-.268,0},.149,b,.151);
 Mat palm=fore.mv({0,-.35,0});ball(palm,{},{.132,.143,.132},k==3?skin:white);
 ball(palm,{.077f*s,-.01,.079},{.063,.087,.067},k==3?skin:white);
 Mat hand=body.mv({}).mv({});hand.o=palm.o;
 if(carry)bell(hand.rz((one({21,23,34,45,92,93,94})?.8:.11)*br).mv({0,.08,.09}),id<61);
 if((k==0&&one({6,7,8,9,66,67,68})||k==1&&one({69,70,71})||k==3&&one({105,106,107}))&&s==1)ticket(hand.mv({0,.072,.16}));
 if(k==1&&id<4&&s==-1)ball(hand,{0,.21,.036},{.159,.217,.159},0xffefd2,18,-.14);
 }}
void world(F offset){
 Mat a;for(int i=0;i<H;i++)for(int j=i*W;j<(i+1)*W;j++){
 F f=i/F(H);rgb[j*3]=104+150*f;rgb[j*3+1]=192+52*f;rgb[j*3+2]=247;depth[j]=-500;}
 box(a,{0,-.22,0},{14,.19,6},scene==3?0xe8b772:0xe68869);
 if(scene<3){
 for(int j=-3;j<4;j++)for(int a1=-7;a1<=7;a1++)box(a,{a1*2.f,-.004,j*1.4f+.64f},{1,.003,.024},white);
 box(a,{0,.008,-6.7},{22,.032,4.47},0x85c969);
 for(F y:{.27f,.69f})box(a,{0,y,-2.55},{16,.039,.05},white);
 for(int j=-11;j<12;j++){
 F x=j*1.68f-fmod(offset,1.68f);box(a,{x,.34,-2.57},{.047,.38,.055},0xe1fafa);
 if(!(j%2))box(a,{x,.44,-2.55},{.065,.08,.064},0x13a097);}
 for(int j=-4;j<5;j++){
 F x=j*4.3f-fmod(offset,4.3f);
 Mat b=a.mv({x,0,-10});box(b,{0,2.35,0},{2.15,2.35,.48},0xd6845e);
 for(int i=-2;i<=2;i++)for(int h=0;h<3;h++){
 V v{i*.81f,.8f+h*1.38f,.51};box(b,v,{.327,.54,.035},0xffe7bc);box(b,v+Z*.038,{.27,.47,.031},0x477791);box(b,v+Z*.08,{.015,.48,.018},white);}
 box(b,{0,4.7,0},{2.19,.126,.76},0xfbeac3);
 box(b,{0,5,0},{2.18,.22,.6},0x34536c);
 Mat tr=a.mv({x-1,0,-5.65});rod(tr,{},Y*2.41,.16,0x985839,.096);
 for(int i=-1;i<=1;i++)ball(tr,{i*.58f,2.33f+(i==0?.68f:0),0},{.89,1,.85},scene==1?0xffb2cc:i==0?0x94cd54:0x57aa61,10);
 ball(tr,{0,.391,.32},{1.12,.658,.54},0x4da46b);
 }
 if(id<25||scene==2){
 Mat p=a.mv({-2.8,0,-2.15});box(p,{0,1.72,0},{.053,1.72,.061},gold);
 for(int i=0;i<7;i++)for(int j=0;j<4;j++)box(p,{i*.21f+.11f,3.36f-j*.21f,.05},{.106,.106,.026},(i+j)%2?navy:white);}
 if(scene==2){Mat p=a.mv({0,0,-1.68});for(int j=-5;j<=5;j++){box(p,{j*.49f,3.04,.2},{.247,.25,.65},j%2?red:white);box(p,{j*.49f,2.83,.84},{.247,.19,.04},j%2?red:white);}
 for(int s:{-1,1})box(p,{s*2.36f,1.5,0},{.053,1.5,.05},gold);
 box(p,{0,.461,.16},{2.29,.46,.45},0x219aa1);
 box(p,{0,.925,.22},{2.39,.065,.51},0xffc37d);
 for(int i=-4;i<=4;i++){rod(p,{i*.47f,1,0},{i*.47f,1.35,0},.126,0xf9ecca,.178);ball(p,{i*.47f,1.36,0},{.153,.077,.15},0xe85469);}}
 }else{
 box(a,{0,2.45,-3.5},{18,2.51,.1},0xffda98);
 for(int j=-6;j<=6;j++){
 Mat b=a.mv({j*2.18f,0,-3.2});box(b,{0,1.52,0},{1,1.52,.17},0x7b3d38);
 box(b,{0,1.79,.22},{.899,1.102,.07},0x46818e);
 for(int h:{1,2})box(b,{0,h+.05f,.32},{.946,.035,.06},0xffc36c);
 box(b,{0,1.51,.33},{.041,1.49,.085},0xffc36c);
 for(int i=0;i<4;i++)box(b,{i*.545f-.82f,3.45,.46},{.28,.367,.68},i%2?0xffead2:0xd63653);
 if(j==0&&id>=101)box(b,{0,1.49,.46},{.95,1.49,.06},0x553246);
 ball(b,{1.08,2.42,.51},{.16,.25,.155},0xffed91);}
 for(int i=-8;i<8;i++)for(int j=-3;j<=4;j++)if((i+j)%2)box(a,{i*1.f,-.025,j*1.f},{.5,.005,.5},0xffdfa6);
 }
}
int poses[]={6,3,5,0,4,2,10,6,7,4,1,18,3,2,8,16,10,5,18,14,12,9,17,19,10,15,4,3,11,2,6,4,0,4,6,1,7,14,5,3,2,9,17,10,18,12,19,5,3,0,8,14,2,3,4,7,17,18,11,6,7,4,1,5,10,2,18,0,3,11,4,14,7,6,2,18,10,19,4,9,6,0,15,18,12,14,10,8,7,3,18,2,16,14,3,13,5,12,14,1,6,4,8,0,17,10,7,11,1,5,14,2,13,19,3,9,12,6,19};
void frame(){
 scene=id>=87&&id<116?3:id>=61&&id<76?2:id>=38&&id<59?1:0;
 sprint=(id>=76&&id<=86)||id>=116||id==0;
 holder=id<11?-1:id<17?0:id<33?2:id<51?3:id<59?1:id<78?2:id<93?3:id<98?2:-1;
 int order[]={0,1,2,3},count=2;
 int other=who==0?1:who==1?0:who==2?3:2;
 if(one({0,1,18,19,24,29,53,54,57,58,59,71,75,90,94}))other=who==1?2:1;
 if(one({6,7,14,37,44,45,47,61,66,68,77,80,85,95,96,105,106,112,113,117,118}))other=who==0?3:0;
 if(one({12,16,20,21,22,23,27,46,64,65,74,91,102,109,110,111,115,116}))other=who==0?2:0;
 if(other==who)other=(who+1)%4;
 int style=(id*7+id/4)%9;
 if(style==3||style==6||one({2,3,13,22,36,45,50,56,73,84,100,107,114}))count=1;
 if(one({4,8,15,25,35,42,52,60,70,76,79,83,87,98,101,108,117,118}))count=4;
 if(one({32,33,34,57,58,59})){count=2;style=1;other=id>=57?1:3;if(who!=2)other=2;}
 bool left=who==2||who==0;
 order[0]=left?who:other;order[1]=left?other:who;
 if(count==1)order[0]=who;
 if(count==4){order[0]=2;order[1]=3;order[2]=0;order[3]=1;}
 F slide=ease(u),zoom=(count==4?111:count==1?193:style==1||style==7?162:133);
 F high=count==1?1.92:zoom>150?1.72:1.53;
 if(one({32,33,34,58,59})){zoom=158;high=1.46;}
 scale=zoom*(.89+.047*slide+(one({22,45,50,73,100,107})?.21*ease(6*u):0));
 cam=Mat{}.mv({.105f*(slide-.5f),-high,0}).rx(.038f*(style%4)-.018f).ry(.049f*(style-4)+.095f*(slide-.5f));cam.o=cam.d({0,-high,0})+X*(.2*(slide-.5));
 if(one({32,33,34,57,58,59})){scale=154;cam=Mat{}.mv({0,-1.57,0});}
 world(sprint?timef*4.7f:0);
 for(int j=0;j<count;j++){
 int k=order[j];bool act=k==who;F dir=count==1?(left?.6:-.6):j<count*.5?1:-1;
 F sp=sprint?1:0;
 if(id==0)sp=1-ease(2*u);
 if((id>=28&&id<=31&&k==2)||(id>=40&&id<=45&&k==3)||(id>=51&&id<=57&&k==1)||(id==25&&act))sp=.36;
 if(id==87)sp=1-ease(3*u);
 F gap=count==4?1.87:one({32,33,34,58,59})?1.75:2.24;
 F x=(j-(count-1)*.5)*gap,z=count==4?(j%2?-.34:.14):act?.12:-.19;
 if(one({32,33,34,57,58,59})){z=0;sp=0;}if(sp>.01)x+=sp*(sprint?.27*sin(timef*3+j):dir*1.77*(slide-.5));
 if(one({4,14,18,22,37,61,76,88,101,108})&&act)x-=dir*1.9*(1-ease(u*4));
 if(id==118&&k==0)x+=ease(u)*5;
 if(id==118&&k!=0)x+=ease(u)*3.2;
 Mat base=Mat{}.mv({x,0,z});
 for(int a=0;a<2;a++)ball(base,{0,.005f+a*.003f,0},{.61f-a*.13f,.013,.32f-a*.08f},a?0xa35850:0xcb7760,16);
 F yaw=sp>.65?.64+.13*sin(timef*2):dir*(.225+.125*sin(timef*1.5+k));
 if(one({19,26,30,42,52,60,65,87,104})&&act)yaw+=.75*sin(2*pi*u);
 if(one({13,22,27,36,47,56,72,99,109})&&act)yaw*=1-ease(2*u);
 F size=k==0?1.04:k==2?.94:1;
 int mood=act?0:(id+j)%4;
 if(act){
 if(one({12,23,35,46,49,62,64,76,81,92,93,97,108,110,112,114,116,117}))mood=1;
 if(one({8,10,14,28,36,50,60,77,82,87,94,105,109,111,115}))mood=2;
 if(one({2,7,21,45,48,66,71,73,75,88,96,107,113,118}))mood=3;
 if(one({0,17,26,30,34,38,47,54,59,63,74,84,100,101,104}))mood=4;
 if(one({6,13,19,27,44,61,65,72,91,99}))mood=5;}
 if(one({32,33,34,57,58,59})){yaw=dir*.21;}if(id==61&&k==0)base.o.z=-.63;
 actor(base.ry(yaw).sc(size),k,dir,act?poses[id]:(int[]){1,3,5,7,8,11,13,15,17}[(id*4+k*7)%9],mood,sp,act);}
}
int main(){int i=0;while(cin>>id>>who>>timef>>t>>dur>>amp>>roundness>>stress){u=t/dur;frame();fwrite(rgb,1,sizeof rgb,stdout);i++;}}
