#import <Cocoa/Cocoa.h>
#import <objc/runtime.h>
#import <objc/message.h>
#include <mach/mach.h>
#include <mach-o/dyld.h>
#include <pthread.h>
#define W 384
#define H 216
static uint8_t *base; static id ctl;
static uint8_t *q; static size_t qn,qa,cap; static int reads, writes, posts_new, posts_upd, redraws; static uint8_t reply[32]; static size_t replyn;
static double usb_cmd_ms, usb_mbs; static int done;
static double now(void){return CFAbsoluteTimeGetCurrent()*1000;}
static void spin(double ms){double t=now()+ms; while(now()<t);}

#include "/Volumes/Code/cg100-plus/.work/screen/lib/scrproto.h"
static scr_t S; static int live_k, scene, looks; static double live_t0, live_end, nextdraw; static bool fresh; static int kinds[3];
static uint16_t want[H][W];
static void fillr(int s,int x,int y,int w,int h){for(int r=y;r<y+h;r++)for(int c=x;c<x+w;c++)want[r][c]=(uint16_t)((r*211+c*7+s)*40503u);}
static void draw(void){ int k=live_k++; fresh=true;
  switch(scene){case 0: fillr(k+1,8*(k%40),40,12,16);break; case 1: memmove(want,want[8],(H-8)*sizeof want[0]); fillr(k*37,0,H-8,W,8);break;
  case 2: if(k%60==0)fillr(k*7+3,0,0,W,H); break; case 3: fillr(k+1,0,0,384,40); fillr(k+5,100,200,8,8); break; case 4: fillr(k,100,60,160,90);break; } }
static void idle(void){ double n=now(); uint32_t m=(uint32_t)(n-live_t0)+5000;
  if(n<live_end && n>=nextdraw){ draw(); nextdraw+=1000/60.; }
  scr_tick(&S,m); if(!scr_room(&S))return;
  if(fresh){fresh=false; looks++; for(int y=0;y<H;y++){ static uint16_t row[W] __attribute__((aligned(4))); memcpy(row,want[y],sizeof row); scr_row(&S,y,row);} scr_seen(&S,m);}
  if(!scr_due(&S,m)||!scr_make(&S,m))return; const uint8_t*p=S.made; kinds[p[4]=='B'?2:p[25]=='3'?1:0]++; scr_go(&S); }
static int fRead(int i,uint8_t*b,unsigned long*n){ reads++; for(;;){ idle(); if(S.out_n)break; if(now()>live_end+700){done=1;*n=0;return 0;} usleep(500);} 
  size_t k=S.out_n; if(k>*n)k=*n; if(k>4096)k=4096; if(usb_cmd_ms>0)spin(2*usb_cmd_ms+k/(usb_mbs*1000.0)); memcpy(b,S.out,k); scr_taken(&S,k,(uint32_t)(now()-live_t0)+5000); *n=k; return 1;}
static int fWrite(int i,uint8_t*b,unsigned long*n){ writes++; replyn=*n<32?*n:32; memcpy(reply,b,replyn); scr_given(&S,b,*n,(uint32_t)(now()-live_t0)+5000); return 1;}
static void patch(uintptr_t off,void*f){ uint8_t*p=base+off; uint8_t j[12]={0x48,0xb8}; memcpy(j+2,&f,8); j[10]=0xff;j[11]=0xe0;
  kern_return_t r=vm_protect(mach_task_self(),(vm_address_t)p,12,0,VM_PROT_READ|VM_PROT_WRITE|VM_PROT_COPY); if(r){printf("protect %d\n",r);exit(1);}
  memcpy(p,j,12); vm_protect(mach_task_self(),(vm_address_t)p,12,0,VM_PROT_READ|VM_PROT_EXECUTE);}
static void put(const void*d,size_t n){ if(qn+n>cap){cap=(qn+n)*2;q=realloc(q,cap);} memcpy(q+qn,d,n); qn+=n;}
static void packet(int part,int x,int y,int w,int h){
  char hd[40]; int hl; int sz=w*h*2;
  if(part) hl=sprintf(hd,"\x0BTYPB1%08X%04X%04X%04X%04X",sz,x,y,w,h); else hl=sprintf(hd,"\x0BTYPZ2%08X%04X%04X1RC2",sz,h,w);
  uint8_t s=0; for(int i=1;i<hl;i++)s+=hd[i]; put(hd,hl);
  for(int r=0;r<h;r++)for(int c=0;c<w;c++){uint16_t v=want[y+r][x+c]; uint8_t b[2]={v>>8,v}; s+=b[0];s+=b[1]; put(b,2);}
  char e[3]; sprintf(e,"%02X",(uint8_t)-s); put(e,2);}
static int check(void){ int o1=1; Ivar uf=class_getInstanceVariable(object_getClass(ctl),"m_updateFlg"); memcpy((char*)(__bridge void*)ctl+ivar_getOffset(uf),&o1,4); // look at what the app holds
  typedef id (*M)(id,SEL); void*bm=((void*(*)(id,SEL))objc_msgSend)(ctl,sel_registerName("createBitmap")); if(!bm)return -1;
  CGImageRef im=((CGImageRef(*)(void*))(base+0x16cf6))(bm); if(!im)return -2;
  int iw=(int)CGImageGetWidth(im),ih=(int)CGImageGetHeight(im); CFDataRef d=CGDataProviderCopyData(CGImageGetDataProvider(im));
  const uint8_t*p=CFDataGetBytePtr(d); size_t bpr=CGImageGetBytesPerRow(im); int bpp=(int)CGImageGetBitsPerPixel(im)/8; int bad=0,sx=iw/W,sy=ih/H;
  static int said; if(!said++)printf("  app's image %dx%d, %d bytes a pixel\n",iw,ih,bpp);
  if(iw!=W)return -3;
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){const uint8_t*a=p+y*sy*bpr+x*sx*bpp; uint16_t v=want[y][x]; int r=(v>>11)*255/31,g=((v>>5)&63)*255/63,b=(v&31)*255/31;
    if(abs(a[0]-r)>9||abs(a[1]-g)>9||abs(a[2]-b)>9)bad++;}
  CFRelease(d); ((void(*)(id,SEL))objc_msgSend)(ctl,sel_registerName("deleteBitmapScn")); return bad;}
@interface Obs:NSObject @end
@implementation Obs
-(void)n:(NSNotification*)n{posts_new++; [self draw];} -(void)u:(NSNotification*)n{posts_upd++; [self draw];}
-(void)draw{ void*bm=((void*(*)(id,SEL))objc_msgSend)(ctl,sel_registerName("createBitmap")); if(bm){redraws++; ((void(*)(id,SEL))objc_msgSend)(ctl,sel_registerName("deleteBitmapScn"));} }
@end
static void*loop(void*a){ @autoreleasepool{ while(!done) ((void(*)(id,SEL))objc_msgSend)(ctl,sel_registerName("readRequest")); } return 0;}
static void run(const char*name,int pics){ reads=posts_new=posts_upd=redraws=0; done=0; qa=0; double t=now(); pthread_t th; pthread_create(&th,0,loop,0);
  while(!done)[[NSRunLoop currentRunLoop] runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:0.002]]; pthread_join(th,0); double ms=now()-t;
  for(int i=0;i<20;i++)[[NSRunLoop currentRunLoop] runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:0.002]];
  int bad=check(); printf("%-34s %3d pics %7.0f ms  %6.1f ms each  %5.1f a second  reads/pic %5.1f  notices %d+%d redraws %d  wrong pixels %d status %d\n",name,pics,ms,ms/pics,pics*1000/ms,reads/(double)pics,posts_new,posts_upd,redraws,bad,((int(*)(id,SEL))objc_msgSend)(ctl,sel_registerName("status")));
  qn=0; fflush(stdout);}
static void fill(int s,int x,int y,int w,int h){for(int r=y;r<y+h;r++)for(int c=x;c<x+w;c++)want[r][c]=(uint16_t)((r*211+c*7+s)*40503u);}
__attribute__((constructor)) static void go(void){ @autoreleasepool{
  setvbuf(stdout,0,_IOLBF,0); alarm(50); base=(uint8_t*)_dyld_get_image_header(0); patch(0x1e070,fRead); patch(0x1e0f0,fWrite);
  usb_cmd_ms=getenv("CMD")?atof(getenv("CMD")):0; usb_mbs=getenv("MBS")?atof(getenv("MBS")):20;
  ctl=[[objc_getClass("RTSTPControllerASPI") alloc] init];
  int zero=0,one=1; Ivar v=class_getInstanceVariable(object_getClass(ctl),"m_deviceIndex"); memcpy((char*)(__bridge void*)ctl+ivar_getOffset(v),&zero,4);
  v=class_getInstanceVariable(object_getClass(ctl),"m_isAutoUpdate"); memcpy((char*)(__bridge void*)ctl+ivar_getOffset(v),&one,4);
  ((void(*)(id,SEL,int))objc_msgSend)(ctl,sel_registerName("setStatus:"),2);
  Obs*o=[Obs new]; NSNotificationCenter*c=[NSNotificationCenter defaultCenter];
  [c addObserver:o selector:@selector(n:) name:@"com.casio.ScreenReceiver.recvScreenNew.notification" object:nil];
  [c addObserver:o selector:@selector(u:) name:@"com.casio.ScreenReceiver.recvScreenUpdate.notification" object:nil];
  printf("CMD=%.2f ms MBS=%.0f\n",usb_cmd_ms,usb_mbs);

  static uint8_t room[SCR_ROOM] __attribute__((aligned(4))); scr_init(&S,room); live_t0=now(); scr_configured(&S,5000);
  const char*nm[]={"typing (12x16)","list scrolling, all of it","new screen each second","top fifth moves + small below","animation 160x90"};
  fresh=true; live_end=0; scene=-1; run("first picture",1);
  for(int i=0;i<5;i++){ scene=i; live_k=0; memset(kinds,0,sizeof kinds); looks=0; uint32_t p0=S.pics; nextdraw=now(); live_end=nextdraw+3000; run(nm[i],1);
    printf("   packets %u in 3 s = %.1f a second; whole full %d, whole 8 colours %d, rectangles %d; looks %d\n",S.pics-p0,(S.pics-p0)/3.0,kinds[0],kinds[1],kinds[2],looks);}
  exit(0);}}
void raw(const char*hd,const uint8_t*d,int n){ int hl=(int)strlen(hd); uint8_t s=0; for(int i=1;i<hl;i++)s+=hd[i]; for(int i=0;i<n;i++)s+=d[i]; put(hd,hl); put(d,n); char e[3]; sprintf(e,"%02X",(uint8_t)-s); put(e,2);}
