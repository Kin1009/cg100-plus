# sizes and PC-side times for the PC -> calculator picture (396x224 RGB565), made-up desktop-like frames
import numpy as np,time,zlib
from PIL import Image,ImageDraw
W,H=396,224
def desk(t,kind):
    im=Image.new('RGB',(1920,1080),(236,238,242)); d=ImageDraw.Draw(im)
    d.rectangle((0,0,1920,60),fill=(40,44,60)); d.rectangle((80,120,1500,1000),fill=(255,255,255))
    r=np.random.RandomState(1)
    off=t*24 if kind=='scroll' else 0
    for i in range(60):
        y=140+i*34-off%34; 
        if 130<y<980:
            x=110
            for w in np.random.RandomState(i+off//34).randint(20,140,12):
                if x+w<1480: d.rectangle((x,y,x+int(w),y+14),fill=(60,60,70))
                x+=int(w)+12
    if kind=='cursor': d.polygon([(500+t*20,400),(500+t*20,430),(520+t*20,420)],fill=(0,0,0))
    if kind=='type': d.rectangle((110+t*14,960,122+t*14,980),fill=(0,0,0))
    if kind=='video':
        y,x=np.mgrid[0:1080,0:1920]; a=np.stack([127+120*np.sin((x+t*30)/170+y/230),127+120*np.sin((y-t*22)/140),127+120*np.cos((x+y+t*40)/260)],2)
        a+=np.random.RandomState(t).normal(0,4,a.shape); im=Image.fromarray(a.clip(0,255).astype('u1'))
    return im
def to565(im,flt):
    a=np.asarray(im.resize((W,H),flt)).astype('u2'); return (((a[...,0]>>3)<<11)|((a[...,1]>>2)<<5)|(a[...,2]>>3)).astype('u2')
def rle(v): # one count byte + 2 per run (runs <=128) or literals
    f=v.ravel(); cut=np.flatnonzero(np.diff(f))+1; runs=np.diff(np.r_[0,cut,f.size]); n=0
    lit=runs==1; n+=3*np.ceil(runs[~lit]/128).sum()+2*lit.sum(); e=np.diff(np.r_[0,lit.astype(int),0]); n+=(e==1).sum(); return int(n)
def tiles(a,b,s=16):
    n=0
    d=a!=b
    for y in range(0,H,s):
        for x in range(0,W,s):
            if d[y:y+s,x:x+s].any(): n+=4+2*d[y:y+s,x:x+s].size
    return n
full=W*H*2
print('full frame',full)
for k in('still','cursor','type','scroll','video'):
    f=[to565(desk(t,k),Image.BOX) for t in range(8)]
    ch=[tiles(f[i],f[i-1]) for i in range(1,8)]; r=[rle(x) for x in f[1:]]; dr=[rle(f[i]^f[i-1]) for i in range(1,8)]; z=[len(zlib.compress((f[i]^f[i-1]).tobytes(),1)) for i in range(1,8)]
    print(f'{k:7} changed 16x16 tiles {np.mean(ch)/1024:6.1f} KiB  RLE {np.mean(r)/1024:6.1f}  RLE of difference {np.mean(dr)/1024:6.1f}  zlib of difference {np.mean(z)/1024:6.1f}')
im=desk(0,'scroll')
for n,fl in(('LANCZOS',Image.LANCZOS),('BOX',Image.BOX),('BILINEAR',Image.BILINEAR)):
    t=time.perf_counter(); [im.resize((W,H),fl) for _ in range(20)]; print('resize',n,round((time.perf_counter()-t)*50,2),'ms')
s=im.resize((W,H)); t=time.perf_counter(); 
for _ in range(50):
    a=np.asarray(s).astype('u2'); ((((a[...,0]>>3)<<11)|((a[...,1]>>2)<<5)|(a[...,2]>>3)).astype('>u2')).tobytes()
print('convert',round((time.perf_counter()-t)*20,2),'ms')
