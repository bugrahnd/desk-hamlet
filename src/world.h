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
enum {P_CORAL,P_OLIVE,P_TAN,P_BLUE,P_GREEN,P_LILAC,P_TOWER,P_GOLD,PLOT_N};
static const int PX[PLOT_N]={112,342,522,768,988,1168,1268,1370}; // arsa merkezleri, soldan saga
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
};
static bool TR=true; static const wchar_t* T_(const wchar_t*t,const wchar_t*e){return TR?t:e;}
static const wchar_t* stName(int i){return T_(ST[i].tr,ST[i].en);}
const int STAGE_N=sizeof(ST)/sizeof(ST[0]);
static int stageCost(int i){return 120+(i+1)*25;}
struct State{int built=1;int pts=0;int total=0;} G; // pts: siradaki asama icin biriken
static bool done(int s){return s<G.built;}
static bool doneS(int spr){for(int i=0;i<STAGE_N;i++)if(ST[i].spr==spr)return done(i);return false;}
static float progress(){return G.built>=STAGE_N?0.f:(std::min)(1.f,G.pts/(float)stageCost(G.built));}

// --- mevsim ve kisisellestirme ----------------------------------------------
static int season=2,month=7; static bool xmas=false; // 0 kis 1 ilkbahar 2 yaz 3 sonbahar
static void setSeason(int m,int force){month=m;season=force>0?force-1:(m%12)/3;xmas=season==0&&(m==12||m==1||force==1);}
struct Look{int body=0,hair=0,hairC=2,shirt=3,pants=6,skin=0,pet=0;} look; // pet: 0-1 kedi 2-3 kopek 4 yok
struct Txt{std::vector<u8> m;int w=0,h=0;}; static Txt nameT; // koyun tabelasi
static int litPct=60; // isigi yanan pencere orani
static u32 hsh(int x,int y);
static inline bool isTree(int id){return (id>=S_t_round&&id<=S_p_d);}
static inline bool isWarmTree(int id){return id==S_t_round_o||id==S_t_bush_o||id==S_t_oval_o;}

// --- cizim (fb: onceden carpilmis ARGB, bos yerler saydam) -----------------
static int W=330,HH=270,EXT=330; static std::vector<u32> bg,fb,gnd; static std::vector<u8> em,bgEm,lm; static int LW,LH;
static bool night=false; static float amb[3]={1,1,1};
struct Rc{int l,t,r,b;}; static Rc clip;
// gunes: sunX -1 (sol/sabah) .. 1 (sag/aksam), sunP golge gucu; env: arkadaki ekranin ortalama rengi
static float sunX=-.4f,sunP=1; static float env[3]={.5f,.5f,.5f};
struct Fx{bool on=false;bool back=false;int base=0;int id=-1;}; static Fx fx;
static inline u32 mul(u32 c,int m){int R=((c>>16)&255)*m>>8,G_=((c>>8)&255)*m>>8,B=(c&255)*m>>8;return 0xff000000|(u32)(R>255?255:R)<<16|(u32)(G_>255?255:G_)<<8|(u32)(B>255?255:B);}
// kenar isigi (gunese bakan kenar parlak, ters kenar koyu), dipte ortam golgesi, arka plandakiler soguk ve soluk
static inline u32 shade(u32 c,const Spr&s,const u32*p,int i,int j){
  auto op=[&](int x,int y){return x>=0&&y>=0&&x<s.w&&y<s.h&&(p[(y-j)*ATLAS_W+(x-i)]>>24)>=250;};
  int d=sunX<0?-1:1,m=256; bool up=!op(i,j-1),lit=!op(i+d,j),dark=!op(i-d,j);
  if(up)m+=(int)(70*sunP)+18; else if(!op(i,j-2))m+=(int)(26*sunP); if(lit)m+=(int)(62*sunP); else if(!op(i+2*d,j))m+=(int)(24*sunP); if(dark&&!up)m-=70;
  m+=(int)((float)(i*2-s.w)/s.w*d*20*sunP); // yuzeyde hafif yatay gecis
  int h=s.h-j; if(s.h>40&&h<12)m=m*(196+h*5)>>8; c=mul(c,m);
  if(fx.id>=0){
    if(season==1&&isWarmTree(fx.id)){int L=(((c>>16)&255)*2+((c>>8)&255))/3;L=L*7/8+(fx.back?104:66);if(L>255)L=255;c=0xff000000|(u32)L<<16|(u32)(L*66/100)<<8|(u32)(L*76/100);} // kiraz cicegi
    if(season==0){ // kar: silüetin ustunden asagi birikir, catida yer yer iner, agac dallarina serpilir
      int mx=fx.id==S_lamp?1:s.h>90&&!isTree(fx.id)?20:s.h>30?6:3,base=mx==20?6:mx/2,k=1; while(k<=mx&&op(i,j-k))k++;
      u32 n=hsh(i/3+fx.id*7,5)%3; bool sn=k<=mx&&(k<=base+(int)n||(mx==20&&hsh(i/4+fx.id,j/2)%20>(u32)k+2));if(sn){{bool low=k>=base+(int)n;c=low?0xffc2d3ea:k==1?0xffffffff:0xffe9f1fb;}}
      else if(isTree(fx.id)){int L=(((c>>16)&255)+((c>>8)&255)*2)/3,q=(L-58)*5;if(hsh(i/3,j/2+fx.id)%5<2)q+=90;q=q<0?0:q>190?190:q;c=0xff000000|((((c>>16)&255)*(256-q)+228*q)>>8)<<16|((((c>>8)&255)*(256-q)+238*q)>>8)<<8|(((c&255)*(256-q)+250*q)>>8);}
    }}
  if(fx.back){u32 R=(c>>16)&255,G_=(c>>8)&255,B=c&255;c=0xff000000|((R*150+62*62)>>8)<<16|((G_*168+62*84)>>8)<<8|((B*170+62*104)>>8);} return c;}
static inline u32 over(u32 s,u32 d){u32 ia=256-(s>>24);u32 rb=((d&0xff00ff)*ia>>8)&0xff00ff,ag=(((d>>8)&0xff00ff)*ia)&0xff00ff00;return s+rb+ag;}
static void blit(std::vector<u32>&dst,int id,int x,int y,float reveal=1,bool emis=false,u32 seed=0){
  const Spr&s=SPR[id]; x-=s.ax;y-=s.ay; int y0=(int)(s.h*(1-reveal));
  int l=(std::max)(x,clip.l),r=(std::min)(x+s.w,clip.r),t=(std::max)(y+y0,clip.t),b=(std::min)(y+(int)s.h,clip.b); if(l>=r||t>=b)return;
  for(int j=t;j<b;j++){const u32*p=ATL+(s.y+j-y)*ATLAS_W+s.x-x;u32*d=&dst[j*W];u8*e=&em[j*W];
    for(int i=l;i<r;i++){u32 c=p[i];u32 a=c>>24; if(!a)continue;
      if(a==254){ u32 h=(seed*31+(i-x)/10*7+(j-y)/18*13)*2654435761u; bool lamp=(c&0xff0000)>0x900000; if(night&&(lamp||(int)((h>>16)%100)<litPct)){static const u32 WT[4]={0xffffcf6b,0xffffc258,0xffffdb8c,0xfff9b552};d[i]=WT[lamp?0:(h>>9)&3];e[i]=1;}else{d[i]=fx.on?shade(c|0xff000000,s,p+i,i-x,j-y):c|0xff000000;e[i]=0;} }
      else if(a==255){d[i]=fx.on?shade(c,s,p+i,i-x,j-y):c;e[i]=emis;} else {d[i]=over(c,d[i]);e[i]=emis;}}}}
// gri rampali katman -> secilen renk
static void blitTint(int id,int x,int y,const unsigned char(*rp)[3]){const Spr&s=SPR[id];x-=s.ax;y-=s.ay;int l=(std::max)(x,clip.l),r=(std::min)(x+s.w,clip.r),t=(std::max)(y,clip.t),b=(std::min)(y+(int)s.h,clip.b);
  for(int j=t;j<b;j++){const u32*p=ATL+(s.y+j-y)*ATLAS_W+s.x-x;for(int i=l;i<r;i++){u32 c=p[i],a=c>>24;if(!a)continue;u32&d=fb[j*W+i];em[j*W+i]=0;if(a<250){d=over(c,d);continue;}int g=c&255,k=g/51,q=g%51,k2=k<5?k+1:5;u32 o=0xff;for(int z=0;z<3;z++)o=o<<8|(u32)((rp[k][z]*(51-q)+rp[k2][z]*q)/51);d=o;}}}
static void blitSil(int id,int x,int y){const Spr&s=SPR[id];x-=s.ax;y-=s.ay;int l=(std::max)(x,clip.l),r=(std::min)(x+s.w,clip.r),t=(std::max)(y,clip.t),b=(std::min)(y+(int)s.h,clip.b);
  for(int j=t;j<b;j++){const u32*p=ATL+(s.y+j-y)*ATLAS_W+s.x-x;for(int i=l;i<r;i++)if((p[i]>>24)>=250){fb[j*W+i]=0xff2a1c22;em[j*W+i]=0;}}}
static void rect(int x,int y,int w,int h,u32 c,int A=255,bool emis=false){int l=(std::max)(x,clip.l),r=(std::min)(x+w,clip.r),t=(std::max)(y,clip.t),b=(std::min)(y+h,clip.b);
  u32 s=((u32)A<<24)|(((c>>16)&255)*A/255<<16)|(((c>>8)&255)*A/255<<8)|((c&255)*A/255);
  for(int j=t;j<b;j++)for(int i=l;i<r;i++){u32&d=fb[j*W+i];d=A==255?s:over(s,d);em[j*W+i]=emis;}}

// --- sabit nesneler -------------------------------------------------------
struct Obj{int y,spr,x;u8 kind;float rev;u32 seed;bool back=false;}; // kind 1 alev 2 fiskiye 3 kule
static std::vector<Obj> objs; struct Light{int x,y,r;float p;}; static std::vector<Light> lights;
struct House{int plot,spr,stage;}; static std::vector<House> houses;
static std::vector<int> chop,poi; static std::vector<int> seatX; static std::vector<u8> seats; static std::vector<std::pair<int,int>> chim; static std::vector<int> lampX;
static Rc site={0,0,0,0}; static int siteX; static bool siteOn=false;
static void add(int spr,int x,int dy,int kind=0,float rev=1,u32 seed=0){objs.push_back({HH-dy,spr,x,(u8)kind,rev,seed});}
static u32 hsh(int x,int y){u32 h=x*374761393u+y*668265263u;h=(h^(h>>13))*1274126177u;return h^(h>>16);}
static int groundLevel(){return done(13)?3:done(9)?2:done(5)?1:0;}
static void lampAt(int x){if(x<EXT-20){if(!lampX.empty())lights.push_back({(lampX.back()+x)/2,HH-44,46,.4f});lampX.push_back(x);add(S_lamp,x,8);lights.push_back({x,HH-46,54,1.f});}}
static int extent(){int e=330;auto up=[&](int i){const Stage&s=ST[i];if(s.spr<0)return;int x=s.plot>=0?PX[s.plot]:s.x;e=(std::max)(e,x+SPR[s.spr].w/2+70);};for(int i=0;i<G.built&&i<STAGE_N;i++)up(i);if(G.built<STAGE_N)up(G.built);return (e+15)&~15;}
static void ground(){ gnd.assign(W*HH,0); auto&bg=gnd; clip={0,0,W,HH}; int L=groundLevel(),n=W/16-1;
  // cim: ustu tirtikli, uclari yuvarlak; onunde yol
  for(int x=0;x<=n;x++){int X=x*16;bool l=x==0,r=x==n;blit(bg,l?S_e1:r?S_e2:S_e3,X,HH-34);blit(bg,l?S_e5:r?S_e10:S_g_grass2,X,HH-18);blit(bg,l?S_e5:r?S_e10:S_g_grass1,X,HH-6);}
  auto strip=[&](int x0,int x1,int tile,int h){Rc o=clip;clip={(std::max)(8,x0),HH-h,(std::min)(W-8,x1),HH};for(int x=x0&~15;x<x1;x+=16)for(int y=HH-16;y>HH-h-16;y-=16)blit(bg,tile+(tile==S_g_plaza0?0:hsh(x,y)%8==0?0:1+hsh(x,y)%2),x,y);
    for(int x=clip.l;x<clip.r;x++){bg[(HH-h)*W+x]=0xff6b5436;} clip=o;};
  if(L==0)strip(60,300,S_g_dirt0,10);else strip(0,W,L>=2?S_g_pave0:S_g_dirt0,11); if(L==3)strip(168,300,S_g_plaza0,12);
  for(int k=0;k<W/9;k++){u32 h=hsh(k,777);static const int D[]={S_grass1,S_grass2,S_fl9,S_fl8,S_fern,S_fl1,S_fl3,S_fl4,S_fl5,S_grass1,S_grass2,S_mush1};blit(bg,D[(h>>5)%12],10+h%(W-20),HH-12-(int)((h>>12)%12));}}
static void bakeBack(); static void bakeObjs();
static void buildWorld(){
  EXT=W=extent(); fb.assign(W*HH,0);em.assign(W*HH,0); objs.clear();lights.clear();houses.clear();chop.clear();poi.clear();seatX.clear();chim.clear();lampX.clear(); ground();
  int cur[PLOT_N]; for(int&c:cur)c=-1; for(int s=0;s<G.built&&s<STAGE_N;s++)if(ST[s].plot>=0)cur[ST[s].plot]=s;
  siteOn=G.built<STAGE_N; int target=siteOn?ST[G.built].plot:-1;
  for(int p=0;p<PLOT_N;p++)if(cur[p]>=0){int sp=ST[cur[p]].spr;const Spr&s=SPR[sp];add(sp,PX[p],13,p==P_TOWER?3:0,1,p*7+3);poi.push_back(PX[p]);
    if(p==P_TOWER){lights.push_back({PX[p],HH-13-CLK,36,.8f});continue;} houses.push_back({p,sp,cur[p]});
    if(sp!=S_tentbig){for(int k=-1;k<2;k++)lights.push_back({PX[p]+k*s.w/3,HH-38,40,.55f});chim.push_back({PX[p]-s.w/5,HH-13-s.h+14});}}
  if(doneS(S_pool)){add(S_pool,232,11);objs.back().y-=3;for(auto q:{std::pair<int,int>{232,32},{206,22},{258,22},{232,12}}){add(S_fount0,q.first,13,2);objs.back().seed=q.second;}}
  else if(doneS(S_mfount))add(S_mfount,232,11); else {add(S_fire0,232,9,1);lights.push_back({232,HH-16,75,1.1f});}
  poi.push_back(200);poi.push_back(265);
  if(doneS(S_shed)&&!doneS(S_gazebo)){add(S_shed,436,13);add(S_wood,466,11);} if(doneS(S_well)&&!doneS(S_gazebo)){add(S_well,405,12);poi.push_back(405);}
  if(doneS(S_veg)){add(S_veg,616,11);add(S_cartg,652,14);if(doneS(S_flowst))objs.pop_back();poi.push_back(616);}
  if(doneS(S_flowst)){add(S_flowst,660,11);add(S_potsun,682,9);poi.push_back(660);lights.push_back({640,HH-30,40,.6f});}
  if(doneS(S_bench)){for(int x:{170,294,560,720,930,1120,1318})if(x<EXT-40){add(S_bench,x,10);seatX.push_back(x);}}
  if(doneS(S_lamp))for(int x:{182,390,582,694,846,1060,1236,1440})lampAt(x);
  if(doneS(S_bedred)){const int B[]={S_bedred,S_bedblue,S_bedwhite,S_bedpurple,S_bedorange};int k=0;for(int x:{64,300,480,740,820,960,1040,1150,1200,1340,1400})if(x<EXT-40)add(B[k++%5],x,9);}
  if(doneS(S_kiosk)){add(S_kiosk,878,12);poi.push_back(878);lights.push_back({878,HH-28,36,.6f});}
  if(doneS(S_gazebo)){add(S_gazebo,440,12);poi.push_back(440);}
  if(doneS(S_redcart)){add(S_redcart,1084,11);add(S_sign,1106,9);poi.push_back(1084);}
  if(doneS(S_topi))for(int x:{78,148,372,590,800,1020,1200,1300})if(x<EXT-30)add(x%3?S_topi:S_pottree,x,9);
  // sicak koseler: kucuk ates, kisin suslu cam ve kardan adam
  if(doneS(S_pool)&&EXT>960){add(S_fire0,904,6,1);lights.push_back({904,HH-14,60,1.f});poi.push_back(888);poi.push_back(922);}
  if(season==0&&done(6)){int tx=doneS(S_mfount)?302:170;if(xmas){add(S_p_b,tx,9,6,1,5);lights.push_back({tx,HH-40,50,.8f});poi.push_back(tx);}add(S_snowman,doneS(S_lamp)?406:330,8);}
  if(nameT.w){int x=14+nameT.w/2;add(S_fl1,x,7,5);lights.push_back({x,HH-26,40,.75f});}
  add(S_board,284,12);objs.back().x=doneS(S_mfount)?374:290; poi.push_back(objs.back().x);
  if(siteOn){const Stage&s=ST[G.built];float p=progress();siteX=s.plot>=0?PX[s.plot]:s.x;int y=HH-12;
    if(s.spr>=0){const Spr&q=SPR[s.spr];site={siteX-q.ax,y-q.h,siteX-q.ax+q.w,y};objs.push_back({y,s.spr,siteX,0,.06f+.94f*p,(u32)(s.plot+1)*7+3});}else site={siteX-24,y-20,siteX+24,y};
    add(S_wood,(std::min)(W-20,site.r+6),7);}
  // orman: evlerin arkasinda, bos arsalarda ve sag ucta
  static const int T[]={S_t_round,S_t_bush,S_t_big,S_t_oak,S_t_tall,S_t_oval,S_t_round_o,S_t_bush_o,S_p_a,S_p_b,S_p_c,S_p_d,S_t_oval_o,S_t_round,S_p_a,S_t_bush};
  for(int k=0;k*21+22<W-14;k++){u32 h=hsh(k+5,31);int x=22+k*21+(int)(h%9),dy=17+(h>>7)%9;int t=T[(h>>11)%16]; if(isWarmTree(t)&&(season==0||season==2))t=season?S_t_bush:S_p_a; else if(season==3&&h%3&&(t==S_t_round||t==S_t_bush||t==S_t_oval))t=t==S_t_round?S_t_round_o:t==S_t_bush?S_t_bush_o:S_t_oval_o; const Spr&s=SPR[t];if(x<s.w/2)x=s.w/2+1;if(x+s.w/2>W)x=W-s.w/2-1;
    bool behind=false,open=true;for(int p=0;p<PLOT_N;p++){int sp=cur[p]>=0?ST[cur[p]].spr:-1;if(target==p)sp=ST[G.built].spr;if(sp>=0&&abs(x-PX[p])<SPR[sp].w/2+14){open=false;if(SPR[sp].h>95||cur[p]<0)behind=true;}}
    if(abs(x-232)<62){open=false;if(h%3)continue;} if(behind)continue; if(open&&done(15)&&x<EXT-90&&h%5<2)continue; add(t,x,dy); objs.back().back=!open||dy>21; if(open)chop.push_back(x);}
  if(chop.empty())chop.push_back(W-24);
  std::stable_sort(objs.begin(),objs.end(),[](const Obj&a,const Obj&b){return a.y<b.y;});
}

// --- derinlik: uzak orman, kontur + yumusak hale, duser golgeler, gece parlamasi (bg icine pisirilir) ---
static void bakeBack(){ if(gnd.size()!=(size_t)W*HH)return; int N=W*HH; bg.assign(N,0);bgEm.assign(N,0); clip={0,0,W,HH};
  static const int FT[]={S_p_a,S_t_round,S_p_b,S_t_big,S_t_oak,S_p_a,S_t_bush,S_p_b,S_t_tall,S_p_c};
  auto ends=[&](int x,float w){float q=(std::min)(x,W-1-x)/w;return q<0?0.f:q>1?1.f:q*q*(3-2*q);};
  // 1) uzak orman: iki kat, uzaktaki daha soluk ve yuksek; ucta kaybolur
  for(int L=0;L<2;L++){ std::vector<u8> m(N,0); for(int k=0;k*(17+L*4)<W+20;k++){u32 h=hsh(k+L*300,97);const Spr&s=SPR[FT[(h>>4)%10]];int x=k*(17+L*4)+(int)(h%9)-s.ax,y=HH-(L?24:36)-(int)((h>>9)%(L?8:13))-s.ay;
      for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){int X=x+i,Y=y+j;if(X>=0&&Y>=0&&X<W&&Y<HH-14&&(ATL[(s.y+j)*ATLAS_W+s.x+i]>>24)>=250){u32 c=ATL[(s.y+j)*ATLAS_W+s.x+i];int v=(((c>>16)&255)+((c>>8)&255)*2)/3;m[Y*W+X]=(u8)(60+v*3/5);}}}
    for(int x=0;x<W;x++){bool in=false;for(int y=0;y<HH-12;y++){u8&q=m[y*W+x];if(q)in=true;else if(in)q=58;}}
    for(int y=0;y<HH;y++)for(int x=0;x<W;x++)if(int v=m[y*W+x]){float a=(L?.80f:.50f)*ends(x,70);int A=(int)(a*255);int lum=L?v*3/5+34:v/3+86;if(season==0)lum+=L?46:40;int R=lum*(L?62:88)/100,G_=lum*(L?92:104)/100,B=lum*(L?88:118)/100;u32 c=((u32)A<<24)|(u32)(R*A/255)<<16|(u32)(G_*A/255)<<8|(u32)(B*A/255);u32&d=bg[y*W+x];d=over(c,d);}}
  // 2) koyun silueti -> 1px koyu kontur + disa dogru sonen hale
  std::vector<u8> sil(N,0); for(auto&o:objs){if(o.kind==1||o.kind==5)continue;const Spr&s=SPR[o.spr];int x=o.x-s.ax,y=o.y-s.ay-(o.kind==2?(int)o.seed:0),y0=o.rev>1?0:(int)(s.h*(1-o.rev));for(int j=y0;j<s.h;j++)for(int i=0;i<s.w;i++){int X=x+i,Y=y+j;if(X>=0&&Y>=0&&X<W&&Y<HH&&(ATL[(s.y+j)*ATLAS_W+s.x+i]>>24)>=250)sil[Y*W+X]=1;}}
  std::vector<u8> D(N,255); for(int i=0;i<N;i++)if(sil[i]||(gnd[i]>>24)>200)D[i]=0;
  for(int y=0;y<HH;y++)for(int x=0;x<W;x++){int v=D[y*W+x];if(x&&D[y*W+x-1]+3<v)v=D[y*W+x-1]+3;if(y){if(D[(y-1)*W+x]+3<v)v=D[(y-1)*W+x]+3;if(x&&D[(y-1)*W+x-1]+4<v)v=D[(y-1)*W+x-1]+4;if(x<W-1&&D[(y-1)*W+x+1]+4<v)v=D[(y-1)*W+x+1]+4;}D[y*W+x]=(u8)v;}
  for(int y=HH-1;y>=0;y--)for(int x=W-1;x>=0;x--){int v=D[y*W+x];if(x<W-1&&D[y*W+x+1]+3<v)v=D[y*W+x+1]+3;if(y<HH-1){if(D[(y+1)*W+x]+3<v)v=D[(y+1)*W+x]+3;if(x<W-1&&D[(y+1)*W+x+1]+4<v)v=D[(y+1)*W+x+1]+4;if(x&&D[(y+1)*W+x-1]+4<v)v=D[(y+1)*W+x-1]+4;}D[y*W+x]=(u8)v;}
  for(int y=0;y<HH;y++)for(int x=0;x<W;x++){int d=D[y*W+x];if(!d)continue;int a=d<=4?175:d<42?(int)(74.f*(1-d/42.f)*(1-d/42.f)+4):0;a=(int)(a*ends(x,30));if(a>0)bg[y*W+x]=over((u32)a<<24|(u32)(a*10/255)<<16|(u32)(a*14/255)<<8|(u32)(a*26/255),bg[y*W+x]);}
  // 3) zemin + duser golgeler (izgara yerine siluetin yere yatirilmis hali)
  std::vector<u8> sh(N,0); for(auto&o:objs){if(o.kind==1||o.kind==5)continue;const Spr&s=SPR[o.spr];if(s.h<14)continue;int y0=o.rev>1?0:(int)(s.h*(1-o.rev));float k=s.h>60?.11f:.2f,sl=-sunX*(s.h>60?.45f:.6f);
      for(int j=y0;j<s.h;j++)for(int i=0;i<s.w;i++)if((ATL[(s.y+j)*ATLAS_W+s.x+i]>>24)>=250){int H=s.h-j;int X=(int)(o.x-s.ax+i+sl*H),Y=o.y+(int)(H*k)-1;if(X>=0&&X<W&&Y>=0&&Y<HH)sh[Y*W+X]=1;}
      for(int j=-2;j<3;j++)for(int i=-s.w/2;i<=s.w/2;i++)if(i*i*9<(s.w*s.w/4)*(9-j*j)){int X=o.x+i,Y=o.y+j;if(X>=0&&X<W&&Y>=0&&Y<HH)sh[Y*W+X]=(std::max)(sh[Y*W+X],(u8)2);}}
  float g=.12f+.20f*sunP; for(int y=0;y<HH;y++)for(int x=0;x<W;x++){u32 c=gnd[y*W+x];if(!(c>>24))continue;
    if(season==0&&(c>>24)==255){int L=(((c>>16)&255)+((c>>8)&255)*2+(c&255))/4,up=HH-y;bool road=up<=11&&((c>>8)&255)<=((c>>16)&255)+6;u32 n=hsh(x/5+y%2,y/2);int w=road?(up>=10?200:up>=8?(n%3?120:30):n%9==0?110:24):225;int S=190+L*2/5;if(S>250)S=250;u32 sr=S*95/100,sg=S*98/100,sb=S;c=0xff000000|((((c>>16)&255)*(256-w)+sr*w)>>8)<<16|((((c>>8)&255)*(256-w)+sg*w)>>8)<<8|(((c&255)*(256-w)+sb*w)>>8);}
    float m=sh[y*W+x]==2?1-g*1.25f:sh[y*W+x]?1-g:1.f;int dy=HH-y;if(dy<=2)m*=dy==1?.55f:.78f;if(dy>11)m*=1-(dy-11)*.012f; u32 q=(c>>24)==255?mul(c,(int)(m*256)):c; int A=(int)(ends(x,26)*255);if(A<255){q=((q>>24)*A/255)<<24|(((q>>16)&255)*A/255)<<16|(((q>>8)&255)*A/255)<<8|((q&255)*A/255);}bg[y*W+x]=over(q,bg[y*W+x]);}
  // 4) gece: lamba ve pencerelerin havaya yayilan sicakligi
  if(night)for(auto&l:lights){int R=(int)(l.r*(l.p>.9f?.8f:.7f));for(int y=-R;y<=R;y++)for(int x=-R;x<=R;x++){int X=l.x+x,Y=l.y+y;if(X<0||Y<0||X>=W||Y>=HH-30||sil[Y*W+X])continue;float q=1-sqrtf((float)(x*x+y*y))/R;if(q<=0)continue;int a=(int)(q*q*(l.p>.9f?95:45));if(a<1)continue;u32&b0=bg[Y*W+X];if(!bgEm[Y*W+X]){const u8*q3=&lm[((Y>>2)*LW+(X>>2))*3];u32 A0=b0>>24,r0=(std::min)(A0,((b0>>16)&255)*q3[0]/200),g0=(std::min)(A0,((b0>>8)&255)*q3[1]/200),b1=(std::min)(A0,(b0&255)*q3[2]/200);b0=A0<<24|r0<<16|g0<<8|b1;}bg[Y*W+X]=over((u32)a<<24|(u32)(a*255/255)<<16|(u32)(a*188/255)<<8|(u32)(a*92/255),bg[Y*W+X]);bgEm[Y*W+X]=1;}}
}
// isik: gece carpani (1/4 cozunurluk)
static void buildLight(float hour){
  auto mix=[](const float*a,const float*b,float t,float*o){for(int i=0;i<3;i++)o[i]=a[i]+(b[i]-a[i])*t;};
  static const float D[3]={1,1,1},N[3]={.56f,.51f,.66f},S[3]={1.f,.78f,.62f}; // gunduz gece gunbatimi (r,g,b)
  float h=hour; if(h>=8&&h<17)mix(D,D,0,amb);else if(h>=17&&h<18.5f)mix(D,S,(h-17)/1.5f,amb);else if(h>=18.5f&&h<20)mix(S,N,(h-18.5f)/1.5f,amb);else if(h>=20||h<5.5f)mix(N,N,0,amb);else if(h<7)mix(N,S,(h-5.5f)/1.5f,amb);else mix(S,D,h-7,amb);
  { float dl=h>7&&h<18.5f?1.f:0.f; sunX=dl?(h-12.75f)/5.75f:.35f; if(fabsf(sunX)<.12f)sunX=sunX<0?-.12f:.12f; sunP=dl?(std::min)(1.f,(std::min)(h-6.6f,18.9f-h)/1.6f):.22f;
    float L=env[0]*.3f+env[1]*.59f+env[2]*.11f,k=.90f+.16f*L; for(int c=0;c<3;c++){float t=env[c]/(std::max)(L,.12f);t=(std::max)(.6f,(std::min)(1.5f,t));amb[c]*=k*(1+(t-1)*.20f);} }
  litPct=h>=19&&h<22?78:h>=22&&h<23?58:h>=23?36:h<5.5f?14:h<7?40:42;
  night=h>=17.7f||h<7; LW=W/4+1;LH=HH/4+1;lm.assign(LW*LH*3,0); std::vector<float> f(LW*LH,0.f);
  if(night)for(auto&l:lights){int r=l.r/4;for(int y=-r;y<=r;y++)for(int x=-r;x<=r;x++){int X=l.x/4+x,Y=l.y/4+y;if(X<0||Y<0||X>=LW||Y>=LH)continue;float d=sqrtf((float)(x*x+y*y*1.3f))/r;if(d<1)f[Y*LW+X]+=l.p*(1-d)*(1-d)*1.15f;}}
  static const float WARM[3]={1.f,.80f,.48f}; for(int i=0;i<LW*LH;i++){float q=f[i];q=floorf(q*12)/12;for(int c=0;c<3;c++){float v=amb[c]+q*WARM[c]*(1.15f-amb[c]*.4f);lm[i*3+c]=(u8)(std::min)(255.f,v*200);}} // 200 = 1.0
  bakeBack();bakeObjs();
}
static void lightRect(Rc r){if(amb[0]>.999f&&amb[2]>.999f&&!night)return;for(int y=r.t;y<r.b;y++)for(int x=r.l;x<r.r;x++){u32&p=fb[y*W+x];u32 A=p>>24;if(!A||em[y*W+x])continue;const u8*l=&lm[((y>>2)*LW+(x>>2))*3];
  u32 R=((p>>16)&255)*l[0]/200,G_=((p>>8)&255)*l[1]/200,B=(p&255)*l[2]/200;if(R>A)R=A;if(G_>A)G_=A;if(B>A)B=A;p=A<<24|R<<16|G_<<8|B;}}


// --- canlilar -------------------------------------------------------------
enum {A_IDLE,A_WALK,A_CHOP,A_HAMMER,A_SIT,A_HOME,A_SLEEP};
struct Npc{int kind,v;float x,y;int dir=2,act=A_IDLE;float t=0,spd=30,an=0;int next=A_IDLE;bool carry=false,busy=false;int seat=-1;float tx=0,ty=0;int face=2;int own=0;}; // own 1: sen, 2: evcil hayvanin
static float cheerT=0;
static std::vector<Npc> npc; struct Part{float x,y,vx,vy,t,life;int type;u32 c;}; static std::vector<Part> parts; // 0 duman 1 yaprak 2 kivilcim 3 atesbocegi 4 kus 5 yonga
struct Float{Txt t;float x,y,life;u32 c;}; static std::vector<Float> floats;
static bool working=false; static float simT=0; static float hourNow=12;
static int villagers(){return (std::min)(NPC_N-3,1+G.built/3);}
static float lane(){return HH-1.f-ri(0,8);}
static void syncNpc(){ std::vector<Npc> n; int wk=1+(G.built>4)+(G.built>12); auto keep=[&](int kind,int v){for(auto&q:npc)if(!q.own&&q.kind==kind&&q.v==v){n.push_back(q);return;}Npc q;q.kind=kind;q.v=v;q.x=(float)(poi[rnd()%poi.size()]+ri(-20,20));q.y=lane();q.t=rf()*3;q.spd=kind?20.f:25+rf()*9;n.push_back(q);};
  for(int i=0;i<wk;i++)keep(0,i); for(int i=0;i<villagers();i++)keep(0,3+i); if(G.built>2)keep(2,0); if(G.built>6)keep(1,0); if(G.built>12)keep(1,1); if(G.built>18)keep(2,1);
  auto mine=[&](int own,int kind,int v){for(auto&q:npc)if(q.own==own){n.push_back(q);n.back().kind=kind;n.back().v=v;return;}Npc q;q.own=own;q.kind=kind;q.v=v;q.x=(float)(poi[rnd()%poi.size()]);q.y=HH-3.f;q.spd=kind?33.f:30.f;n.push_back(q);};
  if(look.pet<4){int k=look.pet<2?1:2,v=look.pet&1;for(size_t i=0;i<n.size();i++)if(n[i].kind==k&&n[i].v==v){n.erase(n.begin()+i);break;}mine(1,0,0);mine(2,k,v);}else mine(1,0,0);
  npc.swap(n); seats.assign(seatX.size(),0); for(auto&q:npc){q.seat=-1;if(q.act!=A_IDLE){q.act=A_IDLE;q.t=.2f+rf();}q.x=(std::min)(q.x,W-16.f);}}
static void go(Npc&n,float x,float y,int next,int face){n.tx=(std::max)(14.f,(std::min)(W-14.f,x));n.ty=y;n.act=A_WALK;n.next=next;n.face=face;}
static void part(int type,float x,float y,float vx,float vy,float life,u32 c=0);
static void think(Npc&n){ 
  if(n.own==2){Npc*h=0;for(auto&q:npc)if(q.own==1)h=&q;if(h){float d=fabsf(h->x-n.x);if(h->act==A_SIT||h->act==A_HOME){if(d<34){if(h->act==A_SIT)part(7,n.x,n.y-20,0,-7,1.8f,0xff6f8e);n.act=A_SLEEP;n.t=5+rf()*6;return;}}else if(d<30){n.act=A_IDLE;n.t=.6f+rf();n.dir=2;if(rnd()%7==0)part(7,n.x,n.y-20,0,-7,1.8f,0xff6f8e);return;}go(n,h->x+(h->x>n.x?-22.f:22.f),(std::min)(HH-1.f,h->y+1),A_IDLE,2);return;}}
  bool late=hourNow>=23||hourNow<6.5f; if(n.seat>=0){seats[n.seat]=0;n.seat=-1;}
  if(n.kind==0&&n.v<3&&(working||(n.v==0&&!n.own&&!late&&rnd()%3)||(n.carry&&!n.own))&&siteOn){ n.busy=true; if(!n.carry&&!n.own){int b=chop[rnd()%chop.size()];for(int k=0;k<2;k++){int c=chop[rnd()%chop.size()];if(abs(c-n.x)<abs(b-n.x))b=c;}bool l=rnd()&1;go(n,b+(l?-18.f:18.f),HH-9.f,A_CHOP,l?3:1);return;}
    go(n,(float)(siteX+ri(-(site.r-site.l)/3,(site.r-site.l)/3)),HH-5.f-(n.own?-2:n.v),A_HAMMER,0);return;}
  n.busy=false; int p=poi[rnd()%poi.size()]; if(n.kind){ if(rnd()%4==0){n.act=A_SLEEP;n.t=8+rf()*20;return;}go(n,(float)(p+ri(-40,40)),lane(),A_IDLE,ri(0,3));return;}
  auto home=[&]{auto&h=houses[rnd()%houses.size()];go(n,(float)PX[h.plot],HH-9.f,A_HOME,0);};
  if(late&&(n.v>2||n.own)&&rnd()%10<7&&!houses.empty()){home();return;}
  u32 r=rnd()%10; if(r<2&&!seatX.empty()){int s=rnd()%seatX.size();if(!seats[s]){seats[s]=1;go(n,(float)seatX[s],HH-7.f,A_SIT,2);n.seat=s;return;}}
  if(r==2&&!houses.empty()){home();return;} go(n,(float)(p+ri(-26,26)),lane(),A_IDLE,rnd()%3?2:ri(0,3));}
static void arrive(Npc&n){n.act=n.next;n.an=0;n.dir=n.face;switch(n.act){case A_CHOP:n.t=working?5.f:8.f;break;case A_HAMMER:n.t=working?6.f:9.f;break;case A_SIT:n.t=12+rf()*25;break;case A_HOME:n.t=(hourNow>=23||hourNow<6.5f)?90+rf()*200:6+rf()*14;break;default:n.t=2+rf()*7;}}
static void part(int type,float x,float y,float vx,float vy,float life,u32 c){if(parts.size()<150)parts.push_back({x,y,vx,vy,0,life,type,c});}
static void sim(float dt){ simT+=dt; if(cheerT>0){cheerT-=dt;if(rnd()%4==0&&!npc.empty()){auto&q=npc[rnd()%npc.size()];if(q.act!=A_HOME&&!q.kind)part(7,q.x+ri(-4,4),q.y-38,0,-9,1.6f,rnd()%2?0xff6f8e:0xffd166);}}
  for(auto&n:npc){ n.an+=dt; switch(n.act){
    case A_WALK:{float s=n.spd*dt*(n.busy&&working?1.5f:1.f),dx=n.tx-n.x,dy=n.ty-n.y;if(fabsf(dy)>.1f){float m=(std::min)(s*.5f,fabsf(dy));n.y+=dy>0?m:-m;}if(fabsf(dx)>s){n.x+=dx>0?s:-s;n.dir=dx>0?3:1;}else{n.x=n.tx;if(fabsf(n.ty-n.y)<.2f){n.y=n.ty;arrive(n);}else n.dir=dy>0?2:0;}break;}
    case A_CHOP:{float a=fmodf(n.an,.9f);if(a<dt){float sx=n.x+(n.dir==3?17:-17);for(int k=0;k<2;k++)part(5,sx,n.y-13,rf()*20-10,-15-rf()*10,.6f,0xc89b5a);part(1,sx+ri(-12,12),n.y-35-ri(0,15),rf()*6-3,9,2.2f,rnd()%2?0x6a9a2a:0x86b83a);}n.t-=dt;if(n.t<=0){n.carry=true;think(n);}break;}
    case A_HAMMER:{float a=fmodf(n.an,.7f);if(a<dt)for(int k=0;k<2;k++)part(2,n.x+ri(-2,2),n.y-25,rf()*30-15,-rf()*20,.35f,0xffe08a);n.t-=dt;if(n.t<=0){n.carry=false;think(n);}break;}
    default:n.t-=dt;if(n.t<=0)think(n);} }
  static float ts=0,tl=0,tb=3,tf=0; ts-=dt;tl-=dt;tb-=dt;tf-=dt;
  if(ts<0&&!chim.empty()){ts=.7f;auto c=chim[rnd()%chim.size()];part(0,(float)c.first,(float)c.second,2+rf()*3,-7-rf()*3,3.2f,0xd8d8dc);}
  if(tl<0){tl=season==3?.9f:season==1?.7f:season==2?6.f:99.f;if(season)part(1,(float)ri(10,W-20),(float)(HH-ri(40,80)),3+rf()*4,10,6,season==1?(rnd()%2?0xf7b6cc:0xffd9e4):season==3?(rnd()%3?0xe0722c:0xd9a520):0x9cbf3c);}
  static float tw=0,snowT=0;snowT+=dt;if(season==0&&fmodf(snowT,600.f)<330){tw-=dt;while(tw<0){tw+=110.f/W;float l=5+rf()*3;part(6,(float)ri(-10,W),(float)(HH-ri(90,190)),3+rf()*5,17+rf()*7,l,rnd()%2);}}
  if(tb<0){tb=20+rf()*40;if(!night){float y=(float)(HH-ri(130,180));for(int k=0;k<ri(1,3);k++)part(4,-8.f-k*16,y+ri(-7,7),38,rf()*3-1.5f,(W+60)/38.f);}}
  if(tf<0&&night&&season&&season<3){tf=1.2f;part(3,(float)ri(0,W),(float)(HH-ri(8,50)),rf()*6-3,rf()*4-3,4,0xd8ff70);}
  for(size_t i=0;i<parts.size();){auto&p=parts[i];p.t+=dt;p.x+=p.vx*dt;p.y+=p.vy*dt;if(p.type==5)p.vy+=90*dt;if(p.type==1||p.type==6)p.x+=sinf(p.t*(p.type==6?1.7f:4)+p.vy)*.2f;if(p.t>p.life||((p.type==1||p.type==6)&&p.y>HH-5)){parts[i]=parts.back();parts.pop_back();}else i++;}
  for(size_t i=0;i<floats.size();){floats[i].life-=dt;floats[i].y-=6*dt;if(floats[i].life<=0)floats.erase(floats.begin()+i);else i++;}
}
// senin koylun: kare no 0-35 yuruyus, 36 oturma, 37-42 cekic
static int heroF(const Npc&n){if(n.act==A_SIT)return 36;if(n.act==A_HAMMER){float p=fmodf(n.an,.7f)/.7f;return 37+(p<.2f?5:p<.35f?4:p<.5f?3:p<.6f?1:0);}return n.dir*9+(n.act==A_WALK?1+(int)(n.an*n.spd/3.9f)%8:0);}
static void drawHero(int f,int x,int y){int L[5]={look.body?S_hsk1_0:S_hsk0_0,look.body?S_hfx1_0:S_hfx0_0,look.body?S_hpa1_0:S_hpa0_0,look.body?S_hsh1_0:S_hsh0_0,S_hr0_0+look.hair*(S_hr1_0-S_hr0_0)};
  if(f>=37)blit(fb,S_htbg_0+f-37,x,y); static const int O[4][2]={{1,0},{-1,0},{0,1},{0,-1}};for(int k:{0,4})for(auto&o:O)blitSil(L[k]+f,x+o[0],y+o[1]);
  blitTint(L[0]+f,x,y,SKINC[look.skin]);blit(fb,L[1]+f,x,y);blitTint(L[2]+f,x,y,CLOTHC[look.pants]);blitTint(L[3]+f,x,y,CLOTHC[look.shirt]);blitTint(L[4]+f,x,y,HAIRC[look.hairC]); if(f>=37)blit(fb,S_htfg_0+f-37,x,y);}
static int npcSpr(const Npc&n){int f; if(n.own==1)return heroF(n);if(n.kind){int base=n.kind==1?(n.v?S_cat1_0_0:S_cat0_0_0):(n.v?S_dog1_0_0:S_dog0_0_0);if(n.act==A_SLEEP)return n.kind==1?(n.v?S_cat1_sleep:S_cat0_sleep):(n.v?S_dog1_sleep:S_dog0_sleep);f=n.act==A_WALK?(int)(n.an*7)%3:0;return base+n.dir*3+f;}
  static const int AX[3]={S_axe0_0_0,S_axe1_0_0,S_axe2_0_0},HM[3]={S_hammer0_0_0,S_hammer1_0_0,S_hammer2_0_0};
  if(n.act==A_CHOP||n.act==A_HAMMER){bool c=n.act==A_CHOP;float p=fmodf(n.an,c?.9f:.7f)/(c?.9f:.7f);f=p<.12f?5:p<.2f?5:p<.35f?4:p<.5f?3:p<.6f?1:0;return (c?AX:HM)[n.v]+n.dir*6+f;}
  int w0=S_w0_0_0+n.v*(S_w1_0_0-S_w0_0_0); if(n.v>=1&&n.v<3)w0=n.v==1?S_w1_0_0:S_w2_0_0; else if(n.v>=3)w0=S_w3_0_0+(n.v-3)*(S_w4_0_0-S_w3_0_0);
  if(n.act==A_SIT){static const int SI[NPC_N]={S_s0,S_s1,S_s2,S_s3,S_s4,S_s5,S_s6,S_s7,S_s8,S_s9,S_s10,S_s11};return SI[n.v];}
  f=n.act==A_WALK?1+(int)(n.an*n.spd/3.9f*(n.busy&&working?1.3f:1))%8:0;return w0+n.dir*9+f;}
static void scaffold(){ if(!siteOn)return; int l=site.l+2,r=site.r-3,b=site.b,t=site.t+(int)((site.b-site.t)*(1-progress()))-12; if(r-l>125)r-=14; t=(std::max)(t,site.t-4);if(b-t<16)t=b-16;
  auto post=[&](int x){rect(x,t,3,b-t,0x4a2d17);rect(x+1,t,1,b-t,0xb07d45);}; for(int k=0;k<=3;k++)post(l+(r-l-3)*k/3);
  for(int y=b-20;y>t;y-=22){rect(l-3,y,r-l+6,3,0x4a2d17);rect(l-2,y,r-l+4,2,0xb98548);}}
static void clockHands(int x,int y){SYSTEMTIME s;GetLocalTime(&s);auto hand=[&](float a,int len,u32 c){for(int k=0;k<len*2;k++)rect((int)floorf(x+sinf(a)*k/2.f+.5f),(int)floorf(y-cosf(a)*k/2.f+.5f),1,1,c);};float m=s.wMinute/60.f;hand((s.wHour%12+m)*.5236f,6,0x1d131e);hand(m*6.2832f,9,0x41303a);rect(x-1,y-1,2,2,0x8a6a2c);}
static const u32 BULB[5]={0xff5a4a,0xffd14a,0x58d068,0x4aa8ff,0xff8ad0};
static void bulb(int x,int y,u32 c,bool on,bool tiny=false){if(night&&on){rect(x-1,y-1,tiny?3:4,tiny?3:4,c,70,true);rect(x,y,tiny?1:2,tiny?1:2,c,255,true);rect(x,y,1,1,0xfff6dc,170,true);}else rect(x,y,tiny?1:2,tiny?1:2,c,on?255:150);}
static int blink(){return (int)(simT/1.6f);}
static int wireY(int a,int b,int x){float t=(x-a)/(float)(b-a);return HH-53+(int)(4*t*(1-t)*12);}
static void garland(){for(size_t k=0;k+1<lampX.size();k++){int a=lampX[k]+3,b=lampX[k+1]-3;if(b<=clip.l||a>=clip.r)continue;for(int x=a;x<b;x++)rect(x,wireY(a,b,x),1,1,0x2b2430,200);int n=0;for(int x=a+7;x<b-3;x+=11,n++)bulb(x,wireY(a,b,x)+1,season==0?BULB[n%5]:0xffcf7a,season!=0||(n+blink())%3!=0);}}
static void drawXmas(int x,int y){const Spr&s=SPR[S_p_b];for(int k=0;k<70;k++){u32 h=hsh(k,411);int i=(int)(h%s.w),j=8+(int)((h>>8)%(s.h-16));auto op=[&](int a,int b){return a>=0&&a<s.w&&(ATL[(s.y+b)*ATLAS_W+s.x+a]>>24)>=250;};if(!op(i-2,j)||!op(i+2,j)||!op(i,j+2))continue;if((k&1)==0)continue;bulb(x-s.ax+i,y-s.ay+j,BULB[k/2%5],(k/2+blink())%3!=0);}
  int tx=x,ty=y-s.ay-1;rect(tx-1,ty-3,3,7,0xffd14a,255,night);rect(tx-3,ty-1,7,3,0xffd14a,255,night);rect(tx,ty,1,1,0xfff6dc,255,night);}
static void drawSign(int x,int y){int w=nameT.w+12,h=nameT.h+5,l=x-w/2,t=y-h-11;for(int px:{l+5,l+w-8}){rect(px,t+h,3,11,0x3a2414);rect(px+1,t+h,1,11,0x8a5a30);}
  rect(l,t,w,h,0x3a2414);rect(l+1,t+1,w-2,h-2,0xa9713c);rect(l+1,t+1,w-2,1,0xd09a5c);rect(l+1,t+h/2,w-2,1,0x94602f);rect(l+1,t+h-2,w-2,1,0x7c4d26);
  for(int j=0;j<nameT.h;j++)for(int i=0;i<nameT.w;i++)if(nameT.m[j*nameT.w+i]){rect(l+7+i,t+3+j,1,1,0x4a2c14);}for(int j=0;j<nameT.h;j++)for(int i=0;i<nameT.w;i++)if(nameT.m[j*nameT.w+i])rect(l+6+i,t+2+j,1,1,0xfff0cc);
  if(season==0)for(int i=-1;i<=w;i++){int d=2+(int)(hsh(i/3,9)%3);rect(l+i,t-2,1,d,0xeef4fc);}}
static void drawObj(const Obj&o){fx={o.kind!=1,o.back,o.y,o.kind==2?-1:o.spr};switch(o.kind){case 5:drawSign(o.x,o.y);break;case 6:blit(fb,o.spr,o.x,o.y);drawXmas(o.x,o.y);break;case 1:blit(fb,S_fire0+(int)(simT*8)%5,o.x,o.y,1,true);break;case 2:blit(fb,S_fount0+(int)(simT*5+o.x)%3,o.x,o.y-(int)o.seed);break;case 3:blit(fb,o.spr,o.x,o.y,o.rev);clockHands(o.x,o.y-CLK);break;default:blit(fb,o.spr,o.x,o.y,o.rev,false,o.seed);}fx.on=false;}
// duran nesneler arka plana bir kez cizilir; her karede yalnizca canlilar, ates, su ve isiklar cizilir
static bool isStatic(const Obj&o){return (o.kind==0||o.kind==3)&&o.y<=HH-8;}
static void bakeObjs(){if(bg.size()!=fb.size())return;bg.swap(fb);em=bgEm;clip={0,0,W,HH};for(auto&o:objs)if(isStatic(o))drawObj(o);bgEm=em;bg.swap(fb);}
static void drawText(const Txt&t,int x,int y,u32 c,bool box){if(box){rect(x-7,y-5,t.w+14,t.h+10,0x2b1a10,255,true);rect(x-6,y-4,t.w+12,t.h+8,0xb98a52,255,true);rect(x-5,y-3,t.w+10,t.h+6,0xf1dfb4,255,true);}
  auto px=[&](int dx,int dy,u32 k){for(int j=0;j<t.h;j++){int Y=y+j+dy;if(Y<clip.t||Y>=clip.b)continue;for(int i=0;i<t.w;i++)if(t.m[j*t.w+i]){int X=x+i+dx;if(X>=clip.l&&X<clip.r){fb[Y*W+X]=k|0xff000000;em[Y*W+X]=1;}}}};
  if(!box)for(int k=0;k<9;k++)if(k!=4)px(k%3-1,k/3-1,0x24160e);px(0,0,c);}
static Txt tip; static int tipX=0,tipY=0; static bool tipOn=false;
// --- kare: yalnizca degisen 32px bloklar yeniden cizilir ------------------
static std::vector<u8> dNow,dPrev; static int BW,BH; static bool full=true; static std::vector<Rc> dirty;
static void mark(int x,int y,int w,int h){int l=(std::max)(0,x>>5),r=(std::min)(BW-1,(x+w-1)>>5),t=(std::max)(0,y>>5),b=(std::min)(BH-1,(y+h-1)>>5);for(int j=t;j<=b;j++)for(int i=l;i<=r;i++)dNow[j*BW+i]=1;}
static void markSpr(int id,int x,int y){const Spr&s=SPR[id];mark(x-s.ax,y-s.ay,s.w,s.h);}
static void frame(){
  BW=(W+31)/32;BH=(HH+31)/32; dNow.assign(BW*BH,0); if(dPrev.size()!=dNow.size()){dPrev.assign(BW*BH,1);}
  static int bk=-1;if(bk!=blink()){bk=blink();if(season==0){if(lampX.size()>1)mark(lampX[0],HH-55,lampX.back()-lampX[0],18);for(auto&o:objs)if(o.kind==6)markSpr(o.spr,o.x,o.y);}}
  static int fk=-1,wk=-1; int f=(int)(simT*8),w=(int)(simT*5); for(auto&o:objs)if((o.kind==1&&f!=fk)||(o.kind==2&&w!=wk)){if(o.kind==1)mark(o.x-10,o.y-34,20,36);else markSpr(S_fount0,o.x,o.y-(int)o.seed);}; fk=f;wk=w;
  struct D{float y;int i;int s;};static std::vector<D> ds;ds.clear(); 
  for(size_t i=0;i<npc.size();i++){auto&n=npc[i];if(n.act==A_HOME)continue;int s=npcSpr(n);ds.push_back({n.y,(int)i,s});if(n.own==1)mark((int)n.x-30,(int)n.y-56,60,64);else markSpr(s,(int)n.x,(int)n.y);if(cheerT>0)mark((int)n.x-16,(int)n.y-48,32,48);if(n.carry)mark((int)n.x-18,(int)n.y-40,36,20);}
  for(auto&p:parts){int r=p.type==4?9:p.type==0?6:p.type==7?5:3;mark((int)p.x-r,(int)p.y-r,r*2,r*2);} for(auto&q:floats)mark((int)q.x-2,(int)q.y-2,q.t.w+4,q.t.h+4); if(tipOn)mark(tipX-8,tipY-6,tip.w+16,tip.h+12);
  std::sort(ds.begin(),ds.end(),[](const D&a,const D&b){return a.y<b.y;});
  dirty.clear(); if(full)dirty.push_back({0,0,W,HH}); else for(int j=0;j<BH;j++)for(int i=0;i<BW;i++)if(dNow[j*BW+i]||dPrev[j*BW+i]){int k=i;while(k<BW&&(dNow[j*BW+k]||dPrev[j*BW+k]))k++;Rc r={i*32,j*32,(std::min)(W,k*32),(std::min)(HH,j*32+32)};if(!dirty.empty()&&dirty.back().l==r.l&&dirty.back().r==r.r&&dirty.back().b==r.t)dirty.back().b=r.b;else dirty.push_back(r);i=k;}
  for(auto&r:dirty){clip=r;for(int y=r.t;y<r.b;y++){memcpy(&fb[y*W+r.l],&bg[y*W+r.l],(r.r-r.l)*4);memcpy(&em[y*W+r.l],&bgEm[y*W+r.l],r.r-r.l);}
    size_t a=0; bool sc=false; auto dyn=[&](const D&d){auto&n=npc[d.i];int x=(int)n.x,y=(int)n.y;if(cheerT>0&&n.act!=A_SIT&&n.act!=A_SLEEP)y-=(int)(fabsf(sinf(simT*9+n.v))*5);if(n.own==1)drawHero(d.s,x,y);else blit(fb,d.s,x,y);if(n.carry&&n.act!=A_HAMMER)blit(fb,S_log,x,y-25);};
    for(auto&o:objs){if(isStatic(o))continue;const Spr&s=SPR[o.spr]; if(siteOn&&!sc&&o.y>site.b+1){scaffold();sc=true;} while(a<ds.size()&&ds[a].y<o.y)dyn(ds[a++]); if(o.kind==5||(o.x-s.ax<r.r&&o.x-s.ax+s.w>r.l&&o.y-s.ay-34<r.b&&o.y-s.ay+s.h>r.t))drawObj(o);}
    if(siteOn&&!sc)scaffold(); while(a<ds.size())dyn(ds[a++]);
    garland();
    for(auto&p:parts){float q=p.t/p.life;int x=(int)p.x,y=(int)p.y;switch(p.type){case 0:{int s=2+(int)(q*5);rect(x-s/2,y-s/2,s,s-1,p.c,(int)(150*(1-q)));break;}case 1:rect(x,y,2,1,p.c);rect(x+1,y+1,1,1,p.c);break;case 2:rect(x,y,1,1,p.c,255,true);break;case 3:if(fmodf(p.t,1.f)<.7f)rect(x,y,1,1,p.c,255,true);break;case 4:blit(fb,S_bird1_0+(int)(p.t*9+p.y)%3,x,y);break;case 5:rect(x,y,1,1,p.c);break;case 6:{int A=(int)(235*(std::min)(1.f,p.t*.8f));if(p.c){rect(x,y,2,2,0xffffff,A);}else rect(x,y,1,1,0xf2f7ff,A);break;}case 7:{int A=(int)(255*(std::min)(1.f,(1-q)*2));static const u8 HT[5]={0x0a,0x1f,0x1f,0x0e,0x04};for(int j=0;j<5;j++)for(int i=0;i<5;i++)if(HT[j]>>(4-i)&1)rect(x-2+i,y-2+j,1,1,p.c,A,true);}}}
    lightRect(r); for(auto&q:floats)drawText(q.t,(int)q.x,(int)q.y,q.c,false); if(tipOn)drawText(tip,tipX,tipY,0x3a2414,true);}
  dPrev.swap(dNow); full=false;
}
