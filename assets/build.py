# assets/src -> build/atlas.bin (LZMS) + src/atlas.h + build/koy.ico   (python build.py)
import os,json,ctypes,struct,lzma
from collections import deque
from PIL import Image
import numpy as np
import extract
H=extract.H; G=H+'/src/lpcgen/spritesheets/'; OUT=os.path.join(H,'..','build'); os.makedirs(OUT,exist_ok=True)
PAL={m:json.load(open(H+f'/src/lpcgen/pal/{m}.json')) for m in('hair','cloth','body')}; BASE=dict(hair='orange',cloth='white',body='light')
rgb=lambda h:tuple(int(h[i:i+2],16) for i in(1,3,5))
def recolor(i,mat,col):
    a=[rgb(c) for c in PAL[mat][BASE[mat]]]; b=[rgb(c) for c in PAL[mat][col]]; i=i.copy(); p=i.load(); cache={}
    for y in range(i.height):
        for x in range(i.width):
            r,g,bb,al=p[x,y]
            if not al: continue
            c=(r,g,bb)
            if c not in cache:
                k=min(range(len(a)),key=lambda k:sum((u-v)**2 for u,v in zip(a[k],c))); cache[c]=b[k]
            p[x,y]=cache[c]+(al,)
    return i
def layer(path,anim,size):
    for q in(G+f'{path}/{anim}.png',):
        if os.path.exists(q): return Image.open(q).convert('RGBA')
    print('  eksik',path,anim); return Image.new('RGBA',size)
SZ=dict(walk=(576,256),slash=(384,256),sit=(192,256))
def person(anim,sex,skin,head,hair,hc,parts,beard=None):
    s=SZ[anim]; o=Image.new('RGBA',s); leg='male' if sex=='male' else 'thin'
    sh=layer('shadow/adult',anim,s)
    for y in range(s[1]):
        pass
    o.alpha_composite(sh) if sh.size==s else None
    def add(p,m=None,c=None):
        i=layer(p,anim,s)
        if c: i=recolor(i,m,c)
        o.alpha_composite(i.crop((0,0)+s))
    add(f'body/bodies/{sex}','body',skin)
    for p,c in parts: add(p.format(sex=sex,leg=leg),'cloth',c)
    add(f'head/heads/human/{head}','body',skin); add('eyes/human/adult/default')
    if beard: add(f'beards/{beard}','hair',hc)
    if hair: add(f'hair/{hair}/adult','hair',hc)
    return tag(o,layer(f'head/heads/human/{head}',anim,s),'hb')
def tag(o,head,what):
    """kislik bolgeleri alfa ile isaretle: 253 bere, 251 bere kenari, 252 atki (yalnizca kisin boyanir)"""
    o=o.copy(); p=o.load()
    for fy in range(0,o.height,64):
        for fx in range(0,o.width,64):
            bb=head.crop((fx,fy,fx+64,fy+64)).getbbox()
            if not bb: continue
            x0,y0,x1,y1=bb; cx=(x0+x1)/2
            for y in range(64):
                for x in range(64):
                    if p[fx+x,fy+y][3]<250: continue
                    t=0
                    if 'h' in what and x0-3<=x<=x1+2:
                        if y<y0+7: t=253
                        elif y<y0+10: t=251
                    if 'b' in what and y1-1<=y<=y1+3 and abs(x+.5-cx)<=8: t=252
                    if 'b' in what and fy!=0 and y1+3<y<=y1+9 and 2<=x-cx<=5: t=252
                    if t: p[fx+x,fy+y]=p[fx+x,fy+y][:3]+(t,)
    return o
LS='torso/clothes/longsleeve/longsleeve/{sex}'; CA='torso/clothes/longsleeve/longsleeve2_cardigan/{sex}'; OV='torso/aprons/overalls/{sex}'; SU='torso/aprons/suspenders/{sex}'
PA='legs/pants/{leg}'; SK='legs/skirts/plain/{leg}'; SH='feet/shoes/basic/{leg}'; BO='feet/boots/basic/{leg}'
NPC=[ # ilk ucu isci
 ('male','light','male','messy1','dark_brown',[(BO,'brown'),(PA,'navy'),(LS,'red'),(OV,'blue')],'beard/medium'),
 ('male','bronze','male','curly_short','black',[(BO,'leather'),(PA,'brown'),(LS,'yellow'),(SU,'walnut')],None),
 ('female','light','female','bangs_bun','ginger',[(BO,'brown'),(PA,'bluegray'),(LS,'teal'),(OV,'brown')],None),
 ('female','olive','female','long','dark_brown',[(SH,'brown'),(SK,'purple'),(LS,'lavender')],None),
 ('male','light','male_elderly','balding','white',[(SH,'black'),(PA,'gray'),(CA,'forest')],'beard/winter/male'),
 ('female','light','female_elderly','bangs_bun','white',[(SH,'black'),(SK,'maroon'),(LS,'rose')],None),
 ('male','brown','male','parted','black',[(SH,'walnut'),(PA,'tan'),(LS,'sky')],None),
 ('female','brown','female','bob','black',[(SH,'red'),(SK,'yellow'),(LS,'orange')],None),
 ('male','light','male_plump','plain','blonde',[(SH,'brown'),(PA,'charcoal'),(LS,'white'),(SU,'black')],'mustache/handlebar'),
 ('female','light','female','pigtails','redhead',[(SH,'brown'),(SK,'green'),(LS,'white')],None),
 ('male','olive','male','bedhead','chestnut',[(SH,'black'),(PA,'bluegray'),(LS,'green')],None),
 ('female','light','female','page','blonde',[(SH,'maroon'),(PA,'navy'),(LS,'pink')],None),
]
ELF=[ # yilbasi elfleri: LPC elf kulagi + Noel sapkasi (yesil/kirmizi) + elf kenari; kis beresi icin isaretlenmez
 ('male','light','male','bedhead','ginger',[(BO,'red'),(PA,'red'),(LS,'green'),(SU,'brown')],'green'),
 ('female','olive','female','pigtails','blonde',[(SH,'green'),(SK,'red'),(LS,'forest')],'red'),
 ('male','bronze','male','curly_short','black',[(BO,'brown'),(PA,'forest'),(LS,'red'),(SU,'walnut')],'green'),
 ('female','light','female','bob','redhead',[(SH,'red'),(PA,'red'),(LS,'green'),(OV,'forest')],'red'),
]
ELFK=float(os.environ.get('ELFK','.6'))
def elf(anim,sex,skin,head,hair,hc,parts,hat):
    s=SZ[anim]; o=Image.new('RGBA',s); leg='male' if sex=='male' else 'thin'
    sh=layer('shadow/adult',anim,s)
    if sh.size==s: o.alpha_composite(sh)
    def add(p,m=None,c=None):
        i=layer(p,anim,s)
        if c: i=recolor(i,m,c)
        o.alpha_composite(i.crop((0,0)+s))
    add(f'body/bodies/{sex}','body',skin)
    for p,c in parts: add(p.format(sex=sex,leg=leg),'cloth',c)
    add(f'head/heads/human/{head}','body',skin); add('eyes/human/adult/default')
    if hair: add(f'hair/{hair}/adult','hair',hc)
    add('head/ears/elven/adult','body',skin)
    add(f'hat/holiday/christmas_{hat}/adult'); add('hat/holiday/elf_white/adult')
    return o
SPR=[]; IDX={}
HEROHAIR=['messy1','parted','curly_short','bedhead','bob','long','bangs_bun','pigtails']
HAIRC=['black','dark_brown','chestnut','blonde','ginger','redhead','white','gray','pink','purple','blue','green']
CLOTHC=['red','orange','yellow','green','teal','sky','blue','purple','pink','white','brown','black']
SKINC=['light','amber','olive','bronze','brown','black']
def snowman():
    from PIL import ImageDraw
    i=Image.new('RGBA',(56,88)); d=ImageDraw.Draw(i)
    def ball(cx,cy,r):
        d.ellipse((cx-r,cy-r,cx+r,cy+r),fill=(150,172,204,255)); d.ellipse((cx-r+2,cy-r+2,cx+r-3,cy+r-4),fill=(206,220,238,255)); d.ellipse((cx-r+4,cy-r+3,cx+r-9,cy+r-10),fill=(244,249,255,255))
    ball(28,68,17); ball(28,44,13); ball(28,25,10)
    for a,b in(((14,44),(4,34)),((42,44),(52,36))): d.line(a+b,fill=(92,60,36,255),width=3)
    d.rectangle((18,31,38,36),fill=(196,48,52,255)); d.rectangle((33,36,38,50),fill=(168,36,44,255)); d.rectangle((18,31,38,32),fill=(224,88,84,255))
    d.rectangle((15,13,41,16),fill=(44,40,56,255)); d.rectangle((19,0,37,13),fill=(58,52,72,255)); d.rectangle((19,9,37,12),fill=(196,48,52,255))
    for x in(23,32): d.rectangle((x,21,x+2,23),fill=(30,28,40,255))
    d.polygon(((28,25),(28,29),(38,28)),fill=(238,132,44,255))
    for y in(42,48): d.rectangle((27,y,29,y+2),fill=(48,44,60,255))
    return i
def half(i):
    """2x2 -> 1: siluet keskin kalir, renk ortalanir."""
    w,h=i.width//2,i.height//2; o=Image.new('RGBA',(w,h)); p=i.load(); q=o.load()
    for y in range(h):
        for x in range(w):
            c=[p[2*x+u,2*y+v] for v in(0,1) for u in(0,1)]; s=[k for k in c if k[3]>=250]
            if len(s)>=2:
                m=sum(k[3]==254 for k in s); s=[k for k in s if (k[3]==254)==(m*2>=len(s))]; n=len(s); q[x,y]=tuple(sum(k[t] for k in s)//n for t in range(3))+((254 if m*2>=n and m else 255),)
            else:
                al=sum(k[3] for k in c if k[3]<250)//4
                if al>8: n=[k for k in c if 0<k[3]<250]; q[x,y]=tuple(sum(k[t] for k in n)//len(n) for t in range(3))+(al,)
    return o
# olcekler: evler biraz kucuk, canlilar ve esyalari belirgin buyuk
NPCK=float(os.environ.get('NPCK','.75')); PETK=.74; HOUSEK=.45; PROPK=.62
def kof(n):
    if n.startswith(('b_','c_','tower')): return HOUSEK
    if n in('bench','benchred','cartg','cartt','cartr','veg','flowst','board','sign','wood','log'): return PROPK
    return .5
def scale(i,k,ax,ay,sharp=.5):
    """alan ortalamasi + merkez piksel: siluet keskin, ic cizgiler okunur. (ax,ay) tam piksele oturur."""
    bb=i.getbbox() or (int(ax),int(ay),int(ax)+2,int(ay)+2); X0,X1=int(np.floor((bb[0]-ax)*k)),int(np.ceil((bb[2]-ax)*k)); Y0,Y1=int(np.floor((bb[1]-ay)*k)),int(np.ceil((bb[3]-ay)*k))
    a=np.asarray(i).astype(float); h,w=a.shape[:2]
    def wt(A0,A1,c,n):
        m=np.zeros((A1-A0,n))
        for q in range(A0,A1):
            lo,hi=c+q/k,c+(q+1)/k
            for u in range(max(0,int(lo)),min(n,int(np.ceil(hi)))): m[q-A0,u]=max(0,min(hi,u+1)-max(lo,u))*k
        return m
    wy,wx=wt(Y0,Y1,ay,h),wt(X0,X1,ax,w); al=a[:,:,3]; res=lambda m:wy@m@wx.T
    op=(al>=250)*1.; pn=(al==254)*1.; se=((al>0)&(al<250))*1.
    O,P,SE=res(op),res(pn),res(se); usep=(P*2>=O)&(P>0); out=np.zeros((Y1-Y0,X1-X0,4))
    cy=np.clip((ay+(np.arange(Y0,Y1)+.5)/k).astype(int),0,h-1); cx=np.clip((ax+(np.arange(X0,X1)+.5)/k).astype(int),0,w-1); cen=a[np.ix_(cy,cx)]
    for c in range(3):
        v=a[:,:,c]; A=res(v*(op-pn)); B=res(v*pn); n=np.where(usep,P,O-P); avg=np.where(usep,B,A)/np.maximum(n,1e-6)
        ok=(cen[:,:,3]>=250)&((cen[:,:,3]==254)==usep); avg=np.where(ok,avg*(1-sharp)+cen[:,:,c]*sharp,avg)
        out[:,:,c]=np.where(O>=.5,avg,res(v*se)/np.maximum(SE,1e-6))
    tg=np.where((cen[:,:,3]>=250)&(cen[:,:,3]<254),cen[:,:,3],255)
    out[:,:,3]=np.where(O>=.5,np.where(usep,254,tg),np.where(res(al*se)>8,res(al*se),0)); out[out[:,:,3]==0]=0
    return Image.fromarray(out.round().astype('uint8'),'RGBA'),-X0,-Y0
def rim(i,ax,ay,c=(26,16,20,170)):
    """canlilarin cevresine ince koyu cizgi: kalabalikta secilsinler"""
    o=Image.new('RGBA',(i.width+2,i.height+2)); o.paste(i,(1,1)); p=o.load(); f={(x,y) for x in range(o.width) for y in range(o.height) if p[x,y][3]>=250}
    for x in range(o.width):
        for y in range(o.height):
            if (x,y) not in f and any(q in f for q in((x+1,y),(x-1,y),(x,y+1),(x,y-1))): p[x,y]=c
    return o,ax+1,ay+1
def put(name,i,ax=None,ay=None,fixed=False,k=None,line=False):
    bb=i.getbbox() or (0,0,2,2)
    if not fixed: ax,ay=(bb[0]+bb[2])//2,bb[3]
    k=k or kof(name); c,x,y=scale(i,k,ax,ay,0. if k==.5 else .5)
    if line: c,x,y=rim(c,x,y)
    IDX[name]=len(SPR); SPR.append((name,c,x,y))
def panes(i):
    p=i.load(); w,h=i.size; dark=lambda x,y:p[x,y][3]==255 and max(p[x,y][:3])<13; seen=set(); n=0
    for sy in range(h):
        for sx in range(w):
            if (sx,sy) in seen or not dark(sx,sy): continue
            q=deque([(sx,sy)]); seen.add((sx,sy)); c=[]
            while q:
                x,y=q.popleft(); c.append((x,y))
                for u,v in((x+1,y),(x-1,y),(x,y+1),(x,y-1)):
                    if 0<=u<w and 0<=v<h and (u,v) not in seen and dark(u,v): seen.add((u,v)); q.append((u,v))
            xs=[a for a,_ in c]; ys=[b for _,b in c]; bw,bh=max(xs)-min(xs)+1,max(ys)-min(ys)+1
            if len(c)>=9 and bw>=3 and bh>=3 and len(c)/(bw*bh)>.5 and bw<40:
                for a in c: p[a]=p[a][:3]+(254,); n+=1
    return n
def main():
    S=extract.sheets()
    for n in('b_shop','b_yellow','b_teal','b_mint','lamp2','cafe','plbox','t_ball','wagon','logs'): S.pop(n)
    S['tower'].paste((0,0,0,0),(0,0,128,10)) if S['tower'].getpixel((5,12))[3]==0 else None
    g=S['tower'].load(); 
    W=S['tower']; bb=W.getbbox(); cx,cy=64,bb[3]-237
    for y in range(cy-25,cy+26):
        for x in range(cx-25,cx+26):
            if (x-cx)**2+(y-cy)**2<=23**2 and 0<=x<W.width: g[x,y]=(255,255,255,255)
    for n,i in S.items():
        if n.startswith(('b_','c_')) and n!='cafe': print(n,panes(i))
        if n.startswith(('b_','t_','p_','tower')): i.putalpha(i.getchannel('A').point(lambda v:0 if v<250 else v)) # hazir golgeler: oyun kendi golgesini duser
        if n.startswith('lamp'):
            p=i.load()
            for y in range(i.height):
                for x in range(i.width):
                    c=p[x,y]
                    if c[3]==255 and c[0]>190 and c[1]>150 and c[2]<120: p[x,y]=c[:3]+(254,)
        if n.startswith('fire'): put(n,i,16,58,True)
        else: put(n,i)
    T=Image.open(H+'/src/terrain-v7.png').convert('RGBA'); B=Image.open(extract.T+'bricks.png').convert('RGBA')
    t=lambda im,x,y:im.crop((x*32,y*32,x*32+32,y*32+32))
    def tile(n,i):
        i=half(i); IDX[n]=len(SPR); SPR.append((n,i,0,0))
    for k in range(3): tile(f'g_grass{k}',t(T,k,12))
    for k in range(3): tile(f'g_dirt{k}',t(T,k,5))
    for k in range(3): tile(f'g_pave{k}',t(B,21+k,58))
    for k in range(3): tile(f'g_plaza{k}',t(B,1,57))
    tile('g_red',t(B,8,57))
    for m,(x,y) in {0b0001:(0,9),0b0011:(1,9),0b0010:(2,9),0b0101:(0,10),0b1010:(2,10),0b0100:(0,11),0b1100:(1,11),0b1000:(2,11),0b1110:(1,7),0b1101:(2,7),0b1011:(1,8),0b0111:(2,8)}.items(): IDX[f'e{m}']=len(SPR); SPR.append((f'e{m}',half(t(T,x,y)),0,0))
    for k,(sx,sk,hd,hr,hc,pt,bd) in enumerate(NPC):
        w=person('walk',sx,sk,hd,hr,hc,pt,bd)
        for d in range(4):
            for f in range(9): put(f'w{k}_{d}_{f}',w.crop((f*64,d*64,f*64+64,d*64+64)),32,61,True,NPCK,True)
        s=person('sit',sx,sk,hd,hr,hc,pt,bd); put(f's{k}',s.crop((128,128,192,192)),32,61,True,NPCK,True)
        if k<3:
            a=person('slash',sx,sk,hd,hr,hc,pt,bd)
            for tool in('axe','hammer'):
                bg,fg=(Image.open(G+f'tools/{tool}/{z}.png').convert('RGBA') for z in('bg','fg'))
                for d0 in range(4):
                    d=(3 if d0==3 else 1) if tool=='axe' else 0
                    for f in range(6):
                        o=bg.crop((f*128,d*128,f*128+128,d*128+128)); o.alpha_composite(a.crop((f*64,d*64,f*64+64,d*64+64)),(32,32)); o.alpha_composite(fg.crop((f*128,d*128,f*128+128,d*128+128)))
                        put(f'{tool}{k}_{d0}_{f}',o,64,93,True,NPCK,True)
    # Noel Baba: LPC Santa kabani, kis sakali, Noel sapkasi ve kenari
    def santa(anim):
        s=SZ[anim]; o=Image.new('RGBA',s)
        sh=layer('shadow/adult',anim,s)
        if sh.size==s: o.alpha_composite(sh)
        def add(p,m=None,c=None):
            i=layer(p,anim,s)
            if c: i=recolor(i,m,c)
            o.alpha_composite(i.crop((0,0)+s))
        add('body/bodies/male','body','light'); add(BO.format(leg='male'),'cloth','black'); add(PA.format(leg='male'),'cloth','red')
        add('torso/jacket/santa_red/male'); add('head/heads/human/male_plump','body','light'); add('eyes/human/adult/default')
        add('beards/beard/winter/male','hair','white'); add('hat/holiday/christmas_red/adult'); add('hat/holiday/santa_white/adult')
        return o
    w=santa('walk')
    for d in range(4):
        for f in range(9): put(f'sw_{d}_{f}',w.crop((f*64,d*64,f*64+64,d*64+64)),32,61,True,NPCK*1.04,True)
    for k,(sx,sk,hd,hr,hc,pt,ht) in enumerate(ELF):
        w=elf('walk',sx,sk,hd,hr,hc,pt,ht)
        for d in range(4):
            for f in range(9): put(f'ew{k}_{d}_{f}',w.crop((f*64,d*64,f*64+64,d*64+64)),32,61,True,ELFK,True)
        a=elf('slash',sx,sk,hd,hr,hc,pt,ht); bg,fg=(Image.open(G+f'tools/hammer/{z}.png').convert('RGBA') for z in('bg','fg'))
        for d0 in range(4):
            for f in range(6):
                o=bg.crop((f*128,0,f*128+128,128)); o.alpha_composite(a.crop((f*64,0,f*64+64,64)),(32,32)); o.alpha_composite(fg.crop((f*128,0,f*128+128,128)))
                put(f'eh{k}_{d0}_{f}',o,64,93,True,ELFK,True)
    # --- senin koylun: katmanlar gri rampa olarak saklanir, renk oyunda secilir ---
    def gray(i,mat):
        a=[rgb(c) for c in PAL[mat][BASE[mat]]]; i=i.copy(); p=i.load()
        for y in range(i.height):
            for x in range(i.width):
                c=p[x,y]
                if c[3]>=250: k=min(range(6),key=lambda k:sum((u-v)**2 for u,v in zip(a[k],c)))*51; p[x,y]=(k,k,k,255)
                elif c[3]: p[x,y]=(0,0,0,0)
        return i
    def frames(nm,fn):
        W_={a:fn(a) for a in('walk','sit','slash')}; n=0
        fr=[W_['walk'].crop((f*64,d*64,f*64+64,d*64+64)) for d in range(4) for f in range(9)]+[W_['sit'].crop((128,128,192,192))]+[W_['slash'].crop((f*64,0,f*64+64,64)) for f in range(6)]
        for i in fr: put(f'{nm}_{n}',i,32,61,True,NPCK); n+=1
    def lay(path,mat): return lambda a:gray(layer(path,a,SZ[a]).crop((0,0)+SZ[a]),mat)
    for b,(sx,leg) in enumerate((('male','male'),('female','thin'))):
        def skin(a,sx=sx):
            o=layer(f'body/bodies/{sx}',a,SZ[a]).crop((0,0)+SZ[a]); o.alpha_composite(layer(f'head/heads/human/{sx}',a,SZ[a]).crop((0,0)+SZ[a])); o=tag(gray(o,'body'),layer(f'head/heads/human/{sx}',a,SZ[a]),'b'); z=Image.new('RGBA',SZ[a]); sh=layer('shadow/adult',a,SZ[a])
            if sh.size==SZ[a]: z.alpha_composite(sh)
            z.alpha_composite(o); return z
        def fixed(a,leg=leg):
            o=recolor(layer(BO.format(leg=leg),a,SZ[a]).crop((0,0)+SZ[a]),'cloth','brown'); o.alpha_composite(layer('eyes/human/adult/default',a,SZ[a]).crop((0,0)+SZ[a])); return o
        frames(f'hsk{b}',skin); frames(f'hfx{b}',fixed); frames(f'hpa{b}',lay(PA.format(leg=leg),'cloth')); frames(f'hsh{b}',lambda a,sx=sx:tag(lay(LS.format(sex=sx),'cloth')(a),layer(f'head/heads/human/{sx}',a,SZ[a]),'b'))
    for n,hr in enumerate(HEROHAIR): frames(f'hr{n}',lay(f'hair/{hr}/adult','hair'))
    for z in('bg','fg'):
        im=Image.open(G+f'tools/hammer/{z}.png').convert('RGBA')
        for f in range(6): put(f'ht{z}_{f}',im.crop((f*128,0,f*128+128,128)),64,93,True,NPCK)
    put('snowman',snowman(),28,84,True,.5)
    # hayvanlar: satir sirasi kuzey,bati,guney,dogu
    for nm,fn,cols in(('cat','cat_0',(4,12)),('dog','dog_2',(0,8))):
        a=extract.img(fn+'.png')
        for v,c0 in enumerate(cols):
            for d,row in enumerate((1,3,2,0)):
                for f in range(3): put(f'{nm}{v}_{d}_{f}',t(a,c0+f,row),16,28,True,PETK,True)
            put(f'{nm}{v}_sleep',t(a,c0+3,0),16,28,True,PETK,True)
    for v,fn in enumerate(('bird_1_bluejay','bird_2_brown_1')):
        a=extract.img(fn+'.png')
        for f in range(3): put(f'bird{v}_{f}',t(a,f,0),16,16,True)
        for f in range(3): put(f'peck{v}_{f}',t(a,f,7),16,28,True)
    import regions
    for n,(i,k) in regions.deco().items(): i.putalpha(i.getchannel('A').point(lambda v:0 if v<250 else v)); put(n,i,k=k)
    base=len(SPR); cut=[base]
    for f in(regions.farm,regions.harbour,regions.castle,regions.old):
        st,an=f()
        for n,(i,k) in st.items():
            i=i.copy(); i.putalpha(i.getchannel('A').point(lambda v:0 if v<250 else v))
            if n[:2] in('h_','o_','k_','f_') and i.width>60 and not n.startswith(('h_sail','h_merc','h_gall','h_cra','f_hay','o_st_','o_tent','o_cart')): panes(i)
            put(n,i,k=k)
        for n,(i,z) in an.items():
            g=n[:n.index('_')]; ay=max(q[0].getbbox()[3] for m,q in an.items() if m.startswith(g)); put(n,i,z//2,ay,True,.75 if g!='cow' else .7,True)
        cut.append(len(SPR))
    pos={}; W=1024; HS=[]
    def pack(lo,hi,y0,out):
        order=sorted(range(lo,hi),key=lambda k:(-SPR[k][1].height,-SPR[k][1].width)); x=y=rh=0; seen={}
        for k in order:
            i=SPR[k][1]; key=(i.size,i.tobytes())
            if key in seen: pos[k]=pos[seen[key]]; continue
            seen[key]=k
            if x+i.width>W: x=0; y+=rh; rh=0
            pos[k]=(x,y0+y); x+=i.width; rh=max(rh,i.height)
        HH=y+rh; A=Image.new('RGBA',(W,HH))
        for k in seen.values(): A.paste(SPR[k][1],(pos[k][0],pos[k][1]-y0))
        A.save(OUT+'/'+out+'_preview.png'); raw=bytearray(A.tobytes())
        for q in range(0,len(raw),4):
            r,g_,b,a=raw[q:q+4]
            if a==0: raw[q:q+4]=b'\0\0\0\0'
            elif a>=250: raw[q],raw[q+2]=b,r
            else: raw[q:q+4]=bytes((b*a//255,g_*a//255,r*a//255,a))
        if os.name!='nt': d=lzma.compress(bytes(raw),check=lzma.CHECK_CRC32,preset=6); open(OUT+'/'+out+'.xz','wb').write(d); print(out,HH,len(d)//1024,'KB'); HS.append(HH); return HH # macOS
        c=ctypes.WinDLL('cabinet'); h=ctypes.c_void_p(); assert c.CreateCompressor(5,None,ctypes.byref(h))
        buf=ctypes.create_string_buffer(len(raw)+4096); n=ctypes.c_size_t(); assert c.Compress(h,bytes(raw),ctypes.c_size_t(len(raw)),buf,ctypes.c_size_t(len(buf)),ctypes.byref(n))
        open(OUT+'/'+out+'.bin','wb').write(buf.raw[:n.value]); print(out,W,HH,'sprite',hi-lo,'sikisik',n.value//1024,'KB'); HS.append(HH); return HH
    HH=pack(0,base,0,'atlas')
    for r in range(4): pack(cut[r],cut[r+1],HH,f'reg{r+1}')
    with open(H+'/../src/atlas.h','w') as f:
        f.write('// build.py uretir, elle degistirme\n#pragma once\n#define ATLAS_W %d\n#define ATLAS_H %d\n#define NPC_N %d\nstruct Spr{short x,y,w,h,ax,ay;};\nenum SprId{\n'%(W,HH,len(NPC)))
        for k,s in enumerate(SPR): f.write(f'S_{s[0]},')
        f.write('\nSPR_N};\nstatic const Spr SPR[SPR_N]={\n')
        for k,s in enumerate(SPR): f.write('{%d,%d,%d,%d,%d,%d},'%(*pos[k],*s[1].size,s[2],s[3]))
        f.write('\n};\n')
        f.write('// bolge atlaslari: ana atlasin altina acilir (0 ana atlas)\nstatic const int REG_H[5]={0,%d,%d,%d,%d},REG_S[5]={%d,%d,%d,%d,%d};\n'%(*HS[1:],*cut))
        for nm,m,cs in(('HAIRC','hair',HAIRC),('CLOTHC','cloth',CLOTHC),('SKINC','body',SKINC)): f.write('static const unsigned char %s[%d][6][3]={%s};\n'%(nm,len(cs),','.join('{'+','.join('{%d,%d,%d}'%rgb(c) for c in PAL[m][k])+'}' for k in cs)))
        f.write('#define HAIR_N %d\n'%len(HEROHAIR))
    ic=next(s[1] for s in SPR if s[0]=='c_small'); ic=ic.crop(ic.getbbox()); z=max(ic.size)
    q=Image.new('RGBA',(z,z)); q.alpha_composite(ic,((z-ic.width)//2,z-ic.height))
    def fit(n):
        k=max(1,n//z); r=q.resize((z*k,z*k),0) if k>1 else q
        return r.resize((n,n),Image.LANCZOS)
    fit(512).save(OUT+'/koy.png')
    fit(256).save(OUT+'/koy.ico',sizes=[(n,n) for n in (16,20,24,32,48,64,256)],append_images=[fit(n) for n in (16,20,24,32,48,64)])
main()
