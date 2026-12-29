#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wchar.h>
#include "agenda.h"
static wchar_t path[1024],tmpPath[1024];
static HWND dog,box,edit;
static HDC dc;
static void *pixels;
static HFONT font;
static int answer,busy;
static RECT area;
static wchar_t *wide(const char *s){
 static wchar_t out[1600];MultiByteToWideChar(CP_UTF8,0,s,-1,out,1600);return out;
}
static int writeData(void){
 FILE *f=_wfopen(tmpPath,L"wb");if(!f)return 0;
 int ok=fwrite(&db,sizeof db,1,f)==1;
 int e=fclose(f);return ok&&!e&&MoveFileExW(tmpPath,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}
static int prompt(const char *title,const char *value,char buf[LEN]){
 answer=0;
 box=CreateWindowExW(WS_EX_TOPMOST|WS_EX_DLGMODALFRAME,L"DockPupsInput",wide(title),WS_CAPTION|WS_SYSMENU|WS_POPUP,
 area.left+width/2-217,area.top+height/2-80,434,160,dog,0,GetModuleHandleW(0),0);
 if(!box)return 0;
 edit=CreateWindowExW(WS_EX_CLIENTEDGE,L"EDIT",wide(value),WS_VISIBLE|WS_CHILD|WS_TABSTOP|ES_AUTOHSCROLL,18,18,390,33,box,(HMENU)3,0,0);
 SendMessageW(edit,EM_SETLIMITTEXT,78,0);
 HWND ok=CreateWindowW(L"BUTTON",L"确定",WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_DEFPUSHBUTTON,318,70,90,34,box,(HMENU)1,0,0);
 HWND cancel=CreateWindowW(L"BUTTON",L"取消",WS_CHILD|WS_VISIBLE|WS_TABSTOP,211,70,90,34,box,(HMENU)2,0,0);
 SendMessageW(edit,WM_SETFONT,(WPARAM)font,1);SendMessageW(ok,WM_SETFONT,(WPARAM)font,1);SendMessageW(cancel,WM_SETFONT,(WPARAM)font,1);
 EnableWindow(dog,FALSE);ShowWindow(box,SW_SHOW);SetForegroundWindow(box);SetFocus(edit);SendMessageW(edit,EM_SETSEL,0,-1);
 MSG msg;
 while(!answer&&GetMessageW(&msg,0,0,0)>0){
  if(msg.message==WM_KEYDOWN&&msg.wParam==VK_ESCAPE){answer=2;break;}
  if(msg.message==WM_KEYDOWN&&msg.wParam==VK_RETURN&&msg.hwnd==edit){answer=1;break;}
  if(!IsDialogMessageW(box,&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}
 }
 wchar_t v[80];GetWindowTextW(edit,v,80);
 if(answer==1)WideCharToMultiByte(CP_UTF8,0,v,-1,buf,LEN,0,0);
 EnableWindow(dog,TRUE);DestroyWindow(box);box=NULL;return answer==1;
}
static HMENU cur;
static void append(int id,const char *s){
 if(!id){AppendMenuW(cur,MF_SEPARATOR,0,0);return;}
 if(id==99&&strcmp(s,"退出 DockPups")==0&&cur==NULL)return;
 if(id<0){
  HMENU prev=cur;cur=CreatePopupMenu();menuContent(-id,append);
  AppendMenuW(prev,MF_POPUP,(UINT_PTR)cur,wide(s));cur=prev;
 }else{
  wchar_t text[1500],*w=wide(s);int i=0;
  while(*w&&i<1498){if(*w==L'&')text[i++]=L'&';text[i++]=*w++;}
  text[i]=0;AppendMenuW(cur,MF_STRING|(checked(id)?MF_CHECKED:0),id,text);
 }
}
static void display(void){
 paint();
 memcpy(pixels,frame,sizeof frame);
 if(caption[0]){
  wchar_t *s=wide(caption);SIZE sz;
  GetTextExtentPoint32W(dc,s,lstrlenW(s),&sz);
  int len=(int)bound(sz.cx+30,102,442);
  int l=(int)bound(CX-len/2,CX-x+4,CX+width-x-len-4);
  int top=(int)bound(H-size-39-(mode==JUMP?30:0),3,H-42);
  RECT r={l,top,l+len,top+33};
  HBRUSH br=CreateSolidBrush(RGB(255,246,219));FillRect(dc,&r,br);DeleteObject(br);
  RECT tx={l+10,top,l+len-10,top+33};
  DrawTextW(dc,s,-1,&tx,DT_SINGLELINE|DT_CENTER|DT_END_ELLIPSIS|DT_VCENTER|DT_NOPREFIX);
  for(int j=top;j<top+33;j++)for(int k=l;k<l+len;k++){
   int a=min(k-l,l+len-1-k),b=min(j-top,top+32-j);
   unsigned char *v=(unsigned char*)pixels+(j*W+k)*4;
   v[3]=a<8&&b<8&&(8-a)*(8-a)+(8-b)*(8-b)>64?0:255;
   if(!v[3])memset(v,0,4);
  }
 }
 POINT p={area.left+(int)x-CX,area.top+(int)y-H},src={0,0};
 SIZE wh={W,H};BLENDFUNCTION blend={0,0,255,AC_SRC_ALPHA};
 UpdateLayeredWindow(dog,NULL,&p,&wh,dc,&src,0,&blend,ULW_ALPHA);
}
static LRESULT CALLBACK windowProc(HWND h,UINT m,WPARAM w,LPARAM l){
 if(h==box){
  if(m==WM_CLOSE){answer=2;return 0;}
  if(m==WM_COMMAND&&(LOWORD(w)==1||LOWORD(w)==2)){answer=LOWORD(w);return 0;}
  return DefWindowProcW(h,m,w,l);
 }
 POINT p;GetCursorPos(&p);int mx=p.x-area.left,my=p.y-area.top;
 switch(m){
 case WM_DISPLAYCHANGE:case WM_SETTINGCHANGE:
  SystemParametersInfoW(SPI_GETWORKAREA,0,&area,0);width=area.right-area.left;height=area.bottom-area.top;clampPos();break;
 case WM_LBUTTONDOWN:down(mx,my);SetCapture(h);return 0;
 case WM_MOUSEMOVE:if(pressed)drag(mx,my);return 0;
 case WM_LBUTTONUP:up();ReleaseCapture();return 0;
 case WM_CAPTURECHANGED:if(pressed)up();return 0;
 case WM_RBUTTONUP:{
  if(busy)return 0;busy=1;
  SetForegroundWindow(h);cur=CreatePopupMenu();menuRoot(append);
  int id=TrackPopupMenu(cur,TPM_RETURNCMD|TPM_RIGHTBUTTON,p.x,p.y,0,h,NULL);
  DestroyMenu(cur);cur=NULL;PostMessageW(h,WM_NULL,0,0);
  if(id==99)DestroyWindow(h);else if(id)action(id);
  busy=0;return 0;
 }
 case WM_TIMER:{
  static ULONGLONG prev,deadline;ULONGLONG t=GetTickCount64();
  double dt=bound((t-prev)*.001,0,.2);
  if(!busy){
   if(t<deadline&&mode==REST&&!pressed)return 0;
   prev=t;updateTime(time(NULL));tick(dt,mx);display();deadline=t+((mode==REST&&!pressed)?120:0);
  }return 0;
 }
 case WM_DESTROY:PostQuitMessage(0);return 0;
 }
 return DefWindowProcW(h,m,w,l);
}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE prev,LPSTR args,int cmd){
 if(CreateMutexW(NULL,TRUE,L"Local\\DockPupsPlay-v3")&&GetLastError()==ERROR_ALREADY_EXISTS)return 0;
 wchar_t file[1024];if(GetModuleFileNameW(NULL,file,1000)>=1000)return 1;
 wcscpy(wcsrchr(file,L'\\')+1,L"dogs.bin");
 if(!load(_wfopen(file,L"rb"))){MessageBoxW(NULL,L"请先全部提取，保留同目录的 dogs.bin。",L"DockPups",MB_OK);return 1;}
 DWORD len=GetEnvironmentVariableW(L"LOCALAPPDATA",path,900);if(len<1||len>=900)return 1;
 wcscat(path,L"\\DockPupsPlay");CreateDirectoryW(path,NULL);wcscat(path,L"\\agenda.dat");
 wcscpy(tmpPath,path);wcscat(tmpPath,L".tmp");restore(_wfopen(path,L"rb"));
 SystemParametersInfoW(SPI_GETWORKAREA,0,&area,0);width=area.right-area.left;height=area.bottom-area.top;x=.76*width;y=height;
 WNDCLASSW cls={0};cls.lpfnWndProc=windowProc;cls.hInstance=inst;cls.hCursor=LoadCursorW(NULL,IDC_HAND);cls.hIcon=LoadIconW(inst,MAKEINTRESOURCE(1));cls.lpszClassName=L"DockPupsWindow";RegisterClassW(&cls);
 cls.lpszClassName=L"DockPupsInput";cls.hCursor=LoadCursorW(NULL,IDC_ARROW);cls.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&cls);
 dog=CreateWindowExW(WS_EX_LAYERED|WS_EX_TOOLWINDOW|WS_EX_TOPMOST,L"DockPupsWindow",L"DockPups 3.0",WS_POPUP,0,0,W,H,NULL,NULL,inst,NULL);
 if(!dog)return 1;
 dc=CreateCompatibleDC(NULL);BITMAPINFO b={0};b.bmiHeader=(BITMAPINFOHEADER){sizeof(BITMAPINFOHEADER),W,-H,1,32,BI_RGB};
 HBITMAP bm=CreateDIBSection(dc,&b,DIB_RGB_COLORS,&pixels,NULL,0);if(!bm)return 1;SelectObject(dc,bm);
 font=CreateFontW(-16,0,0,0,FW_MEDIUM,FALSE,FALSE,FALSE,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Microsoft YaHei UI");SelectObject(dc,font);
 SetTextColor(dc,RGB(72,48,29));SetBkMode(dc,TRANSPARENT);
 display();ShowWindow(dog,SW_SHOWNOACTIVATE);SetTimer(dog,1,33,NULL);
 MSG msg;while(GetMessageW(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}
 return 0;
}
