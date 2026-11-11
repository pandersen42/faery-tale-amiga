import sys, math
N=1024; px=bytearray(N*N*3)
def put(x,y,c):
    if 0<=x<N and 0<=y<N: i=(y*N+x)*3; px[i:i+3]=bytes(c)
for y in range(N):
    for x in range(N):
        t=y/N; put(x,y,(int(20+30*t),int(30+40*t),int(80+50*t)))
import random; random.seed(3)
for _ in range(40):
    x,y=random.randrange(N),random.randrange(int(N*.45))
    for dx in range(-2,3):
        for dy in range(-2,3): put(x+dx,y+dy,(230,230,255))
def poly(pts,c):
    ys=[p[1] for p in pts]
    for y in range(int(min(ys)),int(max(ys))+1):
        xs=[]
        for i in range(len(pts)):
            (x1,y1),(x2,y2)=pts[i],pts[(i+1)%len(pts)]
            if (y1<=y<y2) or (y2<=y<y1): xs.append(x1+(y-y1)*(x2-x1)/(y2-y1))
        xs.sort()
        for a,b in zip(xs[::2],xs[1::2]):
            for x in range(int(a),int(b)+1): put(x,y,c)
# glow
for y in range(N):
    for x in range(N):
        d=math.hypot(x-512,y-560)
        if d<380:
            i=(y*N+x)*3; k=(1-d/380)**2*0.6
            px[i]=min(255,int(px[i]+k*200)); px[i+1]=min(255,int(px[i+1]+k*160)); px[i+2]=int(px[i+2]*(1-k*.5))
poly([(170,800),(512,860),(854,800),(854,830),(512,890),(170,830)],(90,50,30))   # cover
poly([(190,520),(512,600),(512,850),(190,790)],(245,225,160))   # left page
poly([(834,520),(512,600),(512,850),(834,790)],(240,215,150))   # right page
# sword: blade from (300,820) to (760,260)
def thick(x1,y1,x2,y2,w,c):
    L=math.hypot(x2-x1,y2-y1); nx,ny=-(y2-y1)/L*w,(x2-x1)/L*w
    poly([(x1+nx,y1+ny),(x2+nx,y2+ny),(x2-nx,y2-ny),(x1-nx,y1-ny)],c)
thick(360,760,780,240,22,(200,205,215)); thick(360,760,780,240,6,(250,250,255))
thick(300,690,420,830,18,(210,160,40))   # crossguard
thick(250,880,350,760,14,(110,60,30))    # grip
for dx in range(-26,27):
    for dy in range(-26,27):
        if dx*dx+dy*dy<26*26: put(235+dx,900+dy,(220,170,50))
sys.stdout.buffer.write(b"P6 %d %d 255\n"%(N,N)+px)
