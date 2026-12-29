#include "animal.h"
#include <time.h>
#include <stdlib.h>
#define LIMIT 40
#define LEN 256
typedef struct {char text[LEN];int done;} Task;
typedef struct {int version,n,pet,size,stay,mins[3];char custom[LEN];Task todo[LIMIT];} Data;
static Data db={.version=3,.size=154,.mins={30,60,0},.custom="看看远处，放松眼睛"};
static time_t due[3],until,noticeEnd;
static int pauseLeft,focused=-1;
static char notice[1024],caption[1024];
static int writeData(void);
static int prompt(const char *title,const char *value,char buf[LEN]);
static void say(const char *text,int seconds){
 snprintf(notice,sizeof notice,"%s",text);noticeEnd=time(NULL)+seconds;
}
static void save(void){
 db.pet=pet; db.stay=stay;db.size=size;
 if(!writeData())say("保存失败，本次更改暂时只在内存中",12);
}
static int valid(Data *d){
 if(d->version!=3||d->n<0||d->n>LIMIT||d->pet<0||d->pet>=5||
    (d->size!=114&&d->size!=154&&d->size!=194)||d->custom[LEN-1])return 0;
 for(int i=0;i<3;i++)if(d->mins[i]<0||d->mins[i]>1440)return 0;
 for(int i=0;i<d->n;i++)if(d->todo[i].text[LEN-1])return 0;
 return 1;
}
static void restore(FILE *f){
 Data a;
 if(f){if(fread(&a,sizeof a,1,f)==1&&valid(&a))db=a;fclose(f);}
 pet=db.pet;size=db.size;stay=db.stay;
 for(int i=0;i<3;i++)due[i]=time(NULL)+db.mins[i]*60;
 say("右键打开待办、专注和提醒",7);
}
static void updateTime(time_t now){
 char line[1024]="";
 if(until&&now>=until){
  until=0;focused=-1;act(JUMP);strcpy(line,"专注结束，休息一下吧");
 }
 for(int i=0;i<3;i++){
  if(!db.mins[i]||now<due[i])continue;
  if(*line)strcat(line,"  ·  ");
  strcat(line,i==0?"喝口水":i==1?"起来走一走":db.custom);
  due[i]=now+db.mins[i]*60;
 }
 if(*line){say(line,30);if(mode!=JUMP)act(PAT);}
 int n=until?(int)(until-now):pauseLeft;
 if(now<noticeEnd)snprintf(caption,sizeof caption,"%s",notice);
 else if(n>0)snprintf(caption,sizeof caption,"%s %02d:%02d  %s",until?"专注":"暂停",n/60,n%60,focused>=0?db.todo[focused].text:"");
 else *caption=0;
}
static void focus(int minutes,int index){
 focused=index;pauseLeft=0;until=time(NULL)+minutes*60;
 noticeEnd=0;reset(REST);interval=minutes*60+1;
}
static int minutesInput(const char *label,int value,int min,int max){
 char tmp[LEN],buf[LEN]={0},*p;snprintf(tmp,LEN,"%d",value);
 if(!prompt(label,tmp,buf))return -1;
 long n=strtol(buf,&p,10);
 if(!buf[0]||*p||n<min||n>max){say("请填写范围内的整数分钟",6);return -1;}
 return (int)n;
}
static void action(int id){
 char buf[LEN]={0};
 time_t now=time(NULL);
 if(id<30){command(id);if(id>=10)save();return;}
 if(id==30){
  if(db.n>=LIMIT){say("最多 40 项，清理已完成后可继续添加",8);return;}
  if(prompt("添加待办","",buf)&&*buf){
   Task *t=&db.todo[db.n++];memset(t,0,sizeof *t);strcpy(t->text,buf);
   say("记下了，陪你一起完成",4);save();
  }
 }else if(id==31){
  int j=0;
  for(int i=0;i<db.n;i++)if(!db.todo[i].done){if(focused==i)focused=j;db.todo[j++]=db.todo[i];}
  memset(db.todo+j,0,(LIMIT-j)*sizeof(Task));db.n=j;save();
 }else if(id>=100&&id<100+db.n){
  int k=id-100;Task *t=&db.todo[k];t->done=!t->done;
  if(t->done){
   if(focused==k){until=pauseLeft=0;focused=-1;}
   int left=0;for(int i=0;i<db.n;i++)left+=!db.todo[i].done;
   act(JUMP);say(left?"又完成一项，给你一颗星！":"全部完成，今天辛苦啦！",5);
  }else say("已恢复到待办清单",4);
  save();
 }else if(id>=200&&id<200+db.n){
  int k=id-200;
  if(!db.todo[k].done&&!until&&!pauseLeft)focus(25,k);
 }else if(id>=300&&id<300+db.n){
  Task *t=&db.todo[id-300];
  if(prompt("编辑待办",t->text,buf)&&buf[0]){strcpy(t->text,buf);save();}
 }else if(id>=40&&id<=43){
  int n=id==43?minutesInput("专注时长（1 到 180 分钟）",25,1,180):(int[]){25,45,5}[id-40];
  if(n>0)focus(n,-1);
 }else if(id==44){
  if(until>now){pauseLeft=until-now;until=0;}
  else if(pauseLeft){until=now+pauseLeft;pauseLeft=0;}
  noticeEnd=0;
 }else if(id==45){until=0;pauseLeft=0;focused=-1;say("本次专注已停止",3);}
 else if(id>=50&&id<=52){
  int i=id-50;
  if(i==2&&!prompt("自定义提醒内容",db.custom,buf))return;
  int n=minutesInput(i==0?"喝水间隔（分钟，0 关闭）":i==1?"走动间隔（分钟，0 关闭）":"提醒间隔（分钟，0 关闭）",db.mins[i]?db.mins[i]:30,0,1440);
  if(n<0)return;
  if(i==2&&buf[0])strcpy(db.custom,buf);
  db.mins[i]=n;due[i]=time(NULL)+n*60;say(n?"已开启，按新间隔计时":"已关闭这项提醒",5);save();
 }else if(id==53){for(int i=0;i<3;i++)db.mins[i]=0;say("已关闭循环提醒",4);save();}
 else if(id==54){say(db.custom,8);act(PAT);}
}
typedef void (*Add)(int,const char*);
static void menuContent(int group,Add add){
 char text[720];
 if(group==1||group==2||group==3){
  if(group==1)add(30,"＋  添加待办");
  int done=0;
  for(int i=0;i<db.n;i++){
   Task *t=&db.todo[i];done+=t->done;
   if(group==2&&t->done)continue;
   snprintf(text,sizeof text,"%s%s",group==1?(t->done?"✓  ":"□  "):"",t->text);
   add(group*100+i,text);
  }
  if(group==1&&done){add(0,"");add(31,"清理已完成");}
 }else if(group==4){
  if(until||pauseLeft){add(44,until?"暂停计时":"继续计时");add(45,"停止计时");}
  else{add(40,"专注 25 分钟");add(41,"专注 45 分钟");add(42,"计时 5 分钟");add(43,"自定义时长…");}
 }else if(group==5){
  for(int i=0;i<3;i++){
   const char *label=i==0?"喝水":i==1?"走动":db.custom;
   if(db.mins[i])snprintf(text,sizeof text,"%s   ·   每 %d 分钟",label,db.mins[i]);
   else snprintf(text,sizeof text,"%s   ·   已关",label);
   add(50+i,text);
  }
  add(0,"");add(54,"预览自定义提醒");add(53,"关闭全部循环提醒");
 }else if(group==6)menuOptions(add);
}
static void menuRoot(Add add){
 int done=0;for(int i=0;i<db.n;i++)done+=db.todo[i].done;
 char label[90];snprintf(label,sizeof label,"待办清单   %d / %d",done,db.n);
 add(30,"＋  添加待办");add(-1,label);
 if(db.n)add(-3,"编辑待办");
 if(!until&&!pauseLeft&&done<db.n)add(-2,"选择任务专注 25 分钟");
 add(-4,until?"专注中":pauseLeft?"专注已暂停":"专注计时");add(-5,"循环提醒");
 add(0,"");add(-6,"换狗狗和互动");add(99,"退出 DockPups");
}

