# Bolgelerin (ciftlik, liman, kale, eski sehir) sprite'lari. Her bolge kendi atlasinda durur, yalnizca goruntulenirken acilir.
import math
from PIL import Image,ImageDraw
import numpy as np
import extract
D=extract.H+'/src/regions/'
op=lambda n:Image.open(D+n).convert('RGBA')
clr=lambda i:(i.putalpha(i.getchannel('A').point(lambda v:0 if v<250 else 255)),i)[1]
def trim(i): return i.crop(i.getbbox())
def rep(i,n,w):
    """yatay tekrar: sol 16, orta, sag 16"""
    o=Image.new('RGBA',(w,i.height)); m=i.crop((16,0,i.width-16,i.height)); x=16; o.paste(i.crop((0,0,16,i.height)),(0,0))
    while x<w-16: o.paste(m,(x,0)); x+=m.width
    o.paste(i.crop((i.width-16,0,i.width,i.height)),(w-16,0)); return o
def recol(i,f):
    a=np.asarray(i).copy(); h=a[:,:,3]>0; rgb=a[:,:,:3].astype(float); L=(rgb@np.array([.3,.59,.11]))/255; out=f(L,rgb); a[:,:,:3]=np.where(h[:,:,None],np.clip(out,0,255),0); return Image.fromarray(a,'RGBA')
def round_shade(i):
    a=np.asarray(i).copy().astype(float); w=i.width; x=(np.arange(w)+.5)/w; m=1.12-.62*np.abs(x-.34)**1.35*1.5; a[:,:,:3]=np.clip(a[:,:,:3]*m[None,:,None],0,255); return Image.fromarray(a.astype('uint8'),'RGBA')
def taper(i,top):
    """ustu dar, alti genis: satir satir sikistir"""
    w,h=i.size; o=Image.new('RGBA',i.size)
    for y in range(h):
        k=top+(1-top)*y/(h-1); n=max(2,int(w*k)); r=i.crop((0,y,w,y+1)).resize((n,1),0); o.paste(r,((w-n)//2,y))
    return o
def ship(box):
    i=op('lpc-ship-preview.png').crop(box); a=np.asarray(i).copy(); r,g,b=(a[:,:,k].astype(int) for k in range(3))
    a[(b>r+40)&(b>=g-12)|((g>r+60)&(b>r+60))]=0; return clr(Image.fromarray(a,'RGBA'))
def farm():
    S={}; T=extract.town; m=extract.img('decorations-medieval.png'); c=op('crops.png')
    S['f_barn']=(T(3,0,10,8.4,'b'),.45); S['f_coop']=(m.crop((288,650,352,768)),.6); S['f_hayb']=(m.crop((352,698,416,768)),.7); S['f_hay']=(m.crop((0,650,60,730)),.62); S['f_bale']=(m.crop((128,684,224,736)),.6); S['f_trough']=(m.crop((424,576,502,608)),.5); S['f_hayt']=(m.crop((424,534,502,576)),.5)
    S['f_hayc']=(m.crop((130,738,218,790)),.6)
    # ekinler: 0 filiz 1 yesil 2 olgun 3 bicilmis
    for k,(x,top) in enumerate(((976,0),(864,0),(896,320),(160,320),(672,0))):
        x=x//32*32
        for q,y in enumerate((64 if top==0 else 384,128 if top==0 else 448,192 if top==0 else 512)): S[f'f_cr{k}_{q}']=(c.crop((x,top-top+y,x+32,y+64)),.62)
        S[f'f_cr{k}_3']=(c.crop((64,256,96,320)),.62)
    t=extract.Image.open(extract.T+'trees-green.png').convert('RGBA')
    S['f_orch']=(clr(t.crop((128,96,224,220))),.42)
    # yel degirmeni govdesi: kale tasi + sivri cati
    k=op('lpc_castle_2.png'); w=Image.new('RGBA',(96,250)); br=k.crop((256,192,320,224))
    for y in range(0,250,32):
        for x in range(0,96,64): w.paste(br,(x-(y//32%2)*16 if x else 0,y))
        w.paste(br,(64,y))
    w=recol(w,lambda L,c:np.stack([150+L*190-60,140+L*180-60,118+L*165-60],-1)); w=taper(round_shade(w),.66); o=Image.new('RGBA',(120,330)); o.alpha_composite(w,(12,80)); r=trim(op('colonial.png').crop((704,832,768,948))).resize((92,96),0); o.alpha_composite(recol(r,lambda L,c:np.stack([60+L*330,34+L*200,22+L*130],-1)),(14,0))
    d=k.crop((64,180,96,224)); o.alpha_composite(d,(44,286))
    for p in((166,86),(166,86)): o.alpha_composite(k.crop((165,86,187,118)),(49,150)); o.alpha_composite(k.crop((165,86,187,118)),(49,222))
    S['f_mill']=(o,.6)
    A={}
    for n,f,z,cols in(('cow','cow',128,4),('sheep','sheep',128,4),('chick','chicken',32,4)):
        for a,fn in enumerate((f+'_walk.png',f+'_eat.png')):
            i=op(fn)
            for d in(1,3):
                for q in range(cols): A[f'{n}_{a}_{d//2}_{q}']=(i.crop((q*z,d*z,q*z+z,d*z+z)),z)
    i=op('horse-brown.png')
    for d,row in((0,3),(1,1)):
        for q in range(3): A[f'horse_0_{d}_{q}']=(i.crop((q*64,row*64,q*64+64,row*64+64)),64)
    return S,A
def harbour():
    S={}; T=extract.town; m=extract.img('decorations-medieval.png'); a=op('lpc-ship-accessories.png'); k=op('lpc_castle_2.png'); c=op('colonial.png')
    S['h_hut']=(T(97,107.9,106,114.6,'b'),.45); S['h_inn']=(T(12,67.35,23.3,79,'b'),.45); S['h_ware']=(T(39,111.4,52.1,124.1,'b'),.45)
    s=Image.new('RGBA',(96,160)); s.alpha_composite(m.crop((0,862,96,960)),(0,50)); s.alpha_composite(m.crop((32,800,96,868)),(0,0)); s.alpha_composite(m.crop((32,800,96,868)),(32,0)); S['h_stall']=(s,.5)
    S['h_anchor']=(a.crop((256,92,320,164)),.62); S['h_rope']=(a.crop((0,124,64,192)),.5)
    b=trim(op('rowboat_2.png').crop((104,0,231,66))); S['h_row']=(clr(b),.5); S['h_row2']=(clr(b.transpose(Image.FLIP_LEFT_RIGHT)),.5)
    S['h_sail']=(ship((88,0,520,486)),.30); S['h_merc']=(ship((1015,0,1855,612)),.28); g=ship((14,500,1246,1346)); g.paste((0,0,0,0),(960,0,1232,440)); S['h_gall']=(g,.235)
    # deniz feneri
    o=Image.new('RGBA',(110,400)); w=Image.new('RGBA',(84,290)); d=ImageDraw.Draw(w); br=c.crop((8,168,92,232))
    for y in range(0,290,64): w.paste(br,(0,y))
    red=recol(c.crop((8,8,92,72)),lambda L,q:np.stack([110+L*250,22+L*130,24+L*120],-1))
    for y in(48,160): w.paste(red.crop((0,0,84,56)),(0,y))
    w=taper(round_shade(w),.62); o.alpha_composite(w,(13,104)); d=ImageDraw.Draw(o)
    d.rectangle((20,98,90,106),fill=(58,48,54,255)); d.rectangle((20,98,90,100),fill=(120,108,112,255))
    for x in range(22,90,8): d.rectangle((x,84,x+1,98),fill=(58,48,54,255))
    d.rectangle((20,82,90,84),fill=(74,62,68,255)); d.rectangle((36,52,74,98),fill=(40,36,46,255)); d.rectangle((39,56,71,94),fill=(255,226,140,254)); d.rectangle((54,52,56,98),fill=(40,36,46,255))
    r=trim(c.crop((704,832,768,948))).resize((60,50),0); o.alpha_composite(recol(r,lambda L,q:np.stack([100+L*330,26+L*120,26+L*110],-1)),(25,4)); o.alpha_composite(k.crop((64,180,96,224)),(39,350))
    for y in(150,212,262): o.alpha_composite(k.crop((165,86,187,118)),(44,y))
    S['h_light']=(o,.5)
    # vinc: direk, kol, halat ve sandik
    o=Image.new('RGBA',(150,190)); d=ImageDraw.Draw(o); W1,W2,W0=(124,80,44,255),(166,114,66,255),(56,34,22,255)
    def beam(a,b,t):
        d.line((a,b),fill=W0,width=t+4); d.line((a,b),fill=W1,width=t); d.line(((a[0]-1,a[1]-1),(b[0]-1,b[1]-1)),fill=W2,width=2)
    beam((40,186),(40,30),8); beam((14,186),(40,120),6); beam((66,186),(40,120),6); beam((40,36),(132,14),7); beam((40,84),(96,24),5)
    d.line(((128,18),(128,118)),fill=(70,54,34,255),width=2)
    box=Image.new('RGBA',(44,38)); e=ImageDraw.Draw(box); e.rectangle((0,0,43,37),fill=W0); e.rectangle((2,2,41,35),fill=W1)
    for y in(2,14,26): e.rectangle((2,y,41,y+1),fill=W2); e.rectangle((2,y+10,41,y+11),fill=(92,58,32,255))
    e.rectangle((2,2,7,35),fill=W2); e.rectangle((36,2,41,35),fill=W2); o.alpha_composite(box,(106,118)); S['h_crane']=(o,.62)
    g=Image.new('RGBA',(100,80)); g.alpha_composite(box,(0,42)); g.alpha_composite(box,(46,42)); g.alpha_composite(box,(22,6)); S['h_crates']=(g,.5)
    return S,{}
def castle():
    S={}; k=op('lpc_castle_2.png'); m=extract.img('decorations-medieval.png'); c=op('colonial.png')
    brick=k.crop((256,224,320,320))
    def wall(w,h,win=0):
        o=Image.new('RGBA',(w,h)); t=k.crop((224,160,320,224)); b=t.crop((32,32,64,64)); e=k.crop((256,224,320,256))
        for y in range(24,h,32):
            for x in range(0,w,64): o.paste(k.crop((256,(224,256,288)[(x//64+y//32)%3],320,(256,288,320)[(x//64+y//32)%3])),(x,y))
        for x in range(0,w,64): o.paste(k.crop((240,160,304,176)),(x,8))
        for x in range(0,w,64): o.alpha_composite(k.crop((240,158,304,192)),(x,0))
        return o
    def win(o,x,y,big=False): o.alpha_composite(k.crop((165,86,187,118)) if big else k.crop((138,86,150,116)),(x,y))
    def tower(h,wins):
        o=Image.new('RGBA',(96,h)); body=k.crop((320,192,416,224)); y=h-32; o.alpha_composite(k.crop((320,224,416,256)),(0,y)); y-=32
        while y>40: o.alpha_composite(body,(0,y)); y-=32
        o.alpha_composite(k.crop((320,150,416,224)),(0,max(0,y+32-74)));
        for q in wins: win(o,42,q)
        return trim(o)
    w=wall(320,150); [win(w,x,62) for x in(52,148,244)]; S['k_wall']=(w,.62); S['k_tower']=(tower(330,(100,170,240)),.66)
    # kapi
    o=Image.new('RGBA',(160,264)); q=wall(160,264); o.alpha_composite(q); g=k.crop((32,128,128,224)); o.paste((0,0,0,0),(43,200,117,264)); o.alpha_composite(g,(32,168)); d=ImageDraw.Draw(o)
    gg=Image.new('RGBA',(160,264)); e=ImageDraw.Draw(gg); e.rectangle((43,196,117,263),fill=(34,24,26,255)); z=k.crop((44,60,116,104)); gg.alpha_composite(z,(44,190)); gg.alpha_composite(o); o=gg
    for x in(30,112): win(o,x,90,True)
    win(o,70,60,True); S['k_gate']=(o,.62)
    for n,(x,y) in dict(r=(416,96),b=(448,96),t=(416,160),p=(448,160),g=(416,224)).items(): S['k_ban_'+n]=(k.crop((x,y,x+32,y+60)),.62)
    # buyuk salon: tas govde + arduvaz cati
    o=Image.new('RGBA',(288,340)); b=wall(288,210); o.alpha_composite(b,(0,130)); o.alpha_composite(c.crop((0,328,288,496)),(0,0)); 
    for x in(38,96,170,228): o.alpha_composite(trim(c.crop((16,768,80,872))).resize((40,66),0),(x,196))
    o.alpha_composite(k.crop((64,180,96,224)).resize((48,66),0),(120,274)); S['k_hall']=(o,.55)
    # ana kule
    o=Image.new('RGBA',(200,430)); b=wall(160,340); o.alpha_composite(b,(20,90)); t=tower(360,()).resize((64,380),0)
    o.alpha_composite(t,(0,50)); o.alpha_composite(t,(136,50)); r=trim(c.crop((704,832,768,948)))
    for x in(0,136): o.alpha_composite(r.resize((64,74),0),(x,0)); 
    for y in(140,220): 
        for x in(74,106): win(o,x,y,True)
    for x in(26,162):
        for y in(150,240): win(o,x,y)
    o.alpha_composite(k.crop((64,180,96,224)).resize((44,62),0),(78,368)); S['k_keep']=(o,.55)
    S['k_smith']=(m.crop((288,650,352,768)),.62); S['k_anvil']=(m.crop((416,732,448,768)),.62); S['k_targ']=(m.crop((138,1510,176,1566)),.6); S['k_targ2']=(m.crop((96,1520,128,1568)),.62); S['k_rack']=(m.crop((36,1500,90,1538)),.6); S['k_bows']=(m.crop((64,1544,98,1602)),.6); t=m.crop((384,1728,512,1888)); t.paste((0,0,0,0),(0,0,20,30)); S['k_tent']=(t,.5)
    return S,{}
def old():
    S={}; T=extract.town; m=extract.img('decorations-medieval.png'); c=op('colonial.png')
    for n,b in dict(brick=(11,99,19,110.1),stone=(27,37,35,50),bake=(35,38,42,50),cloth=(0,66,10,79.2),hall=(42,21.2,51,37),libr=(50,2,64,16)).items(): S['o_'+n]=(T(*b,'b'),.45 if n!='hall' else .42); n!='cloth' or S['o_'+n][0].paste((0,0,0,0),(290,0,320,30))
    def stall(x):
        s=Image.new('RGBA',(96,160)); s.alpha_composite(m.crop((160 if x>300 else x,862,256 if x>300 else x+96,960)),(0,50)); t=m.crop((x+32,800,x+96,868)); s.alpha_composite(t,(0,0)); s.alpha_composite(t,(32,0)); return s
    S['o_st_o']=(stall(160),.5); S['o_st_g']=(stall(320),.5); S['o_st_w']=(stall(0),.5)
    for n,y in dict(o=1024,b=1152,g=1280).items(): S['o_tent_'+n]=(m.crop((320,y,384,y+128)),.5)
    S['o_cart']=(m.crop((192,512,288,580)),.55)
    o=Image.new('RGBA',(80,400)); w=c.crop((8,8,72,72))
    for y in range(172,400,64): o.paste(w,(8,y))
    d=ImageDraw.Draw(o)
    for y in(172,286): o.paste(c.crop((8,80,72,96)),(8,y))
    o.paste((0,0,0,255),(8,396,72,400)); o.alpha_composite(c.crop((752,656,816,832)),(8,0)); o.alpha_composite(trim(c.crop((64,680,96,744))),(26,206)); o.alpha_composite(op('lpc_castle_2.png').crop((64,180,96,224)),(24,352)); S['o_bell']=(o,.6)
    return S,{}
def deco():
    """sonsuz suslemeler: her bolgede gorunur, ana atlasta durur"""
    m=extract.img('decorations-medieval.png'); o={}
    for k in range(5): o[f'd_st{k}']=(m.crop((k*32,288,k*32+32,352)),.62)
    o['d_tree']=(m.crop((448,288,512,416)),.6); o['d_van']=(m.crop((198,1280,316,1386)),.5); return o
if __name__=='__main__':
    import sys
    b=Image.new('RGBA',(2000,2300),(80,140,70,255)); d=ImageDraw.Draw(b); x=y=0; rh=0
    L=list(deco().items())
    for f in(farm,harbour,castle,old): s,a=f(); L+=list(s.items())+[(n,(i,.75)) for n,(i,_) in a.items() if n.endswith('_0')]
    for n,(i,k) in L:
        i=trim(i); i=i.resize((max(1,int(i.width*k*1.3)),max(1,int(i.height*k*1.3))),Image.BOX)
        if x+i.width>2000: x=0; y+=rh+14; rh=0
        b.alpha_composite(i,(x,y+12)); d.text((x,y),n,fill=(255,255,0)); x+=max(i.width,52)+6; rh=max(rh,i.height)
    b.crop((0,0,2000,y+rh+14)).convert('RGB').save(sys.argv[1])
