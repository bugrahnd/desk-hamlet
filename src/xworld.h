// 3.4: koyun yeni canlari. Ajanlar, evcil hayvanin oyunu, mola balonu, gazete, ay, sis, firtina, havai fisek, bayram, balonlar, susler.
// Burada yalnizca koyun icinde olan biter; ne zaman olacagina koy.cpp tarafi (extra.h) karar verir.
#pragma once
// --- ajanlar: her calisan yapay zeka oturumu koyde bir koylu olur
struct Ag{unsigned long long id;int x;int st;int tool;std::wstring who,proj;bool side;float ring;int job=0;}; // job 0 bina 1 okuma 2 atolye (komut, test) // st 1 calisiyor 2 onay bekliyor 3 isi bitti; tool 0 Claude 1 Codex 2 diger
static std::vector<Ag> agents; static bool agentsOn=true;
static Ag* agOf(unsigned long long id){for(auto&a:agents)if(a.id==id)return &a;return 0;}
static void agentSync(){if(!agentsOn)agents.clear();
  for(size_t i=npc.size();i-->0;)if(npc[i].own>=3&&!agOf(npc[i].aid)){npc.erase(npc.begin()+i);}
  for(auto&a:agents){bool h=false;for(auto&q:npc)if(q.own>=3&&q.aid==a.id)h=true;if(h)continue;Npc q;q.kind=0;q.own=a.side?4:3;q.aid=a.id;q.v=a.side?3+(int)(a.id%9):(int)(a.id%3);
    q.x=(float)(std::max)(16,(std::min)(W-16,a.x+(a.id&1?-70:70)));q.y=HH-4.f;q.spd=a.side?40.f:34.f;q.act=A_IDLE;q.t=.1f;npc.push_back(q);}
  full=true;}
// ---- yilbasi elfleri: 15 Aralik - 6 Ocak arasi, kizaktan hediye alip evlerin kapisina birakirlar
struct Gift{int x,y;u32 c;bool open;}; static std::vector<Gift> gifts; static int giftV=0,sleighX=-1,elfDay=-1;
static void giftBox(int x,int y,u32 c,bool lit){auto L=[&](u32 k,int px,int py){return lit?litC(k,px,py):k;};
  rect(x-4,y-7,9,8,L(0x2b1a10,x,y));rect(x-3,y-6,7,6,L(c,x,y));rect(x,y-6,1,6,L(0xf2d36a,x,y));rect(x-3,y-4,7,1,L(0xf2d36a,x,y));rect(x-2,y-8,2,2,L(0xf2d36a,x,y));rect(x+1,y-8,2,2,L(0xf2d36a,x,y));}
static void elfDraw(const Npc&n,int x,int y){blit(fb,npcSpr(n),x,y,1,false,0);if(n.carry&&n.act!=A_HAMMER)giftBox(x+(n.dir==1?-3:n.dir==3?3:0),y-9,n.v&1?0x3f7fd0:0xd8402a,false);}
static void elfBase(){sleighX=-1;if(RG)return;int best=-1,bd=-1;for(int k=0;k<40;k++){int c=W/2+((k&1)?-1:1)*(k/2)*24;if(c<80||c>W-80)continue;int d=1<<30;for(auto&h:houses){const Spr&s=SPR[h.spr];int l=h.x-s.ax,r=l+s.w;int dd=c<l?l-c:c>r?c-r:0;d=(std::min)(d,dd);}if(c>hearthX-50&&c<hearthX+50)d=0;if(d>bd){bd=d;best=c;}if(d>=40){best=c;break;}}sleighX=best;}
static void elfThink(Npc&n){n.spd=34;if(sleighX<0)elfBase();int bx=sleighX<0?W/2:sleighX;
  // insaat varsa elflerin yarisi ustalara yardima gider, cekicle calisir
  if(siteOn&&!sites.empty()&&!n.carry&&(n.v%2==0||coding)&&rnd()%3){const Site&q=sites[(size_t)n.v%sites.size()];int sp=(std::max)(104,q.r.r-q.r.l);go(n,(float)(q.x+(int)((((n.v/2)%3)*.3f-.3f+.15f)*sp)+ri(-3,3)),HH-4.f,A_HAMMER,0);return;}
  if(n.carry&&n.x1>0&&fabsf(n.x-n.x1)<2){n.carry=false;bool has=false;for(auto&g:gifts)if(abs(g.x-n.x1)<6)has=true;if(!has&&gifts.size()<14){static const u32 GC[4]={0xd8402a,0x3f7fd0,0x4aa84e,0xe8b53a};gifts.push_back({n.x1,HH-3,GC[hsh(n.x1,today())%4],false});giftV++;}n.x1=0;n.act=A_IDLE;n.t=.8f+rf();n.dir=2;return;}
  if(n.carry){go(n,(float)n.x1,HH-3.f,A_IDLE,2);return;}
  if(fabsf(n.x-(bx-24+n.v*9))<3){if(houses.empty()){n.act=A_IDLE;n.t=3;return;}auto&h=houses[rnd()%houses.size()];n.x1=h.x+((rnd()&1)?16:-16);n.x1=(std::max)(20,(std::min)(W-20,n.x1));n.carry=true;n.act=A_IDLE;n.t=.6f+rf()*.8f;n.dir=2;return;}
  go(n,(float)(bx-24+n.v*9),HH-3.f,A_IDLE,2);}
static void sleighDraw(const Rc&r){if(sleighX<0||sleighX+36<r.l||sleighX-36>r.r)return;int x=sleighX,y=HH-4;auto P=[&](int px,int py,int w,int h,u32 c){rect(px,py,w,h,litC(c,px,py));};
  const u32 O=0x2b1a10,RD=0xc8302a,RH=0xe0503e,RS=0x8e1f1c,GD=0xe8c04a,GS=0xb8902a;
  P(x-26,y,47,2,O);P(x-25,y,45,1,0x9aa4b0);P(x-28,y-2,3,2,O);P(x+20,y-1,3,1,O);P(x+22,y-4,2,3,O);P(x+23,y-8,2,4,O);P(x+21,y-10,3,2,O);P(x+20,y-9,2,2,O);
  for(int sx:{-18,-4,10})P(x+sx,y-5,2,5,O);
  for(int k=0;k<14;k++){int yy=y-5-k,l=k>=10?-23:-22,rr=k<8?17:(std::min)(22,17+(k-7));P(x+l,yy,rr-l+1,1,O);}
  for(int k=0;k<6;k++)P(x-23,y-19-k,9,1,O);
  for(int k=1;k<13;k++){int yy=y-5-k,l=k>=10?-22:-21,rr=(std::min)(21,k<8?16:16+(k-7));P(x+l,yy,rr-l+1,1,k>9?RH:k<3?RS:RD);}
  for(int k=0;k<6;k++)P(x-22,y-19-k,7,1,k==5?RH:RD);P(x-22,y-25,7,1,O);
  P(x-21,y-11,38,1,GD);P(x-21,y-10,38,1,GS);P(x+17,y-18,5,1,GD);P(x+20,y-16,2,4,GD);P(x-21,y-22,6,1,GD);
  for(int j=0;j<14;j++){float q=(j-7)/7.5f;int hw=(int)(10*sqrtf((std::max)(0.f,1-q*q)))+1;P(x-4-hw,y-30+j,hw*2+1,1,O);if(hw>1)P(x-3-hw,y-30+j,hw*2-1,1,j<4?0xb88450:j>10?0x7a5230:0x9a6a3a);}
  P(x-7,y-31,7,2,O);P(x-6,y-31,5,1,0xc89a60);
  giftBox(x-10,y-30,0x3f7fd0,true);giftBox(x+1,y-31,0x4aa84e,true);giftBox(x+5,y-27,0xd8402a,true);}
// ---- Noel Baba, ren geyikli kizak, paracutle inen hediyeler, seker bastonlari, yilbasi geri sayimi
static Txt nyT; static int nyV=0,nyLv=-1,nyLx=-9999,nyLw=0; static int nyX(){int L=edL,Wd=edW>0?edW:W;return L+Wd/2-nyT.w/2;}
struct Fly{float x=-1,y=0,t=0;bool on=false;int lx=-9999,ly=0;float drop=0;}; static Fly fly; static float flyT=20;
struct Drop{float x,y;u32 c;int lx=-9999,ly=0;}; static std::vector<Drop> drops; static std::vector<std::pair<int,int>> dropGone;
static void santaThink(Npc&n){n.spd=26;if(houses.empty()){n.act=A_IDLE;n.t=4;return;}int r=rnd()%5;if(r==0&&sleighX>=0){go(n,(float)(sleighX+40),HH-3.f,A_IDLE,2);return;}auto&h=houses[rnd()%houses.size()];go(n,(float)(h.x+ri(-20,20)),HH-3.f,A_IDLE,2);}
static void flyStart(){if(fly.on)return;fly.on=true;int L=edL,R=edW>0?edL+edW:W;fly.x=(float)(L-90);fly.y=(float)(HH-210+ri(-14,14));fly.t=0;fly.drop=1.5f+rf()*4;}
static void flyTick(float dt){bool ok=elfSeason&&elfOn&&!RG;if(!ok){fly.on=false;if(!drops.empty()){drops.clear();full=true;}return;}
  if(!fly.on){flyT-=dt;if(flyT<0){flyT=(night?90:200)+rf()*160;flyStart();}}
  else{int R=edW>0?edL+edW:W;fly.t+=dt;fly.x+=46*dt;fly.y+=sinf(fly.t*1.7f)*6*dt;static float st=0;st-=dt;if(st<0){st=.05f;part(2,fly.x-60+ri(-2,2),fly.y+ri(-2,3),-12,10+rf()*8,.9f,rnd()%3?0xffe08a:0xffffff);}
    fly.drop-=dt;if(fly.drop<0&&drops.size()<3){fly.drop=4+rf()*6;static const u32 GC[4]={0xd8402a,0x3f7fd0,0x4aa84e,0xe8b53a};drops.push_back({fly.x-58,fly.y+6,GC[rnd()%4]});}
    if(fly.x>R+110)fly.on=false;}
  for(size_t i=drops.size();i-->0;){auto&d=drops[i];d.y+=26*dt;d.x+=sinf(d.y*.08f)*4*dt;if(d.y>=HH-3){int gx=(int)d.x;bool has=false;for(auto&g:gifts)if(abs(g.x-gx)<10)has=true;if(!has&&gifts.size()<16){gifts.push_back({gx,HH-3,d.c,false});giftV++;}for(int k=0;k<5;k++)part(8,d.x+ri(-4,4),(float)(HH-4),0,0,.5f,0xffffff);if(d.lx!=-9999)dropGone.push_back({d.lx,d.ly});drops.erase(drops.begin()+i);}}}
static void reindeer(int x,int y,int f,bool lead,u32 dk){auto P=[&](int px,int py,int w,int h,u32 c){rect(px,py,w,h,c);};
  u32 B=0x8a5a34,Bl=0xa8743f,O=0x2b1a10;if(dk){B=0x3a2a20;Bl=0x4a3428;}
  P(x-6,y-3,11,5,O);P(x-5,y-2,9,3,B);P(x-5,y-2,9,1,Bl);P(x+3,y-6,4,4,O);P(x+4,y-5,3,3,B);P(x+6,y-4,2,2,O);
  P(x+3,y-9,1,3,O);P(x+2,y-10,1,1,O);P(x+5,y-9,1,3,O);P(x+6,y-10,1,1,O);P(x+4,y-10,1,1,O);
  int a=f%2;P(x-5,y+2,1,2+a,O);P(x-3,y+2,1,3-a,O);P(x+1,y+2,1,2+a,O);P(x+3,y+2,1,3-a,O);P(x-7,y-3,1,1,0xf2f2ee);
  if(lead){P(x+8,y-4,2,2,0xff3020);if(night){rect(x+7,y-5,4,4,0xff4a30,90,true);rect(x+6,y-6,6,6,0xff4a30,40,true);}}}
static void flyDraw(const Rc&r){if(!fly.on)return;int x=(int)fly.x,y=(int)fly.y;if(x+20<r.l||x-110>r.r||y+20<r.t||y-20>r.b)return;bool dk=night;int f=((int)(fly.x/6))&1;
  for(int i=0;i<4;i++){int rx=x-i*16,ry=y+(int)(sinf(fly.t*6+i)*1.2f);reindeer(rx,ry,f+i,i==0,dk);}
  for(int k=x-64;k<x-6;k+=2)rect(k,y-1+((k/2)&1),1,1,dk?0x2a1c14:0xc8a040);
  int sx=x-80,sy=y+1;u32 O=0x2b1a10,Rd=dk?0x5a1a14:0xc8302a,Gd=dk?0x6a5a20:0xe8c04a;
  rect(sx-12,sy+5,26,1,O);rect(sx+13,sy+3,2,2,O);rect(sx-13,sy+4,1,1,O);rect(sx-11,sy-4,22,9,O);rect(sx-10,sy-3,20,7,Rd);rect(sx-10,sy,20,1,Gd);rect(sx+8,sy-7,3,4,O);rect(sx+9,sy-6,1,3,Rd);
  rect(sx-3,sy-12,7,9,O);rect(sx-2,sy-11,5,7,dk?0x5a1a14:0xd03a2c);rect(sx-2,sy-9,5,1,0xf2f2ee);rect(sx-1,sy-8,3,3,dk?0x8a8a88:0xf2f2ee);rect(sx-1,sy-11,3,1,dk?0x8a6a50:0xf0c8a0);rect(sx-3,sy-14,6,3,O);rect(sx-2,sy-13,4,2,Rd);rect(sx+2,sy-15,2,2,0xf2f2ee);
  rect(sx-10,sy-11,7,8,O);rect(sx-9,sy-10,5,6,dk?0x4a3420:0x9a6a3a);}
static void dropDraw(const Rc&r){for(auto&d:drops){int x=(int)d.x,y=(int)d.y;if(x+12<r.l||x-12>r.r)continue;for(int k=-6;k<=6;k++){int h=(int)(3*sqrtf(1-(k*k)/40.f));rect(x+k,y-18-h,1,h+1,k&1?0xf2f2ee:0xd8402a);}rect(x-6,y-17,1,8,0x6a5a4a);rect(x+6,y-17,1,8,0x6a5a4a);rect(x-5,y-11,1,4,0x6a5a4a);rect(x+5,y-11,1,4,0x6a5a4a);giftBox(x,y,d.c,true);}}
static void caneDraw(const Rc&r){if(!elfSeason||!elfOn||RG)return;for(size_t i=0;i<lampX.size();i++){int x=lampX[i]+(i&1?13:-13),y=HH-4;if(x+6<r.l||x-6>r.r)continue;
  for(int k=0;k<11;k++){u32 c=((k+1)/2)&1?0xd8302a:0xf6f2ee;rect(x,y-k,2,1,litC(c,x,y-k));}rect(x+1,y-12,2,1,litC(0xd8302a,x,y));rect(x+3,y-11,1,2,litC(0xf6f2ee,x,y));rect(x+3,y-10,1,1,litC(0xd8302a,x,y));rect(x-1,y-12,2,1,litC(0x2b1a10,x,y));}}
static void agentThink(Npc&n){if(n.own==7){santaThink(n);return;}if(n.own==6){elfThink(n);return;}if(n.own==5){n.spd=24;go(n,W-14.f,HH-2.f,A_IDLE,3);return;}Ag*a=agOf(n.aid);if(!a){n.act=A_IDLE;n.t=2;return;}int off=(int)(n.aid%5)*9-18;
  if(n.own==4){Ag*p=0;for(auto&q:agents)if(!q.side&&(q.id^0x5151)==a->id)p=&q;int X=(p?p->x:a->x)+(rnd()&1?-26:26)+ri(-6,6);go(n,(float)X,HH-2.f-ri(0,3),A_IDLE,2);return;}
  if(a->st==1&&a->job==1){int X=a->x+off+34;if(fabsf(n.x-X)<4){n.act=A_IDLE;n.dir=2;n.t=4+rf()*3;return;}go(n,(float)X,HH-3.f,A_IDLE,2);return;}
  if(a->st==1&&a->job==2){int X=a->x+off-30;if(fabsf(n.x-X)<4&&n.act!=A_HAMMER){n.act=A_HAMMER;n.an=0;n.dir=3;n.t=5+rf()*4;return;}go(n,(float)X,HH-3.f,A_HAMMER,3);return;}
  if(a->st==1){if(fabsf(n.x-(a->x+off))<4&&n.act!=A_HAMMER){n.act=A_HAMMER;n.an=0;n.dir=0;n.t=5+rf()*4;return;}go(n,(float)(a->x+off),HH-5.f,A_HAMMER,0);return;}
  if(fabsf(n.x-(a->x+off))<4){n.act=A_IDLE;n.dir=2;n.t=3;return;}go(n,(float)(a->x+off),HH-2.f,A_IDLE,2);}
static u32 agCol(int t){return t==0?0xe8834a:t==1?0x6fb7ff:0xb79cff;}
// --- evcil hayvan: imlecin pesinden gider, Ctrl ile tutulup birakilinca duser, not bitince zip zip ziplar
static bool petDrag=false,petAir=false; static float petVy=0,petFollowX=0,petFollowT=0;
static Npc* petNpc(){for(auto&q:npc)if(q.own==2)return &q;return 0;}
static void petJump(){Npc*p=petNpc();if(!p||petDrag)return;petAir=true;petVy=-170;p->act=A_IDLE;p->t=2;}
static bool petThink(Npc&n){if(petDrag||petAir){n.act=A_IDLE;n.t=.5f;return true;}if(petFollowT<=0||fState){n.spd=33;return false;}
  float X=(std::max)(14.f,(std::min)(W-14.f,petFollowX));if(fabsf(n.x-X)<12){n.act=A_IDLE;n.dir=2;n.t=.35f;return true;}n.spd=62;go(n,X+(n.x<X?-8.f:8.f),HH-.5f,A_IDLE,2);return true;}
// --- mola balonu ve gazete: koy.cpp yazilari hazirlar
static Txt sayT; static float sayLeft=0; static Txt paperH,paperB; static float paperLeft=0; static int paperX=0;
// --- gokyuzu: ay, balonlar, sis, firtina, kayan yildiz, havai fisek, bayram flamalari
static bool meteorN=false,fireN=false,bunting=false,redWhite=false; static std::vector<std::pair<int,int>> bolt;
// --- susler: kullanicinin koye koydugu esyalar
struct DI{int spr,dy,cost;const wchar_t*tr,*en;};
static const DI DIS[]={{S_bench,10,1,L"Bank",L"Bench"},{S_lamp,8,2,L"Fener",L"Lamp"},{S_bedred,9,1,L"Kırmızı tarh",L"Red flowers"},{S_bedblue,9,1,L"Mavi tarh",L"Blue flowers"},{S_bedpurple,9,1,L"Mor tarh",L"Purple flowers"},{S_pottree,10,1,L"Saksı ağaç",L"Potted tree"},
  {S_topi,11,2,L"Süs ağacı",L"Topiary"},{S_potsun,9,1,L"Ayçiçeği",L"Sunflower pot"},{S_sign,9,1,L"Tabela",L"Signpost"},{S_wood,11,1,L"Odun yığını",L"Woodpile"},{S_cartg,14,2,L"El arabası",L"Hand cart"},{S_redcart,11,3,L"Şemsiyeli araba",L"Umbrella cart"},
  {S_well,12,3,L"Kuyu",L"Well"},{S_veg,11,3,L"Sebze tezgâhı",L"Veg stall"},{S_snowman,9,2,L"Kardan adam",L"Snowman"},{S_kiosk,12,4,L"Büfe",L"Kiosk"},{S_mfount,11,3,L"Küçük çeşme",L"Small fountain"},{S_fount0,13,4,L"Çeşme",L"Fountain"},{S_gazebo,12,5,L"Çardak",L"Gazebo"},{S_t_oak,6,3,L"Meşe",L"Oak tree"}};
const int DI_N=sizeof DIS/sizeof*DIS;
struct UDeco{int k,x;}; static std::vector<UDeco> udeco; static int placing=-1,ghostX=-1;
static int decoSpent(){int s=0;for(auto&d:udeco)s+=DIS[d.k].cost;return s;}
static int decoBonus=0;static int decoTokens(){return G.total/250+3+decoBonus-decoSpent();}
static void userDeco(){if(RG)return;for(auto&d:udeco)if(d.x>10&&d.x<W-10){add(DIS[d.k].spr,d.x,DIS[d.k].dy,DIS[d.k].spr==S_fount0?2:0);if(DIS[d.k].spr==S_lamp)lights.push_back({d.x,HH-46,54,1.f});}}
// uzak daglar: iki kat, ucta kaybolur; kisin ve yuksek tepelerde kar
static float hillH(int L,int x){float f=(float)x;return L?62+20*sinf(f*.011f+3)+9*sinf(f*.031f+1)+4*sinf(f*.09f):98+34*sinf(f*.0061f+1)+17*sinf(f*.017f)+7*sinf(f*.047f+2)+3*sinf(f*.13f);}
// uzaktaki yapilar: tepede kale, yakin tepede yel degirmeni (kanatlari doner)
static int wmX=-1,wmY=0; static float wmA=0,wmBoost=0; static int cbX=-1,cbY=0; static float castT=0;
static void fillB(std::vector<u32>&b,int x,int y,int w,int h,u32 c,int A=255){for(int j=(std::max)(0,y);j<(std::min)(HH,y+h);j++)for(int i=(std::max)(0,x);i<(std::min)(W,x+w);i++){u32&p=b[j*W+i];p=over((u32)A<<24|(((c>>16)&255)*A/255)<<16|(((c>>8)&255)*A/255)<<8|((c&255)*A/255),p);}}
static u32 hzC(u32 c,u32 h,float k){return (u32)((((c>>16)&255)*(1-k)+((h>>16)&255)*k))<<16|(u32)((((c>>8)&255)*(1-k)+((h>>8)&255)*k))<<8|(u32)(((c&255)*(1-k)+(h&255)*k));}
static void castle(std::vector<u32>&b,int bx,int gy,u32 hz,u32 hc){u32 st=hzC(0x8a8478,hz,.55f),lt=hzC(0xb4aa98,hz,.55f),dk=hzC(0x6e6a64,hz,.55f),rf=hzC(0xa84a3c,hz,.5f),rl=hzC(0xc86a54,hz,.5f),wn=hzC(0x3a3640,hz,.45f);
  auto block=[&](int x,int y,int w,int h,bool cren){fillB(b,x,y,w,h,st);fillB(b,x,y,1,h,lt);fillB(b,x+w-2,y,2,h,dk);if(cren)for(int k=0;k<w;k+=4){fillB(b,x+k,y-3,2,3,st);fillB(b,x+k,y-3,1,3,lt);}for(int k=y+3;k<y+h-2;k+=5)fillB(b,x,k,w,1,hzC(0x7a7468,hz,.45f),120);};
  auto cone=[&](int cx,int y,int w,int h){for(int k=0;k<h;k++){int hw=(w*k)/(2*h);fillB(b,cx-hw,y+k,hw*2+1,1,rf);fillB(b,cx-hw,y+k,(hw+1)/2,1,rl);}};
  block(bx-36,gy-20,72,26,true);for(int k=-28;k<=28;k+=8)fillB(b,bx+k,gy-14,1,3,wn);fillB(b,bx-4,gy-11,8,11,wn);fillB(b,bx-3,gy-12,6,1,wn);
  for(int s=-1;s<=1;s+=2){int tx=bx+s*36-6;block(tx,gy-38,13,38,false);cone(tx+6,gy-52,15,14);fillB(b,tx+5,gy-30,2,4,wn);fillB(b,tx+5,gy-18,2,4,wn);}
  block(bx-12,gy-56,24,38,true);fillB(b,bx-6,gy-48,2,4,wn);fillB(b,bx+4,gy-48,2,4,wn);fillB(b,bx-1,gy-36,2,5,wn);
  cbX=bx;cbY=gy;fillB(b,bx,gy-72,1,14,hzC(0x3a3028,hz,.3f));for(int k=0;k<5;k++)fillB(b,bx+1,gy-72+k,6-k,1,hzC(0xd84a3a,hz,.25f));
  for(int i=-56;i<=56;i++){float q=1-(i/56.f)*(i/56.f);int h=(int)(10*q);for(int k=0;k<h+8;k++)fillB(b,bx+i,gy+4-h+k,1,1,hc,(int)(150*(std::min)(1.f,q*2)*(k<h?1.f:1-(k-h)/8.f)));}}
static void mill(std::vector<u32>&b,int mx,int gy,u32 hz){u32 st=hzC(0xc8b490,hz,.35f),lt=hzC(0xe4d4b0,hz,.35f),dk=hzC(0x8a7858,hz,.35f),rf=hzC(0x7a4a34,hz,.3f),dr=hzC(0x4a3424,hz,.3f);
  for(int k=0;k<54;k++){int hw=7+k*4/54;int y=gy-54+k;fillB(b,mx-hw,y,hw*2+1,1,st);fillB(b,mx-hw,y,1,1,lt);fillB(b,mx+hw-1,y,2,1,dk);}
  for(int k=0;k<10;k++){int hw=1+k;fillB(b,mx-hw,gy-64+k,hw*2+1,1,rf);fillB(b,mx-hw,gy-64+k,(hw+1)/2,1,hzC(0x9a6448,hz,.3f));}fillB(b,mx-3,gy-11,7,11,dr);fillB(b,mx-2,gy-34,4,5,dr);fillB(b,mx-2,gy-48,4,4,dr);wmX=mx;wmY=gy-57;}
static int hillTop(int L,int x){return HH-34-(int)hillH(L,x);}
static void hills(std::vector<u32>&b){if(!hillOn||RG)return;for(int L=0;L<2;L++){for(int x=0;x<W;x++){float h=hillH(L,x);int top=HH-34-(int)h;
    float e=(std::min)(x,W-1-x)/90.f;e=e<0?0:e>1?1:e*e*(3-2*e);if(e<=0)continue;u32 c=L?(season==0?0xa9bccd:season==3?0x8c8a78:0x6f8d96):(season==0?0xc3d2e0:0x9db3c9);
    for(int y=(std::max)(0,top);y<HH-26;y++){u32 k=c;int d=y-top;if(!L&&(d<(int)(h-110)/2+3||(season==0&&d<9))&&hsh(x/2,y)%7)k=0xf1f5fa;if(L&&season==0&&d<4)k=0xeef3f8;if(!L&&d>4&&(int)(hsh(x/3,y/4)%11)==0)k=mul(0xff000000|k,236)&0xffffff;
      float a=(L?.62f:.5f)*e*(std::min)(1.f,(HH-26-y)/18.f);if(L&&season==0)a*=.85f;int A=(int)(a*255);if(A<4)continue;u32&p=b[y*W+x];p=over((u32)A<<24|(((k>>16)&255)*A/255)<<16|(((k>>8)&255)*A/255)<<8|((k&255)*A/255),p);}}
    if(W<500)continue;u32 hz=season==0?0xc8d6e4:0xa8bed2;
    auto cover=[&](int x,int top){int c=0;for(auto&o:objs){const Spr&s=SPR[o.spr];if(s.h<50)continue;int l=o.x-s.ax,r=l+s.w,t=o.y-s.ay;if(x+30>l&&x-30<r&&t<top+40)c+=(std::min)(x+30,r)-(std::max)(x-30,l);}return c;};
    u32 hc=L?(season==0?0xa9bccd:season==3?0x8c8a78:0x6f8d96):(season==0?0xc3d2e0:0x9db3c9);
    if(L==0){int bx=W/4,bs=1<<30;for(int x=W/8;x<W*3/5;x+=6){int t=hillTop(0,x);int s=t*3+cover(x,t-60)*2;if(s<bs){bs=s;bx=x;}}castle(b,bx,hillTop(0,bx)+10,hz,hc);}
    else{wmX=-1;int bx=-1,bs=1<<30;for(int x=W/2;x<W-60;x+=6){if(abs(x-W/4)<90)continue;int t=hillTop(1,x);int s=t*2+cover(x,t-70)*4;if(s<bs){bs=s;bx=x;}}if(bx>0)mill(b,bx,hillTop(1,bx)+12,hz);}}}

// gecede ay: evrelerine gore; dolunayda hale daha buyuk
static void moonDraw(const Rc&r){if(!night||(skyOn&&hourNow>5.4f&&hourNow<20.2f)||moonP<0||RG)return;int R=8,cx=moonX,cy=HH-226;if(cx+30<r.l||cx-30>r.r||cy+30<r.t||cy-30>r.b)return;bool fullM=fabsf(moonP-.5f)<.035f;int G2=fullM?26:18;
  for(int y=(std::max)(r.t,cy-G2);y<(std::min)(r.b,cy+G2+1);y++)for(int x=(std::max)(r.l,cx-G2);x<(std::min)(r.r,cx+G2+1);x++){u32&p=fb[y*W+x];if((p>>24)>8)continue;float dx=(float)(x-cx),dy=(float)(y-cy),d=sqrtf(dx*dx+dy*dy);int A=0;u32 c=0;
    if(d<=R){float nx=dx/R,ny=dy/R,s=sqrtf((std::max)(0.f,1-ny*ny)),k=cosf(6.2831853f*moonP)*s;bool lit=moonP<.5f?nx>k:-nx>k;c=lit?((hsh(x,y*3)%9==0||(dx+2)*(dx+2)+(dy-2)*(dy-2)<5)?0xe4dcc0:0xfbf6e2):0x2b3146;A=lit?255:110;}
    else{float q=(d-R)/(G2-R);if(q<1){A=(int)((fullM?70:44)*(1-q)*(1-q)*(fabsf(moonP-.5f)<.3f?1.f:.4f));c=0xfff4d0;}}
    if(A>0){p=(u32)A<<24|(((c>>16)&255)*A/255)<<16|(((c>>8)&255)*A/255)<<8|((c&255)*A/255);em[y*W+x]=1;}}}
static void balloonDraw(int x,int y,u32 c){static const int H_[13]={4,7,8,9,10,10,10,9,8,7,5,3,2};u32 d=mul(0xff000000|c,170)&0xffffff;for(int j=0;j<13;j++){int w=H_[j];rect(x-w-1,y+j,2*w+2,1,0x2a1a18);rect(x-w,y+j,2*w,1,j<3?mul(0xff000000|c,290)&0xffffff:c);rect(x-w/3-1,y+j,2,1,d);rect(x+w/3,y+j,2,1,0xfff3d8);}
  rect(x-4,y+13,1,5,0x3a2a20);rect(x+3,y+13,1,5,0x3a2a20);rect(x-4,y+18,8,4,0x2a1a10);rect(x-3,y+19,6,2,0x9a6a3a);}
static void fogDraw(const Rc&r){if(fogA<.02f)return;for(int y=r.t;y<r.b;y++){float q=y<HH-150?0.f:(std::min)(1.f,(y-(HH-150))/70.f);if(q<=0)continue;int A=(int)(fogA*q*(y>HH-60?150:120)+12*fogA*sinf(y*.21f));if(A<4)continue;for(int x=r.l;x<r.r;x++){u32&p=fb[y*W+x];if((p>>24)<200)continue;int B=A+(int)(10*fogA*sinf(x*.02f+y*.05f));B=(std::max)(0,(std::min)(200,B));p=0xff000000|((((p>>16)&255)*(255-B)+0xd6*B)/255)<<16|((((p>>8)&255)*(255-B)+0xdd*B)/255)<<8|(((p&255)*(255-B)+0xe2*B)/255);}}}
static void flashDraw(const Rc&r){if(flashT<=0)return;float k=(std::min)(1.f,flashT/.12f);for(int y=r.t;y<r.b;y++)for(int x=r.l;x<r.r;x++){u32&p=fb[y*W+x];if((p>>24)<200)continue;int B=(int)(70*k);p=0xff000000|(std::min)(255u,((p>>16)&255)+B)<<16|(std::min)(255u,((p>>8)&255)+B)<<8|(std::min)(255u,(p&255)+B+8);}
  for(auto&b:bolt){int x=b.first,y=b.second;if(x>=r.l&&x<r.r&&y>=r.t&&y<r.b){rect(x-1,y,3,1,0xbcd8ff,160,true);rect(x,y,1,1,0xffffff,255,true);}}}
// bayram flamalari: fenerler arasinda ucgen bayraklar
static void buntDraw(const Rc&r){if(!bunting)return;static const u32 C[5]={0xd8504a,0xf2bd32,0x4a8ad0,0x5aa860,0xe88a4a};std::vector<int> P_=lampX;if(P_.size()<2){P_.clear();for(auto&h:houses)P_.push_back(h.x);std::sort(P_.begin(),P_.end());}
  for(size_t k=0;k+1<P_.size();k++){int a=P_[k]+3,b=P_[k+1]-3;if(b-a>260||b<=r.l||a>=r.r)continue;int n=0;for(int x=a;x<b;x++){int y=wireY(a,b,x)-4;rect(x,y,1,1,0x3a2a24,220);if((x-a)%9==4&&x+6<b){u32 c=redWhite?(n&1?0xf4f0ea:0xd8282c):C[(n+k)%5];n++;for(int j=0;j<6;j++)rect(x-3+j/2,y+1+j,7-j,1,c,255,night);}}}}
static void sparkSpawn(float x,float y){static const u32 C[6]={0xff6a5a,0xffd24a,0x7ad0ff,0xb88aff,0x8aff9a,0xffffff};u32 c=C[rnd()%6];for(int k=0;k<36;k++){float a=k*.1745f+rf()*.1f,s=46+rf()*30;part(16,x,y,cosf(a)*s,sinf(a)*s,1.5f+rf()*.6f,k%5?c:0xffffff);}}
// boyali gokyuzu: saate gore renk, gunes, suzulen bulutlar, yildizlar. Koyun arkasina (bos piksellere) cizilir.
static int skL=0,skW=0; static u32 skT=0,skB=0; static float skA=0; static int skQ=-1;
struct Cloud{float x;int y,w,s;int lx=-9999;}; static std::vector<Cloud> clouds;
static u32 lerpC(u32 a,u32 b,float t){t=t<0?0:t>1?1:t;return (u32)(((a>>16)&255)*(1-t)+((b>>16)&255)*t)<<16|(u32)(((a>>8)&255)*(1-t)+((b>>8)&255)*t)<<8|(u32)((a&255)*(1-t)+(b&255)*t);}
static void skyCols(){float h=hourNow;struct K{float h;u32 t,b;};static const K S[]={{0,0x0c1128,0x232a4c},{4.8f,0x0c1128,0x232a4c},{6,0x34407a,0xe8906a},{7.4f,0x5f8fcf,0xf2d2a8},{9,0x5fa0dc,0xcfe7f4},{16,0x5fa0dc,0xcfe7f4},{17.6f,0x5a6aa8,0xf4b07a},{19,0x3a3a78,0xe8785e},{20.3f,0x161c3c,0x3a3a68},{24,0x0c1128,0x232a4c}};
  int i=0;while(i<9&&!(h>=S[i].h&&h<S[i+1].h))i++;float t=(h-S[i].h)/(S[i+1].h-S[i].h);skT=lerpC(S[i].t,S[i+1].t,t);skB=lerpC(S[i].b,S[i+1].b,t);if(season==0){skT=lerpC(skT,0x9aa8bc,.18f);skB=lerpC(skB,0xe8eef4,.15f);}
  if(rain>.1f||stormA>.5f){skT=lerpC(skT,0x5a6270,.55f);skB=lerpC(skB,0x8a929c,.5f);}skA=1;}
static void skyTickW(){if(!skyOn||RG){skQ=-1;return;}int q=(int)(hourNow*12)+(rain>.1f?1000:0)+season*3000;if(q!=skQ){skQ=q;skyCols();full=true;}
  if(clouds.empty()&&W>0)for(int k=0;k<(W/170+2);k++){Cloud c;c.x=(float)ri(-60,W);c.y=HH-ri(196,246);c.w=ri(40,84);c.s=ri(0,9999);clouds.push_back(c);}}
static inline void behind(int x,int y,u32 c,int A){u32&p=fb[y*W+x];u32 q=255-(p>>24);if(!q||A<2)return;A=A*(int)q/255;if((p>>24)<60)em[y*W+x]=1;p+=(u32)A<<24|(u32)(((c>>16)&255)*A/255)<<16|(u32)(((c>>8)&255)*A/255)<<8|(u32)((c&255)*A/255);}
static int skyAlpha(int y){int top=HH-262;if(y<top)return 0;float q=(y-top)/80.f;return (int)(255*(q>1?1:q*q*(3-2*q)));}
static bool cloudPix(const Cloud&c,int x,int y,int&shade){float dx=(float)(x-(int)c.x);if(dx<0||dx>c.w)return false;int base=c.y+10;float u=dx/c.w;float top=base-(5+9*sinf(u*3.14159f))-(3.5f*fabsf(sinf(u*7.5f+c.s))+2*fabsf(sinf(u*15.f+c.s*.3f)))*sinf(u*3.14159f);if(y<top||y>base)return false;shade=(y>base-3)?2:(y<top+2)?0:1;return true;}
static void skyPaint(const Rc&r){if(!skyOn||RG||skQ<0)return;bool dark=hourNow<5.4f||hourNow>20.2f;float day=dark?0.f:1.f;bool dusk=hourNow>16.8f&&hourNow<20.2f,dawn=hourNow>5.5f&&hourNow<7.6f;
  // gunes
  if(hourNow>5.6f&&hourNow<20&&rain<.1f&&stormA<.5f){float h=hourNow,u=(h-5.6f)/14.4f;int sx=(int)(skL+(skW?skW:W)*(.06f+.88f*u)),sy=HH-140-(int)(64*sinf(u*3.14159f));u32 sc=dusk||dawn?0xffb070:0xfff4c8;int R=dusk||dawn?11:8;
    if(sx+40>r.l&&sx-40<r.r)for(int y=(std::max)(r.t,sy-40);y<(std::min)(r.b,sy+40);y++)for(int x=(std::max)(r.l,sx-40);x<(std::min)(r.r,sx+40);x++){float d=sqrtf((float)(x-sx)*(x-sx)+(float)(y-sy)*(y-sy));if(d<=R)behind(x,y,sc,255);else if(d<40){float q=1-(d-R)/(40-R);behind(x,y,dusk||dawn?0xffa060:0xfff0c0,(int)(110*q*q));}}}
  // bulutlar
  u32 c0=dark?0x3a4268:dusk?0xffd0b0:dawn?0xffd8c0:0xffffff,c1=dark?0x2a3050:dusk?0xe8a088:dawn?0xf0b8a0:0xeef3f8,c2=dark?0x20263e:dusk?0xb87878:dawn?0xc89090:0xc8d4e2;int CA=dark?150:rain>.1f?240:225;
  for(size_t ci=0;ci<clouds.size();ci++){auto&c=clouds[ci];bool rn_=ci<16&&cloudRain[ci]>0;u32 d0=rn_?0x9aa0aa:c0,d1=rn_?0x80868f:c1,d2=rn_?0x666c76:c2;if(c.x+c.w<r.l||c.x>r.r||c.y+12<r.t||c.y-12>r.b)continue;for(int y=(std::max)(r.t,c.y-12);y<(std::min)(r.b,c.y+12);y++)for(int x=(std::max)(r.l,(int)c.x);x<(std::min)(r.r,(int)c.x+c.w+1);x++){int s;if(cloudPix(c,x,y,s))behind(x,y,s==0?d0:s==1?d1:d2,(rn_?250:CA)*skyAlpha(y)/255);}}
  // yildizlar
  if(dark)for(int y=r.t;y<r.b;y++){if(y>HH-60)break;for(int x=r.l;x<r.r;x++){u32 h=hsh(x,y*7+3);if(h%311==0)behind(x,y,h%3?0xfff6d8:0xc8d8ff,(int)(140+h%100)*skyAlpha(y)/255);}}
  // renk gecisi
  for(int y=r.t;y<r.b;y++){int A=skyAlpha(y);if(A<2)continue;float t=(float)(y-(HH-262))/262.f;u32 c=lerpC(skT,skB,t*1.25f);if(y>HH-40)c=lerpC(c,lerpC(skB,0xffffff,.1f),(y-(HH-40))/40.f);for(int x=r.l;x<r.r;x++)behind(x,y,c,A);}
  (void)day;}
static void cloudSim(float dt){if(!skyOn||RG)return;for(auto&c:clouds){int o=(int)c.x;c.x+=dt*(2.2f+(c.s%5)*.4f)*(stormA>.5f?3:1);if(c.x>W+20){c.x=-(float)c.w-20;c.y=HH-ri(196,246);c.w=ri(40,84);c.s=ri(0,9999);full=true;}(void)o;}}
// koyden gecen satici: el arabasini iterek soldan saga yurur
static float travT=40; static int travCart=0;
static void travTick(float dt){if(RG)return;for(size_t i=npc.size();i-->0;)if(npc[i].own==5&&npc[i].act!=A_WALK&&npc[i].x>W-30){mark((int)npc[i].x-30,(int)npc[i].y-60,70,70);npc.erase(npc.begin()+i);}
  bool has=false;for(auto&q:npc)if(q.own==5)has=true;if(has)return;travT-=dt;if(travT>0)return;travT=150+rf()*200;if(hourNow<7.5f||hourNow>19.5f||rain>.1f||fState==1)return;
  Npc q;q.kind=0;q.own=5;q.v=ri(3,NPC_N-1);q.x=14;q.y=HH-2.f;q.spd=24;q.dir=3;q.act=A_IDLE;q.t=.05f;travCart=ri(0,2);npc.push_back(q);}
// catida kedi: duz bir catinin ustunde uyur (gunduz)
static int catX=-1,catY=0;
static void roofCat(){catX=-1;if(RG||houses.size()<2)return;u32 pick=hsh((int)houses.size(),G.built)%houses.size();for(size_t k=0;k<houses.size();k++){auto&h=houses[(pick+k)%houses.size()];const Spr&s=SPR[h.spr];int oy=HH-13;for(auto&o:objs)if(o.spr==h.spr&&o.x==h.x){oy=o.y;break;}
    int best=0,bi=-1,bt=0,run=0,rt=-1;for(int i=4;i<s.w-4;i++){int t=-1;for(int j=0;j<s.h;j++)if((ATL[(s.y+j)*ATLAS_W+s.x+i]>>24)>=250){t=j;break;}if(t>=0&&t==rt)run++;else{run=1;rt=t;}if(run>best&&t>=0&&t<s.h/2){best=run;bi=i-run/2;bt=t;}}
    if(best>=16){catX=h.x-s.ax+bi;catY=oy-s.ay+bt;break;}}}
// ---- etkilesim: konusma balonlari, ziplama, guvercin, kuslar, kedi, ocak, bulut yagmuru
struct Say{int n;float x,y;Txt t;float left;int lx=-9999,ly=0;}; static std::vector<Say> says;
struct Hop{int n;float t,y0;}; static std::vector<Hop> hops;
struct Pig{float x,y,tx,ty;int st;std::wstring msg;float t;}; static std::vector<Pig> pigs; // st 0 geliyor 1 konmus 2 gidiyor
struct Perch{int x,y;float away;}; static std::vector<Perch> perches;
static float fireT=0; static int catSt=0; static float catT=0,catRx=0,catRy=0,catVy=0; // kedi: 0 catida 1 gerinir 2 duser 3 kosar 4 yok
static void roofSpots(std::vector<std::pair<int,int>>&out){out.clear();if(RG)return;for(size_t k=0;k<houses.size();k++){auto&h=houses[k];const Spr&s=SPR[h.spr];int oy=HH-13;for(auto&o:objs)if(o.spr==h.spr&&o.x==h.x){oy=o.y;break;}
    int best=0,bi=-1,bt=0,run=0,rt=-1;for(int i=4;i<s.w-4;i++){int t=-1;for(int j=0;j<s.h;j++)if((ATL[(s.y+j)*ATLAS_W+s.x+i]>>24)>=250){t=j;break;}if(t>=0&&t==rt)run++;else{run=1;rt=t;}if(run>best&&t>=0&&t<s.h/2){best=run;bi=i-run/2;bt=t;}}
    if(best>=12)out.push_back({h.x-s.ax+bi,oy-s.ay+bt});else{int i=s.w/2,t=0;for(int j=0;j<s.h;j++)if((ATL[(s.y+j)*ATLAS_W+s.x+i]>>24)>=250){t=j;break;}out.push_back({h.x-s.ax+i,oy-s.ay+t});}}}
static void perchSetup(){perches.clear();full=true;std::vector<std::pair<int,int>> sp;roofSpots(sp);if(sp.size()<2)return;for(size_t k=0;k<sp.size()&&perches.size()<4;k++){if(sp[k].first>=catX-30&&sp[k].first<=catX+30)continue;if(hsh((int)k,77)%3==0)continue;perches.push_back({sp[k].first+(int)(hsh((int)k,5)%9)-4,sp[k].second,0});}}
static void pigeonSend(int hx,const std::wstring&msg){std::vector<std::pair<int,int>> sp;roofSpots(sp);int tx=hx,ty=HH-150,bd=1<<30;for(auto&p:sp){int d=abs(p.first-hx);if(d<bd){bd=d;tx=p.first;ty=p.second;}}if(pigs.size()>=3)pigs.erase(pigs.begin());pigs.push_back({(float)(skL-12),(float)(HH-230),(float)tx+6,(float)ty,0,msg,0});}
static void xInter(float dt){
  for(size_t i=says.size();i-->0;){says[i].left-=dt;if(says[i].left<=0){if(says[i].lx!=-9999)mark(says[i].lx-4,says[i].ly-4,says[i].t.w+16,says[i].t.h+20);says.erase(says.begin()+i);}}
  for(size_t i=hops.size();i-->0;){auto&h=hops[i];h.t+=dt;if(h.n<0||h.n>=(int)npc.size()){hops.erase(hops.begin()+i);continue;}Npc&n=npc[h.n];if(h.t>=.5f){n.y=h.y0;hops.erase(hops.begin()+i);continue;}n.y=h.y0-12*sinf(h.t/.5f*3.14159f);}
  for(size_t i=pigs.size();i-->0;){auto&p=pigs[i];p.t+=dt;if(p.st==0){float dx=p.tx-p.x,dy=p.ty-p.y,d=sqrtf(dx*dx+dy*dy);if(d<2){p.x=p.tx;p.y=p.ty;p.st=1;p.t=0;}else{float v=(std::min)(d,70*dt);p.x+=dx/d*v;p.y+=dy/d*v;}}
    else if(p.st==1){if(p.t>600){p.st=2;p.t=0;}}else{p.x+=60*dt;p.y-=30*dt;if(p.y<HH-268||p.x>W+20)pigs.erase(pigs.begin()+i);}}
  for(auto&b:perches)if(b.away>0)b.away-=dt;
  if(fireT>0){fireT-=dt;static float ft=0;ft-=dt;while(ft<0){ft+=.04f;part(2,(float)(hearthX+ri(-8,8)),(float)(HH-ri(14,30)),rf()*30-15,-30-rf()*40,.9f,rnd()%2?0xffc45a:0xff7a2c);}if((int)(fireT*10)%3==0)part(0,(float)hearthX,(float)(HH-40),rf()*6-3,-14,2.5f,0x8a8a8a);}
  for(size_t k=0;k<clouds.size()&&k<16;k++)if(cloudRain[k]>0){float o=cloudRain[k];cloudRain[k]-=dt;if(o>0&&cloudRain[k]<=0)full=true;auto&c=clouds[k];static float rt=0;rt-=dt;while(rt<0){rt+=.012f;float x=c.x+ri(4,(std::max)(6,c.w-4));part(17,x,(float)(c.y+10),-6,150,(HH-6-(c.y+10))/150.f,0x9fc4e8);}}
  if(catSt==1){catT-=dt;if(catT<=0){catSt=2;catRx=(float)catX;catRy=(float)catY;catVy=-60;}}
  else if(catSt==2){catVy+=520*dt;catRy+=catVy*dt;catRx+=18*dt;if(catRy>=HH-1){catRy=HH-1.f;catSt=3;for(int k=0;k<3;k++)part(5,catRx+ri(-5,5),catRy-2,rf()*30-15,-20,.5f,0xc8a070);}}
  else if(catSt==3){catRx+=46*dt;if(catRx>W+16){catSt=4;catT=120;}}
  else if(catSt==4){catT-=dt;if(catT<=0){catSt=0;full=true;}}
  if(castT>0)castT-=dt;}
static void xInterMark(){for(auto&s:says){int x,y;if(s.n>=0&&s.n<(int)npc.size()){x=(int)npc[s.n].x;y=(int)npc[s.n].y-60;}else{x=(int)s.x;y=(int)s.y;}int X=x-s.t.w/2-6,Y=y-s.t.h-8;if(X!=s.lx||Y!=s.ly){if(s.lx!=-9999)mark(s.lx-4,s.ly-4,s.t.w+16,s.t.h+20);mark(X-4,Y-4,s.t.w+16,s.t.h+20);s.lx=X;s.ly=Y;}}
  for(auto&p:pigs)if(p.st!=1||((int)(p.t*3))!=((int)((p.t-.05f)*3)))mark((int)p.x-12,(int)p.y-14,26,22);
  {static float la[8]={0};for(size_t i=0;i<perches.size()&&i<8;i++){bool on=perches[i].away<=0;if(on!=(la[i]<=0)){mark(perches[i].x-8,perches[i].y-10,18,14);}la[i]=perches[i].away;}}
  if(fireT>0)mark(hearthX-16,HH-52,32,50);if(catSt>=1&&catSt<=3)mark((int)catRx-16,(int)catRy-26,34,30);if(catSt>=1)mark(catX-14,catY-24,30,28);
  if(castT>0&&cbX>=0)mark(cbX-4,cbY-80,20,20);}
static void xInterDraw(const Rc&r){caneDraw(r);sleighDraw(r);dropDraw(r);for(auto&g:gifts)if(g.x+8>r.l&&g.x-8<r.r){if(g.open){rect(g.x-4,g.y-3,9,4,litC(0x2b1a10,g.x,g.y));rect(g.x-3,g.y-2,7,2,litC(g.c,g.x,g.y));rect(g.x-5,g.y-9,4,2,litC(g.c,g.x,g.y));}else giftBox(g.x,g.y,g.c,true);}

  for(auto&b:perches)if(b.away<=0&&b.x+8>r.l&&b.x-8<r.r){blit(fb,S_bird0_0,b.x,b.y-1,1,false);}
  for(auto&p:pigs){int x=(int)p.x,y=(int)p.y;if(x+12<r.l||x-12>r.r)continue;int f=p.st==1?0:((int)(p.t*10))%3;static const int F[3]={S_bird0_0,S_bird0_1,S_bird0_2};
    // guvercin: beyaz-gri kus, ayakta iken kucuk zarf
    const Spr&s=SPR[F[f]];int X=x-s.ax,Y=y-s.ay-(p.st==1?2:0);for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){u32 c=ATL[(s.y+j)*ATLAS_W+s.x+i];if((c>>24)<128)continue;int L=(((c>>16)&255)+((c>>8)&255)+(c&255))/3;u32 g=L<60?0x3a3a44:L<120?0xb8bcc8:0xf2f2f6;rect(X+i,Y+j,1,1,g,255,true);}
    if(p.st==1){rect(x+4,y-14,7,5,0x6a4a2a,255,true);rect(x+5,y-13,5,3,0xf6ecd2,255,true);rect(x+5,y-13,5,1,0xd8c8a0,255,true);}}
  if(catSt==1&&!night)blit(fb,S_cat0_2_0,catX,catY+1,1,false);
  else if(catSt==2)blit(fb,S_cat0_2_0,(int)catRx,(int)catRy,1,false);
  else if(catSt==3){static const int F[3]={S_cat0_3_0,S_cat0_3_1,S_cat0_3_2};blit(fb,F[((int)(simT*10))%3],(int)catRx,(int)catRy,1,false);}
  if(fireT>0&&hearthX+20>r.l&&hearthX-20<r.r){float k=(std::min)(1.f,fireT);for(int i=-6;i<=6;i++){int h=(int)((10+8*sinf(simT*13+i*1.7f))*(1-abs(i)/7.f)*k);if(h>0){rect(hearthX+i,HH-12-h,1,h,0xff9a2c,200,true);rect(hearthX+i,HH-12-h/2,1,h/2,0xffd86a,220,true);}}}
  for(auto&p:parts)if(p.type==17){int x=(int)p.x,y=(int)p.y;rect(x,y,1,5,0x4a6c96,230,true);rect(x,y+1,1,3,0x7ea4cc,255,true);}
  for(auto&p:parts)if(p.type==18){int x=(int)p.x,y=(int)p.y;rect(x,y-6,1,6,0x2a1c10,230,true);rect(x-3,y-1,4,3,0x2a1c10,230,true);rect(x+1,y-6,3,1,0x2a1c10,230,true);}
  for(auto&s:says){if(s.lx==-9999)continue;int x=s.lx+6+s.t.w/2,y=s.ly+s.t.h+8;drawText(s.t,s.lx+6,s.ly+4,0x3a2414,true);rect(x-2,y+1,5,2,0x2b1a10,255,true);rect(x-1,y+3,3,2,0x2b1a10,255,true);rect(x-1,y+1,3,1,0xf1dfb4,255,true);}}
static void elfTick(float dt){static float t=0;t-=dt;if(t>0)return;t=1;if(elfDay!=today()){elfDay=today();if(!gifts.empty()){gifts.clear();giftV++;full=true;}}
  int want=(elfSeason&&elfOn&&!RG)?(std::min)(6,3+(int)houses.size()/3):0,have=0;for(auto&q:npc)if(q.own==6)have++;
  if(!want&&!gifts.empty()){gifts.clear();giftV++;}if(want&&sleighX<0)elfBase();if(!want)sleighX=-1;
  if(have>want){for(size_t i=npc.size();i-->0&&have>want;)if(npc[i].own==6){mark((int)npc[i].x-20,(int)npc[i].y-40,40,44);npc.erase(npc.begin()+i);have--;}full=true;}
  {bool sw=want>0,hs=false;for(auto&q:npc)if(q.own==7)hs=true;if(sw&&!hs){Npc q;q.kind=0;q.own=7;q.v=0;q.x=(float)((sleighX<0?W/2:sleighX)+40);q.y=HH-3.f;q.spd=26;q.dir=2;q.act=A_IDLE;q.t=2;npc.push_back(q);}if(!sw&&hs){for(size_t i=npc.size();i-->0;)if(npc[i].own==7)npc.erase(npc.begin()+i);full=true;}}
  while(have<want){Npc q;q.kind=0;q.own=6;q.v=have;q.x=(float)((sleighX<0?W/2:sleighX)-24+have*9);q.y=HH-3.f;q.spd=34;q.dir=2;q.act=A_IDLE;q.t=.3f+have*.7f;npc.push_back(q);have++;if(have==1)full=true;}}
static void xSim(float dt){travTick(dt);elfTick(dt);flyTick(dt);if(nyBoom){static float bt=0;bt-=dt;if(bt<0){bt=.35f+rf()*.4f;int L=edL,Wd=edW>0?edW:W;part(15,(float)(L+40+rnd()%(std::max)(1,Wd-80)),(float)(HH-20),rf()*14-7,-160-rf()*40,.9f+rf()*.35f,0xffe8b0);}}if(fireN&&elfSeason&&elfOn&&sleighX>=0){static float ft=0;ft-=dt;if(ft<0){ft=2.5f+rf()*3;part(15,(float)(sleighX+ri(-20,20)),(float)(HH-20),rf()*10-5,-150-rf()*30,.9f+rf()*.3f,0xffe8b0);}}xInter(dt);{static size_t hc=0;static int cx=-2;if(hc!=houses.size()||cx!=catX){hc=houses.size();cx=catX;perchSetup();}}
  if(flashT>0){flashT-=dt;if(flashT<=0)full=true;}
  skyTickW();cloudSim(dt);if(wmBoost>0)wmBoost-=dt;wmA+=dt*(wmBoost>0?3.f:1.f)*(stormA>.5f?1.4f:rain>.1f?.8f:.45f);if(wmA>6.2831853f)wmA-=6.2831853f;
  if(stormA>.5f&&flashT<=0&&rnd()%(int)(9/(std::max)(dt,.005f)+1)==0){flashT=.22f;full=true;bolt.clear();int x=ri(40,(std::max)(60,W-40)),y=HH-250;while(y<HH-120){bolt.push_back({x,y});y++;if(rnd()%3==0)x+=ri(-1,1);if(rnd()%26==0)for(int q=0,xx=x,yy=y;q<18;q++){bolt.push_back({xx,yy});xx+=1;yy+=1;}}}
  {float d=fogTo-fogA,m=dt*.05f;float o=fogA;fogA+=d>m?m:d<-m?-m:d;if((int)(o*40)!=(int)(fogA*40))full=true;}
  if(night&&meteorN&&rnd()%(int)(4/(std::max)(dt,.005f)+1)==0)part(13,(float)ri(20,(std::max)(40,W-160)),(float)(HH-ri(200,250)),190+rf()*40,60,.7f,0xfff6d8);
  if(fireN&&night){static float tf=0;tf-=dt;if(tf<0){tf=.7f+rf()*1.6f;part(15,(float)ri(60,(std::max)(80,W-60)),(float)(HH-20),rf()*10-5,-150-rf()*30,.9f+rf()*.3f,0xffe8b0);}}
  for(size_t i=0,n=parts.size();i<n;i++){auto&p=parts[i];if(p.type==16){p.vy+=36*dt;p.vx*=1-.8f*dt;}if(p.type==15&&p.lk==0&&p.t+dt>=p.life){p.lk=1;sparkSpawn(p.x,p.y);}}
  if(hillOn&&!night&&rain<.1f&&!RG){static float tb=8;tb-=dt;if(tb<0){tb=50+rf()*60;static const u32 C[4]={0xd8504a,0xe8b53a,0x4a8ad0,0x9a6ac0};part(14,-20,(float)(HH-ri(236,206)),5+rf()*4,0,(W+60)/6.f,C[rnd()%4]);}}
  for(auto&a:agents)if(a.ring>0)a.ring-=dt;
  if(sayLeft>0)sayLeft-=dt;if(paperLeft>0){paperLeft-=dt;if(paperLeft<=0)full=true;}if(petFollowT>0)petFollowT-=dt;
  if(petAir&&!petDrag){Npc*p=petNpc();if(!p)petAir=false;else{petVy+=620*dt;p->y+=petVy*dt;if(p->y>=HH-.5f){p->y=HH-.5f;if(petVy>140){petVy=-petVy*.38f;for(int k=0;k<3;k++)part(5,p->x+ri(-6,6),p->y-2,rf()*30-15,-20-rf()*20,.5f,0xc8a070);}else{petAir=false;petVy=0;p->act=A_IDLE;p->t=.6f;part(7,p->x,p->y-20,0,-8,1.6f,0xff6f8e);}}}}}
static void xMark(){if(fly.on||fly.lx!=-9999){int X=(int)fly.x,Y=(int)fly.y;if(fly.lx!=-9999)mark(fly.lx-96,fly.ly-20,124,34);if(fly.on){mark(X-96,Y-20,124,34);fly.lx=X;fly.ly=Y;}else fly.lx=-9999;}
  for(auto&g:dropGone)mark(g.first-10,g.second-22,20,26);dropGone.clear();
  for(auto&d:drops){int X=(int)d.x,Y=(int)d.y;if(X!=d.lx||Y!=d.ly){if(d.lx!=-9999)mark(d.lx-10,d.ly-22,20,26);mark(X-10,Y-22,20,26);d.lx=X;d.ly=Y;}}
  {static bool cs=false;bool c=elfSeason&&elfOn;if(c!=cs){cs=c;full=true;}}
  if(nyLx!=-9999||nyT.w){int X=nyX(),Y=HH-252;if(X!=nyLx||nyV!=nyLv){if(nyLx!=-9999)mark(nyLx-8,Y-6,nyLw+16,nyT.h+14);mark(X-8,Y-6,nyT.w+16,nyT.h+14);nyLx=nyT.w?X:-9999;nyLw=nyT.w;nyLv=nyV;}}{static int gv=-1;if(gv!=giftV){gv=giftV;for(auto&g:gifts)mark(g.x-8,g.y-12,16,14);}}{static int lv=-1,lw=-1;if(edL!=lv||edW!=lw){lv=edL;lw=edW;full=true;}}xInterMark();if(catX>=0&&catSt==0)mark(catX-14,catY-24,30,28);for(auto&n:npc)if(n.own==5)mark((int)n.x-4,(int)n.y-36,50,40);for(auto&n:npc)if(n.own>=3&&n.act!=A_HOME)mark((int)n.x-16,(int)n.y-66,40,32),mark((int)n.x-10,(int)n.y-30,36,32);if(sayLeft>0||sayT.w){for(auto&n:npc)if(n.own==1)mark((int)n.x-sayT.w/2-10,(int)n.y-90,sayT.w+20,44);if(sayLeft<=0)sayT=Txt();}
  if(paperLeft>0)mark(paperX-6,HH-176,(std::max)(paperH.w,paperB.w)+40,(paperH.h+paperB.h)+40);for(auto&p:parts)if(p.type==14)mark((int)p.x-14,(int)p.y-4,30,30);if(ghostX>=0&&placing>=0){static int lg=-1;if(lg>=0)mark(lg-50,HH-120,100,120);mark(ghostX-50,HH-120,100,120);lg=ghostX;}
  if(flashT>0)mark(0,HH-256,W,256);
  for(auto&c:clouds){int x=(int)c.x;if(x!=c.lx){if(c.lx!=-9999)mark(c.lx-1,c.y-14,c.w+4,28);mark(x-1,c.y-14,c.w+4,28);c.lx=x;}}
  if(wmX>=0&&hillOn){static int la=-1;int q=(int)(wmA*8);if(q!=la){la=q;mark(wmX-34,wmY-34,68,68);}}}
static void bubble(int x,int y,u32 c,int k){rect(x-1,y-1,13,13,0x2a1a10,255,true);rect(x,y,11,11,0xfff8e6,255,true);rect(x+2,y+11,3,2,0x2a1a10,255,true);rect(x+3,y+11,1,1,0xfff8e6,255,true);
  if(k==2){rect(x+5,y+2,2,5,c,255,true);rect(x+5,y+8,2,2,c,255,true);}else{static const int Y[6]={6,7,8,7,6,5};for(int i=0;i<6;i++){rect(x+2+i,y+Y[i]-1,1,2,0x3f9a46,255,true);}}}
static void bell(int x,int y,float t){int s=(int)(sinf(t*14)*2);rect(x+s+2,y,3,1,0x6a4a14,255,true);rect(x+s+1,y+1,5,4,0xf2c040,255,true);rect(x+s,y+5,7,2,0xd89a20,255,true);rect(x+s+3,y+7,1,1,0x6a4a14,255,true);}
static void inkText(const Txt&t,int x,int y,u32 c){for(int j=0;j<t.h;j++){int Y=y+j;if(Y<clip.t||Y>=clip.b)continue;for(int i=0;i<t.w;i++)if(t.m[j*t.w+i]){int X=x+i;if(X>=clip.l&&X<clip.r){fb[Y*W+X]=0xff000000|c;em[Y*W+X]=1;}}}}
static void xDraw(const Rc&r){if(nyT.w){int x=nyX(),y=HH-252;if(x+nyT.w+8>r.l&&x-8<r.r&&y+nyT.h+8>r.t&&y-6<r.b)drawText(nyT,x,y,0x3a2414,true);}fogDraw(r);flashDraw(r);buntDraw(r);
  for(auto&p:parts){if(p.type==14){int x=(int)p.x,y=(int)p.y;if(x+16>r.l&&x-16<r.r&&y+24>r.t&&y-2<r.b)balloonDraw(x,y,p.c);}
    else if(p.type==15){int x=(int)p.x,y=(int)p.y;rect(x,y,1,3,0xffe8b0,255,true);rect(x,y+3,1,3,0xff9a3c,160,true);}
    else if(p.type==16){float q=p.t/p.life;int x=(int)p.x,y=(int)p.y;rect(x,y,1,1,p.c,(int)(255*(1-q*q)),true);if(q<.4f)rect(x-1,y,3,1,p.c,(int)(90*(1-q)),true);}}
  if(placing>=0&&ghostX>=0){const DI&d=DIS[placing];blit(fb,d.spr,ghostX,HH-d.dy,1,true);int y=HH-d.dy-SPR[d.spr].ay-8;for(int k=0;k<4;k++)rect(ghostX-k,y-k,2*k+1,1,0xffd25a,255,true);}
  xInterDraw(r);
  if(catSt==0&&catX>=0&&!night&&catX+12>r.l&&catX-12<r.r&&catY-16<r.b&&catY>r.t){blit(fb,S_cat0_sleep,catX,catY+1,1,false);if(((int)(simT/3))%5==0){int zx=catX+8,zy=catY-14-(int)fmodf(simT*4,6.f);rect(zx,zy,3,1,0xfff8e6,200,true);rect(zx+1,zy+1,1,1,0xfff8e6,200,true);rect(zx,zy+2,3,1,0xfff8e6,200,true);}}
  for(auto&n:npc)if(n.own==5&&n.act==A_WALK){static const int C[3]={S_cartg,S_cartt,S_cartr};blit(fb,C[travCart%3],(int)n.x+20,(int)n.y+1,1,false);}
  for(auto&n:npc){if(n.own<3||n.own>4||n.act==A_HOME)continue;Ag*a=agOf(n.aid);if(!a)continue;int x=(int)n.x,y=(int)n.y;if(x+20<r.l||x-20>r.r)continue;u32 c=agCol(a->tool);
    int ty=y-(n.act==A_SIT?40:47)+((int)(simT*2+n.aid)%2);if(a->side){rect(x-2,ty,5,5,0x2a1a10,255,true);rect(x-1,ty+1,3,3,c,255,true);}else{rect(x-3,ty-1,7,7,0x2a1a10,255,true);rect(x-2,ty,5,5,c,255,true);rect(x-1,ty+1,3,1,0xffffff,255,true);rect(x-1,ty+3,3,1,0xffffff,255,true);rect(x-1,ty+2,1,1,0xffffff,255,true);rect(x,ty+6,1,2,0x2a1a10,255,true);}
    if(a->st==1&&a->job==2&&n.act==A_HAMMER&&n.dir==3){blit(fb,S_anvil,x+13,y+1,1,false);}
    if(a->st==1&&a->job==1&&n.act==A_IDLE&&n.dir==2){int bx=x-6,by=y-24;rect(bx-1,by-1,14,9,0x3a2414,255,true);rect(bx,by,6,7,0xf6ecd2,255,true);rect(bx+7,by,5,7,0xece0c0,255,true);rect(bx+6,by,1,8,0x8a5a2c,255,true);for(int k=0;k<3;k++){rect(bx+1,by+2+k*2,4,1,0xb8a888,255,true);rect(bx+8,by+2+k*2,3,1,0xb8a888,255,true);}
      int ph=(int)(simT*1.3f+n.aid)%3;if(ph==0)rect(bx+6+(int)(fmodf(simT*1.3f,1.f)*6)-3,by-2,1,4,0xfff8e6,255,true);
      int iy=y-60+(int)(sinf(simT*2+n.aid)*1.5f);rect(x-5,iy,11,9,0x2a1a10,255,true);rect(x-4,iy+1,9,7,0xfff8e6,255,true);rect(x-3,iy+2,3,5,0x4a8ad0,255,true);rect(x+1,iy+2,3,5,0x4a8ad0,255,true);rect(x,iy+2,1,5,0x2a1a10,255,true);}
    if(!a->side&&a->st>=2)bubble(x+5,y-58,a->st==2?0xe0742c:0x3f9a46,a->st);if(a->ring>0)bell(x-13,y-56,a->ring);}
  for(auto&n:npc)if(n.own==1&&sayLeft>0&&sayT.w&&n.act!=A_HOME){int x=(int)n.x-sayT.w/2,y=(int)n.y-58-sayT.h;drawText(sayT,x,y,0x3a2414,true);rect((int)n.x-2,y+sayT.h+5,5,2,0x2b1a10,255,true);rect((int)n.x-1,y+sayT.h+7,3,2,0x2b1a10,255,true);rect((int)n.x-1,y+sayT.h+5,3,1,0xf1dfb4,255,true);}
  if(paperLeft>0&&paperH.w){int w=(std::max)(paperH.w,paperB.w)+28,h=paperH.h+paperB.h+26,x=paperX,y=HH-150-h/2+(int)(paperLeft>24.5f?(paperLeft-24.5f)*120:0);rect(x+3,y+3,w,h,0x1a100a,90,true);rect(x-1,y-1,w+2,h+2,0x3a2a1c,255,true);rect(x,y,w,h,0xf3ead2,255,true);
    for(int k=0;k<w;k+=3)rect(x+k,y+h-2,2,1,0xd9cba8,255,true);inkText(paperH,x+(w-paperH.w)/2,y+6,0x2a1a10);rect(x+8,y+paperH.h+9,w-16,1,0x2a1a10,255,true);rect(x+8,y+paperH.h+11,w-16,1,0x2a1a10,255,true);inkText(paperB,x+14,y+paperH.h+16,0x3a2a1c);}}
// gokte: ay (koyun arkasinda kalir)
static void millDraw(const Rc&r){if(wmX<0||!hillOn||RG)return;if(wmX+34<r.l||wmX-34>r.r||wmY+34<r.t||wmY-34>r.b)return;u32 c=0x6a5440,s=0xe8dcc4;
  float a0=floorf(wmA*8)/8;for(int k=0;k<4;k++){float a=a0+k*1.5707963f,ca=cosf(a),sa=sinf(a);for(int d=2;d<30;d++){int x=wmX+(int)lroundf(ca*d),y=wmY+(int)lroundf(sa*d);rect(x,y,1,1,c,255);if(d>8){int px=x+(int)lroundf(-sa*2),py=y+(int)lroundf(ca*2);rect(px,py,1,1,(d&1)?s:c,220);int qx=x+(int)lroundf(-sa*3),qy=y+(int)lroundf(ca*3);rect(qx,qy,1,1,c,200);}}}
  rect(wmX-1,wmY-1,3,3,0x3a2a1c,255);}
static void castleFlag(const Rc&r){if(castT<=0||cbX<0||cbX+16<r.l||cbX>r.r)return;int y0=cbY-72;for(int k=0;k<9;k++){int w=9-k/2,dy=(int)(sinf(simT*12+k*.8f)*1.5f);rect(cbX+1+k,y0+dy+k/3,1,(std::max)(1,6-k/2),0xd84a3a,255,true);}(void)0;}
// pencere kenarinda arka plan (gok, tepeler, kale, uzak orman) yumusakca saydamlasir; evler ve agaclar net kalir
static void edgeFade(const Rc&r){const int F=96;int L=edL,R=edW>0?edL+edW:W;if(r.l>=L+F&&r.r<=R-F)return;int yb=HH-12;
  for(int x=(std::max)(r.l,L);x<(std::min)(r.r,R);x++){int d=(std::min)(x-L,R-1-x);if(d>=F)continue;float q=(d+.5f)/F;q=q*q*(3-2*q);
    for(int y=r.t;y<(std::min)(r.b,yb);y++){float v=y<HH-40?q:q+(1-q)*(y-(HH-40))/28.f;int k=(int)(v*256);u32 c=fb[y*W+x];fb[y*W+x]=((((c>>24)&255)*k>>8)<<24)|((((c>>16)&255)*k>>8)<<16)|((((c>>8)&255)*k>>8)<<8)|((c&255)*k>>8);}}}
static void xSky(const Rc&r){moonDraw(r);millDraw(r);castleFlag(r);skyPaint(r);edgeFade(r);flyDraw(r);}
