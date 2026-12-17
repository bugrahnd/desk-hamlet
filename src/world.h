// Koyun kendisi: serit duzeni, insaat sirasi, koyluler, cizim. Birim = ekran pikseli.
#pragma once
#include <windows.h>
#include <vector>
#include <string>
#include <algorithm>
#include <math.h>
#include "atlas.h"
typedef unsigned char u8; typedef unsigned int u32;
extern u32* ATL;
static u32 rs=2463534242u; static u32 rnd(){rs^=rs<<13;rs^=rs>>17;rs^=rs<<5;return rs;}
static int ri(int a,int b){return a+(int)(rnd()%(u32)(b-a+1));} static float rf(){return (rnd()&0xffff)/65535.f;}


// --- ilerleme -------------------------------------------------------------
enum {P_CORAL,P_OLIVE,P_TAN,P_BLUE,P_GREEN,P_LILAC,P_TOWER,P_GOLD,P_X1,P_X2,P_X3,P_X4,P_X5,PLOT_N};
static const int PX[PLOT_N]={112,342,522,768,988,1168,1268,1370,1540,1722,1902,2086,2262}; // arsa merkezleri, soldan saga
enum {F_GROUND=1}; static const int CLK=106; // saat kadraninin yerden yuksekligi
struct Stage{const wchar_t*tr,*en;int plot,spr,x;int flag;}; // plot<0: x = santiye yeri
static const Stage ST[]={
 {L"Çadır ve kamp ateşi",L"Tent and campfire",P_CORAL,S_tentbig,0},
 {L"Odunluk",L"Woodshed",-1,S_shed,436},
 {L"Küçük kulübe",L"Little cottage",P_OLIVE,S_c_small,0},
 {L"Kuyu",L"Well",-1,S_well,405},
 {L"Çiftlik evi",L"Farmhouse",P_CORAL,S_c_brown,0},
 {L"Toprak yol",L"Dirt road",-1,-1,300,F_GROUND},
 {L"Kuleli ev",L"Gabled house",P_TAN,S_c_tower,0},
 {L"Pazar tezgâhı",L"Market table",-1,S_veg,616},
 {L"Uzun ev",L"Longhouse",P_BLUE,S_c_long,0},
 {L"Taş kaldırım",L"Stone pavement",-1,-1,480,F_GROUND},
 {L"Meydan çeşmesi",L"Town fountain",-1,S_mfount,232},
 {L"Banklar",L"Benches",-1,S_bench,290},
 {L"Büyük çiftlik",L"Big farmstead",P_GREEN,S_c_big,0},
 {L"Köy meydanı",L"Village square",-1,-1,232,F_GROUND},
 {L"Sokak lambaları",L"Street lamps",-1,S_lamp,180},
 {L"Mercan konak",L"Coral house",P_CORAL,S_b_coral,0},
 {L"Çiçek tarhları",L"Flower beds",-1,S_bedred,470},
 {L"Büyük havuz",L"Grand pool",-1,S_pool,232},
 {L"Leylak ev",L"Lilac house",P_LILAC,S_b_lilac,0},
 {L"Zeytin köşk",L"Olive villa",P_OLIVE,S_b_olive,0},
 {L"Gazete büfesi",L"Newspaper kiosk",-1,S_kiosk,878},
 {L"Manav",L"Greengrocer",-1,S_flowst,660},
 {L"Kehribar konak",L"Amber house",P_TAN,S_b_tan,0},
 {L"Altın ev",L"Golden house",P_GOLD,S_b_gold,0},
 {L"Çardak",L"Gazebo",-1,S_gazebo,436},
 {L"Kırmızı şemsiye",L"Red umbrella cart",-1,S_redcart,1084},
 {L"Mavi konak",L"Blue manor",P_BLUE,S_b_blue,0},
 {L"Süs ağaçları",L"Topiary",-1,S_topi,590},
 {L"Yeşil malikâne",L"Green mansion",P_GREEN,S_b_green,0},
 {L"Saat kulesi",L"Clock tower",P_TOWER,S_tower,0},
 // bolgeler: ciftlik, liman, kale, eski sehir (12'ser asama)
 {L"Çit ve otlak",L"Fence",-1,-1,280,F_GROUND},
 {L"Tarla",L"Crop field",-1,S_f_cr0_2,280},
 {L"Ahır",L"Barn",-1,S_f_barn,90},
 {L"Kümes",L"Chicken coop",-1,S_f_coop,178},
 {L"İnekler",L"Cows",-1,S_cow_0_0_0,427},
 {L"Sebze bahçesi",L"Vegetables",-1,S_f_cr2_2,549},
 {L"Koyunlar",L"Sheep",-1,S_sheep_0_0_0,666},
 {L"Samanlık",L"Hay barn",-1,S_f_hayb,766},
 {L"Yel değirmeni",L"Windmill",-1,S_f_mill,850},
 {L"Atlar",L"Horses",-1,S_horse_0_0_0,980},
 {L"Meyve bahçesi",L"Orchard",-1,S_f_orch,1124},
 {L"Çiftlik konağı",L"Big farmhouse",-1,S_c_big,1272},
 {L"İskele",L"Boardwalk",-1,-1,640,F_GROUND},
 {L"Kayık",L"Rowing boat",-1,S_h_row,790},
 {L"Balıkçı evi",L"Fisher's house",-1,S_h_hut,106},
 {L"Balık tezgâhı",L"Fish stall",-1,S_h_stall,196},
 {L"Deniz feneri",L"Lighthouse",-1,S_h_light,724},
 {L"Vinç",L"Crane",-1,S_h_crane,660},
 {L"Yelkenli",L"Sailing boat",-1,S_h_sail,884},
 {L"Liman hanı",L"Harbour inn",-1,S_h_inn,330},
 {L"Çapa anıtı",L"Anchor",-1,S_h_anchor,434},
 {L"Tüccar gemisi",L"Merchant ship",-1,S_h_merc,1080},
 {L"Ambar",L"Warehouse",-1,S_h_ware,540},
 {L"Kalyon",L"Galleon",-1,S_h_gall,1362},
 {L"Muhafız çadırı",L"Guard tent",-1,S_k_tent,66},
 {L"Batı kulesi",L"West tower",-1,S_k_tower,162},
 {L"Batı suru",L"West wall",-1,S_k_wall,268},
 {L"Kale kapısı",L"Gatehouse",-1,S_k_gate,404},
 {L"Doğu suru",L"East wall",-1,S_k_wall,540},
 {L"Doğu kulesi",L"East tower",-1,S_k_tower,648},
 {L"Sancaklar",L"Banners",-1,S_k_ban_r,404},
 {L"Demirci",L"Blacksmith",-1,S_k_smith,756},
 {L"Talim alanı",L"Training yard",-1,S_k_targ,860},
 {L"Büyük salon",L"Great hall",-1,S_k_hall,274},
 {L"Kral bahçesi",L"Royal garden",-1,S_topi,1016},
 {L"Ana kule",L"The keep",-1,S_k_keep,532},
 {L"Taş cadde",L"Cobbled street",-1,-1,240,F_GROUND},
 {L"Tuğla ev",L"Brick house",-1,S_o_brick,92},
 {L"Sokak tezgâhı",L"Street stall",-1,S_o_st_o,176},
 {L"Taş konak",L"Stone house",-1,S_o_stone,270},
 {L"Fırın",L"Bakery",-1,S_o_bake,380},
 {L"Cadde saati",L"Street clock",-1,S_clock,458},
 {L"Pazar çadırı",L"Market tent",-1,S_o_st_g,536},
 {L"Kumaşçı",L"Draper's shop",-1,S_o_cloth,836},
 {L"Büyük pazar",L"Grand market",-1,S_o_tent_o,650},
 {L"Kütüphane",L"Library",-1,S_o_libr,1140},
 {L"Çan kulesi",L"Bell tower",-1,S_o_bell,1272},
 {L"Belediye",L"Town hall",-1,S_o_hall,1370},
};
static bool TR=true; static const wchar_t* T_(const wchar_t*t,const wchar_t*e){return TR?t:e;}
static const wchar_t* stName(int i){return T_(ST[i].tr,ST[i].en);}
const int STAGE_N=sizeof(ST)/sizeof(ST[0]);
const int VN=30,RN=12; // koyun ve her bolgenin asama sayisi
static int regStart(int r){return r?VN+(r-1)*RN:0;} static int regOf(int i){return i<VN?0:(std::min)(4,1+(i-VN)/RN);}
static int stageCost(int i){return i<VN?120+(i+1)*25:700+100*regOf(i);} const int DCOST=1000; // bolgelerden sonra her 1.000 emek bir susleme
// --- insaatlar: her repo kendi arsasinda kendi emegiyle buyur ---
// arsa -> cadir -> kulube -> ev -> konak, sonra her 1.000 emekte bir susleme. Ortak yerler ve bolgeler toplam emekle buyur
const int HL=4; static const int HC[HL]={40,200,600,1500}; // o basamagin bitmesi icin toplam emek
static const int HS[PLOT_N][HL]={{S_tentbig,S_c_small,S_c_brown,S_b_coral},{S_tentbig,S_c_small,S_c_tower,S_b_olive},{S_tentbig,S_c_small,S_c_tower,S_b_tan},{S_tentbig,S_c_small,S_c_long,S_b_blue},{S_tentbig,S_c_small,S_c_big,S_b_green},{S_tentbig,S_c_small,S_c_brown,S_b_lilac},{0,0,0,0},{S_tentbig,S_c_small,S_c_brown,S_b_gold},
  {S_tentbig,S_c_small,S_c_long,S_b_olive},{S_tentbig,S_c_small,S_c_brown,S_b_coral},{S_tentbig,S_c_small,S_c_tower,S_b_blue},{S_tentbig,S_c_small,S_c_big,S_b_tan},{S_tentbig,S_c_small,S_c_brown,S_b_green}};
struct Lot{int repo=-1,e=0;bool on=false;long long w=0;}; static Lot lots[PLOT_N]; // on: son gunlerde calisildi, iskele kurulu; w: son calisma
static int hbOld=1; // 2.x'te koye yapilmis evler: sahibi yoksa da yerinde durur
static int lvOf(int e){int l=0;while(l<HL&&e>=HC[l])l++;return l<HL?l:HL+(e-HC[HL-1])/1000;}
static int lvNext(int e){int l=lvOf(e);return l<HL?HC[l]:HC[HL-1]+(l-HL+1)*1000;}
static float lvP(int e){int l=lvOf(e),a=l?l<=HL?HC[l-1]:HC[HL-1]+(l-HL)*1000:0;return (e-a)/(float)(lvNext(e)-a);}
static bool skipS(int i){return i<VN&&ST[i].plot>=0&&ST[i].plot!=P_TOWER;} // evler artik ortak sirada degil
static int stageOf(int spr){for(int i=0;i<VN;i++)if(ST[i].spr==spr)return i;return 0;}
static int oldSt(int p){int r=-1;for(int s=0;s<hbOld&&s<VN;s++)if(ST[s].plot==p)r=s;return r;}
static int lvSpr(int spr){return spr==S_tentbig?1:spr==S_c_small?2:spr==S_c_brown||spr==S_c_tower||spr==S_c_long||spr==S_c_big?3:4;}
static int RG=0,seaL=0; // goruntulenen bolge; denizin basladigi yer (0 deniz yok)
struct State{int built=1;int pts=0;int total=0;int dc[5]={0,0,0,0,0};} G; // pts: siradaki asama icin biriken
static bool done(int s){return s<G.built;} static bool opened(int r){return G.built>=regStart(r);} static int nextCost(){return G.built<STAGE_N?stageCost(G.built):DCOST;} static int decoN(){int n=0;for(int d:G.dc)n+=d;return n;}
static void norm(){while(skipS(G.built))G.built++;}
static bool doneS(int spr){for(int i=0;i<STAGE_N;i++)if(ST[i].spr==spr)return done(i);return false;}
static float progress(){return (std::min)(1.f,G.pts/(float)nextCost());}

// --- mevsim ve kisisellestirme ----------------------------------------------
static bool hillOn=true; static bool skyOn=true; static int moonX=0; static float moonP=-1; static float fogA=0,fogTo=0,flashT=0,stormA=0; static int wxReal=-1; // wxReal: -1 kapali 0 acik 1 yagmur 2 firtina 3 sis 4 kar 5 bulutlu
static void hills(std::vector<u32>&); static void userDeco();
static void roofCat(); static int edL=0,edW=0; static bool elfSeason=false,elfOn=true,nyBoom=false; static int today(); static void elfDraw(const struct Npc&,int,int); static float cloudRain[16]={0}; static int itN=0,petFed=0,logDay=0,logN=0,vendDay=0; static bool vendDisc=false;
static int season=2,month=7; static bool xmas=false; // 0 kis 1 ilkbahar 2 yaz 3 sonbahar
static void setSeason(int m,int force){month=m;season=force>0?force-1:(m%12)/3;xmas=season==0&&(m==12||m==1||force==1);}
struct Look{int body=0,hair=0,hairC=2,shirt=3,pants=6,skin=0,pet=0;} look; // pet: 0-1 kedi 2-3 kopek 4 yok
struct Txt{std::vector<u8> m;int w=0,h=0;}; static Txt nameT; // koyun tabelasi
static std::vector<Txt> signT; static bool signsOn=true; // evlerin onundeki proje adlari (arsa sirasiyla)
static int litPct=60; // isigi yanan pencere orani
static u32 hsh(int x,int y);
static inline bool isTree(int id){return (id>=S_t_round&&id<=S_p_d)||id==S_f_orch;} static inline bool isBroad(int id){return isTree(id)&&(id<S_p_a||id==S_f_orch);}
static inline bool isWarmTree(int id){return id==S_t_round_o||id==S_t_bush_o||id==S_t_oval_o;}

// --- cizim (fb: onceden carpilmis ARGB, bos yerler saydam) -----------------
static int W=330,HH=270,EXT=330; static std::vector<u32> bg,fb,gnd; static int gndY=0; /* gnd bu satirdan baslar, ustu bos */ static std::vector<u8> em,bgEm,lm; static int LW,LH;
static bool night=false; static float amb[3]={1,1,1};
struct Rc{int l,t,r,b;}; static Rc clip;
// gunes: sunX -1 (sol/sabah) .. 1 (sag/aksam), sunP golge gucu; env: arkadaki ekranin ortalama rengi
static float sunX=-.4f,sunP=1; static float env[3]={.5f,.5f,.5f};
struct Fx{bool on=false;bool back=false;int base=0;int id=-1;int s1=0,s2=0;u32 v=0;int lv=0;}; static float sunW=0; static Fx fx;
static inline u32 mul(u32 c,int m){int R=((c>>16)&255)*m>>8,G_=((c>>8)&255)*m>>8,B=(c&255)*m>>8;return 0xff000000|(u32)(R>255?255:R)<<16|(u32)(G_>255?255:G_)<<8|(u32)(B>255?255:B);}
// kenar isigi (gunese bakan kenar parlak, ters kenar koyu), dipte ortam golgesi, arka plandakiler soguk ve soluk
static inline u32 shade(u32 c,const Spr&s,const u32*p,int i,int j){
  auto op=[&](int x,int y){return x>=0&&y>=0&&x<s.w&&y<s.h&&(p[(y-j)*ATLAS_W+(x-i)]>>24)>=250;};
  int d=sunX<0?-1:1,m=256; bool up=!op(i,j-1),lit=!op(i+d,j),dark=!op(i-d,j);
  if(up)m+=(int)(70*sunP)+18; else if(!op(i,j-2))m+=(int)(26*sunP); if(lit)m+=(int)(62*sunP); else if(!op(i+2*d,j))m+=(int)(24*sunP); if(dark&&!up)m-=70;
  m+=(int)((float)(i*2-s.w)/s.w*d*20*sunP); // yuzeyde hafif yatay gecis
  int h=s.h-j; if(s.h>40&&h<12)m=m*(196+h*5)>>8; c=mul(c,m); if(fx.lv){int L=(((c>>16)&255)+((c>>8)&255)*2+(c&255))/4;c=0xff000000|(u32)(std::min)(255,fx.lv>1?L*170/100+24:L*135/100)<<16|(u32)(std::min)(255,fx.lv>1?L*130/100+4:L*88/100)<<8|(u32)(fx.lv>1?L*48/100:L*46/100);} // bronz, altin
  if(sunW>0&&s.h>24){int k=(int)(sunW*(up||lit?120:j*5<s.h*2?52:16));c=0xff000000|((((c>>16)&255)*(256-k)+255*k)>>8)<<16|((((c>>8)&255)*(256-k)+150*k)>>8)<<8|(((c&255)*(256-k)+70*k)>>8);}
  if(fx.id>=0){
    int R0=(c>>16)&255,G0=(c>>8)&255,B0=c&255;bool broad=isBroad(fx.id),leaf=G0>B0+4&&G0*10>R0*9;
    if(season==3&&broad&&!isWarmTree(fx.id)&&leaf&&fx.v%7){ // sonbahar: her agac kendi renginde
      static const u32 RP[4][3]={{0x5a1a16,0xb8382a,0xf07a48},{0x6a2c10,0xd2661e,0xffb050},{0x6e4a12,0xd6a024,0xffe078},{0x5c2414,0xa84a24,0xe08a4a}};const u32*q=RP[fx.v%4];int L=(std::min)(255,(R0+G0*2)/3*8/5),k=L<128?L*2:(L-128)*2;u32 a=q[L<128?0:1],b=q[L<128?1:2],o=0xff;for(int sh=16;sh>=0;sh-=8)o=o<<8|((((a>>sh)&255)*(256-k)+((b>>sh)&255)*k)>>8);c=o;}
    else if(season==1&&broad&&leaf){int R1=R0*118/100+14,G1=G0*116/100+16,B1=B0*92/100;c=0xff000000|(u32)(std::min)(255,R1)<<16|(u32)(std::min)(255,G1)<<8|(u32)B1; // taze yesil, kimi agac cicekte
      if(fx.v%3==0){u32 n=hsh(i/2+fx.v,j/2);if(n%9==0)c=n%2?0xfffdeef2:0xfff9c6d6;}}
    else if(season==2&&broad&&leaf){c=0xff000000|(u32)(R0*96/100)<<16|(u32)(std::min)(255,G0*108/100)<<8|(u32)(B0*88/100);if(fx.v%2==1&&hsh(i/4+fx.v,j/4)%9==0&&i%4<2&&j%4<2)c=i%4==0&&j%4==0?0xffff9a7a:0xffd23a2c;} // yaz: olgun elmalar
    if((season==1||season==3)&&!isTree(fx.id)&&s.h>90&&fx.id!=S_tower&&(!op(i,j-1)||!op(i,j-2))&&hsh(i/2+fx.id*3,7)%4==0)c=season==3?(hsh(i/2,fx.id)%2?0xffd8641f:0xffe2a032):0xfff8bfd2; // catiya dusen yaprak
    if(season==1&&isWarmTree(fx.id)){int L=(((c>>16)&255)*2+((c>>8)&255))/3;L=L*7/8+(fx.back?104:66);if(L>255)L=255;c=0xff000000|(u32)L<<16|(u32)(L*66/100)<<8|(u32)(L*76/100);} // kiraz cicegi
    if(season==0&&fx.id!=S_snowman){ // kar: silüetin ustunden asagi birikir, catida yer yer iner, agac dallarina serpilir
      int mx=fx.id==S_lamp?1:s.h>90&&!isTree(fx.id)?20:s.h>30?6:3,base=mx==20?6:mx/2,k=1; while(k<=mx&&op(i,j-k))k++;
      u32 n=hsh(i/3+fx.id*7,5)%3; int dep=mx<=1?1:base+(int)floorf((mx==20?1.7f:.8f)*sinf(i*.42f+fx.id)+(mx==20?1.1f:.5f)*sinf(i*1.07f+fx.id*2)+.5f);bool ln=mx==20&&k>dep+1&&(j%5)==0&&sinf(i*.31f+j*1.9f+fx.id)+sinf(i*.13f+j)>.2f+k*.06f;bool sn=k<=mx&&(k<=dep||ln);(void)n;if(sn){{bool low=k>=dep;c=low?0xffc2d3ea:k==1?0xffffffff:0xffe9f1fb;}}
      else if(isTree(fx.id)){int L=(((c>>16)&255)+((c>>8)&255)*2)/3,q=(L-58)*5;if(hsh(i/3,j/2+fx.id)%5<2)q+=90;q=q<0?0:q>190?190:q;c=0xff000000|((((c>>16)&255)*(256-q)+228*q)>>8)<<16|((((c>>8)&255)*(256-q)+238*q)>>8)<<8|(((c&255)*(256-q)+250*q)>>8);}
    }}
  if(fx.id==S_pool){int B=c&255,R0=(c>>16)&255;if(B>R0+28){float ex=(i-s.w*.5f)/(s.w*.43f),ey=(j-s.h*.5f)/(s.h*.40f),q=ex*ex+ey*ey+.10f*sinf(i*.5f+j*.9f);
      if(season==0&&q>.62f){int k=q>.8f?190:130;c=0xff000000|((R0*(256-k)+214*k)>>8)<<16|((((c>>8)&255)*(256-k)+232*k)>>8)<<8|((B*(256-k)+246*k)>>8);}
      if(night){float a=0;for(float lx:{.10f,.36f,.64f,.90f}){float d=fabsf(i/(float)s.w-lx+.012f*sinf(j*1.3f));if(d<.045f)a=(std::max)(a,(1-d/.045f)*((j&1)?.75f:.35f));}int k=(int)(a*210);c=0xff000000|((((c>>16)&255)*(256-k)+255*k)>>8)<<16|((((c>>8)&255)*(256-k)+205*k)>>8)<<8|(((c&255)*(256-k)+120*k)>>8);}}}
  if(fx.back&&season&&isBroad(fx.id)){c=mul(c,season==1?240:222);}else if(fx.back){u32 R=(c>>16)&255,G_=(c>>8)&255,B=c&255;c=0xff000000|((R*150+62*62)>>8)<<16|((G_*168+62*84)>>8)<<8|((B*170+62*104)>>8);} return c;}
static inline u32 over(u32 s,u32 d){u32 ia=256-(s>>24);u32 rb=((d&0xff00ff)*ia>>8)&0xff00ff,ag=(((d>>8)&0xff00ff)*ia)&0xff00ff00;return s+rb+ag;}
// kislik: 253 bere, 251 bere kenari, 252 atki (baska mevsimde altindaki renk gorunur)
static inline u32 wear(u32 c,u32 a,u32 v){static const u32 H[6]={0xb8383c,0x3f6fb0,0x4c8a4a,0xd8a03a,0x8a5aa6,0x3d8f94},K[6]={0xe8dcc0,0xd04a4a,0xf0c860,0x3f6fb0,0xe8dcc0,0xc8485a};
  int L=(((c>>16)&255)+((c>>8)&255)*2+(c&255))/4; if(a!=252&&v%3==2&&v!=99)return c|0xff000000; u32 k=a==252?K[v%6]:H[v%6]; int m=a==251?300:190+L/3; return mul(0xff000000|k,m);}
static bool noLit=false; // uzun suredir ugranmayan ev karanliktir
static void blit(std::vector<u32>&dst,int id,int x,int y,float reveal=1,bool emis=false,u32 seed=0){
  const Spr&s=SPR[id]; x-=s.ax;y-=s.ay; int y0=(int)(s.h*(1-reveal));
  int l=(std::max)(x,clip.l),r=(std::min)(x+s.w,clip.r),t=(std::max)(y+y0,clip.t),b=(std::min)(y+(int)s.h,clip.b); if(l>=r||t>=b)return;
  for(int j=t;j<b;j++){int so=!fx.on?0:(j-y)*10<s.h*3?fx.s1:(j-y)*10<s.h*6?fx.s2:0;const u32*p=ATL+(s.y+j-y)*ATLAS_W+s.x-x-so;u32*d=&dst[j*W];u8*e=&em[j*W];
    for(int i=l+so;i<r;i++){u32 c=p[i];u32 a=c>>24; if(!a)continue;
      if(a==254){ u32 h=(seed*31+(i-x)/10*7+(j-y)/18*13)*2654435761u; bool lamp=(c&0xff0000)>0x900000; if(night&&!noLit&&(lamp||(int)((h>>16)%100)<litPct)){static const u32 WT[4]={0xffffcf6b,0xffffc258,0xffffdb8c,0xfff9b552};d[i]=WT[lamp?0:(h>>9)&3];e[i]=1;}else{d[i]=fx.on?shade(c|0xff000000,s,p+i,i-x-so,j-y):c|0xff000000;e[i]=0;} }
      else if(a==255){d[i]=fx.on?shade(c,s,p+i,i-x-so,j-y):c;e[i]=emis;} else if(a>=250){d[i]=season&&!(season==3&&a==252)?c|0xff000000:wear(c,a,seed);e[i]=emis;} else {d[i]=over(c,d[i]);if(emis)e[i]=1;}}}}
// gri rampali katman -> secilen renk
static void blitTint(int id,int x,int y,const unsigned char(*rp)[3]){const Spr&s=SPR[id];x-=s.ax;y-=s.ay;int l=(std::max)(x,clip.l),r=(std::min)(x+s.w,clip.r),t=(std::max)(y,clip.t),b=(std::min)(y+(int)s.h,clip.b);
  for(int j=t;j<b;j++){const u32*p=ATL+(s.y+j-y)*ATLAS_W+s.x-x;for(int i=l;i<r;i++){u32 c=p[i],a=c>>24;if(!a)continue;u32&d=fb[j*W+i];em[j*W+i]=0;if(a<250){d=over(c,d);continue;}if(a==252&&(!season||season==3)){d=wear(c,252,1);continue;}int g=c&255,k=g/51,q=g%51,k2=k<5?k+1:5;u32 o=0xff;for(int z=0;z<3;z++)o=o<<8|(u32)((rp[k][z]*(51-q)+rp[k2][z]*q)/51);d=o;}}}
static void blitSil(int id,int x,int y){const Spr&s=SPR[id];x-=s.ax;y-=s.ay;int l=(std::max)(x,clip.l),r=(std::min)(x+s.w,clip.r),t=(std::max)(y,clip.t),b=(std::min)(y+(int)s.h,clip.b);
  for(int j=t;j<b;j++){const u32*p=ATL+(s.y+j-y)*ATLAS_W+s.x-x;for(int i=l;i<r;i++)if((p[i]>>24)>=250){fb[j*W+i]=0xff2a1c22;em[j*W+i]=0;}}}
static void rect(int x,int y,int w,int h,u32 c,int A=255,bool emis=false){int l=(std::max)(x,clip.l),r=(std::min)(x+w,clip.r),t=(std::max)(y,clip.t),b=(std::min)(y+h,clip.b);
  u32 s=((u32)A<<24)|(((c>>16)&255)*A/255<<16)|(((c>>8)&255)*A/255<<8)|((c&255)*A/255);
  for(int j=t;j<b;j++)for(int i=l;i<r;i++){u32&d=fb[j*W+i];d=A==255?s:over(s,d);if(A==255||emis)em[j*W+i]=emis;}}

enum De{D_PUMP,D_JACK,D_PUMPS,D_PILE,D_SUNF,D_TULIP,D_DAFF,D_MELON};struct Deco{const char*p;int w,h;};
static const Deco DECO[]={{"......g..........gggg.......oOogoOoo....oOOoOOoOOo..oOOoOOOoOOOo.oOOoOOOoOOOo.oOOoOOOoOOOo.oOooOOOooOOo..ooOoOOoOoo.....ooooooo...",13,10},{"......g..........gggg.......oOogoOoo....oOOoOOoOOo..oOyoOOOoyOOo.oyyyOOOyyyOo.oOOoOyOoOOOo.oyOyOyOyOyOo..oyyyyyyyoo.....ooooooo...",13,10},{"...g.....oOgOo..oOoOoOo.oOoOoOo.oOoOoOo..ooooo..",8,6},{"........r..............aRoa...........oRaorRaa........raOoaRorao......oRaorOaRoRar....aorRaoarOoraRo..roaRoraRoaraoRoar",17,7},{"..yYy....yYYyYYy..yYkkkYy..YykKkyY..yYkkkYy..yYYyYYy....yYy.......g........g..G.....g.Gg...G.gGg....gGgg......ggg.......g........g........g.....",9,16},{"r..p..w..y...rr.pp.ww.yy..rr.pp.ww.yy..g..g..g..g...gGgg.GggGg.G..ggGggg.ggGg...gg.gg..gg..",13,7},{".y...w...y..yoy.wyw.yoy..y...w...y...g.G.g.G.g...gG.ggG.gG....gggg.ggg..",12,6},{"...dDd.........dDdDd.dDd...dDdDdDdDdDd.bBBBBBBBBBBBbbnnnnnnnnnnnbbBBBBBBBBBBBb.bb.......bb.",13,7}};
static u32 decoC(char c){switch(c){case 'g':return 0x3f7a34;case 'G':return 0x67a845;case 'o':return 0xc45a18;case 'O':return 0xee8426;case 'y':return 0xf2bd32;case 'Y':return 0xffd95a;case 'r':return 0xc23a34;case 'R':return 0xd8552c;case 'a':return 0xe09a2e;case 'p':return 0xe884b4;case 'w':return 0xfaf2e6;case 'k':return 0x4a2a16;case 'K':return 0x6e4222;case 'd':return 0x2f6a34;case 'D':return 0x6fb04c;case 'b':return 0x5a3a20;case 'B':return 0x9a6a3a;}return 0x7c5028;}
static void drawDeco(int id,int x,int y){const Deco&q=DECO[id];int l=x-q.w/2,t=y-q.h;rect(l,y-1,q.w-1,2,0x1a1410,70);const char*c=q.p;for(int j=0;j<q.h;j++)for(int i=0;i<q.w;i++,c++)if(*c!='.'){bool f=id==D_JACK&&*c=='y';rect(l+i,t+j,1,1,f&&!night?0x4a2410:decoC(*c),255,f&&night);}}
// --- sabit nesneler -------------------------------------------------------
// ocak basi (odak): 0 yok, 1 odak, 2 mola; hearthX atesin yeri
static std::vector<u8> vineH,markH; // arsa sirasiyla: sarmasik, unutulan is isareti
static int fState=0; static bool fHold=false,focMark=false; static float fProg=0; static int hearthX=232; static Txt focT; static bool coding=false;
// atesin cevresindeki kutukler: 0 senin yerin; on sira ve arka sira
static const int FS_N=14,FSX[FS_N]={-42,42,-27,27,68,-68,54,-54,81,-81,94,-94,108,-108}; static bool fsBack(int k){return k==2||k==3||(k>5&&k<10)||k>11;}
static int seatPos(int k){return hearthX+FSX[k];}
struct Obj{int y,spr,x;u8 kind;float rev;u32 seed;bool back=false;bool dark=false;}; // kind 1 alev 2 fiskiye 3 kule
static std::vector<Obj> objs; struct Light{int x,y,r;float p;}; static std::vector<Light> lights;
struct House{int plot,spr,stage,x;int repo=-1;}; static std::vector<House> houses;
static std::vector<int> chop,poi; static std::vector<int> seatX; static std::vector<u8> seats; static std::vector<std::pair<int,int>> chim; static std::vector<int> lampX; static std::vector<std::pair<int,int>> signX; struct Win{Rc r;u8 dim;}; static std::vector<Win> wins;
static Rc site={0,0,0,0}; static int siteX; static bool siteOn=false; struct Site{Rc r;int x,plot;}; static std::vector<Site> sites; // ilki en son calisilan; plot -1 ortak insaat
static float siteP(const Site&s){return s.plot<0?progress():lvP(lots[s.plot].e);}
static void add(int spr,int x,int dy,int kind=0,float rev=1,u32 seed=0){objs.push_back({HH-dy,spr,x,(u8)kind,rev,seed});}
static u32 hsh(int x,int y){u32 h=x*374761393u+y*668265263u;h=(h^(h>>13))*1274126177u;return h^(h>>16);}
static int groundLevel(){if(RG)return RG==3?2:RG==4?(done(regStart(4))?2:1):1;return done(13)?3:done(9)?2:done(5)?1:0;}
static void lampAt(int x){if(x<EXT-20){if(!lampX.empty())lights.push_back({(lampX.back()+x)/2,HH-44,46,.4f});lampX.push_back(x);add(S_lamp,x,8);lights.push_back({x,HH-46,54,1.f});}}
static float simT=0;
#include "regions.h"
static int extent(){int e=330,a=regStart(RG),z=RG?a+RN:VN;auto up=[&](int i){if(skipS(i))return;const Stage&s=ST[i];if(s.spr<0&&!RG)return;if(s.spr<0){e=(std::max)(e,s.x+70);return;}int x=s.plot>=0?PX[s.plot]:s.x;e=(std::max)(e,x+SPR[s.spr].w/2+70);};for(int i=a;i<G.built&&i<z;i++)up(i);if(G.built>=a&&G.built<z)up(G.built);if(!RG)for(int p=0;p<PLOT_N;p++){int o=oldSt(p),q=lots[p].repo>=0?S_tentbig:p!=P_TOWER&&o>=0?ST[o].spr:-1;if(lots[p].repo>=0)for(int k:HS[p])if(SPR[k].w>SPR[q].w)q=k;if(q>=0)e=(std::max)(e,PX[p]+SPR[q].w/2+60);}for(int i=0;i<10&&i<G.dc[RG];i++)e=(std::max)(e,DS[RG][i].x+56);return (e+15)&~15;}
static void ground(){ gnd.assign(W*HH,0); auto&bg=gnd; clip={0,0,W,HH}; int L=groundLevel(),n=W/16-1;
  // cim: ustu tirtikli, uclari yuvarlak; onunde yol
  for(int x=0;x<=n;x++){int X=x*16;bool l=x==0,r=x==n;blit(bg,l?S_e1:r?S_e2:S_e3,X,HH-34);blit(bg,l?S_e5:r?S_e10:S_g_grass2,X,HH-18);blit(bg,l?S_e5:r?S_e10:S_g_grass1,X,HH-6);}
  auto strip=[&](int x0,int x1,int tile,int h){Rc o=clip;clip={(std::max)(8,x0),HH-h,(std::min)(W-8,x1),HH};for(int x=x0&~15;x<x1;x+=16)for(int y=HH-16;y>HH-h-16;y-=16)blit(bg,tile+(tile==S_g_plaza0?0:hsh(x,y)%8==0?0:1+hsh(x,y)%2),x,y);
    for(int x=clip.l;x<clip.r;x++){bg[(HH-h)*W+x]=0xff6b5436;} clip=o;};
  if(L==0)strip(60,(std::max)(300,W-60),S_g_dirt0,10);else strip(0,W,L>=2?S_g_pave0:S_g_dirt0,11); seaL=RG==2&&has(0)?740:0;seaGround(); if(L==3)strip(168,300,S_g_plaza0,12);
  for(int k=0;k<W/9;k++){u32 h=hsh(k,777);static const int D[]={S_grass1,S_grass2,S_fl9,S_fl8,S_fern,S_fl1,S_fl3,S_fl4,S_fl5,S_grass1,S_grass2,S_mush1};if(!seaL||10+(int)(h%(W-20))<seaL-12)blit(bg,D[(h>>5)%12],10+h%(W-20),HH-12-(int)((h>>12)%12));}}
static void bakeBack(); static void bakeObjs();
static void buildWorld(){
  EXT=W=(extent()+3)&~3; fb.assign(W*HH,0);em.assign(W*HH,0); objs.clear();lights.clear();houses.clear();chop.clear();poi.clear();seatX.clear();chim.clear();lampX.clear();signX.clear();wins.clear();feet.clear(); ground();{size_t z=0;while(z<gnd.size()&&!gnd[z])z++;gndY=(int)(z/W);if(gndY<HH)gnd=std::vector<u32>(gnd.begin()+(size_t)gndY*W,gnd.end());else gndY=0;}
  int cs[PLOT_N],ts[PLOT_N];for(int p=0;p<PLOT_N;p++){cs[p]=ts[p]=-1;if(p==P_TOWER){if(doneS(S_tower))cs[p]=S_tower;continue;}auto&l=lots[p];if(l.repo<0){int o=oldSt(p);if(o>=0)cs[p]=ST[o].spr;continue;}int L=lvOf(l.e);if(L)cs[p]=HS[p][(std::min)(L,HL)-1];if(L<HL&&(l.on||!L))ts[p]=HS[p][L];}
  bool infra=G.built<STAGE_N&&G.built>=regStart(RG)&&regOf(G.built)==RG;siteOn=infra;sites.clear(); if(RG)regWorld();else{
  for(int p=0;p<PLOT_N;p++)if(cs[p]>=0){int sp=cs[p];const Spr&s=SPR[sp];add(sp,PX[p],13,p==P_TOWER?3:0,1,p*7+3);poi.push_back(PX[p]);
    if(p==P_TOWER){lights.push_back({PX[p],HH-13-CLK,36,.8f});continue;} bool dk=(size_t)p<vineH.size()&&vineH[p];objs.back().dark=dk;houses.push_back({p,sp,stageOf(sp),PX[p],lots[p].repo});
    if(int n=lots[p].repo<0?0:lvOf(lots[p].e)-HL;n>0){static const int B[]={S_bedred,S_bedblue,S_bedwhite,S_bedpurple,S_bedorange};int d=p==P_TAN?-1:1;add(B[p%5],PX[p]-d*(s.w/2-14),9);if(n>1)add(S_pottree,PX[p]-d*(s.w/2+6),10);if(n>2)add(S_topi,PX[p]+d*(s.w/2+8),11);}
    if(sp!=S_tentbig&&!dk){for(int k=-1;k<2;k++)lights.push_back({PX[p]+k*s.w/3,HH-38,40,.55f});chim.push_back({PX[p]-s.w/5,HH-13-s.h+14});}}
  if(doneS(S_pool)){add(S_pool,232,11);objs.back().y-=3;for(auto q:{std::pair<int,int>{232,32},{206,22},{258,22},{232,12}}){add(S_fount0,q.first,13,2);objs.back().seed=q.second;}}
  else if(doneS(S_mfount))add(S_mfount,232,11); else {add(S_fire0,232,9,1);lights.push_back({232,HH-16,75,1.1f});}
  poi.push_back(200);poi.push_back(265);
  if(doneS(S_shed)&&!doneS(S_gazebo)){add(S_shed,436,13);add(S_wood,466,11);} if(doneS(S_well)&&!doneS(S_gazebo)){add(S_well,405,12);poi.push_back(405);}
  if(doneS(S_veg)){add(S_veg,616,11);add(S_cartg,652,14);if(doneS(S_flowst))objs.pop_back();poi.push_back(616);}
  if(doneS(S_flowst)){add(S_flowst,660,11);add(S_potsun,682,9);poi.push_back(660);lights.push_back({640,HH-30,40,.6f});}
  if(doneS(S_bench)){for(int x:{170,294,560,720,930,1120,1318,1630,1994})if(x<EXT-40){add(S_bench,x,10);seatX.push_back(x);}}
  if(doneS(S_lamp))for(int x:{182,390,582,694,846,1060,1236,1440,1630,1812,1994,2174})lampAt(x);
  if(doneS(S_bedred)){const int B[]={S_bedred,S_bedblue,S_bedwhite,S_bedpurple,S_bedorange};int k=0;for(int x:{64,300,480,740,820,960,1040,1150,1200,1340,1400,1460,1650,1830,2010,2190})if(x<EXT-40)add(B[k++%5],x,9);}
  if(doneS(S_kiosk)){add(S_kiosk,878,12);poi.push_back(878);lights.push_back({878,HH-28,36,.6f});}
  if(doneS(S_gazebo)){add(S_gazebo,440,12);poi.push_back(440);}
  if(doneS(S_redcart)){add(S_redcart,1084,11);add(S_sign,1106,9);poi.push_back(1084);}
  if(doneS(S_topi))for(int x:{78,148,372,590,800,1020,1200,1300,1600,1790,1970,2150})if(x<EXT-30)add(x%3?S_topi:S_pottree,x,9);
  // sicak koseler: kucuk ates, kisin suslu cam ve kardan adam
  if(doneS(S_pool)&&EXT>960){add(S_fire0,904,6,1);lights.push_back({904,HH-14,60,1.f});poi.push_back(888);poi.push_back(922);}
  userDeco();roofCat();
  }if(season==0&&!RG&&done(6)){int tx=doneS(S_mfount)?302:170;if(xmas){add(S_p_b,tx,9,6,1,5);lights.push_back({tx,HH-40,50,.8f});poi.push_back(tx);}add(S_snowman,doneS(S_pool)?262:330,9);}
  if(season){auto deco=[&](int id,int x,int dy){if(x>24&&x<EXT-40&&(!seaL||x<seaL-30)&&(RG!=1||dy<12)){add(S_fl1,x,dy,8,1,(u32)id);}};
    for(size_t i=0;i<houses.size();i++){auto&h=houses[i];int w=SPR[h.spr].w/2,sd=h.plot==P_TAN?1:-1,x=h.x+sd*(w-6);
      if(season==3){bool jk=month==10||month==11;deco(jk?D_JACK:D_PUMP,x,9);deco(D_PUMPS,x+sd*11,8);if(jk)lights.push_back({x,HH-14,26,.7f});}
      else if(season==2){deco(D_SUNF,x,12);deco(D_SUNF,x+sd*9,10);if(i%2)deco(D_MELON,x-sd*14,8);}
      else{deco(D_TULIP,x,9);deco(D_DAFF,x+sd*13,8);}}
    for(size_t i=0;i<lampX.size();i++){int x=lampX[i];if(season==2){deco(D_SUNF,x-12,8);deco(D_SUNF,x+13,8);if(i%2)deco(D_SUNF,x+21,10);}else if(season==1){deco(D_TULIP,x-13,8);deco(D_DAFF,x+14,8);}else if(i%2)deco(D_PUMP,x+14,8);}
    for(int k=0;k*118+96<EXT-60;k++){int x=96+k*118+(int)(hsh(k,55)%40);if(season==3)deco(D_PILE,x,9);else if(season==1&&groundLevel()<3)deco(k%2?D_DAFF:D_TULIP,x,12);else if(season==2&&k%3==0&&houses.size()<3)deco(D_SUNF,x,12);}}
  if(nameT.w){int x=14+nameT.w/2;signX.push_back({x,nameT.w/2+6});add(S_fl1,x,7,5);lights.push_back({x,HH-26,40,.75f});}
  // pencereler: titreyen mum isigi ve perde arkasindan gecenler icin
  for(auto&h:houses){const Spr&q=SPR[h.spr];int ox=h.x-q.ax,oy=HH-13-q.ay;for(auto&o:objs)if(o.spr==h.spr&&o.x==h.x){oy=o.y-q.ay;break;}size_t b0=wins.size();for(int j=0;j<q.h;j++)for(int i=0;i<q.w;i++)if((ATL[(q.y+j)*ATLAS_W+q.x+i]>>24)==254){int X=ox+i,Y=oy+j;bool ok=false;for(size_t w=b0;w<wins.size();w++){Rc&z=wins[w].r;if(X>=z.l-3&&X<z.r+3&&Y>=z.t-3&&Y<z.b+3){z.l=(std::min)(z.l,X);z.r=(std::max)(z.r,X+1);z.t=(std::min)(z.t,Y);z.b=(std::max)(z.b,Y+1);ok=true;break;}}if(!ok)wins.push_back({{X,Y,X+1,Y+1},0});}}
  add(S_board,284,12);objs.back().x=RG?regBoard():doneS(S_mfount)?374:290; poi.push_back(objs.back().x);
  if(!RG)decos();if(signsOn&&!RG)for(size_t i=0;i<PLOT_N&&i<signT.size();i++)if(signT[i].w){const Spr&q=SPR[cs[i]>=0?cs[i]:(int)S_tentbig];bool rt=i!=P_TAN;int hw=signT[i].w/2+3;add(S_fl1,rt?PX[i]+q.w/2-hw-2:PX[i]-q.w/2+hw+4,9,7,1,(u32)i);signX.push_back({objs.back().x,hw});}
  if(!RG){int o[PLOT_N],n=0;for(int p=0;p<PLOT_N;p++)if(ts[p]>=0)o[n++]=p;std::stable_sort(o,o+n,[](int a,int b){return lots[a].w>lots[b].w;});
    for(int i=0;i<n;i++){int p=o[i],y=HH-12;const Spr&q=SPR[ts[p]];objs.push_back({y,ts[p],PX[p],0,.06f+.94f*lvP(lots[p].e),(u32)(p+1)*7+3});sites.push_back({{PX[p]-q.ax,y-q.h,PX[p]-q.ax+q.w,y},PX[p],p});add(S_wood,(std::min)(W-20,sites.back().r.r+17),7);}}
  if(infra){const Stage&s=ST[G.built];float p=progress();int X=s.plot>=0?PX[s.plot]:s.x,y=HH-12;Rc r={X-24,y-20,X+24,y};
    if(s.spr>=0){const Spr&q=SPR[s.spr];r={X-q.ax,y-q.h,X-q.ax+q.w,y};objs.push_back({y,s.spr,X,0,.06f+.94f*p,(u32)(s.plot+1)*7+3});}sites.push_back({r,X,-1});
    add(S_wood,(std::min)(W-20,r.r+6),7);}
  siteOn=!sites.empty();if(siteOn){siteX=sites[0].x;site=sites[0].r;}
  // orman: evlerin arkasinda, bos arsalarda ve sag ucta
  static const int T[]={S_t_round,S_t_bush,S_t_big,S_t_oak,S_t_tall,S_t_oval,S_t_round_o,S_t_bush_o,S_p_a,S_p_b,S_p_c,S_p_d,S_t_oval_o,S_t_round,S_p_a,S_t_bush};
  for(int k=0;k*21+22<W-14;k++){u32 h=hsh(k+5,31);int x=22+k*21+(int)(h%9),dy=17+(h>>7)%9;int t=T[(h>>11)%16]; if(isWarmTree(t)&&(season==0||season==2))t=season?S_t_bush:S_p_a; else if(season==3&&h%3&&(t==S_t_round||t==S_t_bush||t==S_t_oval))t=t==S_t_round?S_t_round_o:t==S_t_bush?S_t_bush_o:S_t_oval_o; const Spr&s=SPR[t];if(x<s.w/2)x=s.w/2+1;if(x+s.w/2>W)x=W-s.w/2-1;
    bool behind=false,open=true;for(auto&q:feet)if(abs(x-q.x)<q.hw+(RG?s.w/3:0)){open=false;behind=true;}if(seaL&&x>seaL-44)behind=true;for(int p=0;p<PLOT_N&&!RG;p++){int sp=ts[p]>=0?ts[p]:cs[p];if(p==P_TOWER&&infra&&ST[G.built].plot==p)sp=S_tower;if(sp>=0&&abs(x-PX[p])<SPR[sp].w/2+14){open=false;if(SPR[sp].h>95||cs[p]<0)behind=true;}}
    if(!RG&&abs(x-232)<62){open=false;if(h%3)continue;} if(behind)continue; if(open&&done(15)&&x<EXT-90&&h%5<2)continue; add(t,x,dy); objs.back().back=!open||dy>21; if(open)chop.push_back(x);}
  // meydan atesi: koyun ortasina en yakin, onunde en az sey olan yer
  {float bs=-1e9f;for(int x=W*3/10;x<=W*7/10;x+=2){float c=-(float)abs(x-W/2);for(auto&h:houses){int w=SPR[h.spr].w/2,d=abs(x-h.x);if(d<w)c-=25+(w-d)*.6f;}
      if(seaL&&x>seaL-110)c-=900;if(!RG&&doneS(S_mfount)&&abs(x-232)<120)c-=300;for(auto&q:sites)if(abs(x-q.x)<95)c-=70;if(!RG&&doneS(S_gazebo)&&abs(x-440)<45)c-=60;if(!RG&&doneS(S_kiosk)&&abs(x-878)<40)c-=60;
      for(int l:lampX)if(abs(x-l)<16)c-=25;for(auto&g:signX)if(abs(x-g.first)<g.second+24)c-=30;if(c>bs){bs=c;hearthX=x;}}
    auto off=[&](const Obj&o){int d=abs(o.x-hearthX);if(o.kind==1)return fState&&d<150;if(o.kind==8)return d<(fState?110:26);if(o.kind==16)return d<(fState?122:30);if(o.kind)return false;
      bool t=o.spr==S_bench||o.spr==S_wood||o.spr==S_cartg||o.spr==S_potsun||o.spr==S_topi||o.spr==S_pottree||(o.spr>=S_bed1&&o.spr<=S_bedorange);return t&&d<(fState?122:34);};
    objs.erase(std::remove_if(objs.begin(),objs.end(),off),objs.end());seatX.erase(std::remove_if(seatX.begin(),seatX.end(),[&](int x){return abs(x-hearthX)<(fState?122:34);}),seatX.end());
    add(S_fl1,hearthX,6,10);if(fState){add(S_fire0,hearthX,6,1);for(int k=0;k<FS_N;k++)if(seatPos(k)>14&&seatPos(k)<W-14)add(S_fl1,seatPos(k),fsBack(k)?13:2,9);lights.push_back({hearthX,HH-18,90,1.1f});lights.push_back({hearthX,HH-34,150,.8f});}}
  if(chop.empty())chop.push_back(W-24);
  std::stable_sort(objs.begin(),objs.end(),[](const Obj&a,const Obj&b){return a.y<b.y;});
}

// --- derinlik: uzak orman, kontur + yumusak hale, duser golgeler, gece parlamasi (bg icine pisirilir) ---
static bool flat(const Obj&o){return o.kind==1||o.kind==5||o.kind==7||o.kind==8||(o.kind>8&&o.kind<12)||o.kind==14||o.kind==15||o.kind==17;}
static void bakeBack(){ if(gnd.size()!=(size_t)W*(HH-gndY))return; int N=W*HH;auto gAt=[&](int i)->u32{return i<gndY*W?0:gnd[i-gndY*W];}; bg.assign(N,0);bgEm.assign(N,0); clip={0,0,W,HH};hills(bg);
  static const int FT[]={S_p_a,S_t_round,S_p_b,S_t_big,S_t_oak,S_p_a,S_t_bush,S_p_b,S_t_tall,S_p_c};
  auto ends=[&](int x,float w){float q=(std::min)(x,W-1-x)/w;return q<0?0.f:q>1?1.f:q*q*(3-2*q);};
  // 1) uzak orman: iki kat, uzaktaki daha soluk ve yuksek; ucta kaybolur
  for(int L=0;L<2;L++){ std::vector<u8> m(N,0); for(int k=0;k*(17+L*4)<W+20;k++){u32 h=hsh(k+L*300,97);const Spr&s=SPR[FT[(h>>4)%10]];int x=k*(17+L*4)+(int)(h%9)-s.ax,y=HH-(L?24:36)-(int)((h>>9)%(L?8:13))-s.ay;
      for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){int X=x+i,Y=y+j;if(X>=0&&Y>=0&&X<W&&Y<HH-14&&(ATL[(s.y+j)*ATLAS_W+s.x+i]>>24)>=250){u32 c=ATL[(s.y+j)*ATLAS_W+s.x+i];int v=(((c>>16)&255)+((c>>8)&255)*2)/3;m[Y*W+X]=(u8)(60+v*3/5);}}}
    for(int x=0;x<W;x++){bool in=false;for(int y=0;y<HH-12;y++){u8&q=m[y*W+x];if(q)in=true;else if(in)q=58;}}
    for(int y=0;y<HH;y++)for(int x=0;x<W;x++)if(int v=m[y*W+x]){float a=(L?.80f:.50f)*ends(x,70);if(seaL){float e=(seaL+50-x)/110.f;a*=e<0?0:e>1?1:e;if(a<=0)continue;}int A=(int)(a*255);int lum=L?v*3/5+34:v/3+86;if(season==0)lum+=L?46:40;int R=lum*(L?62:88)/100,G_=lum*(L?92:104)/100,B=lum*(L?88:118)/100;if(season==3){float w=.55f+.45f*sinf(x*.031f+L*2)*sinf(x*.013f+1);R=(int)(R*(1.15f+.5f*w));G_=(int)(G_*(1.f-.03f*w));B=(int)(B*(.82f-.25f*w));}else if(season==1){float w=(std::max)(0.f,sinf(x*.027f+L*2)*sinf(x*.011f+2));R=(int)(R*(1.08f+1.0f*w));G_=(int)(G_*(1.12f+.12f*w));B=(int)(B*(.90f+.50f*w));}else if(season==2){R=(int)(R*.92f);G_=(int)(G_*1.14f);B=(int)(B*.78f);}if(G_>250)G_=250;if(B>250)B=250;if(R>250)R=250;u32 c=((u32)A<<24)|(u32)(R*A/255)<<16|(u32)(G_*A/255)<<8|(u32)(B*A/255);u32&d=bg[y*W+x];d=over(c,d);}}
  // 2) koyun silueti -> 1px koyu kontur + disa dogru sonen hale
  std::vector<u8> sil(N,0); for(auto&o:objs){if(flat(o))continue;const Spr&s=SPR[o.spr];int x=o.x-s.ax,y=o.y-s.ay-(o.kind==2||o.kind==12?(int)o.seed:0),y0=o.rev>1?0:(int)(s.h*(1-o.rev));for(int j=y0;j<s.h;j++)for(int i=0;i<s.w;i++){int X=x+i,Y=y+j;if(X>=0&&Y>=0&&X<W&&Y<HH&&(ATL[(s.y+j)*ATLAS_W+s.x+i]>>24)>=250)sil[Y*W+X]=1;}}
  std::vector<u8> D(N,255); for(int i=0;i<N;i++)if(sil[i]||(gAt(i)>>24)>200)D[i]=0;
  for(int y=0;y<HH;y++)for(int x=0;x<W;x++){int v=D[y*W+x];if(x&&D[y*W+x-1]+3<v)v=D[y*W+x-1]+3;if(y){if(D[(y-1)*W+x]+3<v)v=D[(y-1)*W+x]+3;if(x&&D[(y-1)*W+x-1]+4<v)v=D[(y-1)*W+x-1]+4;if(x<W-1&&D[(y-1)*W+x+1]+4<v)v=D[(y-1)*W+x+1]+4;}D[y*W+x]=(u8)v;}
  for(int y=HH-1;y>=0;y--)for(int x=W-1;x>=0;x--){int v=D[y*W+x];if(x<W-1&&D[y*W+x+1]+3<v)v=D[y*W+x+1]+3;if(y<HH-1){if(D[(y+1)*W+x]+3<v)v=D[(y+1)*W+x]+3;if(x<W-1&&D[(y+1)*W+x+1]+4<v)v=D[(y+1)*W+x+1]+4;if(x&&D[(y+1)*W+x-1]+4<v)v=D[(y+1)*W+x-1]+4;}D[y*W+x]=(u8)v;}
  for(int y=0;y<HH;y++)for(int x=0;x<W;x++){int d=D[y*W+x];if(!d)continue;float eL=env[0]*.3f+env[1]*.59f+env[2]*.11f,eK=(std::max)(.16f,(std::min)(1.f,(.86f-eL)/.4f));int a=d<=4?(int)(175-60*(1-eK)):d<42?(int)((74.f*(1-d/42.f)*(1-d/42.f)+4)*eK):0;a=(int)(a*ends(x,30));if(a>0)bg[y*W+x]=over((u32)a<<24|(u32)(a*10/255)<<16|(u32)(a*14/255)<<8|(u32)(a*26/255),bg[y*W+x]);}
  // 3) zemin + duser golgeler (izgara yerine siluetin yere yatirilmis hali)
  std::vector<u8> sh(N,0); for(auto&o:objs){if(flat(o))continue;const Spr&s=SPR[o.spr];if(s.h<14||o.kind==12||o.kind==13)continue;int y0=o.rev>1?0:(int)(s.h*(1-o.rev));float k=s.h>60?.11f:.2f,sl=-sunX*(s.h>60?.45f:.6f);
      for(int j=y0;j<s.h;j++)for(int i=0;i<s.w;i++)if((ATL[(s.y+j)*ATLAS_W+s.x+i]>>24)>=250){int H=s.h-j;int X=(int)(o.x-s.ax+i+sl*H),Y=o.y+(int)(H*k)-1;if(X>=0&&X<W&&Y>=0&&Y<HH)sh[Y*W+X]=1;}
      for(int j=-2;j<3;j++)for(int i=-s.w/2;i<=s.w/2;i++)if(i*i*9<(s.w*s.w/4)*(9-j*j)){int X=o.x+i,Y=o.y+j;if(X>=0&&X<W&&Y>=0&&Y<HH)sh[Y*W+X]=(std::max)(sh[Y*W+X],(u8)2);}}
  float g=.12f+.20f*sunP; for(int y=0;y<HH;y++)for(int x=0;x<W;x++){u32 c=gAt(y*W+x);if(!(c>>24))continue;
    if(season==0&&(c>>24)==255&&!isSea(x,y)){int L=(((c>>16)&255)+((c>>8)&255)*2+(c&255))/4,up=HH-y;bool road=up<=11&&((c>>8)&255)<=((c>>16)&255)+6;u32 n=hsh(x/5+y%2,y/2);int w=road?(up>=10?200:up>=8?(n%3?120:30):n%9==0?150:78):225;int S=190+L*2/5;if(S>250)S=250;u32 sr=S*95/100,sg=S*98/100,sb=S;c=0xff000000|((((c>>16)&255)*(256-w)+sr*w)>>8)<<16|((((c>>8)&255)*(256-w)+sg*w)>>8)<<8|(((c&255)*(256-w)+sb*w)>>8);}
    if(season&&(c>>24)==255&&!isSea(x,y)){int R=(c>>16)&255,G0=(c>>8)&255,B=c&255;if(G0>R&&G0>B+8){if(season==3){float w=.5f+.5f*sinf(x*.05f)*sinf(x*.021f+2);int L=(R+G0*2)/3;R=(int)(L*(1.02f+.16f*w));G0=(int)(L*(.94f-.10f*w));B=L*44/100;}else if(season==1){R=R*112/100+6;G0=G0*112/100+8;}else{R=R*104/100+4;B=B*90/100;}c=0xff000000|(u32)(std::min)(255,R)<<16|(u32)(std::min)(255,G0)<<8|(u32)B;}}
    float m=sh[y*W+x]==2?1-g*1.25f:sh[y*W+x]?1-g:1.f;int dy=HH-y;m*=.95f+.05f*sinf(x*.11f)*sinf(x*.037f+y);if(dy>11)m*=1-(dy-11)*.012f; u32 q=(c>>24)==255?mul(c,(int)(m*256)):c; int A=(int)(ends(x,26)*(dy==1?.34f:dy==2?.66f:dy==3?.88f:1.f)*255);if(A<255){q=((q>>24)*A/255)<<24|(((q>>16)&255)*A/255)<<16|(((q>>8)&255)*A/255)<<8|((q&255)*A/255);}bg[y*W+x]=over(q,bg[y*W+x]);}
  if(season)for(int k=0;k<W*(season==3?10:season==1?6:3)/24;k++){u32 h=hsh(k,6161+season);int x=12+(int)(h%(u32)(W-24)),up=3+(int)((h>>11)%24);if(up>11&&season==2)up=12+up%14;if(up>26||ends(x,26)<.8f)continue;int y=HH-up;u32 q=h>>17;if((bg[y*W+x]>>24)<250||isSea(x,y))continue;
    if(season==3){static const u32 C[5]={0xd8641f,0xe2a032,0xb8382a,0xc87a28,0x9a4a22};u32 c=0xff000000|C[q%5];bg[y*W+x]=c;bg[y*W+x+1]=c;if(q%3)bg[(y-1)*W+x+(q&1)]=mul(c,300);}
    else if(up>11){static const u32 C[5]={0xffffff,0xffe066,0xf49ac0,0xb58af0,0xff7a6a};u32 c=0xff000000|C[q%5];if(season==2&&q%2)c=0xffffe066;bg[y*W+x]=c;if(season==1){bg[(y-1)*W+x]=c;bg[y*W+x+1]=mul(c,220);}bg[(y+1)*W+x]=0xff4f8a3a;}
    else if(season==1&&q%3==0){bg[y*W+x]=0xfff7b6cc;if(q&8)bg[y*W+x+1]=0xffffd9e4;}}
  // yol kenarinda kar yiginlari / tas aralarinda ot, catlak, yaprak
  for(int k=0;k<W/13;k++){u32 h=hsh(k,4242);int x=16+(int)(h%(u32)(W-32)),y=HH-4-(int)((h>>9)%7);if(ends(x,26)<.9f||(seaL&&x>seaL-20))continue;auto px=[&](int X,int Y,u32 c){if(X>0&&X<W&&Y>=0&&Y<HH-2)bg[Y*W+X]=0xff000000|c;};
    if(season==0){if(k%3)continue;int w=7+(int)((h>>13)%9),hh=2+(int)((h>>17)%3);for(int i=-w;i<=w;i++){int t=(int)(hh*sqrtf((std::max)(0.f,1-i*i/(float)(w*w)))+.5f);for(int j=0;j<=t;j++)px(x+i,HH-11-j+1,j==t?0xf8fbff:j==0?0xb9cbe2:0xe3ecf8);}continue;}
    if(groundLevel()<2)continue; switch((h>>20)%4){case 0:px(x,y,0x4a4a44);px(x+1,y+1,0x4a4a44);px(x+2,y+1,0x4a4a44);px(x+3,y+2,0x4a4a44);break;case 1:px(x,y,0x5d8a35);px(x+1,y,0x76a543);px(x+1,y-1,0x76a543);px(x+3,y,0x5d8a35);break;
      case 2:if(season==3){px(x,y,0xd2702a);px(x+1,y,0xe69a3c);}else if(season==1){px(x,y,0xf7b6cc);px(x+2,y+1,0xffd9e4);}break;default:px(x,y,0xb7b2a2);px(x+1,y,0xb7b2a2);}}
  // 4) gece: lamba ve pencerelerin havaya yayilan sicakligi
  if(night)for(auto&l:lights){int R=(int)(l.r*(l.p>.9f?.8f:.7f));for(int y=-R;y<=R;y++)for(int x=-R;x<=R;x++){int X=l.x+x,Y=l.y+y;if(X<0||Y<0||X>=W||Y>=HH-30||sil[Y*W+X])continue;float q=1-sqrtf((float)(x*x+y*y))/R;if(q<=0)continue;int a=(int)(q*q*(l.p>.9f?95:45));if(a<1)continue;u32&b0=bg[Y*W+X];if(!bgEm[Y*W+X]){const u8*q3=&lm[((Y>>2)*LW+(X>>2))*3];u32 A0=b0>>24,r0=(std::min)(A0,((b0>>16)&255)*q3[0]/200),g0=(std::min)(A0,((b0>>8)&255)*q3[1]/200),b1=(std::min)(A0,(b0&255)*q3[2]/200);b0=A0<<24|r0<<16|g0<<8|b1;}bg[Y*W+X]=over((u32)a<<24|(u32)(a*255/255)<<16|(u32)(a*188/255)<<8|(u32)(a*92/255),bg[Y*W+X]);bgEm[Y*W+X]=1;}}
}
// isik: gece carpani (1/4 cozunurluk)
static void buildLight(float hour){
  auto mix=[](const float*a,const float*b,float t,float*o){for(int i=0;i<3;i++)o[i]=a[i]+(b[i]-a[i])*t;};
  static const float D[3]={1,1,1},N[3]={.56f,.51f,.66f},S[3]={1.f,.78f,.62f}; // gunduz gece gunbatimi (r,g,b)
  float h=hour; if(h>=8&&h<17)mix(D,D,0,amb);else if(h>=17&&h<18.5f)mix(D,S,(h-17)/1.5f,amb);else if(h>=18.5f&&h<20)mix(S,N,(h-18.5f)/1.5f,amb);else if(h>=20||h<5.5f)mix(N,N,0,amb);else if(h<7)mix(N,S,(h-5.5f)/1.5f,amb);else mix(S,D,h-7,amb);
  { float dl=h>7&&h<18.5f?1.f:0.f; sunX=dl?(h-12.75f)/5.75f:.35f; if(fabsf(sunX)<.12f)sunX=sunX<0?-.12f:.12f; sunW=(h>16.2f&&h<19.2f)?1-fabsf(h-17.7f)/1.5f:(h>6&&h<8.4f)?(1-fabsf(h-7.2f)/1.2f)*.7f:0; sunP=dl?(std::min)(1.f,(std::min)(h-6.6f,18.9f-h)/1.6f):.22f;
    float L=env[0]*.3f+env[1]*.59f+env[2]*.11f,k=.90f+.16f*L; for(int c=0;c<3;c++){float t=env[c]/(std::max)(L,.12f);t=(std::max)(.6f,(std::min)(1.5f,t));amb[c]*=k*(1+(t-1)*.20f);} }
  litPct=h>=19&&h<22?78:h>=22&&h<23?58:h>=23?36:h<5.5f?14:h<7?40:42;
  night=h>=17.7f||h<7; LW=W/4+1;LH=HH/4+1;lm.assign(LW*LH*3,0); std::vector<float> f(LW*LH,0.f);
  if(night)for(auto&l:lights){int r=l.r/4;for(int y=-r;y<=r;y++)for(int x=-r;x<=r;x++){int X=l.x/4+x,Y=l.y/4+y;if(X<0||Y<0||X>=LW||Y>=LH)continue;float d=sqrtf((float)(x*x+y*y*1.3f))/r;if(d<1)f[Y*LW+X]+=l.p*(1-d)*(1-d)*1.15f;}
    if(l.p>=.9f)for(int Y=(HH-14)/4;Y<LH;Y++)for(int x=-10;x<=10;x++){int X=l.x/4+x;if(X<0||X>=LW)continue;float dx=x/10.f,dy=(Y*4-(HH-5))/11.f,d=dx*dx+dy*dy;if(d<1)f[Y*LW+X]+=.62f*(1-d);}}
  static const float WARM[3]={1.f,.80f,.48f}; for(int i=0;i<LW*LH;i++){float q=f[i];for(int c=0;c<3;c++){float v=amb[c]+q*WARM[c]*(1.15f-amb[c]*.4f);lm[i*3+c]=(u8)(std::min)(255.f,v*200);}} // 200 = 1.0
  bakeBack();bakeObjs();
}
static inline u32 litPx(u32 p,int x,int y){u32 A=p>>24;int gx=x-2,gy=y-2;if(gx<0)gx=0;if(gy<0)gy=0;int X=gx>>2,Y=gy>>2,u=gx&3,v=gy&3;if(X>LW-2)X=LW-2;if(Y>LH-2)Y=LH-2;const u8*a=&lm[(Y*LW+X)*3],*b=a+LW*3;u32 o=A<<24;
  for(int c=0;c<3;c++){int l=((a[c]*(4-u)+a[c+3]*u)*(4-v)+(b[c]*(4-u)+b[c+3]*u)*v)>>4;int sh=16-8*c;u32 q=((p>>sh)&255)*l/200;if(q>A)q=A;o|=q<<sh;}return o;}
static bool dayFlat(){return amb[0]>.999f&&amb[2]>.999f&&!night;}
static void lightRect(Rc r){if(dayFlat())return;for(int y=r.t;y<r.b;y++)for(int x=r.l;x<r.r;x++){u32&p=fb[y*W+x];if((p>>24)&&!em[y*W+x])p=litPx(p,x,y);}}
// yari saydam parcaciklarin rengi: bulundugu yerin isigi
static u32 litC(u32 c,int x,int y){if(dayFlat()||x<0||y<0||x>=W||y>=HH)return c;return litPx(0xff000000|c,x,y)&0xffffff;}


static int swP=0,swD=0; static bool swMark=false; static bool isSway(int id); // ruzgar
// --- canlilar -------------------------------------------------------------
enum {A_IDLE,A_WALK,A_CHOP,A_HAMMER,A_SIT,A_HOME,A_SLEEP};
struct Npc{int kind,v;float x,y;int dir=2,act=A_IDLE;float t=0,spd=30,an=0;int next=A_IDLE;bool carry=false,busy=false;int seat=-1,fs=-1;float tx=0,ty=0;int face=2;int own=0;int step=0;int x0=0,x1=0;unsigned long long aid=0;}; // own 3 ajan, 4 ajanin ciragi // own 1: sen, 2: evcil hayvanin
static float cheerT=0;
static std::vector<Npc> npc; struct Part{float x,y,vx,vy,t,life;int type;u32 c;int lx=-9999,ly=0,lk=0;};static std::vector<std::pair<int,int>> gone; static std::vector<Part> parts; // 0 duman 1 yaprak 2 kivilcim 3 atesbocegi 4 kus 5 yonga
struct Float{Txt t;float x,y,life;u32 c;}; static std::vector<Float> floats;
static void agentThink(Npc&); static bool petThink(Npc&); static void hills(std::vector<u32>&); static void userDeco();
static bool working=false; static float hourNow=12;
static int villagers(){int n=0;for(auto&l:lots)n+=l.repo>=0;return (std::min)(NPC_N-3,1+G.built/3+n/2);}
static float seatY(int k){return fsBack(k)?HH-11.f:HH-.8f;}
static float lane(){return HH-1.f-ri(0,8);}
static void syncNpc(){ std::vector<Npc> n; int wk=RG?(siteOn?3:1):(std::min)(3,(std::max)(1+(G.built>4)+(G.built>12),(int)sites.size())); auto keep=[&](int kind,int v){for(auto&q:npc)if(!q.own&&q.kind==kind&&q.v==v){n.push_back(q);return;}Npc q;q.kind=kind;q.v=v;q.x=(float)(poi[rnd()%poi.size()]+ri(-20,20));q.y=lane();q.t=rf()*3;q.spd=kind?20.f:25+rf()*9;n.push_back(q);};
  for(int i=0;i<wk;i++)keep(0,i); int rb=G.built-regStart(RG),np=RG?(std::min)(NPC_N-3,2+rb*2/3):villagers();for(int i=0;i<np;i++)keep(0,3+(i+RG*2)%(NPC_N-3)); if(!RG){if(G.built>2)keep(2,0); if(G.built>6)keep(1,0); if(G.built>12)keep(1,1); if(G.built>18)keep(2,1);}else if(rb>2)keep(RG==1?2:1,RG&1);
  int pt=pets();if(RG==1){auto bst=[&](int kind,int v,int a,int b,float y){Npc q;q.kind=kind;q.v=v;q.x=(float)ri(a,b);for(auto&o:npc)if(o.kind==kind&&o.v==v)q.x=(std::max)((float)a,(std::min)((float)b,o.x));q.y=y;q.x0=a;q.x1=b;q.t=rf()*4;q.spd=kind==3?9.f:kind==4?11.f:kind==5?24.f:15.f;q.dir=rnd()&1?1:3;n.push_back(q);};
    if(has(3))for(int i=0;i<4;i++)bst(6,i,152,206,HH-11.4f-i);if(has(4))for(int i=0;i<3+(pt>0);i++)bst(3,i,386,468,HH-13.f-i*3);if(has(6))for(int i=0;i<3+(pt>1);i++)bst(4,i,628,704,HH-13.f-i*3);if(has(9))for(int i=0;i<2+(pt>2);i++)bst(5,i,934,1026,HH-13.f-i*4);}
  else for(int i=0;i<pt;i++)keep(i&1?1:2,2+i);
  auto mine=[&](int own,int kind,int v){for(auto&q:npc)if(q.own==own){n.push_back(q);n.back().kind=kind;n.back().v=v;return;}Npc q;q.own=own;q.kind=kind;q.v=v;q.x=(float)(poi[rnd()%poi.size()]);q.y=HH-3.f;q.spd=kind?33.f:30.f;n.push_back(q);};
  if(look.pet<4){int k=look.pet<2?1:2,v=look.pet&1;for(size_t i=0;i<n.size();i++)if(n[i].kind==k&&n[i].v==v){n.erase(n.begin()+i);break;}mine(1,0,0);mine(2,k,v);}else mine(1,0,0);
  for(auto&q:npc)if(q.own>=3)n.push_back(q);
  npc.swap(n); seats.assign(seatX.size(),0); for(auto&q:npc){q.seat=-1;if(!fState)q.fs=-1;if(fState&&q.fs>=0&&q.act==A_SIT)q.t=.1f;else if(q.act!=A_IDLE){q.act=A_IDLE;q.t=.2f+rf();}q.x=(std::min)(q.x,W-16.f);}}
static void go(Npc&n,float x,float y,int next,int face){n.tx=(std::max)(14.f,(std::min)(W-14.f,x));n.ty=y;n.act=A_WALK;n.next=next;n.face=face;}
static void part(int type,float x,float y,float vx,float vy,float life,u32 c=0);
// kalabalik olmasin, tabelalarin onunde durulmasin
static float spot(const Npc&me,int p,int range){float best=(float)p;int bs=-999;for(int k=0;k<14;k++){int x=(std::max)(16,(std::min)(W-16,p+ri(-range,range)));int sc=60;if(fState&&abs(x-hearthX)<118)sc-=80;for(auto&g:signX){int o=g.second+12-abs(x-g.first);if(o>0)sc-=o*2;}for(auto&q:npc)if(&q!=&me&&!q.kind&&q.act!=A_HOME){int d=abs(x-(int)(q.act==A_WALK?q.tx:q.x));if(d<26)sc-=(26-d)*2;}if(sc>bs){bs=sc;best=(float)x;}if(bs>=60)break;}return best;}
static void think(Npc&n){ if(n.own>=3){agentThink(n);return;}if(n.own==2&&petThink(n))return;
  if(n.kind>2){if(rnd()%5<2){n.act=A_SLEEP;n.t=3+rf()*6;n.an=0;return;}if(rnd()%3==0){n.act=A_IDLE;n.t=1+rf()*4;return;}float x=(float)ri(n.x0,n.x1);go(n,x,n.y,A_IDLE,x>n.x?3:1);return;} // ciftlik hayvanlari: gezer, otlar, bakinir
  bool code=fState?coding:working;
  // odak ve mola: isi olan calisir, bos gezen atesin cevresine oturur
  if(fState){int was=n.fs;n.fs=-1;if(!n.kind&&!(code&&(n.own?siteOn&&fState==1:n.v<3))){
    if(n.seat>=0){seats[n.seat]=0;n.seat=-1;}n.busy=n.carry=false;bool tk_[FS_N]={};tk_[0]=true;for(auto&q:npc)if(&q!=&n&&q.fs>=0)tk_[q.fs]=true;
    if(was>=0&&fabsf(n.x-seatPos(was))<2&&fabsf(n.y-seatY(was))<2&&(n.own||rnd()%12)){n.fs=was;n.act=A_SIT;n.dir=2;n.t=25+rf()*50;return;}
    int k=n.own?0:-1;if(k<0&&was<0){int f[FS_N],m=0;for(int q=1;q<FS_N;q++)if(!tk_[q])f[m++]=q;if(m)k=f[rnd()%(std::min)(m,3)];}
    if(k>=0){n.fs=k;go(n,(float)seatPos(k),seatY(k),A_SIT,2);return;}}
   else if(n.kind&&!n.own&&rnd()%3){static const int P[5]={53,79,-79,105,-105};int x=hearthX+P[rnd()%5]+ri(-3,3);if(abs(x-(int)n.x)<8)n.act=A_SLEEP,n.t=25+rf()*40;else go(n,(float)x,HH-.6f,A_SLEEP,3);return;}}
  if(n.own==2){Npc*h=0;for(auto&q:npc)if(q.own==1)h=&q;if(h&&fState&&h->act==A_SIT){float X=h->x-13;if(fabsf(n.x-X)<3){n.act=A_SLEEP;n.t=15;return;}go(n,X,HH-.5f,A_SLEEP,3);return;}if(h){float d=fabsf(h->x-n.x);if(h->act==A_SIT||h->act==A_HOME){if(d<34){if(h->act==A_SIT)part(7,n.x,n.y-20,0,-7,1.8f,0xff6f8e);n.act=A_SLEEP;n.t=5+rf()*6;return;}}else if(d<30){n.act=A_IDLE;n.t=.6f+rf();n.dir=2;if(rnd()%7==0)part(7,n.x,n.y-20,0,-7,1.8f,0xff6f8e);return;}go(n,h->x+(h->x>n.x?-22.f:22.f),(std::min)(HH-1.f,h->y+1),A_IDLE,2);return;}}
  bool late=hourNow>=23||hourNow<6.5f; if(n.seat>=0){seats[n.seat]=0;n.seat=-1;}
  if(n.kind==0&&n.v<3&&fState&&code&&!siteOn&&!n.own){n.busy=true;n.carry=false;int b=chop[rnd()%chop.size()];bool l=rnd()&1;go(n,b+(l?-18.f:18.f),HH-9.f,A_CHOP,l?3:1);return;}
  if(n.kind==0&&n.v<3&&(code||(n.v==0&&!n.own&&!late&&rnd()%3)||(n.carry&&!n.own))&&siteOn){ n.busy=true; if(!n.carry&&!n.own){int b=chop[rnd()%chop.size()];for(int k=0;k<2;k++){int c=chop[rnd()%chop.size()];if(abs(c-n.x)<abs(b-n.x))b=c;}bool l=rnd()&1;go(n,b+(l?-18.f:18.f),HH-9.f,A_CHOP,l?3:1);return;}
    const Site&q=sites[n.own?0:(size_t)n.v%sites.size()];go(n,(float)(q.x+(int)(((n.own?3:n.v)*.28f-.42f)*(std::max)(104,q.r.r-q.r.l))+ri(-3,3)),HH-5.f-(n.own?-2:n.v),A_HAMMER,0);return;}
  n.busy=false; int p=poi[rnd()%poi.size()]; if(n.kind){ if(rnd()%4==0){n.act=A_SLEEP;n.t=8+rf()*20;return;}go(n,(float)(p+ri(-40,40)),lane(),A_IDLE,ri(0,3));return;}
  auto home=[&]{auto&h=houses[rnd()%houses.size()];go(n,(float)h.x,HH-9.f,A_HOME,0);};
  if(late&&(n.v>2||n.own)&&rnd()%10<7&&!houses.empty()){home();return;}
  u32 r=rnd()%10; if(r<2&&!seatX.empty()){int s=rnd()%seatX.size();if(!seats[s]){seats[s]=1;go(n,(float)seatX[s],HH-7.f,A_SIT,2);n.seat=s;return;}}
  if(r==2&&!houses.empty()){home();return;} go(n,spot(n,p,70),lane(),A_IDLE,rnd()%3?2:ri(0,3));}
static void arrive(Npc&n){n.act=n.next;n.an=0;n.dir=n.face;switch(n.act){case A_CHOP:n.t=working?5.f:8.f;break;case A_HAMMER:n.t=working?6.f:9.f;break;case A_SIT:n.t=12+rf()*25;break;case A_HOME:n.t=(hourNow>=23||hourNow<6.5f)?90+rf()*200:6+rf()*14;break;default:n.t=(2+rf()*7)*(fState==1&&!n.own?2.5f:1.f);}}
struct Print{float x,y,t;};static std::vector<Print> prints;static std::vector<std::pair<int,int>> printMark;static std::vector<int> winMark;static int whoW=-1;static float whoT=0;static bool whoD=false;
static void part(int type,float x,float y,float vx,float vy,float life,u32 c){if(parts.size()<340)parts.push_back({x,y,vx,vy,0,life,type,c});}
static float rain=0,wet=0,bow=0,auro=0,gust=0,wxT=0;static int wxForce=-1;static std::vector<std::pair<int,int>> pud;static bool skyMark=false;static int wetS=-1;
static void weather(float dt){static int ls=-1;static float tr=0,tk=0,tg2=6,tbf=1,tst=8;if(ls!=season){ls=season;wxT=0;rain=0;bow=0;auro=0;wet=0;skyMark=true;}wxT+=dt;
  auto to=[&](float&v,float t,float sp){float d=sp*dt;v=v<t?(std::min)(t,v+d):(std::max)(t,v-d);};
  float c=fmodf(wxT,season==3?520.f:640.f);bool rn=season==1?c>150&&c<225:season==3?c>210&&c<300:season==2?c>430&&c<470:false,bw=season&&season<3&&!night&&(season==1?c>215&&c<320:c>462&&c<540);
  bool au=season==0&&night&&fmodf(simT,600.f)>430&&fmodf(simT,600.f)<590;if(wxReal>=0){rn=wxReal==1||wxReal==2;bw=false;}if(wxForce==1)rn=true;if(wxForce==4)wxReal=3;if(wxForce==5)wxReal=2;if(wxForce==6)wxReal=4;fogTo=wxReal==3?.75f:wxReal==5?.2f:0.f;if(wxForce==4)fogA=fogTo;stormA=wxReal==2?1.f:0.f;if(stormA>0)rn=true;if(wxForce==2)bw=!night&&season&&season<3;if(wxForce==3)au=season==0&&night;
  to(rain,rn?1.f:0.f,.25f);to(wet,rn?1.f:0.f,rn?.08f:.02f);float b0=bow,a0=auro;to(bow,bw?1.f:0.f,.12f);to(auro,au?1.f:0.f,.12f);
  static float st=0;st+=dt;if(st>.4f){st=0;if(b0!=bow||auro>0||a0>0)skyMark=true;}
  if(rain>0){tr-=dt;while(tr<0){tr+=9.f/W/(.2f+rain);float g=(float)(HH-ri(2,16)),h=(float)ri(110,150);part(10,(float)ri(-10,W+30),g-h,-40,330,h/330,0x9fc4e8);}}
  if(season==1||season==3){tg2-=dt;if(tg2<0){tg2=(season==3?14:24)+rf()*16;gust=season==3?4.5f:3.f;}if(gust>0){gust-=dt;tk-=dt;while(tk<0){tk+=season==3?.07f:.13f;static const u32 L[5]={0xe0722c,0xd9a520,0xc23a2a,0xe89a3a,0xa85a28};part(1,(float)ri(-20,W*3/4),(float)(HH-ri(30,110)),45+rf()*40,8+rf()*9,5,season==3?L[rnd()%5]:rnd()%2?0xf7b6cc:0xffe6ee);}}}
  if((season==1||season==2)&&!night&&rain<.1f){tbf-=dt;if(tbf<0){tbf=1500.f/W;static const u32 C[5]={0xffffff,0xffd24a,0xff9a4a,0x8ac4ff,0xf49ac0};part(12,(float)ri(30,W-30),(float)(HH-ri(14,44)),rf()*16-8,rf()*4-2,9,C[rnd()%5]);}}
  if(season==2&&night){tst-=dt;if(tst<0){tst=14+rf()*22;part(13,(float)ri(20,(std::max)(40,W-160)),(float)(HH-ri(200,250)),190,60,.8f,0xfff6d8);}}
  if(season==0&&!night&&rnd()%(int)(.35f/(std::max)(dt,.005f)+1)==0)part(8,(float)ri(20,W-20),(float)(HH-ri(5,24)),0,0,.7f,0xffffff);}
static void xSim(float); static void sim(float dt){ weather(dt);xSim(dt);simT+=dt; if(cheerT>0){cheerT-=dt;if(rf()<3.8f*dt&&!npc.empty()){auto&q=npc[rnd()%npc.size()];if(q.act!=A_HOME&&!q.kind)part(7,q.x+ri(-4,4),q.y-38,0,-9,1.6f,rnd()%2?0xff6f8e:0xffd166);}}
  for(auto&n:npc){ n.an+=dt; switch(n.act){
    case A_WALK:{if(season==0&&prints.size()<110){int st=(int)(n.an*n.spd/(n.kind?9.f:11.f));if(st!=n.step){n.step=st;prints.push_back({n.x+((st&1)?2:-2),n.y-1+(st&1),22});printMark.push_back({(int)n.x,(int)n.y});}}float s=n.spd*dt*(n.busy&&working?1.5f:fState&&(n.own||n.fs>=0)?2.f:1.f),dx=n.tx-n.x,dy=n.ty-n.y;if(fabsf(dy)>.1f){float m=(std::min)(s*.5f,fabsf(dy));n.y+=dy>0?m:-m;}if(fabsf(dx)>s){n.x+=dx>0?s:-s;n.dir=dx>0?3:1;}else{n.x=n.tx;if(fabsf(n.ty-n.y)<.2f){n.y=n.ty;arrive(n);}else n.dir=dy>0?2:0;}break;}
    case A_CHOP:{float a=fmodf(n.an,.9f);if(a<dt){float sx=n.x+(n.dir==3?17:-17);for(int k=0;k<2;k++)part(5,sx,n.y-13,rf()*20-10,-15-rf()*10,.6f,0xc89b5a);part(1,sx+ri(-12,12),n.y-35-ri(0,15),rf()*6-3,9,2.2f,rnd()%2?0x6a9a2a:0x86b83a);}n.t-=dt;if(n.t<=0){n.carry=true;think(n);}break;}
    case A_HAMMER:{float a=fmodf(n.an,.7f);if(a<dt)for(int k=0;k<2;k++)part(2,n.x+ri(-2,2),n.y-25,rf()*30-15,-rf()*20,.35f,0xffe08a);n.t-=dt;if(n.t<=0){n.carry=false;think(n);}break;}
    default:n.t-=dt;if(n.t<=0)think(n);} }
  if(fState&&!fHold){static float tk=0;tk-=dt;if(tk<0){tk=.2f+rf()*.35f;part(2,(float)(hearthX+ri(-12,12)),(float)(HH-ri(30,60)),rf()*14-7,-18-rf()*14,1.4f,rnd()%2?0xffc45a:0xff8a3c);}}
  static float ts=0,tl=0,tb=3,tf=0; ts-=dt;tl-=dt;tb-=dt;tf-=dt;
  if(ts<0&&!chim.empty()){ts=.85f;static int ci=0;size_t n=(std::min)((size_t)3,chim.size());auto c=chim[(ci++%n)*chim.size()/n];part(0,(float)c.first,(float)c.second,2.5f+rf()*2,-8-rf()*2,4.6f,0xe2e2e8);}
  // havuz pariltisi, nefes, ayak izi, ruzgar, mum isigi
  static float tp=0,tn=0,tw2=0,tg=0,tc=0;tp-=dt;tn-=dt;tw2-=dt;tg+=dt;tc-=dt;
  if(seaL&&tp<0){tp=.16f;part(8,(float)ri(seaL+12,W-12),(float)(HH-ri(14,32)),0,0,.7f,night?0x9fc8e8:0xffffff);}if(tp<0&&!RG&&doneS(S_pool)){tp=.28f;const Spr&q=SPR[S_pool];for(int k=0;k<6;k++){int i=ri(8,q.w-9),j=ri(6,q.h-7);u32 c=ATL[(q.y+j)*ATLAS_W+q.x+i];if((c>>24)>=250&&(int)(c&255)>(int)((c>>16)&255)+28){part(8,(float)(232-q.ax+i),(float)(HH-14-q.ay+j),0,0,.7f,night?0xffe2a0:0xffffff);break;}}}
  if(season==0&&tn<0&&!npc.empty()){tn=.7f;auto&q=npc[rnd()%npc.size()];if(!q.kind&&q.act!=A_HOME&&q.dir!=0)part(9,q.x+(q.dir==1?-6:q.dir==3?6:2),q.y-(q.act==A_SIT?19:22),q.dir==1?-4.f:4.f,-3,1.3f,0xf4f8ff);}
  if(tw2<0){tw2=.5f;if(fmodf(tg,14.f)<9){swP=(swP+1)&3;swMark=true;}}
  if(night&&tc<0&&!wins.empty()){tc=.17f;size_t k=rnd()%wins.size();for(size_t z=0;z<wins.size();z++)if(wins[z].dim&&rnd()%3==0){wins[z].dim=0;winMark.push_back((int)z);}wins[k].dim=(u8)ri(14,52);winMark.push_back((int)k);}
  if(whoW>=(int)wins.size())whoW=-1; if(whoW<0){if(night&&!wins.empty()&&rnd()%(int)(6/(std::max)(dt,.01f))==0){int k=rnd()%wins.size();if(wins[k].r.r-wins[k].r.l>7){whoW=k;whoT=0;whoD=(rnd()&1)!=0;}}}else{whoT+=dt/2.6f;winMark.push_back(whoW);if(whoT>1)whoW=-1;}
  for(size_t i=0;i<prints.size();){prints[i].t-=dt;if(prints[i].t<=0){prints[i].t=0;printMark.push_back({(int)prints[i].x,(int)prints[i].y});prints[i]=prints.back();prints.pop_back();}else i++;}
  if(tl<0){tl=season==3?.5f:season==1?.4f:season==2?6.f:99.f;if(season)part(1,(float)ri(10,W-20),(float)(HH-ri(40,80)),3+rf()*4,10,6,season==1?(rnd()%2?0xf7b6cc:0xffd9e4):season==3?(rnd()%3?0xe0722c:0xd9a520):0x9cbf3c);}
  static float tw=0,snowT=0;snowT+=dt;if((season==0&&wxReal<0&&fmodf(snowT,600.f)<420)||wxReal==4){tw-=dt;while(tw<0){tw+=42.f/W;float l=5+rf()*3;part(6,(float)ri(-10,W),(float)(HH-ri(90,190)),3+rf()*5,17+rf()*7,l,rnd()%5<2?1:rnd()%4==0?2:0);}}
  if(tb<0){tb=20+rf()*40;if(!night){float y=(float)(HH-ri(130,180));if(season==3){y-=20;for(int k=0;k<7;k++){int q=(k+1)/2;part(4,-8.f-q*13,y+(k&1?q:-q)*7.f,34,0,(W+110)/34.f);}}else for(int k=0;k<ri(1,3);k++)part(4,-8.f-k*16,y+ri(-7,7),38,rf()*3-1.5f,(W+60)/38.f);}}
  if(tf<0&&night&&season&&season<3&&rain<.1f){tf=(season==2?130.f:600.f)/W;part(3,(float)ri(0,W),(float)(HH-ri(8,64)),rf()*8-4,rf()*5-3,5,0xd8ff70);}
  for(size_t i=0;i<parts.size();){auto&p=parts[i];p.t+=dt;p.x+=p.vx*dt;p.y+=p.vy*dt;if(p.type==5)p.vy+=90*dt;if(p.type==0){p.x+=sinf(p.t*1.6f+p.vx*3)*6*dt*p.t;p.vy*=1-.12f*dt;}if(p.type==1||p.type==6)p.x+=sinf(p.t*(p.type==6?1.7f:4)+p.vy)*3*dt;if(p.type==10&&p.t>p.life){p.type=11;p.t=0;p.vx=p.vy=0;p.life=.28f;i++;continue;}if(p.type==12){p.vx+=sinf(p.t*2.3f+p.life+p.c%7)*22*dt;p.vy=sinf(p.t*3.1f+p.c%5)*9;}if(p.t>p.life||((p.type==1||p.type==6)&&p.y>HH-5)){if(p.lx!=-9999)gone.push_back({p.lx,p.ly});else if(p.type>=14){gone.push_back({(int)p.x,(int)p.y});gone.push_back({(int)p.x,(int)p.y+5});}parts[i]=parts.back();parts.pop_back();}else i++;}
  for(size_t i=0;i<floats.size();){floats[i].life-=dt;floats[i].y-=6*dt;if(floats[i].life<=0)floats.erase(floats.begin()+i);else i++;}
}
// senin koylun: kare no 0-35 yuruyus, 36 oturma, 37-42 cekic
static int heroF(const Npc&n){if(n.act==A_SIT)return 36;if(n.act==A_HAMMER){float p=fmodf(n.an,.7f)/.7f;return 37+(p<.2f?5:p<.35f?4:p<.5f?3:p<.6f?1:0);}return n.dir*9+(n.act==A_WALK?1+(int)(n.an*n.spd/3.9f)%8:0);}
static void drawHero(int f,int x,int y){int L[5]={look.body?S_hsk1_0:S_hsk0_0,look.body?S_hfx1_0:S_hfx0_0,look.body?S_hpa1_0:S_hpa0_0,look.body?S_hsh1_0:S_hsh0_0,S_hr0_0+look.hair*(S_hr1_0-S_hr0_0)};
  if(f>=37)blit(fb,S_htbg_0+f-37,x,y); static const int O[4][2]={{1,0},{-1,0},{0,1},{0,-1}};for(int k:{0,4})for(auto&o:O)blitSil(L[k]+f,x+o[0],y+o[1]);
  blitTint(L[0]+f,x,y,SKINC[look.skin]);blit(fb,L[1]+f,x,y);blitTint(L[2]+f,x,y,CLOTHC[look.pants]);blitTint(L[3]+f,x,y,CLOTHC[look.shirt]);blitTint(L[4]+f,x,y,HAIRC[look.hairC]); if(f>=37)blit(fb,S_htfg_0+f-37,x,y);}
static int npcSpr(const Npc&n){int f; if(n.own==1)return heroF(n);if(n.own==7){f=n.act==A_WALK?1+(int)(n.an*n.spd/3.9f)%8:0;return S_sw_0_0+n.dir*9+f;}if(n.own==6){int k=n.v%4;if(n.act==A_HAMMER){float p=fmodf(n.an,.7f)/.7f;f=p<.2f?5:p<.35f?4:p<.5f?3:p<.6f?1:0;return S_eh0_0_0+k*(S_eh1_0_0-S_eh0_0_0)+n.dir*6+f;}f=n.act==A_WALK?1+(int)(n.an*n.spd/3.9f)%8:0;return S_ew0_0_0+k*(S_ew1_0_0-S_ew0_0_0)+n.dir*9+f;}if(n.kind>2){static const int B[4]={S_cow_0_0_0,S_sheep_0_0_0,S_horse_0_0_0,S_chick_0_0_0};int d=n.dir==3;if(n.kind==5)return B[2]+d*3+(n.act==A_WALK?(int)(n.an*5)%3:1);bool e=n.act==A_SLEEP;return B[n.kind-3]+(e?8:0)+d*4+(n.act==A_WALK?(int)(n.an*5)%4:e?(std::min)(3,(int)(n.an*4))-(n.an>1?(int)(n.an*2)%2:0):0);}if(n.kind){int base=n.kind==1?(n.v&1?S_cat1_0_0:S_cat0_0_0):(n.v&1?S_dog1_0_0:S_dog0_0_0);if(n.act==A_SLEEP)return n.kind==1?(n.v&1?S_cat1_sleep:S_cat0_sleep):(n.v&1?S_dog1_sleep:S_dog0_sleep);f=n.act==A_WALK?(int)(n.an*7)%3:0;return base+n.dir*3+f;}
  static const int AX[3]={S_axe0_0_0,S_axe1_0_0,S_axe2_0_0},HM[3]={S_hammer0_0_0,S_hammer1_0_0,S_hammer2_0_0};
  if(n.act==A_CHOP||n.act==A_HAMMER){bool c=n.act==A_CHOP;float p=fmodf(n.an,c?.9f:.7f)/(c?.9f:.7f);f=p<.12f?5:p<.2f?5:p<.35f?4:p<.5f?3:p<.6f?1:0;return (c?AX:HM)[n.v]+n.dir*6+f;}
  int w0=S_w0_0_0+n.v*(S_w1_0_0-S_w0_0_0); if(n.v>=1&&n.v<3)w0=n.v==1?S_w1_0_0:S_w2_0_0; else if(n.v>=3)w0=S_w3_0_0+(n.v-3)*(S_w4_0_0-S_w3_0_0);
  if(n.act==A_SIT){static const int SI[NPC_N]={S_s0,S_s1,S_s2,S_s3,S_s4,S_s5,S_s6,S_s7,S_s8,S_s9,S_s10,S_s11};return SI[n.v];}
  f=n.act==A_WALK?1+(int)(n.an*n.spd/3.9f*(n.busy&&working?1.3f:1))%8:0;return w0+n.dir*9+f;}
static void scaffold(){for(auto&s:sites){const Rc&q=s.r;if(q.l-4>=clip.r||q.r+4<=clip.l)continue;int l=q.l+2,r=q.r-3,b=q.b,t=q.t+(int)((q.b-q.t)*(1-siteP(s)))-12; if(r-l>125)r-=14; t=(std::max)(t,q.t-4);if(b-t<16)t=b-16;
  auto post=[&](int x){rect(x,t,3,b-t,0x4a2d17);rect(x+1,t,1,b-t,0xb07d45);}; for(int k=0;k<=3;k++)post(l+(r-l-3)*k/3);
  for(int y=b-20;y>t;y-=22){rect(l-3,y,r-l+6,3,0x4a2d17);rect(l-2,y,r-l+4,2,0xb98548);}}}
static void clockHands(int x,int y){SYSTEMTIME s;GetLocalTime(&s);auto hand=[&](float a,int len,u32 c){for(int k=0;k<len*2;k++)rect((int)floorf(x+sinf(a)*k/2.f+.5f),(int)floorf(y-cosf(a)*k/2.f+.5f),1,1,c);};float m=s.wMinute/60.f;hand((s.wHour%12+m)*.5236f,6,0x1d131e);hand(m*6.2832f,9,0x41303a);rect(x-1,y-1,2,2,0x8a6a2c);}
static const u32 BULB[5]={0xff5a4a,0xffd14a,0x58d068,0x4aa8ff,0xff8ad0};
static void bulb(int x,int y,u32 c,bool on,bool tiny=false){if(night&&on){rect(x-1,y-1,tiny?3:4,tiny?3:4,c,70,true);rect(x,y,tiny?1:2,tiny?1:2,c,255,true);rect(x,y,1,1,0xfff6dc,170,true);}else rect(x,y,tiny?1:2,tiny?1:2,c,on?255:150);}
static int blink(){return (int)(simT/1.6f);}
static int wireY(int a,int b,int x){float t=(x-a)/(float)(b-a);return HH-53+(int)(4*t*(1-t)*(swP==1||swP==2?13.4f:12));}
static void garland(){for(size_t k=0;k+1<lampX.size();k++){int a=lampX[k]+3,b=lampX[k+1]-3;if(b<=clip.l||a>=clip.r)continue;for(int x=a;x<b;x++)rect(x,wireY(a,b,x),1,1,0x2b2430,200);int n=0;for(int x=a+7;x<b-3;x+=11,n++){int y=wireY(a,b,x)+1;
    if(season==1){static const u32 F[4]={0xf9b8d0,0xfff4f0,0xffe27a,0xc9a8f4};if(n&1){rect(x-1,y,3,1,F[n/2%4]);rect(x,y-1,1,3,F[n/2%4]);rect(x,y,1,1,0xf2b03a);rect(x+2,y-1,2,1,0x6aa84a);}else bulb(x,y,0xffcf7a,true);}
    else if(season==2){static const u32 F[5]={0xe8554a,0xf6c344,0x4fae6a,0x4a90d8,0xf58a3c};if(n&1)bulb(x,y,0xffcf7a,true);else for(int q=0;q<5;q++){int w=5-q;rect(x-w/2+(swP>1&&q>2?1:0),y-1+q,w,1,q?F[n/2%5]:mul(0xff000000|F[n/2%5],300)&0xffffff);}}
    else if(season==3){if(n%3==1){rect(x-1,y,3,2,0xd8641f);rect(x,y-1,1,4,0xe2a032);}else bulb(x,y,n%3?0xff9a3c:0xffc45a,true);}
    else bulb(x,y,BULB[n%5],(n+blink())%3!=0);}}}
static void drawXmas(int x,int y){const Spr&s=SPR[S_p_b];for(int k=0;k<70;k++){u32 h=hsh(k,411);int i=(int)(h%s.w),j=8+(int)((h>>8)%(s.h-16));auto op=[&](int a,int b){return a>=0&&a<s.w&&(ATL[(s.y+b)*ATLAS_W+s.x+a]>>24)>=250;};if(!op(i-2,j)||!op(i+2,j)||!op(i,j+2))continue;if((k&1)==0)continue;bulb(x-s.ax+i,y-s.ay+j,BULB[k/2%5],(k/2+blink())%3!=0);}
  int tx=x,ty=y-s.ay-1;rect(tx-1,ty-3,3,7,0xffd14a,255,night);rect(tx-3,ty-1,7,3,0xffd14a,255,night);rect(tx,ty,1,1,0xfff6dc,255,night);}
static void drawSign(int x,int y){int w=nameT.w+12,h=nameT.h+5,l=x-w/2,t=y-h-11;for(int px:{l+5,l+w-8}){rect(px,t+h,3,11,0x3a2414);rect(px+1,t+h,1,11,0x8a5a30);}
  rect(l,t,w,h,0x3a2414);rect(l+1,t+1,w-2,h-2,0xa9713c);rect(l+1,t+1,w-2,1,0xd09a5c);rect(l+1,t+h/2,w-2,1,0x94602f);rect(l+1,t+h-2,w-2,1,0x7c4d26);
  for(int j=0;j<nameT.h;j++)for(int i=0;i<nameT.w;i++)if(nameT.m[j*nameT.w+i]){rect(l+7+i,t+3+j,1,1,0x4a2c14);}for(int j=0;j<nameT.h;j++)for(int i=0;i<nameT.w;i++)if(nameT.m[j*nameT.w+i])rect(l+6+i,t+2+j,1,1,0xfff0cc);
  if(season==0)for(int i=-1;i<=w;i++){int d=2+(int)(hsh(i/3,9)%3);rect(l+i,t-2,1,d,0xeef4fc);}}
static void drawRepo(const Txt&n,int x,int y,int plot,bool mk=false){static const u32 F[PLOT_N]={0x8e3f33,0x596b2a,0x6b4524,0x2f5c98,0x2c6a4b,0x66568f,0x55555f,0x8a6220,0x596b2a,0x8e3f33,0x2f5c98,0x6b4524,0x2c6a4b};u32 fr=F[plot%PLOT_N];int w=n.w+6,h=n.h+2,l=x-w/2,t=y-h-7;rect(x-1,t+h,3,7,0x3a2414);rect(x,t+h,1,7,0x8a5a30);rect(l-1,t-1,w+2,h+2,0x24170f);rect(l,t,w,h,fr);rect(l+1,t+1,w-2,h-2,0xeed9ac);rect(l+1,t+1,w-2,1,0xfbeecb);rect(l+1,t+h-2,w-2,1,0xc9a970);
  for(int j=0;j<n.h;j++)for(int i=0;i<n.w;i++)if(n.m[j*n.w+i])rect(l+3+i,t+1+j,1,1,0x3a2010); if(season==0)for(int i=0;i<w;i++)rect(l+i,t-1,1,1+(int)(hsh(i/3,x)%2),0xeef4fc);
  if(mk){int X=l+w-4,Y=t-6;rect(X-1,Y,9,9,0x2a1408);rect(X,Y-1,7,11,0x2a1408);rect(X,Y,7,9,0xf2a03a);rect(X,Y,7,2,0xffc868);rect(X+3,Y+2,1,3,0x3a1c08);rect(X+3,Y+6,1,1,0x3a1c08);}}
static void flameAt(int id,int x,int y,float z){const Spr&q=SPR[id];int w=(int)(q.w*z),h=(int)(q.h*z),l=x-(int)(q.ax*z),t=y-(int)(q.ay*z);
  int a=(std::max)(0,clip.l-l),b=(std::min)(w,clip.r-l),iz=(int)(65536/z);
  for(int j=(std::max)(0,clip.t-t);j<h&&t+j<clip.b;j++){const u32*r=&ATL[(q.y+(std::min)((int)q.h-1,j*iz>>16))*ATLAS_W+q.x];u32*o=&fb[(t+j)*W+l];u8*e=&em[(t+j)*W+l];for(int i=a;i<b;i++){u32 c=r[(std::min)((int)q.w-1,i*iz>>16)];if((c>>24)>127){o[i]=c|0xff000000;e[i]=1;}}}}
// meydan atesi: tas halka, capraz odunlar, uc alev
static void stone(int x,int y,int k){u32 c=k%3==0?0x8d8a86:k%3==1?0x77736f:0x9a958c;rect(x-4,y-5,9,5,0x2a2624);rect(x-3,y-6,7,7,0x2a2624);rect(x-3,y-5,7,5,c);rect(x-2,y-5,4,1,0xb8b3a8);rect(x-3,y-1,7,1,0x55514d);}
static void pit(int x,int y){for(int k=-2;k<=2;k++)stone(x+k*9,y-7+abs(k),k+7);rect(x-20,y-6,41,5,0x2b211b);
  for(int k=0;k<18;k++){int h=k*5/9;rect(x-19+k,y-5-h,2,5,0x2b1a10);rect(x+18-k,y-5-h,2,5,0x2b1a10);}
  for(int k=0;k<17;k++){int h=k*5/9;rect(x-18+k,y-4-h,1,3,0x7a4f2c);rect(x-18+k,y-4-h,1,1,0xa8744a);rect(x+18-k,y-4-h,1,3,0x6a4325);rect(x+18-k,y-4-h,1,1,0x96663e);}}
static void pitFront(int x,int y){for(int k=-3;k<=3;k++)stone(x+k*8,y+4-abs(k)*(abs(k)>2?2:1),k+5);}
static void bigFire(int x,int y){float g=fState==2?.85f:fHold?.2f:fProg,z=1.5f+1.05f*g,s=1.05f+.85f*g;int f=(int)(simT*8),o=(int)(8+5*g);
  flameAt(S_fire0+(f+2)%5,x-o,y-3,s);flameAt(S_fire0+(f+3)%5,x+o,y-3,s*.93f);flameAt(S_fire0+f%5,x,y-1,z);}
static void stool(int x,int y){rect(x-11,y-9,22,9,0x2b1a10);rect(x-10,y-8,20,7,0x7a4f2c);rect(x-10,y-8,20,2,0x9c6b3e);rect(x-10,y-4,20,1,0x5c3a20);rect(x-10,y-7,3,5,0xd9b47c);rect(x-9,y-5,1,1,0x9c6b3e);}
// atese en yakin oturanlar cubukta marsmelov kizartir
static void stick(int x,int y){int d=x<hearthX?1:-1;for(int k=0;k<15;k++)rect(x+d*(7+k),y-13-k/4,1,1,0x5c3a20);rect(x+d*22-2,y-19,5,5,0x3a2a20);rect(x+d*22-1,y-18,3,3,0xfff1dc);}
static void book(int x,int y){int k=(int)(simT/7)&1;rect(x-7,y-17,14,8,0x2b1a10);rect(x-6,y-16,12,6,0xb5483a);rect(x-5,y-16,5,5,0xf6ead0);rect(x+1,y-16,4,5,0xfdf5e0);rect(x-4,y-14+k,3,1,0xb8a58a);rect(x+1,y-15+k,3,1,0xb8a58a);}
// sarmasik: yalnizca evin dolu pikselleri ustunde tirmanir
static void vines(const Obj&o){const Spr&q=SPR[o.spr];int l=o.x-q.ax,t=o.y-q.ay;static const u32 C[4][4]={{0x5a4634,0x6b5540,0x4a3a2c,0xe6eef4},{0x3f7a34,0x5a9a42,0x2f5f2c,0x8cc05a},{0x35702f,0x4f8f3a,0x285428,0x76ab48},{0xa8432a,0xc9632c,0x7d3022,0xdd8f3a}};const u32*c=C[season&3];
  auto leaf=[&](int x,int y,int w,int h,u32 k){for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)if(i>=0&&j>=0&&i<q.w&&j<q.h&&(ATL[(q.y+j)*ATLAS_W+q.x+i]>>24)>=250)rect(l+i,t+j,1,1,k);};
  for(int k=0;k*7<q.w-4;k++){u32 h=hsh(k+o.x,o.spr*7+5);float e=fabsf(k*7-q.w*.5f)/(q.w*.5f);int x=3+k*7+(int)(h%4),top=(int)(q.h*(.32f+.42f*e+((h>>8)%22)/100.f));
    for(int s=0;s<top;s++){int y=q.h-2-s;u32 r=hsh(s+k*97,o.x+3);if(s%5==0)x+=(int)(r%3)-1;leaf(x,y,1,1,c[2]);if(r%3==0&&(season||r%9==0)){int d=(r>>5)&1?1:-3;leaf(x+d,y-1,3,3,c[2]);leaf(x+d,y-1,3,2,c[(r>>7)&1]);leaf(x+d+(int)((r>>9)%2),y-1,1,1,c[3]);}}}}
static int bobK(){return (int)(simT/1.4f);} static int bob(const Obj&o){return (bobK()+o.x/50)&1;}
static void drawObj(const Obj&o){fx={o.kind!=1,o.back,o.y,o.kind==2?-1:o.spr};fx.v=hsh(o.x,91)>>4;if(o.kind==12||o.kind==13||o.kind==16){if(o.kind==16&&o.spr<=S_d_st4)fx.lv=(int)o.seed;blit(fb,o.spr,o.x,o.kind==12?o.y-(int)o.seed:o.y+(o.kind==13?bob(o):0));fx.on=false;return;}if(o.kind==11||o.kind==17||o.kind==14||o.kind==15){fx.on=false;if(o.kind==14)mill(o.x);else if(o.kind==15)beam(o.x);else fence(o.x,o.y,(int)o.seed);return;}if(o.kind>8){fx.on=false;if(o.kind==9)stool(o.x,o.y+1);else{pit(o.x,o.y);if(!fState)pitFront(o.x,o.y);}return;}if(o.kind==8){drawDeco((int)o.seed,o.x,o.y);fx.on=false;return;}if(o.kind==0&&isSway(o.spr)){int q=(swD+(int)(hsh(o.x,3)%4))&3;fx.s1=q==1||q==2;fx.s2=q==2||q==3;}switch(o.kind){case 7:if(o.seed<signT.size())drawRepo(signT[o.seed],o.x,o.y,(int)o.seed,o.seed<markH.size()&&markH[o.seed]);break;case 5:drawSign(o.x,o.y);break;case 6:blit(fb,o.spr,o.x,o.y);drawXmas(o.x,o.y);break;case 1:if(fState&&o.x==hearthX)bigFire(o.x,o.y),pitFront(o.x,o.y);else blit(fb,S_fire0+(int)(simT*8)%5,o.x,o.y,1,true);break;case 2:blit(fb,S_fount0+(int)(simT*5+o.x)%3,o.x,o.y-(int)o.seed);break;case 3:blit(fb,o.spr,o.x,o.y,o.rev);clockHands(o.x,o.y-CLK);break;default:noLit=o.dark;blit(fb,o.spr,o.x,o.y,o.rev,false,o.seed);noLit=false;if(o.dark){fx.on=false;vines(o);}}fx.on=false;}
// duran nesneler arka plana bir kez cizilir; her karede yalnizca canlilar, ates, su ve isiklar cizilir
static const int SK=4,SH=120; static std::vector<u32> sw[SK]; static std::vector<u8> swE[SK],swB;
static bool isSway(int id){return isTree(id)||id==S_bedred||id==S_bedblue||id==S_bedwhite||id==S_bedpurple||id==S_bedorange||id==S_potsun;}
static void icicles(const Obj&o){if(season)return;float f=o.spr==S_b_coral||o.spr==S_b_tan?.345f:o.spr==S_b_lilac||o.spr==S_b_gold?.48f:0;if(f==0||o.rev<1)return;const Spr&s=SPR[o.spr];int y=o.y-s.ay+(int)(s.h*f)+2;for(int i=3;i<s.w*6/10;i+=2+(int)(hsh(i,o.spr)%4)){int h=2+(int)(hsh(i,77+o.spr)%5);rect(o.x-s.ax+i,y,1,h,0xe6f2ff);rect(o.x-s.ax+i,y,2,h/2,0xc4dcf4);}}
static bool isStatic(const Obj&o){return (o.kind==0||o.kind==3||o.kind==7||o.kind==8||o.kind==9||o.kind==11||o.kind==12||o.kind==16)&&o.y<=HH-8;}
static void bakeObjs(){if(bg.size()!=fb.size())return;std::vector<u32> b0=bg;std::vector<u8> e0=bgEm;bool flat=dayFlat();
  int bw=(W+31)/32,bh=(HH+31)/32;swB.assign(bw*bh,0);for(auto&o:objs)if(isStatic(o)&&isSway(o.spr)){const Spr&s=SPR[o.spr];for(int y=(std::max)(0,o.y-s.ay)>>5;y<=(o.y-s.ay+s.h*6/10)>>5&&y<bh;y++)for(int x=(std::max)(0,o.x-s.ax)>>5;x<=(o.x-s.ax+s.w)>>5&&x<bw;x++)swB[y*bw+x]=1;}
  for(int k=SK-1;k>=0;k--){bg=b0;bg.swap(fb);em=e0;clip={0,0,W,HH};swD=k;for(auto&o:objs)if(isStatic(o)){drawObj(o);icicles(o);}
    for(int i=0;i<W*HH;i++)if(fb[i]>>24){if(!flat&&!em[i])fb[i]=litPx(fb[i],i%W,i/W);em[i]=1;} // duranlar isigiyla birlikte pisirilir
    bgEm=em;bg.swap(fb);if(k)sw[k].assign(bg.begin()+(HH-SH)*W,bg.end());if(k)swE[k].assign(bgEm.begin()+(HH-SH)*W,bgEm.end());}}
static void drawText(const Txt&t,int x,int y,u32 c,bool box){if(box){rect(x-7,y-5,t.w+14,t.h+10,0x2b1a10,255,true);rect(x-6,y-4,t.w+12,t.h+8,0xb98a52,255,true);rect(x-5,y-3,t.w+10,t.h+6,0xf1dfb4,255,true);}
  auto px=[&](int dx,int dy,u32 k){for(int j=0;j<t.h;j++){int Y=y+j+dy;if(Y<clip.t||Y>=clip.b)continue;for(int i=0;i<t.w;i++)if(t.m[j*t.w+i]){int X=x+i+dx;if(X>=clip.l&&X<clip.r){fb[Y*W+X]=k|0xff000000;em[Y*W+X]=1;}}}};
  if(!box)for(int k=0;k<9;k++)if(k!=4)px(k%3-1,k/3-1,0x24160e);px(0,0,c);}
// "seni bekliyor" bayragi: k 1 is bitti, 2 onay bekliyor
struct Flag{int x,y,k;}; static std::vector<Flag> flagV;
static void drawFlag(const Flag&f){rect(f.x-1,f.y-25,3,26,0x2a1a12,255,true);rect(f.x,f.y-24,1,24,0xc79a62,255,true);rect(f.x-1,f.y-27,3,3,0xffd98a,255,true);u32 c=f.k==2?0xf08a2c:0x4faa4a,d=f.k==2?0xb8581a:0x2f7a38,w=0xfff8e6;
  auto wv=[&](int i){return (int)(sinf((int)(simT*12)*.5f-i*.45f)*1.6f*(i/17.f)+.5f);};for(int i=0;i<19;i++){int y=f.y-25+wv(i);rect(f.x+2+i,y-1,1,15,0x2a1a12,255,true);if(i<18){rect(f.x+2+i,y,1,13,c,255,true);rect(f.x+2+i,y+11,1,2,d,255,true);}}
  auto p=[&](int i,int j,int h){rect(f.x+2+i,f.y-25+wv(i)+j,1,h,w,255,true);};if(f.k==2){for(int i=8;i<10;i++){p(i,2,5);p(i,8,2);}}else{static const int Y[9]={5,6,7,8,7,6,5,4,3};for(int i=0;i<9;i++)p(i+5,Y[i]-1,2);}}
static void roofFlag(int spr,int x,int by,int k){const Spr&q=SPR[spr];int y=0;while(y<q.h-1&&(ATL[(q.y+y)*ATLAS_W+q.x+q.ax]>>24)<250)y++;flagV.push_back({x,by-q.ay+y+3,k});}
static Txt tip; static int tipX=0,tipY=0; static bool tipOn=false;
// --- kare: yalnizca degisen 32px bloklar yeniden cizilir ------------------
static std::vector<u8> dNow,dPrev; static int BW,BH; static bool full=true; static std::vector<Rc> dirty;
static void mark(int x,int y,int w,int h){int l=(std::max)(0,x>>5),r=(std::min)(BW-1,(x+w-1)>>5),t=(std::max)(0,y>>5),b=(std::min)(BH-1,(y+h-1)>>5);for(int j=t;j<=b;j++)for(int i=l;i<=r;i++)dNow[j*BW+i]=1;}
static void markSpr(int id,int x,int y){const Spr&s=SPR[id];mark(x-s.ax,y-s.ay,s.w,s.h);}
// pencerelerde mum titremesi ve perdenin arkasindan gecen biri
static void candle(const Rc&r){if(!night)return;for(size_t k=0;k<wins.size();k++){auto&w=wins[k];bool who=(int)k==whoW;if(!w.dim&&!who)continue;int l=(std::max)(w.r.l,r.l),R=(std::min)(w.r.r,r.r),t=(std::max)(w.r.t,r.t),b=(std::min)(w.r.b,r.b);int ww=w.r.r-w.r.l+10,cx=w.r.l-5+(int)((whoD?whoT:1-whoT)*ww),ht=w.r.b-(w.r.b-w.r.t)*3/4;
    for(int y=t;y<b;y++)for(int x=l;x<R;x++){u32&p=fb[y*W+x];if(((p>>16)&255)<240||(p&255)>150||!em[y*W+x])continue;int m=256-w.dim;if(who){int d=abs(x-cx);if((y>=ht&&y<ht+4&&d<=1)||(y>=ht+4&&d<=3))m=m*130>>8;}if(m<256)p=mul(p,m);}}}
// gokte, koyun arkasinda kalan isiklar: gokkusagi ve kutup isigi (bos piksellerin altina eklenir)
static void sky(const Rc&r){if(bow<.02f&&auro<.02f)return;auto put=[&](int x,int y,int A,int R,int G_,int B){u32&p=fb[y*W+x];u32 q=255-(p>>24);if(!q||A<2)return;A=A*(int)q/255;if((p>>24)<60)em[y*W+x]=1;p+=(u32)A<<24|(u32)(R*A/255)<<16|(u32)(G_*A/255)<<8|(u32)(B*A/255);};
  if(bow>=.02f){static const u32 C[7]={0xff5a5a,0xff9a42,0xffe05a,0x6ed46a,0x58b4ff,0x6a7cf0,0xb478ea};float cx=W>700?W*.5f:W*.6f,cy=HH+46.f;for(int y=r.t;y<(std::min)(r.b,HH-30);y++)for(int x=r.l;x<r.r;x++){float dx=x-cx,dy=y-cy,d2=dx*dx+dy*dy;if(d2<228.f*228||d2>=256.f*256)continue;float q=(256-sqrtf(d2))/4;int k=(std::min)(6,(int)q);float e=(std::min)(1.f,(std::min)(q,7-q)*1.2f),f=(std::min)(1.f,(HH-30-y)/90.f);u32 c=C[k];put(x,y,(int)(112*bow*e*f),c>>16&255,c>>8&255,c&255);}}
  if(auro>=.02f){float dk=env[0]*.3f+env[1]*.59f+env[2]*.11f;dk=(std::max)(.25f,1-dk);float t=simT;for(int x=r.l;x<r.r;x++){float ed=(std::min)(1.f,(std::min)(x,W-x)/90.f);for(int k=0;k<2;k++){float y0=HH-(k?176.f:150.f)+16*sinf(x*.012f+t*.21f+k*2)+7*sinf(x*.033f-t*.33f),I=(.45f+.55f*sinf(x*.019f-t*.27f+k*3))*(.8f+.2f*sinf(x*.22f+t*.9f));if(I<=.05f)continue;float H=(k?58:72)*(.7f+.3f*sinf(x*.05f+t*.4f));
      for(int y=(std::max)(r.t,(int)(y0-H));y<(std::min)((float)r.b,y0+8);y++){float q=(y0-y)/H,a=q<0?1+q*H/8:(1-q)*(1-q);if(a<=0)continue;float m=(std::max)(0.f,(std::min)(1.f,q*1.5f));put(x,y,(int)(175*auro*dk*I*a*ed),(int)(80+90*m),(int)(245-120*m),(int)(170+60*m));}}}}}
static void umbrella(int x,int y,int v){static const u32 C[6]={0xd8504a,0xe8b53a,0x4a8ad0,0x5aa860,0x9a6ac0,0xe88a4a};u32 c=C[v%6];rect(x+6,y-40,1,16,0x3a2a20);static const int H_[7]={3,7,9,10,11,11,11};for(int j=0;j<7;j++){rect(x+6-H_[j]-1,y-50+j,H_[j]*2+3,1,0x2a1a18);rect(x+6-H_[j],y-50+j,H_[j]*2+1,1,j<2?mul(0xff000000|c,310)&0xffffff:c);rect(x+6-H_[j]/3,y-50+j,1,1,mul(0xff000000|c,190)&0xffffff);rect(x+6+H_[j]/3,y-50+j,1,1,mul(0xff000000|c,190)&0xffffff);}for(int k=-9;k<=9;k+=6)rect(x+6+k,y-43,3,1,0x2a1a18);rect(x+6,y-52,1,2,0x2a1a18);}
#include "xworld.h"
struct Was{int x,y,s,k;};static std::vector<Was> seenN;static std::vector<u8> dX;
static void frame(){
  BW=(W+31)/32;BH=(HH+31)/32; dNow.assign(BW*BH,0); if(dPrev.size()!=dNow.size()){dPrev.assign(BW*BH,1);}
  if(swMark){swMark=false;if(swB.size()==dNow.size())for(size_t i=0;i<swB.size();i++)dNow[i]|=swB[i];if(lampX.size()>1)mark(lampX[0],HH-55,lampX.back()-lampX[0],20);}
  for(int k:winMark)if(k<(int)wins.size()){auto&z=wins[k].r;mark(z.l,z.t,z.r-z.l,z.b-z.t);}winMark.clear();for(auto&q:printMark)mark(q.first-4,q.second-3,8,5);printMark.clear();
  static int bk=-1;if(bk!=blink()){bk=blink();if(season==0){if(lampX.size()>1)mark(lampX[0],HH-55,lampX.back()-lampX[0],18);for(auto&o:objs)if(o.kind==6)markSpr(o.spr,o.x,o.y);}}
  static int fk=-1,wk=-1; int f=(int)(simT*8),w=(int)(simT*5); for(auto&o:objs)if((o.kind==1&&f!=fk)||(o.kind==2&&w!=wk)){if(o.kind==1){if(fState&&o.x==hearthX)mark(o.x-58,o.y-104,116,112);else mark(o.x-10,o.y-34,20,36);}else markSpr(S_fount0,o.x,o.y-(int)o.seed);}; fk=f;wk=w;
  {static int fw=-1;int k=(int)(simT*12);if(k!=fw){fw=k;for(auto&g:flagV)mark(g.x-2,g.y-30,26,33);}}
  for(auto&o:objs)if(o.kind>12&&o.kind<16){static int bk2=-1,mk2=-1,lk2=-1;if(o.kind==13){if(bk2!=bobK()){bk2=bobK();for(auto&p:objs)if(p.kind==13){const Spr&s=SPR[p.spr];mark(p.x-s.ax,p.y-s.ay,s.w,s.h+1);}}}else if(o.kind==14){if(mk2!=millK()){mk2=millK();mark(o.x-48,millY()-48,97,97);}}else if(lk2!=beamK()){lk2=beamK();mark(o.x-152,lampY()-20,304,40);}}
  if(focMark){focMark=false;mark(hearthX-60,HH-126,120,34);}{static int kb=0;int k=(int)(simT/7)&1;if(fState==1&&k!=kb){kb=k;mark(hearthX-54,HH-30,24,26);}}
  bool um=rain>.25f;static bool umb=false;if(skyMark){skyMark=false;mark(0,HH-256,W,226);}
  {if(pud.empty()||pud.back().first>W){pud.clear();for(int k=0;k*97+50<W-30;k++)pud.push_back({50+k*97+(int)(hsh(k,71)%50),HH-3-(int)(hsh(k,72)%5)});}int q=(int)(wet*8+.99f);if(q!=wetS||wet>.9f&&0){wetS=q;for(auto&p:pud)mark(p.first-14,p.second-3,28,7);}}
  struct D{float y;int i;int s;};static std::vector<D> ds;ds.clear(); 
  dX.assign(BW*BH,0);dNow.swap(dX); // buradan sonrasi yalnizca degisince isaretlenir: eski yer + yeni yer
  if(seenN.size()!=npc.size())seenN.assign(npc.size(),{0,0,-1,0}),full=true;
  auto mn=[&](const Npc&n,int x,int y,int s,int k){if(n.own==1)mark(x-30,y-56,60,64);else markSpr(s,x,y);if(k&1)mark(x-8,y-54,30,34);if(k&2)mark(x-18,y-40,36,20);if(k&4)mark(x-16,y-48,32,48);};
  for(size_t i=0;i<npc.size();i++){auto&n=npc[i];Was c={(int)n.x,(int)n.y,-1,0},&o=seenN[i];if(n.act!=A_HOME){c.s=npcSpr(n);c.k=(um&&!n.kind?1:0)|(n.carry?2:0)|(cheerT>0?4:0);ds.push_back({n.y,(int)i,c.s});}
    if(c.x==o.x&&c.y==o.y&&c.s==o.s&&c.k==o.k&&!(c.k&4))continue;if(o.s>=0)mn(n,o.x,o.y,o.s,o.k);if(c.s>=0)mn(n,c.x,c.y,c.s,c.k);o=c;}
  for(auto&g:gone)mark(g.first-4,g.second-4,8,8);gone.clear();
  static float slow=0;bool step=full||simT-slow>.028f||simT<slow;if(step)slow=simT;
  for(auto&p:parts)if((p.type==6||p.type==1)&&(step||p.lx==-9999)){int x=(int)p.x,y=(int)p.y,k=p.type==1?(int)(p.t*5+p.vy)&3:(int)((std::min)(1.f,p.t*.8f)*8);if(x==p.lx&&y==p.ly&&k==p.lk)continue;if(p.lx!=-9999)mark(p.lx-4,p.ly-4,8,8);mark(x-4,y-4,8,8);p.lx=x;p.ly=y;p.lk=k;}
  dNow.swap(dX);
  for(auto&p:parts)if(p.type!=6&&p.type!=1){int r=p.type==13?22:p.type==15?9:p.type==10?11:p.type==12?5:p.type==4?9:p.type==0?9:p.type==7?5:p.type==9?5:p.type==17?7:p.type==18?9:4;mark((int)p.x-r,(int)p.y-r,r*2,r*2);} for(auto&q:floats)mark((int)q.x-2,(int)q.y-2,q.t.w+4,q.t.h+4); if(tipOn)mark(tipX-8,tipY-6,tip.w+16,tip.h+12);xMark();
  std::sort(ds.begin(),ds.end(),[](const D&a,const D&b){return a.y<b.y;});
  for(size_t i=0;i<dX.size();i++)dPrev[i]|=dX[i];
  dirty.clear(); if(full)dirty.push_back({0,0,W,HH}); else for(int j=0;j<BH;j++)for(int i=0;i<BW;i++)if(dNow[j*BW+i]||dPrev[j*BW+i]){int k=i;while(k<BW&&(dNow[j*BW+k]||dPrev[j*BW+k]))k++;Rc r={i*32,j*32,(std::min)(W,k*32),(std::min)(HH,j*32+32)};if(!dirty.empty()&&dirty.back().l==r.l&&dirty.back().r==r.r&&dirty.back().b==r.t)dirty.back().b=r.b;else dirty.push_back(r);i=k;}
  for(auto&r:dirty){clip=r;for(int y=r.t;y<r.b;y++){int q=y-(HH-SH);bool sv=q>=0&&!sw[swP].empty();memcpy(&fb[y*W+r.l],sv?&sw[swP][q*W+r.l]:&bg[y*W+r.l],(r.r-r.l)*4);memcpy(&em[y*W+r.l],sv?&swE[swP][q*W+r.l]:&bgEm[y*W+r.l],r.r-r.l);}
    sky(r);xSky(r);candle(r);if(wet>.02f)for(auto&q:pud){for(int j=-2;j<=2;j++){int w=(int)(12*sqrtf(1-j*j/6.5f)*(.5f+.5f*wet));rect(q.first-w,q.second+j,w*2,1,night?0x5a6a94:0x9cc0de,(int)(110*wet));}rect(q.first-5,q.second-1,6,1,0xf0f8ff,(int)(130*wet));}
    for(auto&q:prints){rect((int)q.x-1,(int)q.y,2,1,0x5f7396,(int)(120*(std::min)(1.f,q.t/6)));}
    size_t a=0; bool sc=false; auto dyn=[&](const D&d){auto&n=npc[d.i];int x=(int)n.x,y=(int)n.y;if(x+40<r.l||x-40>r.r||y+8<r.t||y-70>r.b)return;if(cheerT>0&&n.kind<3&&n.act!=A_SIT&&n.act!=A_SLEEP)y-=(int)(fabsf(sinf(simT*9+n.v))*5);if(n.own==6)elfDraw(n,x,y);else if(n.own==1){bool f=fState==1&&n.act==A_SIT;drawHero(d.s,x,y);if(f)book(x,y);}else blit(fb,d.s,x,y,1,false,(u32)n.v);if(fState&&n.act==A_SIT&&n.fs>0&&n.fs<4)stick(x,y);if(um&&!n.kind&&n.act!=A_HAMMER&&n.act!=A_CHOP&&!n.carry)umbrella(x,y-(n.act==A_SIT?-4:0),n.own?2:n.v);if(n.carry&&n.act!=A_HAMMER)blit(fb,S_log,x,y-25);};
    for(auto&o:objs){if(isStatic(o))continue;const Spr&s=SPR[o.spr]; if(siteOn&&!sc&&o.y>site.b+1){scaffold();sc=true;} while(a<ds.size()&&ds[a].y<o.y)dyn(ds[a++]); if(o.kind==5||(o.kind>8&&o.kind!=13)||(fState&&o.kind==1)||(o.x-s.ax<r.r&&o.x-s.ax+s.w>r.l&&o.y-s.ay-34<r.b&&o.y-s.ay+s.h+2>r.t))drawObj(o);}
    if(siteOn&&!sc)scaffold(); while(a<ds.size())dyn(ds[a++]);
    garland();
    for(auto&p:parts){bool sl=p.type==6||p.type==1;int x=sl?p.lx:(int)p.x,y=sl?p.ly:(int)p.y,R_=sl?5:24;if(x+R_<r.l||x-R_>r.r||y+R_<r.t||y-R_>r.b)continue;float q=p.t/p.life;switch(p.type){case 0:{float R=2+q*5.5f;u32 c=litC(p.c,x,y);int A0=(int)(120*(1-q)*(std::min)(1.f,p.t*3));for(int j=-8;j<=8;j++)for(int i=-8;i<=8;i++){float d=(i*i+j*j*1.3f)/(R*R);if(d<1){int A=(int)(A0*(1-d*d));if(A>3)rect(x+i,y+j,1,1,c,A);}}break;}case 1:{int z=p.lk&3;u32 c2=mul(0xff000000|p.c,190)&0xffffff;if(z==0){rect(x,y,3,1,p.c);rect(x+1,y+1,2,1,c2);}else if(z==1){rect(x,y,2,2,p.c);rect(x+1,y+1,1,1,c2);}else if(z==2){rect(x,y,1,3,p.c);rect(x+1,y+1,1,1,c2);}else{rect(x,y+1,3,1,p.c);rect(x,y,2,1,c2);}break;}
      case 10:{u32 c=night?0x8fb4e0:0xe4f2ff;rect(x+1,y-9,1,4,c,(int)(120*rain+30),true);rect(x,y-5,1,6,c,(int)(170*rain+50),true);}break;case 11:{int w=1+(int)(q*3);rect(x-w,y,1,1,litC(0xd8ecff,x,y),(int)(200*(1-q)));rect(x+w,y,1,1,litC(0xd8ecff,x,y),(int)(200*(1-q)));if(q<.5f)rect(x,y-2,1,1,litC(0xd8ecff,x,y),180);break;}
      case 12:{u32 c=litC(p.c,x,y);int A=(int)(255*(std::min)(1.f,(std::min)(p.t,p.life-p.t)*2));if((int)(p.t*9)&1){rect(x-2,y-1,2,2,c,A);rect(x+1,y-1,2,2,c,A);rect(x-1,y+1,1,1,c,A);rect(x+1,y+1,1,1,c,A);}else{rect(x-1,y-2,1,3,c,A);rect(x+1,y-2,1,3,c,A);}rect(x,y-1,1,3,0x33221a,A);break;}
      case 13:{float a=1-fabsf(q*2-1);for(int k=0;k<20;k++)rect(x-k,y-(int)(k*.316f),k<2?2:1,1,p.c,(int)(255*a*(1-k/20.f)),true);break;}case 2:rect(x,y,1,1,p.c,255,true);break;case 3:{float a=(std::min)(1.f,(std::min)(p.t,p.life-p.t)*2)*(.6f+.4f*sinf(p.t*3.4f));if(a>.1f){rect(x-1,y,3,1,p.c,(int)(90*a),true);rect(x,y-1,1,3,p.c,(int)(90*a),true);rect(x-2,y-2,5,5,p.c,(int)(60*a),true);rect(x-1,y-3,3,7,p.c,(int)(38*a),true);rect(x,y,1,1,0xfdffd0,(int)(255*a),true);if(a>.5f){rect(x+1,y,1,1,0xf0ff90,(int)(255*a),true);}}break;}case 4:blit(fb,S_bird1_0+(int)(p.t*9+p.y)%3,x,y);break;case 5:rect(x,y,1,1,p.c);break;case 6:{int A=235*p.lk/8;if(p.c==2){u32 c=litC(0xffffff,x,y);rect(x-1,y,3,1,c,A);rect(x,y-1,1,3,c,A);rect(x,y,2,2,c,A*3/4);}else if(p.c){rect(x,y,2,2,litC(0xffffff,x,y),A);}else rect(x,y,1,1,litC(0xf2f7ff,x,y),A);break;}case 8:{int z=q<.3f||q>.7f?0:1;rect(x,y,1,1,p.c,255,true);if(z){rect(x-1,y,3,1,p.c,150,true);rect(x,y-1,1,3,p.c,150,true);}break;}case 9:{int s=1+(int)(q*3);rect(x-s/2,y-s/2,s+1,s,litC(p.c,x,y),(int)(125*(1-q)));break;}case 7:{int A=(int)(255*(std::min)(1.f,(1-q)*2));static const u8 HT[5]={0x0a,0x1f,0x1f,0x0e,0x04};for(int j=0;j<5;j++)for(int i=0;i<5;i++)if(HT[j]>>(4-i)&1)rect(x-2+i,y-2+j,1,1,p.c,A,true);}}}
    lightRect(r); for(auto&g:flagV)if(g.x+24>r.l&&g.x-2<r.r&&g.y+2>r.t&&g.y-30<r.b)drawFlag(g); xDraw(r);if(fState&&focT.w)drawText(focT,hearthX-focT.w/2,HH-114,0x3a2414,true); for(auto&q:floats)drawText(q.t,(int)q.x,(int)q.y,q.c,false); if(tipOn)drawText(tip,tipX,tipY,0x3a2414,true);}
  dPrev.swap(dNow); full=false;
}
