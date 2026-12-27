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
static uint16_t want[H][W];
static double now(void){return CFAbsoluteTimeGetCurrent()*1000;}
static void spin(double ms){double t=now()+ms; while(now()<t);}
static int fRead(int i,uint8_t*b,unsigned long*n){ reads++; size_t k=qn-qa; if(!k){done=1;return 0;} if(k>*n)k=*n; if(k>4096)k=4096;
  if(usb_cmd_ms>0)spin(2*usb_cmd_ms+k/(usb_mbs*1000.0)); memcpy(b,q+qa,k); qa+=k; *n=k; return 1;}
static int fWrite(int i,uint8_t*b,unsigned long*n){ writes++; replyn=*n<32?*n:32; memcpy(reply,b,replyn); return 1;}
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
  put("\x16""CAL00D0",8); fill(0,0,0,W,H); packet(0,0,0,W,H); run("hello + first full picture",1); printf("  reply to CAL: %zu bytes: ",replyn); for(size_t i=0;i<replyn;i++)printf("%02x ",reply[i]); puts("");
  for(int i=1;i<=8;i++){fill(i,0,0,W,H);packet(0,0,0,W,H);} run("full TYPZ2",8);

  #define NOTE(x) do{ hdr(x); }while(0)
  extern void raw(const char*,const uint8_t*,int);
  static uint8_t nb[W*H/2]; 
  // 8 colours, whole, each frame different; compare with what it should be
  for(int k=0;k<8;k++){ for(int r=0;r<H;r++)for(int c=0;c<W;c++){int v=((r/9+c/16+k)%8)*2; want[r][c]=(v&8?0xf800:0)|(v&4?0x07e0:0)|(v&2?0x1f:0); int i=r*W+c; if(i&1)nb[i/2]|=v; else nb[i/2]=v<<4;}
    char hd[40]; sprintf(hd,"\x0BTYPZ2%08X%04X%04X1RC3",W*H/2,H,W); raw(hd,nb,W*H/2);} run("1RC3 full, 8 colours",8);
  // 8-colour partial, in 8-colour mode
  int px=64,py=40,pw=200,ph=40; for(int k=0;k<30;k++){ for(int r=0;r<ph;r++)for(int c=0;c<pw;c++){int v=((r/5+c/8+k)%8)*2; want[py+r][px+c]=(v&8?0xf800:0)|(v&4?0x07e0:0)|(v&2?0x1f:0); int i=r*pw+c; if(i&1)nb[i/2]|=v; else nb[i/2]=v<<4;}
    char hd[40]; sprintf(hd,"\x0BTYPB1%08X%04X%04X%04X%04X",pw*ph/2,px,py,pw,ph); raw(hd,nb,pw*ph/2);} run("TYPB1 200x40 in 8 colours",30);
  // back to full colour, then a full-colour partial
  fill(9,0,0,W,H); packet(0,0,0,W,H); fill(10,20,20,100,20); packet(1,20,20,100,20); run("back to full colour + a partial",2);
  // half size
  { static uint8_t z[192*108*2]; for(int k=0;k<8;k++){memset(z,k*17,sizeof z); char hd[40]; sprintf(hd,"\x0BTYPZ2%08X%04X%04X1RC2",192*108*2,108,192); raw(hd,z,sizeof z);} run("half size 192x108 (pixels n/a)",8);
    int o1=1; Ivar uf=class_getInstanceVariable(object_getClass(ctl),"m_updateFlg"); memcpy((char*)(__bridge void*)ctl+ivar_getOffset(uf),&o1,4);
    void*bm=((void*(*)(id,SEL))objc_msgSend)(ctl,sel_registerName("createBitmap")); CGImageRef im=bm?((CGImageRef(*)(void*))(base+0x16cf6))(bm):0; if(im)printf("  half size image %zux%zu\n",CGImageGetWidth(im),CGImageGetHeight(im)); }
  exit(0);}}
void raw(const char*hd,const uint8_t*d,int n){ int hl=(int)strlen(hd); uint8_t s=0; for(int i=1;i<hl;i++)s+=hd[i]; for(int i=0;i<n;i++)s+=d[i]; put(hd,hl); put(d,n); char e[3]; sprintf(e,"%02X",(uint8_t)-s); put(e,2);}
