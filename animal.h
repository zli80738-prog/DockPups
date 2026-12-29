// DockPups Play. Shared state and premultiplied pixel compositor.
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#define W 576
#define H 270
#define S 224
#define UNIT 19
#define HEART 95
#define BALL 96
#define TREAT 97
#define SNOOZE 98
#define STAR 99
#define COUNT 100
#define CX (W/2)
#define PI 3.14159265359
enum Activity {REST,PAT,EAT,FETCH,SLEEP,JUMP,FOLLOW,WALK,HOLD};
static int mode=REST,pet=0,face=1,size=154,pose=0,stage=0,stay=0,pressed=0;
static int width=1440,height=880,ox,oy,px,py,choice=0,taps=0;
static double x=1040,y=880,age=0,step=0,origin,dest,interval=8,clickAge=5;
static uint8_t sprites[COUNT][S][S][4],frame[H][W][4];
static int load(FILE *fp){
 if(!fp)return 0;
 int ok=fread(sprites,1,sizeof sprites,fp)==sizeof sprites;
 fclose(fp);return ok;
}
static double bound(double a,double b,double c){return a<b?b:a>c?c:a;}
static void clampPos(void){
 x=bound(x,size*.49,width-size*.49);
 y=bound(y,size+38,height);
}
static void reset(int m){
 age=0; mode=m;stage=0;pose=0;
 interval=6+(choice++%6);
}
static void act(int m){
 if(m==PAT && mode==SLEEP){reset(JUMP);return;}
 if(m==PAT) taps++;
 if(m==FETCH){
  origin=x;face=x>width*.5?-1:1;
  dest=bound(x+face*248,size*.49,width-size*.49);
 }
 if(m==WALK)face=x>width*.5?-1:1;
 reset(m);
}
static void command(int id){
 if(id>=10&&id<15){pet=id-10;taps=0;act(PAT);}
 else if(id>=20&&id<=22){size=(int[]){114,154,194}[id-20];clampPos();}
 else if(id==23){stay=!stay;reset(REST);}
 else if(id==24){y=height;reset(REST);}
 else if(id>=1&&id<=7)act((mode==id&&(id==FOLLOW||id==SLEEP||id==WALK))?REST:id);
 clickAge=3;
}
static int checked(int id){
 return (id==pet+10)||(id==23&&stay)||(id==mode&&id>0&&id<8)||
        (id>=20&&id<=22&&size==(int[]){114,154,194}[id-20]);
}
static void down(int mx,int my){
 pressed=1;px=mx;py=my;ox=(int)x;oy=(int)y;
}
static void drag(int mx,int my){
 if(!pressed)return;
 if(mode!=HOLD && abs(mx-px)+abs(my-py)>5)reset(HOLD);
 if(mode==HOLD){x=ox+mx-px;y=oy+my-py;clampPos();}
}
static void up(void){
 if(!pressed)return;
 pressed=0;
 if(mode==HOLD){reset(REST);clickAge=3;if(height-y<18)y=height;}
 else if(clickAge<.42){act(FETCH);clickAge=3;}
 else {act(PAT);clickAge=0;}
}
static int towards(double target,double n){
 double dx=target-x;
 if(fabs(dx)<.4)return 1;
 face=dx<0?-1:1;
 double d=bound(dx,-n,n);
 x+=d;step+=fabs(d)/(size*(pet<2?.25:.15))*12;
 return fabs(x-target)<.4;
}
static void tick(double dt,int mx){
 clickAge+=dt;
 if(pressed)return;
 age+=dt;
 if(mode==FETCH){
  if(stage==0 && age>.24 && towards(dest,dt*192)){stage=1;age=0;}
  else if(stage==1 && age>.24){stage=2;age=0;}
  else if(stage==2 && towards(origin,dt*158)){stage=3;age=0;}
  else if(stage==3 && age>.67)act(PAT);
 }else if(mode==FOLLOW){
  double goal=bound(mx,size*.49,width-size*.49);
  stage=fabs(goal-x)>9;
  if(stage)towards(goal,dt*148);
 }else if(mode==WALK){
  int end=towards(face>0?width-size*.49:size*.49,dt*42);
  if(end)face=-face;
  if(age>7)reset(REST);
 }else if(mode==REST){
  if(age>interval){
   if(!stay&&choice%3==0)act(WALK);
   else {reset(REST);pose=(choice%3==0?0:choice%3==1?2:3);}
  }
 }else if((mode==EAT&&age>2.1)||(mode==JUMP&&age>1.5)||(mode==PAT&&age>1.55))reset(REST);
 clampPos();
}
static void draw(int id,int mid,int bottom,int len,int flip){
 if(len<=0)return;
 int x0=mid-len/2,y0=bottom-len;
 for(int v=0;v<len;v++){
  if(v+y0<0||v+y0>=H)continue;
  int sy=(v*S+S/2)/len;
  for(int u=0;u<len;u++){
   if(x0+u<0||x0+u>=W)continue;
   int sx=(u*S+S/2)/len;
   uint8_t *s=sprites[id][sy][flip?S-1-sx:sx];
   if(!s[3])continue;
   uint8_t *p=frame[y0+v][x0+u];
   for(int c=0;c<4;c++)p[c]=s[c]+(p[c]*(255-s[3])+127)/255;
  }
 }
}
static void paint(void){
 memset(frame,0,sizeof frame);
 int id=pose,b=H,f=0,walk=0;
 double t=age;
 if(mode==HOLD)id=1;
 if(mode==PAT){id=(taps%2==1?2:4);b-=round(9*fabs(sin(t*6))*fmax(0,1-t));}
 if(mode==JUMP){id=t<.15?5:2;double a=fmod(t,.75)/.75;b-=round(60*4*a*(1-a));}
 if(mode==SLEEP)id=t<.65?5:3;
 if(mode==EAT){id=t<.38?0:t<1.43?6:2;if(t>.38&&t<1.43)b-=round(fabs(sin(10*t))*5);}
 if(mode==FETCH){
  walk=(stage==0&&t>.24)||stage==2;
  if(stage==1)id=6;
  if(stage==3)id=2;
 }
 if(mode==WALK||(mode==FOLLOW&&stage))walk=1;
 if(walk){id=7+(int)fmod(step,12);f=face<0;}
 draw(pet*UNIT+id,CX,b,size,f);
 if(mode==FETCH){
  int bx=CX,by=H;
  if(stage==0){
   double a=bound(t/.86,0,1);
   bx+=round(origin+(dest-origin)*a-x);
   by-=round(4+a*(1-a)*350+(1-a)*size*.38);
   if(a==1&&t<1.18)by-=round(18*sin(PI*(t-.86)/.32));
  }else if(stage==2){bx+=round(face*size*.31);by-=round(size*(pet<2?.36:.40));}
  else if(stage==3){bx+=round(face*size*.26);by-=round((1-bound(t/.42,0,1))*size*.38);}
  draw(BALL,bx,by,size/5,0);
 }
 if(mode==EAT&&t<1.45){
  double a=bound(t/.6,0,1);
  draw(TREAT,CX+round((1-a)*size*.4),H-(int)(size*(.63-.49*a)),(int)(size*.27*bound((1.45-t)*1.6,.05,1)),0);
 }
 if(mode==PAT||mode==JUMP||(mode==EAT&&t>1.3)){
  if(mode==EAT)t=(t-1.3)*1.8;
  for(int k=0;k<3;k++){
   double a=(t-.18*k)/1.1;
   if(a<=0||a>1)continue;
   draw(mode==JUMP?STAR:HEART,CX+(k-1)*size/3+(int)(7*sin(a*5)),H-(int)(size*.86+44*a),8+(int)(16*sin(a*PI)),0);
  }
 }
 if(mode==SLEEP&&age>.55){
  for(int i=0;i<3;i++){
   double a=fmod(age*.5+i*.333,1);
   draw(SNOOZE,CX+(int)(size*.20+30*a),H-(int)(size*.55+55*a),10+(int)(15*sin(a*PI)),0);
  }
 }
}
static void menuOptions(void (*add)(int,const char*)){
 add(PAT,"摸摸头");add(EAT,"喂一块饼干");add(FETCH,"扔球捡回（双击）");
 add(JUMP,"跳一跳");add(SLEEP,mode==SLEEP?"轻轻叫醒":"哄它睡觉");
 add(FOLLOW,mode==FOLLOW?"停止跟随":"跟随鼠标");add(WALK,"散散步");add(23,"留在原地");add(24,"回到底边");
 add(0,"");
 add(10,"卡通 · 金毛麦芽");add(11,"卡通 · 萨摩耶雪球");add(12,"实拍 · 金毛麦芽");
 add(13,"实拍 · 萨摩耶雪球");add(14,"实拍 · 西高地米粒");add(0,"");
 add(20,"小号");add(21,"中号");add(22,"大号");
}

