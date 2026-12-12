# Kaynak LPC setlerinden oyunun kullandigi sprite'lari cikarir.
import base64,zlib,struct,os
import xml.etree.ElementTree as ET
from collections import deque
from PIL import Image
H=os.path.dirname(os.path.abspath(__file__)); S=H+'/src/'; T=S+'town/'
def img(n): return Image.open(S+n).convert('RGBA')
def load_map():
    t=ET.parse(T+'victorian-preview.tmx').getroot(); ts=[]
    for s in t.findall('tileset'):
        f=int(s.get('firstgid'))
        if s.get('source'): s=ET.parse(T+s.get('source')).getroot()
        n=os.path.basename(s.find('image').get('source')); ts.append((f,int(s.get('columns')),Image.open(T+n).convert('RGBA'),n))
    return ts,[(l.get('name'),struct.unpack('<%dI'%16384,zlib.decompress(base64.b64decode(l.find('data').text.strip())))) for l in t.iter('layer')]
TS,LAY=load_map()
def town(x0,y0,x1,y1,kind):
    ox0,oy0=int(x0),int(y0); ox1,oy1=-int(-x1//1),-int(-y1//1)
    o=Image.new('RGBA',((ox1-ox0)*32,(oy1-oy0)*32))
    for n,d in LAY:
        for y in range(oy0,oy1):
            for x in range(ox0,ox1):
                g=d[y*128+x]; fl=g>>29; g&=0x1fffffff
                if not g: continue
                f,c,im,nm=[t for t in TS if t[0]<=g][-1]
                if nm.startswith(('terrain','trees')) : continue
                if nm=='bricks.png' and n!='Bldg_1' and n!='Bldg_2': continue
                if kind=='b' and nm in('victorian-streets.png','victorian-market.png','victorian-garden.png','container.png','food.png'): continue
                k=g-f; t=im.crop((k%c*32,k//c*32,k%c*32+32,k//c*32+32))
                if fl&1: t=t.transpose(Image.TRANSPOSE)
                if fl&4: t=t.transpose(Image.FLIP_LEFT_RIGHT)
                if fl&2: t=t.transpose(Image.FLIP_TOP_BOTTOM)
                o.alpha_composite(t,((x-ox0)*32,(y-oy0)*32))
    return o.crop((int((x0-ox0)*32),int((y0-oy0)*32),int((x1-ox0)*32),int((y1-oy0)*32)))
def cottage(box):
    """Onizleme resminden evi ayir: kenardan zemin renklerini doldurarak sil."""
    i=img('cottages.png').crop(box); p=i.load(); w,h=i.size
    bg={c for _,c in img('cottages.png').crop((760,600,860,700)).getcolors(99999)}
    for b in ((620,370,860,480),(960,330,1180,385),(240,340,380,400),(150,250,210,350),(740,150,830,240)): bg|={c for _,c in img('cottages.png').crop(b).getcolors(99999)}
    g=lambda c: c in bg or c[3]<255 or c[:3]==(255,255,255)
    q=deque([(x,y) for x in range(w) for y in (0,h-1)]+[(x,y) for y in range(h) for x in (0,w-1)]); seen=set()
    while q:
        x,y=q.popleft()
        if (x,y) in seen or not(0<=x<w and 0<=y<h) or not g(p[x,y]): continue
        seen.add((x,y)); p[x,y]=(0,0,0,0); q.extend(((x+1,y),(x-1,y),(x,y+1),(x,y-1)))
    return i
def sheets():
    m=img('decorations-medieval.png'); g=Image.open(T+'victorian-garden.png').convert('RGBA'); k=Image.open(T+'victorian-market.png').convert('RGBA')
    tg=Image.open(T+'trees-green.png').convert('RGBA'); to=img('trees-orange.png'); co=img('conifers.png'); pl=img('plants.png')
    o={}
    for n,b in dict(b_shop=(14,37,23,50.2),b_olive=(116,31,121.9,43.2),b_tan=(115,46.8,122.6,56.2),b_coral=(112,106,119,115.1),b_blue=(97,46,107,58.2),b_lilac=(88,108,96,114.6),b_gold=(120,108,128,114.6),b_teal=(98,30,108.2,40.6),b_green=(99,7,108.1,18.1),b_yellow=(116,7,125.9,18.1),b_mint=(97,108,107.1,114.6)).items(): o[n]=town(*b,'b')
    o['tower']=town(55,38.1,59,50,'p'); 
    for n,b in dict(lamp=(48,52.9,50,56),lamp2=(53,16,55,19.2),clock=(75,105,77,110.2),kiosk=(51,40,55,44.2),board=(60.8,40.8,63.2,43.3),veg=(64,97,67,99),flowst=(79,108,81,110.2),redcart=(51,52,54,56)).items(): o[n]=town(*b,'p')
    for n,b in dict(c_big=(200,134,516,364),c_tower=(552,86,740,364),c_brown=(872,118,1044,332),c_small=(424,384,580,590),c_long=(872,386,1188,620)).items(): o[n]=cottage(b)
    for i in range(5): o[f'fire{i}']=m.crop((256+32*i,1504,288+32*i,1568))
    for n,b in dict(tent=(384,1728,512,1888),tentbig=(0,1600,212,1760),wood=(448,640,512,704),logs=(352,650,384,692),well=(448,416,512,512),anvil=(416,732,448,768),shed=(288,650,352,768),scare=(320,128,352,192),wagon=(192,1280,320,1376),hay=(64,640,128,692),mcart=(192,512,288,580),mfount=(0,512,64,576)).items(): o[n]=m.crop(b)
    for i in range(3): o[f'fount{i}']=g.crop((320+64*i,1568,384+64*i,1650))
    o['pool']=g.crop((64,1706,288,1836))
    for n,b in dict(bed1=(224,448,320,502),bedred=(320,672,416,720),bedblue=(416,672,512,720),bedpurple=(224,672,320,720),bedwhite=(224,736,320,784),bedorange=(320,800,416,848),topi=(32,320,64,384),pottree=(64,320,96,384),potred=(160,340,192,384),potsun=(256,336,288,384),gazebo=(320,128,416,288),plbox=(64,448,128,480)).items(): o[n]=g.crop(b)
    for n,b in dict(bench=(218,430,264,480),benchred=(24,430,72,480),cartg=(128,360,192,418),cartt=(320,360,384,418),cartr=(256,358,320,418),cafe=(64,544,96,608),sign=(416,560,448,610)).items(): o[n]=k.crop(b)
    for n,b in dict(t_round=(128,352,224,484),t_oval=(0,96,64,220),t_bush=(128,96,224,220),t_big=(416,352,544,500),t_oak=(160,528,290,698),t_ball=(192,0,252,64),t_tall=(64,96,128,212)).items(): o[n]=tg.crop(b); 
    for n in('t_round','t_bush','t_oval'): 
        b=dict(t_round=(128,352,224,484),t_bush=(128,96,224,220),t_oval=(0,96,64,220))[n]; o[n+'_o']=to.crop(b)
    for n,b in dict(p_a=(224,0,288,158),p_b=(384,0,480,158),p_c=(100,96,150,188),p_d=(576,0,640,90)).items(): o[n]=co.crop(b)
    for n,b in dict(bush1=(6,22,8,24),bush2=(8,22,10,24),bush3=(10,22,12,24),fl1=(0,0,1,1),fl2=(1,0,2,1),fl3=(6,5,7,6),fl4=(7,5,8,6),fl5=(8,5,9,6),fl6=(5,4,6,5),fl7=(4,3,5,4),fl8=(0,3,1,4),fl9=(13,1,14,2),mush1=(2,22,3,23),mush2=(1,22,2,23),stump=(1,25,3,27),stump2=(0,25,1,26),log=(4,27,6,28),fern=(1,8,2,9),grass1=(0,10,1,11),grass2=(2,10,3,11),bushs=(13,27,14,28)).items(): o[n]=pl.crop(tuple(v*32 for v in b))
    key=lambda c: c[1]>c[0]>90 and c[2]<40 and c[1]-c[0]<45
    for n in ('tentbig','tent'):
        p=o[n].load()
        for y in range(o[n].height):
            for x in range(o[n].width):
                if key(p[x,y]) or (n=='tentbig' and y<14): p[x,y]=(0,0,0,0)
    o['tent'].paste((0,0,0,0),(0,0,20,30)); o['tentbig'].paste((0,0,0,0),(0,0,212,12))
    l=o['lamp2']; l.paste((0,0,0,0),(0,0,16,96)); l.paste((0,0,0,0),(44,0,64,96))
    for i in range(5): o[f'fire{i}']=o[f'fire{i}']
    return o
if __name__=='__main__':
    import sys
    from PIL import ImageDraw
    o=sheets(); W=1800; b=Image.new('RGBA',(W,2600),(80,140,70,255)); d=ImageDraw.Draw(b); x=y=0; rh=0
    for n,i in o.items():
        bb=i.getbbox(); 
        if not bb: print('EMPTY',n); continue
        i=i.crop(bb)
        if x+i.width>W: x=0; y+=rh+14; rh=0
        b.alpha_composite(i,(x,y+12)); d.text((x,y),f'{n} {i.width}x{i.height}',fill=(255,255,0)); x+=max(i.width,70)+6; rh=max(rh,i.height)
    b.crop((0,0,W,y+rh+14)).convert('RGB').save(sys.argv[1])
