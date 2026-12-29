#ifdef NDEBUG
#undef NDEBUG
#endif
#include "agenda.h"
#include <assert.h>
static Data saved;
static int writeData(void){saved=db;return 1;}
static const char* response="Task A";
static int prompt(const char*a,const char*b,char *c){strcpy(c,response);return 1;}
int main(){
 if(!load(fopen("dogs.bin","rb")))return 1;
 restore(NULL);time_t t=time(NULL);
 updateTime(t+3601);
 assert(strstr(notice,"喝")&&strstr(notice,"走"));
 assert(due[0]==t+5401&&due[1]==t+7201);
 action(30);response="Task B";action(30);
 assert(saved.n==2&&valid(&saved));
 action(100);assert(db.todo[0].done&&mode==JUMP);
 action(100);assert(!db.todo[0].done);
 action(201);assert(until&&focused==1);action(44);assert(!until&&pauseLeft);action(44);assert(until);
 updateTime(until);assert(!until&&!db.todo[1].done&&mode==JUMP);
 action(100);action(201);action(31);assert(focused==0&&db.n==1);
 action(100);assert(!until&&db.todo[0].done);
 response="30";action(52);assert(db.mins[2]==30);
 action(53);assert(!db.mins[2]&&!db.mins[1]&&!db.mins[0]);
 for(int i=0;i<5;i++){
  action(10+i);assert(pet==i&&saved.pet==i);
  action(100);action(100);assert(mode==JUMP);
  tick(.35,300);paint();
  int visible=0;
  for(int row=0;row<H;row++)for(int col=0;col<W;col++)visible+=frame[row][col][3]>50;
  if(visible<1000)return 2;
  FILE *f=fopen((const char*[]){"a0.bgra","a1.bgra","a2.bgra","a3.bgra","a4.bgra"}[i],"wb");
  fwrite(frame,1,sizeof frame,f);fclose(f);
  double s=x;act(FETCH);for(int j=0;j<150;j++){tick(.03,0);paint();}
  assert(fabs(x-s)<1&&mode!=FETCH);
  act(SLEEP);tick(2,0);assert(mode==SLEEP);act(PAT);assert(mode==JUMP);
 }
 puts("PASS: simultaneous reminders, tasks, pause, resume, finish, cleanup, five avatars and feedback");
}
