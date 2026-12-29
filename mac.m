#include "agenda.h"
#include <sys/stat.h>
#include <mach-o/dyld.h>
#include <unistd.h>
typedef struct {double x,y;} Pt;
typedef struct {double w,h;} Sz;
typedef struct {Pt p;Sz s;} Rect;
typedef signed char BOOL;
#define nil ((id)0)
#define rect(a,b,c,d) ((Rect){{a,b},{c,d}})
__attribute__((objc_root_class)) @interface NSObject
+(id)alloc;-(id)init;-(void)release;-(long)tag;
@end
@interface NSString:NSObject
+(id)stringWithUTF8String:(const char*)s;-(const char*)UTF8String;
@end
@interface NSApplication:NSObject
+(NSApplication*)sharedApplication;-(void)run;-(void)activateIgnoringOtherApps:(BOOL)b;-(void)finishLaunching;-(BOOL)setActivationPolicy:(long)mode;
@end
@interface NSScreen:NSObject
+(NSScreen*)mainScreen;-(Rect)visibleFrame;
@end
@interface NSEvent:NSObject
+(Pt)mouseLocation;-(unsigned long)modifierFlags;
@end
@interface NSMenu:NSObject
-(id)initWithTitle:(id)s;-(void)addItem:(id)i;+(void)popUpContextMenu:(id)menu withEvent:(id)e forView:(id)v;
@end
@interface NSMenuItem:NSObject
+(id)separatorItem;-(id)initWithTitle:(id)s action:(SEL)a keyEquivalent:(id)key;
-(void)setTarget:(id)t;-(void)setTag:(long)n;-(void)setState:(long)v;-(void)setSubmenu:(id)m;
@end
@interface NSColor:NSObject
+(id)clearColor;+(id)colorWithCalibratedRed:(double)r green:(double)g blue:(double)b alpha:(double)a;
@end
@interface NSView:NSObject
-(id)initWithFrame:(Rect)frame;-(void)setFrame:(Rect)r;-(void)setNeedsDisplay:(BOOL)b;-(void)addSubview:(id)v;-(void)setHidden:(BOOL)v;
@end
@interface NSTextField:NSView
-(void)setStringValue:(id)s;-(NSString*)stringValue;-(void)setEditable:(BOOL)b;-(void)setSelectable:(BOOL)b;
-(void)setBezeled:(BOOL)b;-(void)setDrawsBackground:(BOOL)b;-(void)setBackgroundColor:(id)c;-(void)setTextColor:(id)c;-(void)setAlignment:(long)a;-(void)setLineBreakMode:(long)n;
@end
@interface NSWindow:NSObject
-(id)initWithContentRect:(Rect)r styleMask:(unsigned long)style backing:(unsigned long)b defer:(BOOL)d;
-(void)setOpaque:(BOOL)b;-(void)setBackgroundColor:(id)c;-(void)setHasShadow:(BOOL)b;-(void)setLevel:(long)v;
-(void)setContentView:(id)v;-(void)orderFrontRegardless;-(void)setFrameOrigin:(Pt)p;-(void)setIgnoresMouseEvents:(BOOL)b;-(void)setInitialFirstResponder:(id)v;
@end
@interface NSAlert:NSObject
-(void)setMessageText:(id)t;-(void)setAccessoryView:(id)v;-(id)addButtonWithTitle:(id)s;-(long)runModal;-(NSWindow*)window;
@end
@interface NSBitmapImageRep:NSObject
-(id)initWithBitmapDataPlanes:(unsigned char**)planes pixelsWide:(long)w pixelsHigh:(long)h bitsPerSample:(long)bits samplesPerPixel:(long)spp hasAlpha:(BOOL)a isPlanar:(BOOL)p colorSpaceName:(id)c bitmapFormat:(unsigned long)flags bytesPerRow:(long)stride bitsPerPixel:(long)bpp;
-(BOOL)drawInRect:(Rect)r;
@end
@interface NSTimer:NSObject
+(id)scheduledTimerWithTimeInterval:(double)t target:(id)target selector:(SEL)s userInfo:(id)info repeats:(BOOL)r;
@end
static NSApplication *app;
static NSWindow *win;
static NSMenu *cur;
static NSView *view;
static NSBitmapImageRep *rep;
static NSTextField *label;
static Rect area;
static char path[4096],tmpPath[4104];
static id str(const char *c){return [NSString stringWithUTF8String:c];}
static int writeData(void){
 FILE *f=fopen(tmpPath,"wb");if(!f)return 0;
 int ok=fwrite(&db,sizeof db,1,f)==1;
 int err=fclose(f);return ok&&!err&&!rename(tmpPath,path);
}
static int prompt(const char *title,const char *value,char buf[LEN]){
 [app activateIgnoringOtherApps:1];
 NSAlert *box=[[NSAlert alloc]init];
 [box setMessageText:str(title)];
 NSTextField *input=[[NSTextField alloc]initWithFrame:rect(0,0,344,26)];
 [input setStringValue:str(value)];[box setAccessoryView:input];
 [box addButtonWithTitle:str("确定")];[box addButtonWithTitle:str("取消")];
 [[box window]setInitialFirstResponder:input];
 long res=[box runModal];const char *s=[[input stringValue]UTF8String];
 if(res==1000&&s&&strlen(s)<LEN)strcpy(buf,s);
 else if(res==1000){say("内容过长，请缩短文字",6);res=0;}
 [input release];[box release];return res==1000;
}
static void append(int n,const char *s){
 if(!n){[cur addItem:[NSMenuItem separatorItem]];return;}
 NSMenuItem *it=[[NSMenuItem alloc]initWithTitle:str(s) action:n>0?@selector(choose:):(SEL)0 keyEquivalent:str("")];
 if(n<0){NSMenu *old=cur;cur=[[NSMenu alloc]initWithTitle:str(s)];menuContent(-n,append);[it setSubmenu:cur];[cur release];cur=old;}
 else{[it setTarget:view];[it setTag:n];[it setState:checked(n)];}
 [cur addItem:it];[it release];
}
static Pt cursor(void){
 Pt pt=[NSEvent mouseLocation];return (Pt){pt.x-area.p.x,area.p.y+height-pt.y};
}
@interface PuppyView:NSView
-(void)choose:(id)sender;
@end
@implementation PuppyView
-(void)drawRect:(Rect)r{[rep drawInRect:rect(0,0,W,H)];}
-(BOOL)acceptsFirstMouse:(id)e{return 1;}
-(void)choose:(id)sender{int i=(int)[sender tag];if(i==99)exit(0);action(i);}
-(void)rightMouseDown:(id)e{
 cur=[[NSMenu alloc]initWithTitle:str("DockPups")];menuRoot(append);
 [NSMenu popUpContextMenu:cur withEvent:e forView:self];[cur release];
}
-(void)mouseDown:(NSEvent*)e{
 if([e modifierFlags]&(1ul<<18)){[self rightMouseDown:e];return;}
 Pt p=cursor();down(p.x,p.y);
}
-(void)mouseDragged:(id)e{Pt p=cursor();drag(p.x,p.y);}
-(void)mouseUp:(id)e{up();}
-(void)pulse:(id)t{
 @autoreleasepool{
 area=[[NSScreen mainScreen]visibleFrame];width=(int)area.s.w;height=(int)area.s.h;
 Pt p=cursor();updateTime(time(NULL));tick(1.0/30,p.x);paint();
 [win setFrameOrigin:(Pt){area.p.x+x-CX,area.p.y+height-y}];
 int ax=(int)(p.x-x+CX),ay=(int)(p.y-y+H);
 BOOL inside=ax>=0&&ax<W&&ay>=0&&ay<H&&frame[ay][ax][3]>28;
 [win setIgnoresMouseEvents:!pressed&&!inside];
 [label setHidden:!*caption];
 if(*caption){
  int w=(int)bound(38+strlen(caption)*6,130,430);
  int left=(int)bound(CX-w/2,CX-x+4,CX+width-x-w-4);
  [label setFrame:rect(left,fmin(H-28,size+7+(mode==JUMP?24:0)),w,25)];
  [label setStringValue:str(caption)];
 }
 [self setNeedsDisplay:1];
 }
}
@end
int main(void){
 @autoreleasepool{
 char file[4096];uint32_t len=sizeof file;
 if(_NSGetExecutablePath(file,&len)||!strrchr(file,'/')||strlen(file)>4050)return 1;
 strcpy(strrchr(file,'/')+1,"../Resources/dogs.bin");
 if(!load(fopen(file,"rb")))return 1;
 const char *home=getenv("HOME");if(!home||strlen(home)>3900)return 1;
 snprintf(path,sizeof path,"%s/Library/Application Support/DockPupsPlay",home);
 mkdir(path,0700);strcat(path,"/agenda.dat");snprintf(tmpPath,sizeof tmpPath,"%s.tmp",path);
 restore(fopen(path,"rb"));
 app=[NSApplication sharedApplication];[app setActivationPolicy:1];[app finishLaunching];
 area=[[NSScreen mainScreen]visibleFrame];x=.76*area.s.w;y=area.s.h;
 win=[[NSWindow alloc]initWithContentRect:rect(0,0,W,H) styleMask:0 backing:2 defer:0];
 [win setOpaque:0];[win setBackgroundColor:[NSColor clearColor]];[win setLevel:3];[win setHasShadow:0];
 view=[[PuppyView alloc]initWithFrame:rect(0,0,W,H)];[win setContentView:view];
 static unsigned char *planes[5];planes[0]=(unsigned char*)frame;
 rep=[[NSBitmapImageRep alloc]initWithBitmapDataPlanes:planes pixelsWide:W pixelsHigh:H bitsPerSample:8 samplesPerPixel:4 hasAlpha:1 isPlanar:0 colorSpaceName:str("NSDeviceRGBColorSpace") bitmapFormat:((1ul<<9)|1) bytesPerRow:W*4 bitsPerPixel:32];
 if(!rep)return 1;
 label=[[NSTextField alloc]initWithFrame:rect(100,170,300,26)];
 [label setBezeled:0];[label setEditable:0];[label setSelectable:0];[label setDrawsBackground:1];[label setAlignment:2];[label setLineBreakMode:4];
 [label setTextColor:[NSColor colorWithCalibratedRed:.27 green:.17 blue:.13 alpha:1]];
 [label setBackgroundColor:[NSColor colorWithCalibratedRed:1 green:.97 blue:.86 alpha:.99]];
 [view addSubview:label];[win orderFrontRegardless];
 [NSTimer scheduledTimerWithTimeInterval:1.0/30 target:view selector:@selector(pulse:) userInfo:nil repeats:1];
 [app run];
 }return 0;
}
