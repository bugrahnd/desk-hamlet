// Uygulama penceresi ve simge menusu. Her sey tek tuvale cizilir; pencere kapaninca bellegi geri verilir.
#pragma once
static bool noteOn=true; static void noteTray(),noteTouch();
namespace ui{
enum:u32{BG=0x2e1f18,SIDE=0x22160f,BTNC=0x4a3325,EDGE=0x160d08,LINE=0x452f23,WELL=0x1a100b,TEXT=0xfbeed3,SUB=0xd3bb9b,ACC=0xf8bf57,INK=0x3a2210,RED=0xff9480,GREEN=0x9fd67a,WOOD=0x94603a,WOODD=0x5c3c28,WOODE=0x3a2317};
enum Id{NAV=1,SWITCH,SEASON,POS,VIS,LANG_,BODY,SKIN,HAIR,HAIRCOL,SHIRT,PANTS,PET,BTN,FPS,FSTEP,MON,OPEN_,HOW,PROJ,HIDE_,REG_,EDGE_,BRK_,SHOP_,SHOPRM_};
enum Sw{W_SIGNS,W_AUTO,W_SHOW,W_AI,W_BELL,W_NT,W_MARK,W_UPD,W_QUIET,W_NOTE,W_AGENT,W_HILL,W_QH,W_WX,W_SKY,W_ELF,W_TRIPLE};
enum Bt{B_SCAN,B_FOLDER,B_BUG,B_GIT,B_EXIT,B_RANDOM,B_FSTART,B_FSTOP,B_FHOLD,B_UPD,B_ADD,B_QUIET,B_RM,B_RMYES,B_RMNO};
static HWND hA=0,hP=0,hE[4]={0};
static int page=0,sy=0,maxY=0,dpi=96,cw=960,ch=744;
static ULONGLONG popT=0;
struct Cv{HDC dc=0;HBITMAP bm=0;HGDIOBJ old=0;u32*px=0;int w=0,h=0;};
static Cv app,pop; static Cv*cv=&app; static RECT cl;
struct Hit{RECT r;int id,a,rad;};
static vector<Hit> hits; static int hotId=0,hotA=0,kf=-1;
static wstring*const NAMES[4]={&vName,&hName,&pName,&wxCity};

static int P(int v){return MulDiv(v,dpi,96);}
static void size(Cv&c,int w,int h){
  if(c.w==w&&c.h==h&&c.dc)return;
  if(c.dc){SelectObject(c.dc,c.old);DeleteObject(c.bm);DeleteDC(c.dc);c=Cv();}
  if(w<1||h<1)return;
  c.dc=CreateCompatibleDC(0);BITMAPINFO b={};b.bmiHeader={sizeof(BITMAPINFOHEADER),w,-h,1,32};
  c.bm=CreateDIBSection(c.dc,&b,0,(void**)&c.px,0,0);c.old=SelectObject(c.dc,c.bm);c.w=w;c.h=h;SetBkMode(c.dc,TRANSPARENT);}
static RECT lim={0,0,99999,99999}; // yalnizca bu alan yeniden cizilir
static int nP=0;static double tP=0;static RECT liveR={};
static void setClip(int l,int t,int r,int b){
  cl={(std::max)((int)lim.left,(std::max)(0,l)),(std::max)((int)lim.top,(std::max)(0,t)),(std::min)((int)lim.right,(std::min)(cv->w,r)),(std::min)((int)lim.bottom,(std::min)(cv->h,b))};
  HRGN g=CreateRectRgn(cl.left,cl.top,cl.right,cl.bottom);SelectClipRgn(cv->dc,g);DeleteObject(g);}
static inline u32 mix(u32 a,u32 b,int k){u32 o=0;for(int s=0;s<24;s+=8)o|=(u32)((((a>>s)&255)*(255-k)+((b>>s)&255)*k)/255)<<s;return o;}
static inline float cov(float x,float y,int l,int t,int w,int h,int r){
  float dx=(std::max)((std::max)(l+r-x,x-(l+w-r)),0.f),dy=(std::max)((std::max)(t+r-y,y-(t+h-r)),0.f);
  if(dx<=0||dy<=0)return 1;
  return (std::max)(0.f,(std::min)(1.f,r-sqrtf(dx*dx+dy*dy)+.5f));}
static void rr(int x,int y,int w,int h,int r,u32 c){
  GdiFlush();r=(std::min)(r,(std::min)(w,h)/2);
  for(int j=(std::max)((int)cl.top,y);j<(std::min)((int)cl.bottom,y+h);j++)
    for(int i=(std::max)((int)cl.left,x);i<(std::min)((int)cl.right,x+w);i++){
      float k=r?cov(i+.5f,j+.5f,x,y,w,h,r):1;u32&p=cv->px[j*cv->w+i];p=k>=1?c:mix(p,c,(int)(k*255));}}
static void box(int x,int y,int w,int h,int r,u32 c,u32 line,int t=1){rr(x,y,w,h,r,line);rr(x+t,y+t,w-2*t,h-2*t,(std::max)(0,r-t),c);}
static bool gdi=false;static void fl(){if(gdi){GdiFlush();gdi=false;}}
static int U(){return (std::max)(2,P(2));}
static void fr(int x,int y,int w,int h,u32 c){fl();int l=(std::max)((int)cl.left,x),R=(std::min)((int)cl.right,x+w),b=(std::min)((int)cl.bottom,y+h);for(int j=(std::max)((int)cl.top,y);j<b;j++)for(int i=l;i<R;i++)cv->px[j*cv->w+i]=c;}
enum Ic{I_HOME,I_SELF,I_SCREEN,I_BOOK,I_SPARK,I_GEAR,I_EYE,I_PIN,I_SNOW,I_SIGN,I_POWER,I_GLOBE,I_INFO,I_BUG,I_DOOR,I_HAMMER,I_COMMIT,I_DICE,I_SCAN,I_FLOWER,I_SUN,I_LEAF,I_TIME,I_BELL,I_NOTE};
static const char*const ICO[]={
 ".....#.........###.......#####.....#######...#########.###########..#######....##ooo##....##ooo##....##ooo##.............",
 "...#####.....#######....#ooooo#....#ooooo#.....ooooo.......ooo......#######...#########..##.###.##..##.###.##............",
 "############ooooooooo##ooooooooo##ooooooooo##oo#ooo#oo##o###o###o############....###........###......#######.............",
 ".#..........#########..#ooooooo##.#ooooooo#..#########..#..........#..........#..........#.........###...................",
 ".....#..........##........###..#..#..####.#..##.######..#########.####oo########oooo#######oooo###..##oooo##.............",
 "....###.....##.###.##..#########...#######..####ooo########ooo########ooo####..#######...#########..##.###.##.....###....",
 "...............###......##ooo##...#oo###oo#.#oo##o##oo##oo#####oo##oo#####oo#.#oo###oo#...##ooo##......###...............",
 "...#####.....#######....##ooo##....##ooo##....##ooo##....#######.....#####.......###........###.........#................",
 ".....#........#.#.#.......###.....#...#...#...#.###.#..###########..#.###.#...#...#...#.....###.......#.#.#........#.....",
 "...#...#......#...#...############ooooooooo##o##o###oo##ooooooooo##o###o##oo##ooooooooo############......................",
 ".....#..........#.......##.#.##...##..#..##.##...#...####.......####.......####.......##.##.....##...#######.....#####...",
 "...#####....##oo#oo##..#oo#o#oo#.##oo#o#oo##############ooo#o#ooo##############oo#o#oo##.#oo#o#oo#..##oo#oo##....#####...",
 "....###........###..................####........###........###........###........###.......#####.........................",
 "..#.....#.....#...#......#####...#.##o#o##.#.#########...###o###..##########...###o###...#########.#..#####..#...........",
 ".#######....#ooooo#....#ooooo#....#ooooo#.#..#ooooo#.##.#ooo#o####.#ooooo#.##.#ooooo#.#..#ooooo#....#######..............",
 "..######....########...########.......##.#.......##.........oo.........oo.........oo.........oo.........oo...............",
 "............##....##..####..####.####..####..##....##...oo...oo....oo..oo.....ooooo......##........####........##........",
 "############ooooooooo##o##oooooo##o##oooooo##ooooooooo##ooo###ooo##ooo###ooo##ooooooooo##ooooo##oo##ooooo##oo############",
 "...#####.....#ooooo#...#ooooooo#..#ooooooo#..#ooooooo#...#ooooo#.....######.........###.........###.........##...........",
 "...##.##.....#######....###.###...###ooo###.####ooo####.###ooo###...#######....###o###.....#.o.#........oo.........o.....",
 ".....#......#...#...#...#.....#......###.......#####...##.#####.##...#####.......###......#.....#...#...#...#......#.....",
 ".....#.........###.....#..###..#..##.###.##...#######..###########.####o####...###o###......#o#.........o..........o.....",
 "###########.#ooooooo#..#ooooooo#...#ooooo#.....#ooo#.......#o#.......#.o.#.....#..o..#...#..ooo..#..#.ooooo.#.###########",
 ".....#........#####.....#ooooo#....#ooooo#....#ooooo#....#ooooo#...#ooooooo#.###########....###.........#................",
 ".#########..#ooooooo#..#o#####o#..#ooooooo#..#o#####o#..#ooooooo#..#o###ooo#..#ooooo###..#ooooo#o#..#ooooo##...#######..."};
static int IW(){return 11*U();}
static void icon(int id,int x,int y,u32 c,u32 c2){int u=U();const char*q=ICO[id];for(int j=0;j<11;j++)for(int i=0;i<11;i++,q++)if(*q!='.')fr(x+i*u,y+j*u,u,u,*q=='#'?c:c2);}
// yumusak gecisler: her kontrolun degeri hedefine dogru akar
struct An{u32 k;float v;};static vector<An> an;static bool moving=false;static float adt=0;static int prId=0,prA=0;static ULONGLONG prT=0,pageT=0;
static float anim(u32 k,float t){for(auto&q:an)if(q.k==k){float d=t-q.v;if(d<.004f&&d>-.004f)q.v=t;else{q.v+=d*(1-expf(-adt/55.f));moving=true;}return q.v;}if(an.size()>400)an.clear();an.push_back({k,t});return t;}
static float heat(int id,int a,bool hv){return anim(0x10000u+id*256+a,hv?1.f:0.f);}
static int down(int id,int a){if(id!=prId||a!=prA||GetTickCount64()-prT>130)return 0;moving=true;return U();}
// kose pikselleri eksik ahsap kutu: ustu isik alir, alti golgede kalir
static void pbox(int x,int y,int w,int h,u32 c,u32 edge=EDGE,bool lit=true){int u=U();fr(x+u,y,w-2*u,h,edge);fr(x,y+u,w,h-2*u,edge);fr(x+u,y+u,w-2*u,h-2*u,c);if(lit){fr(x+u,y+u,w-2*u,u,mix(c,0xffe2b0,46));fr(x+u,y+h-2*u,w-2*u,u,mix(c,0,60));}}
static void panel(int x,int y,int w,int h){int u=U();for(int k=2;k>=1;k--){int q=k*2*u;fl();for(int j=(std::max)((int)cl.top,y+h-u);j<(std::min)((int)cl.bottom,y+h+q);j++)for(int i=(std::max)((int)cl.left,x+u);i<(std::min)((int)cl.right,x+w-u);i++){u32&p=cv->px[j*cv->w+i];p=mix(p,0,38);}}
  pbox(x,y,w,h,0x3a271d,EDGE,false);fr(x+u,y+u,w-2*u,u,0x5b3f2e);fr(x+u,y+h-2*u,w-2*u,u,0x2c1c14);}
static void stitch(int x,int y,int w){int u=U();for(int i=0;i+3*u<=w;i+=5*u)fr(x+i,y,3*u,u,0x54392a);}
static void grain(int x,int y,int w,int h,u32 c,int seed){u32 d=mix(c,0,34);for(int k=0;k<w*h/P(26)/P(26)/2;k++){u32 q=hsh(k,seed);int L=P(10)+(int)(q%(u32)P(22));if(L+P(8)>=w||h<P(14))continue;fr(x+P(4)+(int)((q>>6)%(u32)(w-L-P(7))),y+P(6)+(int)((q>>18)%(u32)(h-P(12))),L,(std::max)(1,P(1)),d);}}
// baska bolgenin kucuk resimleri icin: o bolgenin atlasi pencere acikken yan bellekte durur
static vector<u32> regB[5]; static const u32* sheet(int id){int r=0;while(r<4&&id>=REG_S[r])r++;if(id<REG_S[0])r=0;if(!r||r==regIn)return ATL;if(regB[r].empty()){regB[r].resize(ATLAS_W*(size_t)REG_H[r]);unpack(10+r,regB[r].data(),REG_H[r]);}return regB[r].data()-ATLAS_W*(ptrdiff_t)ATLAS_H;}
static void sprite(int id,int x,int y,int z){fl();const Spr&q=SPR[id];for(int j=0;j<q.h*z;j++){int Y=y+j;if(Y<cl.top||Y>=cl.bottom)continue;for(int i=0;i<q.w*z;i++){int X=x+i;if(X<cl.left||X>=cl.right)continue;u32 c=ATL[(q.y+j/z)*ATLAS_W+q.x+i/z],a=c>>24;if(!a)continue;u32&d=cv->px[Y*cv->w+X];d=a>=250?c&0xffffff:over(c,0xff000000|d)&0xffffff;}}}
static void spriteO(int id,int x,int y,int z){const Spr&q=SPR[id];for(int j=0;j<q.h;j++)for(int i=0;i<q.w;i++)if((ATL[(q.y+j)*ATLAS_W+q.x+i]>>24)>=250)fr(x+i*z-z,y+j*z-z,3*z,3*z,0x1c110b);sprite(id,x,y,z);} // koyu konturlu
static int Z(){return (std::max)(2,dpi/48);}
static int ptext(const wstring&t,int x,int y,u32 c,u32 sh,int big=1){static vector<std::pair<wstring,Txt>> m;const Txt*q=0;for(auto&p:m)if(p.first==t)q=&p.second;if(!q){if(m.size()>24)m.clear();m.push_back({t,mkText(t)});q=&m.back().second;}int z=Z()*big;
  for(int k=0;k<2;k++)for(int j=0;j<q->h;j++)for(int i=0;i<q->w;i++)if(q->m[j*q->w+i])fr(x+i*z+(k?0:z),y+j*z+(k?0:z),z,z,k?c:sh);return q->w*z;}
static int ptw(const wstring&t){return mkText(t).w*Z();}
static int pet(){static const int S[4]={S_cat0_sleep,S_cat1_sleep,S_dog0_sleep,S_dog1_sleep};return look.pet<4?S[look.pet]:-1;}
static int flame(){return S_fire0+(int)(GetTickCount64()/130)%5;}
// sayfanin ustunde sallanan ampuller ve altlarina dusen sicaklik
static void glow_(int x,int w,int y){int n=(std::max)(2,w/P(82)),st=w/n;float R=(float)P(78);
  for(int j=(std::max)((int)cl.top,y);j<(std::min)((int)cl.bottom,y+P(110));j++)for(int i=x;i<x+w&&i<cl.right;i++){float dx=(float)((i-x)%st-st/2),dy=(float)(j-y-P(22)),d=sqrtf(dx*dx+dy*dy)/R;if(d<1){u32&p=cv->px[j*cv->w+i];p=mix(p,0xffb04a,(int)(58*(1-d)*(1-d)));}}
}
static void lights_(int x,int w,int y){int n=(std::max)(2,w/P(82)),st=w/n;
  int u=U();for(int k=0;k<n;k++){int X0=x+k*st;for(int i=0;i<st;i+=u){float t=i/(float)st;fr(X0+i,y+(int)(P(15)*4*t*(1-t)),u,u,0x120a06);}
    static const u32 B[4]={0xffd98a,0xffb27a,0xffe9b0,0xf59a6c};int X=X0+st/2,Y=y+P(15);u32 c=xmas?BULB[k%5]:B[k%4];float f=.5f+.5f*sinf(GetTickCount64()/700.f+k*1.7f);c=mix(c,0xffffff,(int)(60*f));fr(X-u,Y,2*u,u,0x120a06);fr(X-2*u,Y+u,4*u,3*u,c);fr(X-u,Y+4*u,2*u,u,c);fr(X-u,Y+2*u,u,u,0xfffbe8);}}
static HFONT font(int px,int kind=0){
  struct F{int px,k,d;HFONT f;};static vector<F> v;
  for(auto&f:v)if(f.px==px&&f.k==kind&&f.d==dpi)return f.f;
  static const wchar_t*N[]={L"Segoe UI",L"Segoe UI Semibold",L"Segoe MDL2 Assets",L"Tahoma"};
  HFONT f=CreateFontW(-P(px),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,kind==2?ANTIALIASED_QUALITY:CLEARTYPE_QUALITY,0,N[kind]);
  v.push_back({px,kind,dpi,f});return f;}
static int measure(const wstring&s,int px,int k=0){SelectObject(cv->dc,font(px,k));SIZE z;GetTextExtentPoint32W(cv->dc,s.c_str(),(int)s.size(),&z);return z.cx;}
static void text(const wstring&s,int x,int y,int w,int h,int px,u32 c,int k=0,UINT al=DT_LEFT){
  if(x>=cl.right||y>=cl.bottom||x+w<=cl.left||y+h<=cl.top)return;
  SelectObject(cv->dc,font(px,k));SetTextColor(cv->dc,RGB(c>>16&255,c>>8&255,c&255));RECT r={x,y,x+w,y+h};
  gdi=true;DrawTextW(cv->dc,s.c_str(),-1,&r,al|DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX|DT_END_ELLIPSIS);}
static int para(const wstring&s,int x,int y,int w,int px,u32 c){
  SelectObject(cv->dc,font(px));SetTextColor(cv->dc,RGB(c>>16&255,c>>8&255,c&255));RECT r={x,y,x+w,y};
  DrawTextW(cv->dc,s.c_str(),-1,&r,DT_WORDBREAK|DT_NOPREFIX|DT_CALCRECT);r.right=x+w;gdi=true;
  DrawTextW(cv->dc,s.c_str(),-1,&r,DT_WORDBREAK|DT_NOPREFIX);return r.bottom-y;}

// tiklanabilir alan: fare ustundeyse true; klavye odagindaysa cerceve cizer
static bool hit(int x,int y,int w,int h,int id,int a,int r=7){
  if((int)hits.size()==kf)fr(x-2*U(),y-2*U(),w+4*U(),h+4*U(),TEXT),fr(x-U(),y-U(),w+2*U(),h+2*U(),BG);
  hits.push_back({{x,y,x+w,y+h},id,a,r});return hotId==id&&hotA==a;}
static void chip(const wstring&s,int x,int y,int w,int h,bool on,int id,int a){
  float t=heat(id,a,hit(x,y,w,h,id,a)),o=anim(0x40000u+id*256+a,on?1.f:0.f);int d=down(id,a);
  pbox(x,y+d,w,h-d,mix(mix(BTNC,0xffd9a0,(int)(38*t)),ACC,(int)(255*o)));
  text(s,x,y+d,w,h-d,13,mix(TEXT,INK,(int)(255*o)),1,DT_CENTER);}
static int chips(const wchar_t*const*L,int n,int cur,int id,int x,int y,int w){
  int X=x,h=P(32);
  for(int i=0;i<n;i++){int q=measure(L[i],13,1)+P(24);if(X+q>x+w){X=x;y+=h+P(8);}chip(L[i],X,y,q,h,i==cur,id,i);X+=q+P(7);}
  return y+h;}
// secenekler tek yuvada durur, secili parca yerine kayar
static int segW(const wchar_t*const*L,int n){int w=4*U();for(int i=0;i<n;i++)w+=measure(L[i],13,1)+P(24);return w;}
static void seg(const wchar_t*const*L,int n,int cur,int id,int x,int y){
  int u=U(),h=P(34),X=x+2*u,cx=0,cw_=0;pbox(x,y,segW(L,n),h,WELL,EDGE,false);
  struct{int x,w;float t;}q[8];for(int i=0;i<n;i++){q[i].w=measure(L[i],13,1)+P(24);q[i].x=X;X+=q[i].w;if(i==cur){cx=q[i].x-x;cw_=q[i].w;}q[i].t=heat(id,i,hit(q[i].x,y+2*u,q[i].w,h-4*u,id,i));if(i!=cur&&q[i].t>.02f)fr(q[i].x,y+2*u,q[i].w,h-4*u,mix(WELL,0x5c3c28,(int)(200*q[i].t)));}
  int a=(int)(anim(0x50000u+id,(float)cx)+.5f),b=(int)(anim(0x60000u+id,(float)cw_)+.5f);
  fr(x+a,y+2*u,b,h-4*u,ACC);fr(x+a,y+2*u,b,u,0xffe3a3);fr(x+a,y+h-3*u,b,u,0xcc8f3a);
  for(int i=0;i<n;i++)text(L[i],q[i].x,y,q[i].w,h,13,i==cur?(u32)INK:mix(SUB,TEXT,(int)(255*q[i].t)),1,DT_CENTER);}
static void swatches(const u32*c,int n,int cur,int id,int x,int y){ // kumas parcalari
  for(int i=0;i<n;i++){int X=x+i*P(38),d=P(28),u=U();float t=heat(id,i,hit(X,y,d,d,id,i));int up=(int)(u*t+.5f),Y=y-up;if(i==cur){fr(X-2*u,Y-u,d+4*u,d+2*u,ACC);fr(X-u,Y-2*u,d+2*u,d+4*u,ACC);}pbox(X,Y,d,d,mix(c[i],0xffffff,(int)(34*t)));}}
static void toggle(int right,int y,bool on,int a){ // acikken fener yanar
  int w=P(52),h=P(28),x=right-w,u=U(),k=h-4*u;float t=heat(SWITCH,a,hit(x,y,w,h,SWITCH,a)),o=anim(0x70000u+a,on?1.f:0.f);int O=(int)(255*o);
  pbox(x,y,w,h,mix(mix(WELL,0x3d2a1e,(int)(255*t)),0x8a5a24,O),EDGE,false);int X=x+2*u+(int)((w-k-4*u)*o+.5f);
  if(O>8){fl();int R=P(26),cx=X+k/2,cy=y+h/2;for(int j=-R;j<=R;j++)for(int i=-R;i<=R;i++){int A=cx+i,B=cy+j;if(A<cl.left||A>=cl.right||B<cl.top||B>=cl.bottom)continue;float d=sqrtf((float)(i*i+j*j))/R;if(d<1){u32&p=cv->px[B*cv->w+A];p=mix(p,0xffb04a,(int)(70*o*(1-d)));}}}
  fr(X,y+2*u,k,k,mix(0x8a6d55,t>.5f?0xffe2a0:(u32)ACC,O));fr(X,y+2*u,k,u,mix(0xa98a6e,0xfff3cf,O));fr(X,y+2*u+k-u,k,u,mix(0x6d533f,0xcc8f3a,O));}
static bool rmAsk=false;static int rmH=0; // kaldirma onayi acik mi
static int button(const wstring&s,int x,int y,int a,bool right=false,bool danger=false,int ic=-1,bool pri=false){
  int w=measure(s,14,1)+P(30)+(ic<0?0:IW()+P(9)),h=P(36);if(right)x-=w;float t=heat(BTN,a,hit(x,y,w,h,BTN,a));int d=down(BTN,a);
  u32 c=danger?0x7a3026:pri?(u32)ACC:(u32)WOODD;pbox(x,y+d,w,h-d,mix(c,0xffd9a0,(int)(40*t)));u32 tc=danger?0xffe3da:pri?(u32)INK:(u32)TEXT;int X=x;
  if(ic>=0){icon(ic,x+P(14),y+d+(h-IW())/2,pri?(u32)INK:mix(ACC,0xffffff,(int)(90*t)),pri?0xc2502a:0xb77d35);X+=IW()+P(8);}
  text(s,X,y+d,w-(X-x),h-d,14,tc,1,DT_CENTER);return w;}
static void bar(int x,int y,int w,int h,float f){
  f=(std::min)(1.f,f);int u=U();if(h<P(9)){fr(x,y,w,h,WELL);if(f>0)fr(x,y,(std::max)(h,(int)(w*f)),h,ACC);return;}
  pbox(x,y,w,h,WELL,EDGE,false);int in=w-4*u,seg=P(12),n=in/seg,on=(int)(n*f+.5f);if(f>0&&!on)on=1;
  for(int k=0;k<on;k++){int X=x+2*u+in*k/n,W_=in*(k+1)/n-in*k/n-u,yy=y+2*u,hh=h-4*u;fr(X,yy,W_,hh,k==on-1?0xffdc94:(u32)ACC);fr(X,yy,W_,u,0xffe9b8);fr(X,yy+hh-u,W_,u,0xc4842f);}}

// senin koylun ve hayvanin, buyutulmus; motorun tuvali gecici olarak odunc alinir
static void person(int x,int y,int w,int h){
  static const int PS[4]={S_cat0_0_0,S_cat1_0_0,S_dog0_0_0,S_dog1_0_0};
  fl();int gy=y+h*70/100;
  for(int j=(std::max)((int)cl.top,y);j<(std::min)((int)cl.bottom,y+h);j++)for(int i=(std::max)((int)cl.left,x);i<(std::min)((int)cl.right,x+w);i++){
    u32 c=j<gy?mix(season==0?0x86a9c4:0x7fb2dc,0xdce8f0,(j-y)*255/(std::max)(1,gy-y)):season==0?(j-gy<P(3)?0xffffff:0xdbe6f2):(j-gy<P(3)?(season==3?0xd8b04a:season==1?0xb4de72:0x9ccc5e):(season==3?0xb08a38:season==1?0x84bc58:0x6fa548));
    cv->px[j*cv->w+i]=c;}
  if(W<120||fb.size()!=(size_t)W*HH)return;
  static vector<u32> t;static vector<u8> te;t.assign(W*HH,0);te.assign(W*HH,0);t.swap(fb);te.swap(em);
  Rc oc=clip;Fx of=fx;fx=Fx();clip={0,HH-70,110,HH};
  bool pet=look.pet<4;int f=(int)(GetTickCount64()/120)%8;
  drawHero(2*9+1+f,pet?38:55,HH-8);if(pet)blit(fb,PS[look.pet]+1*3,80,HH-7);
  clip=oc;fx=of;t.swap(fb);te.swap(em);
  int z=(std::max)(1,(std::min)(w/90,h/56)),ox=x+(w-110*z)/2,oy=y+h-P(12)-66*z;
  for(int j=0;j<70*z;j++){int Y=oy+j;if(Y<cl.top||Y>=cl.bottom||Y<y||Y>=y+h)continue;
    for(int i=0;i<110*z;i++){int X=ox+i;if(X<cl.left||X>=cl.right||X<x||X>=x+w)continue;
      u32 c=t[(HH-70+j/z)*W+i/z];if(c>>24){u32&d=cv->px[Y*cv->w+X];d=over(c,0xff000000|d)&0xffffff;}}}
  vector<u32>().swap(t);vector<u8>().swap(te);}
// koyun canli goruntusu; serit pencereden genisse agir agir kayar, fare ustundeyken fareyi izler
static void preview(int x,int y,int w,int h){
  fl();
  u32 a=night?0x141a2c:sunW>0?0x7d6a94:season==0?0x86a9c4:0x7fb2dc,b=night?0x35405f:sunW>0?0xf0b183:season==0?0xdce8f0:0xd9edf5;
  int ex=(std::max)(0,W-w);static float pan=0;float go=0;
  if(hA){POINT m;GetCursorPos(&m);ScreenToClient(hA,&m);bool in=m.x>=x&&m.x<x+w&&m.y>=y&&m.y<y+h;
    go=in?(m.x-x)/(float)w:.5f-.5f*cosf((GetTickCount64()%60000)/60000.f*6.2832f);}
  {static double lt=0;double n=qms();pan+=(float)((go*ex-pan)*(1-exp(-(std::min)(200.,n-lt)/900)));lt=n;}liveR={x,y,x+w,y+h};int px=(std::min)(ex,(int)pan),off=w>W?(w-W)/2:0;bool ok=fb.size()==(size_t)W*HH;
  // piksel gokyuzu: gece ay ve yildizlar, gunduz agir bulutlar
  int q=U(),mx=w*3/4/q,my=P(58)/q;double T=GetTickCount64()/1000.0;
  auto deco=[&](int i,int j,u32 sky)->u32{int gx=i/q,gy=j/q;if(j>h*62/100)return sky;
    if(night){int dx=gx-mx,dy=gy-my,r2=dx*dx+dy*dy;if(r2<=49){if((dx+3)*(dx+3)+(dy-1)*(dy-1)>30)return 0xfff3cf;return mix(sky,0xfff3cf,26);}if(r2<200)sky=mix(sky,0xfff3cf,(200-r2)/6);
      u32 k=hsh(gx,gy);if(k%331==0)return mix(sky,0xfff6dd,(int)(90+80*sin(T*1.3+(k>>9)%63)));return sky;}
    for(int k=0;k<3;k++){int cw_=(int)(26+k*7),cx=(int)fmod(T*(1.1+k*.35)+k*w/q*.37,(double)w/q+2*cw_)-cw_,cy=P(34+k*26)/q,dx=gx-cx,dy=gy-cy;
      if(dy<=3&&dy>-9){float e=9.f;bool in=false;for(int z=-1;z<=1;z++){float ox=dx-z*cw_*.28f,ra=z?5.5f:8.f;if(ox*ox/(ra*ra*2.2f)+dy*dy/(ra*ra)<1)in=true;}(void)e;if(in&&dy<=3)return mix(sky,0xffffff,dy>1?90:140);}}
    return sky;};
  // gokyuzu agir degisir: saniyede 8 kez hesaplanir, koy her karede ustune islenir
  static vector<u32> sk;static int kw=0,kh=0,kc=0;static ULONGLONG kt=0;int gw=w/q+1,gh=h/q+1,key=(int)(a^b*31);ULONGLONG nt=GetTickCount64();
  if(sk.size()!=(size_t)gw*h||kw!=w||kh!=h||kc!=key||nt-kt>=120){kw=w;kh=h;kc=key;kt=nt;sk.resize((size_t)gw*h);(void)gh;
    for(int j=0;j<h;j++){u32 s0=mix(a,b,j*255/h);for(int g=0;g<gw;g++){if(j%q&&(j*100/h<62)){u32 o=mix(a,b,(j-1)*255/h);if(o==s0){sk[j*gw+g]=sk[(j-1)*gw+g];continue;}}sk[j*gw+g]=deco(g*q,j/q*q,s0);}}}
  int i0=(std::max)(0,(int)cl.left-x),i1=(std::min)(w,(int)cl.right-x);
  for(int j=0;j<h;j++){int Y=y+j;if(Y<cl.top||Y>=cl.bottom)continue;const u32*row=&sk[j*gw];u32*d=cv->px+Y*cv->w+x;int v=HH-h+j,sh=px-off;
    for(int i=i0;i<i1;i++)d[i]=row[i/q];
    if(ok&&v>=0){const u32*f=&fb[v*W];int l=(std::max)(i0,-sh),r=(std::min)(i1,W-sh);for(int i=l;i<r;i++){u32 c=f[i+sh];if(c>>24==255)d[i]=c&0xffffff;else if(c>>24)d[i]=over(c,0xff000000|d[i])&0xffffff;}}}}
// dakika ayari: dugmeler odagi 5, molayi 1 dakika degistirir; fare tekerlegi hep 1
static RECT stR[4]; static void sizeBy(int); static void dirty_();
static int stepW(){return P(178);}
static int sizeNow(){return sizeOf(mons[monNow]);}
static void step(int i,int x,int y,const wchar_t*l){int w=stepW(),h=P(40),b=P(34),u=U();text(l,x,y,P(44),h,13,SUB);int X=x+P(44),W_=w-P(44);stR[i]={X,y,X+W_,y+h};pbox(X,y,W_,h,WELL,EDGE,false);
  for(int k=0;k<2;k++){int a=i*2+k,bx=k?X+W_-b-2*u:X+2*u,by=y+2*u,bh=h-4*u;bool end=i==3?(k?vOff>=200:vOff<=-200):i==2?sizeNow()==SZ[k?SZ_N-1:0]:k?fSet[i]>=(i?60:180):fSet[i]<=(i?1:5);float t=heat(FSTEP,a,hit(bx,by,b,bh,FSTEP,a));int d=down(FSTEP,a);fr(bx,by+d,b,bh-d,mix(WOODD,0xffd9a0,end?0:(int)(50*t)));
    u32 c=end?0x6b5240:ACC;int cx=bx+b/2,cy=by+d+(bh-d)/2,n=P(5);fr(cx-n,cy-u/2,2*n+u,(std::max)(2,u),c);if(k)fr(cx-u/2+(u&1?0:u/2),cy-n,(std::max)(2,u),2*n+u,c);}
  if(i==3&&vOff!=0)hit(X+b+2*u,y+2*u,W_-2*b-4*u,h-4*u,FSTEP,8);
  wstring v=i==3?(vOff>0?L"+"+std::to_wstring(vOff)+L" px":std::to_wstring(vOff)+L" px"):i==2?(TR?L"%"+std::to_wstring(sizeNow()):std::to_wstring(sizeNow())+L"%"):std::to_wstring(fSet[i])+T_(L" dk",L" min");
  text(v,X+b+2*u,y,W_-2*b-4*u,h,15,i==3&&vOff!=0&&hotId==FSTEP&&hotA==8?(u32)ACC:(u32)TEXT,1,DT_CENTER);}
static void sizeBy(int d){int k=0;while(k<SZ_N-1&&SZ[k]<sizeNow())k++;int n=(std::max)(0,(std::min)(SZ_N-1,k+d));if(n!=k){setSize(SZ[n]);save();dirty_();}}
static void stepBy(int i,int d){if(i==2){sizeBy(d);return;}if(i==3){int o=vOff;vOff=(std::max)(-200,(std::min)(200,o+d));if(o!=vOff){place();save();dirty_();}return;}int o=fSet[i];fSet[i]=(std::max)(i?1:5,(std::min)(i?60:180,o+d));if(o!=fSet[i]){save();dirty_();}}
// bugunun odunu: kabuk, isikli ust kenar, kesik yuzde halka
static void log_(int x,int y,bool on){int u=U();u32 e=on?0x1c110b:0x2c1c14,b=on?0x8a5a30:0x48301f,l=on?0xb98254:0x533826,d=on?0x5f3c20:0x3f2a1c,c=on?0xe9c48c:0x5a3f2c,r=on?0xb5834c:0x48301f;
  fr(x+u,y,12*u,8*u,e);fr(x,y+u,14*u,6*u,e);fr(x+u,y+u,9*u,6*u,b);fr(x+u,y+u,9*u,u,l);fr(x+u,y+6*u,9*u,u,d);fr(x+3*u,y+3*u,3*u,u,d);fr(x+6*u,y+5*u,2*u,u,d);
  fr(x+9*u,y+u,4*u,6*u,c);fr(x+10*u,y+3*u,2*u,2*u,r);}
static void hearth_(int x,int y,int w,int h){
  fl();liveR={x,y,x+w,y+h};int z=(std::max)((std::max)(2,P(5)/2),(h+91)/92),vw=w/z+1,vh=h/z+1,l=(std::max)(0,(std::min)(W-vw,hearthX-vw/2));if(fb.size()!=(size_t)W*HH)return;int off=vw>W?(vw-W)/2:0;
  u32 a=night?0x141a2c:sunW>0?0x7d6a94:season==0?0x86a9c4:0x7fb2dc,b=night?0x35405f:sunW>0?0xf0b183:season==0?0xdce8f0:0xd9edf5;
  for(int j=(std::max)(0,(int)cl.top-y);j<h&&y+j<cl.bottom;j++){int v=HH-vh+j/z;u32 sk=mix(a,b,(j/z*z)*255/h);for(int i=(std::max)(0,(int)cl.left-x);i<w&&x+i<cl.right;i++){int q=l+i/z-off;u32 c=v>=0&&q>=0&&q<W?fb[v*W+q]:0;cv->px[(y+j)*cv->w+x+i]=c>>24?over(c,0xff000000|sk)&0xffffff:sk;}}}
static void frame_(int x,int y,int w,int h){int b=P(10),u=U();
  for(int k=0;k<4;k++){int X=k==1?x+w-b:x,Y=k==3?y+h-b:y,q=k<2?b:w,e=k<2?h:b;fr(X,Y,q,e,WOOD);grain(X,Y,q,e,WOOD,k+9);}
  fr(x,y,w,u,0xb98254);fr(x,y,u,h,0xb98254);fr(x+w-u,y,u,h,WOODE);fr(x+b-u,y+b-u,w-2*b+2*u,u,WOODE);fr(x+b-u,y+b-u,u,h-2*b+2*u,WOODE);fr(x+w-b,y+b,u,h-2*b,0xb98254);fr(x+b,y+h-b,w-2*b,u,0xb98254);}
static void sill(int x,int y,int w){int u=U(),z=Z();pbox(x-P(8),y,w+P(16),P(16),0xa66e44);fr(x-P(2),y+P(16),w+P(4),u,0x1c110b);
  int Z2=z+1;const Spr&p=SPR[S_potsun];spriteO(S_potsun,x+P(22),y+u-p.h*Z2,Z2);int q=pet();if(q<0)return;
  int Z3=z+2;const Spr&a=SPR[q];int X=x+w-P(26)-a.w*Z3,Y=y+2*u-a.h*Z3;spriteO(q,X,Y,Z3);
  for(int k=0;k<2;k++){float t=fmodf(GetTickCount64()/3200.f+k*.5f,1.f);ptext(L"z",X-P(8)-(int)(P(12)*t),Y-P(6)-(int)(P(26)*t),mix(0xffffff,0x9fb8c8,(int)(200*t)),0x4f6b80);}}
static void thumb(int id,int x,int y,int w,int h,bool lock){
  fl();const Spr&p=SPR[id];const u32*AT=sheet(id);float z=(std::min)(w/(float)p.w,h/(float)p.h);if(z>1)z=(float)(std::min)((int)z,Z());int W_=(int)(p.w*z),H_=(int)(p.h*z),ox=x+(w-W_)/2,oy=y+h-H_;
  for(int j=0;j<H_;j++)for(int i=0;i<W_;i++){int X=ox+i,Y=oy+j;if(X<cl.left||X>=cl.right||Y<cl.top||Y>=cl.bottom)continue;
    int a0=(int)(i/z),a1=(std::max)(a0+1,(std::min)((int)p.w,(int)((i+1)/z))),b0=(int)(j/z),b1=(std::max)(b0+1,(std::min)((int)p.h,(int)((j+1)/z))),R=0,G_=0,B=0,A=0,n=0;
    for(int q=b0;q<b1&&q<p.h;q++)for(int k=a0;k<a1&&k<p.w;k++){u32 c=AT[(p.y+q)*ATLAS_W+p.x+k];int a=c>>24;n++;if(a<250)continue;A+=255;R+=c>>16&255;G_+=c>>8&255;B+=c&255;}
    if(!A)continue;int m=A/255;u32 c=lock?0x53382a:(u32)(R/m<<16|G_/m<<8|B/m);u32&d=cv->px[Y*cv->w+X];d=mix(d,c,A/n);}}
static wstring num(int n){wstring s=std::to_wstring(n);for(int i=(int)s.size()-3;i>0;i-=3)s.insert(i,TR?L".":L",");return s;}
static void field(int i,const wstring&t,int x,int y,int w){
  text(t,x,y,w,P(18),13,SUB);y+=P(23);int h=P(36);bool f=hE[i]&&GetFocus()==hE[i];
  pbox(x,y,w,h,0x1f140e,f?(u32)ACC:(u32)EDGE,false);
  if(!hA){text(*NAMES[i],x+P(12),y,w,h,14,TEXT);return;}
  RECT r={x+P(11),y+P(8),x+w-P(11),y+h-P(6)},q;GetWindowRect(hE[i],&q);MapWindowPoints(0,hA,(POINT*)&q,2);
  if(!EqualRect(&r,&q))SetWindowPos(hE[i],0,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_NOZORDER|SWP_NOACTIVATE);
  if(!IsWindowVisible(hE[i]))ShowWindow(hE[i],SW_SHOWNA);}

// pencerenin sabit zemini: cogu duz renk, bu yuzden renk+tekrar olarak saklanir (tam boy ikinci kopya tutulmaz)
static vector<u32> base; static vector<size_t> baseR;
static void packBase(const u32*p,int w,int h){base.clear();baseR.clear();for(int y=0;y<h;y++){baseR.push_back(base.size());for(int x=0;x<w;){u32 c=p[y*w+x]&0xffffff;int n=1;while(n<256&&x+n<w&&(p[y*w+x+n]&0xffffff)==c)n++;base.push_back((u32)(n-1)<<24|c);x+=n;}}base.shrink_to_fit();}
static void baseRow(u32*to,int y,int l,int r){const u32*q=&base[baseR[y]];for(int x=0;x<r;q++){int e=x+(int)(*q>>24)+1;u32 c=*q&0xffffff;for(int i=(std::max)(x,l),z=(std::min)(e,r);i<z;i++)to[i]=c;x=e;}}
static void dirty_(){if(hA)InvalidateRect(hA,0,FALSE);}
static void draw(){
  {static ULONGLONG l=0;ULONGLONG n=GetTickCount64();adt=hA?(float)(std::min)((ULONGLONG)60,n-l):0;l=n;moving=false;}
  cv=&app;hits.clear();setClip(0,0,cw,ch);int sw=P(206),key_=cw*31+ch*17+sy*7+dpi*3+paused;static int lk=0,lw_=0;
  if(base.empty()||lw_!=cw||baseR.size()!=(size_t)ch||lk!=key_){lk=key_;lw_=cw;lim={0,0,cw,ch};setClip(0,0,cw,ch);fr(0,0,cw,ch,BG);
    for(int y=0,k=0;y<ch;y+=P(58),k++){u32 c=mix(SIDE,0x3a2618,k%3*34);fr(0,y,sw,P(58),c);grain(0,y,sw,P(58),c,k+40);fr(0,y+P(58)-U(),sw,U(),0x140c07);}fr(sw-U(),0,U(),ch,0x140c07);
    if(!paused){int R=P(74),cx=P(22)+SPR[S_fire0].w*Z()/2,cy=ch-P(28);for(int j=-R;j<=R;j++)for(int i=-R;i<=R;i++){int X=cx+i,Y=cy+j;if(X<0||X>=sw||Y<0||Y>=ch)continue;float d=sqrtf((float)(i*i+j*j))/R;if(d<1){u32&p=cv->px[Y*cw+X];p=mix(p,0xff9a3c,(int)(80*(1-d)*(1-d)));}}}
    setClip(sw,0,cw,ch);glow_(sw,cw-sw,-sy);setClip(0,0,cw,ch);fl();packBase(cv->px,cw,ch);}
  else{fl();for(int j=cl.top;j<cl.bottom;j++)baseRow(cv->px+j*cw,j,cl.left,cl.right);}
  const wchar_t*NT[]={T_(L"Köyüm",L"My hamlet"),T_(L"Kişiselleştir",L"Personalize"),T_(L"Görünüm",L"Display"),T_(L"Projeler",L"Projects"),T_(L"Yapay zekâ",L"AI tools"),T_(L"Ayarlar",L"Settings"),T_(L"Ocak başı",L"Focus")};
  static const int NI[]={I_HOME,I_SELF,I_SCREEN,I_BOOK,I_SPARK,I_GEAR,I_TIME},ORD[]={0,6,1,2,3,4,5};
  for(int k=0;k<2;k++)fr(k?sw-P(38):P(36),0,U(),P(24)+7*P(50)-P(20),0x8f7553); // tabelalarin asildigi ip
  for(int k_=0;k_<7;k_++){int i=ORD[k_];
    int y=P(20)+k_*P(50),w=sw-P(28),h=P(38),u=U();float t=heat(NAV,i,hit(P(14),y,w,h,NAV,i)),o=anim(0x20000u+i,i==page?1.f:0.f);int O=(int)(255*o);
    pbox(P(14),y,w,h,mix(mix(WOODD,0xffd9a0,(int)(26*t)),WOOD,O));if(O>0){fr(P(14)+u,y+2*u,(int)(2*u*o+.5f),h-4*u,ACC);}
    for(int k=0;k<2;k++)fr(P(14)+w-4*u,k?y+h-5*u:y+3*u,u,u,mix(0x2f1c11,0x5b361d,O)); // civiler
    icon(NI[i],P(14)+P(14),y+(h-IW())/2,mix(0xcda878,0xffdf9a,O),mix(0x8c6443,0xc98a3c,O));
    text(NT[i],P(14)+P(24)+IW(),y,w-IW()-P(30),h,14,mix(mix(0xe3cfae,TEXT,(int)(255*t)),0xfff6dd,O),1);}
  {int z=Z(),fy=ch-P(14),lx=P(22);const Spr&q=SPR[S_fire0];if(!paused){int f=flame();sprite(f,lx,fy-SPR[f].h*z,z);}else fr(lx+P(4),fy-P(5),P(24),P(5),0x3f3029);
    text(paused?T_(L"Köy gizli",L"Hamlet hidden"):fState?(fHold?wstring(T_(L"Odak duraklatıldı",L"Focus paused")):(fState==1?T_(L"Odak · ",L"Focus · "):T_(L"Mola · ",L"Break · "))+fClock()).c_str():working?T_(L"Ateş harlı, işler yolunda",L"Busy and burning"):T_(L"Ocak yanıyor",L"The fire is lit"),lx+q.w*z+P(10),ch-P(38),sw-lx-q.w*z-P(14),P(22),12,SUB);}

  int x=sw+P(28),w=(std::min)(cw-sw-P(56),P(900)),R=x+w,y=P(52)-sy;setClip(sw,0,cw,ch);lights_(sw,cw-sw,-sy);
  if(hA)for(int i=0;i<4;i++)if(hE[i]&&IsWindowVisible(hE[i])&&(i<3?page!=1:page!=2||!wxOn))ShowWindow(hE[i],SW_HIDE);
  auto title=[&](const wchar_t*t,const wchar_t*d){ptext(t,x,y-P(4),TEXT,0x140c07);text(d,x,y+P(25),w-P(130),P(20),13,SUB);y+=P(62);};
  const int pad=P(18);auto rowT=[&](int ic,const wchar_t*t,const wchar_t*d,int H,int rw){icon(ic,x+pad,y+(H-IW())/2,ACC,0x9a6830);int X=x+pad+IW()+P(16),W_=w-(X-x)-pad-rw-P(14);text(t,X,y+H/2-P(21),W_,P(21),15,TEXT,1);text(d,X,y+H/2+P(1),W_,P(19),13,SUB);};
  if(page==0){
    int b=P(10),h=(std::max)(P(220),(std::min)(P(330),ch-P(430)));y-=P(8);preview(x+b,y+b,w-2*b,h-2*b);frame_(x,y,w,h);
    {int tw=ptw(vName),sx=x+P(34),q=tw+P(34),th=14*Z()+P(14);fr(sx+P(16),y+b,U(),P(14),0x8f7553);fr(sx+q-P(18),y+b,U(),P(14),0x8f7553);pbox(sx,y+b+P(12),q,th,WOOD);grain(sx+P(3),y+b+P(14),q-P(6),th-P(4),WOOD,5);ptext(vName,sx+P(17),y+b+P(12)+(th-14*Z())/2,0xfff6dd,0x4a2c17);}
    sill(x,y+h-U(),w);y+=h+P(26);
    if(opened(1)){const wchar_t*L[5];int n=0;while(n<5&&opened(n)){L[n]=rgName(n);n++;}seg(L,n,RG,REG_,x,y-P(8));y+=P(40);}
    bool end=G.built>=STAGE_N;wstring pc=T_(L"%",L"")+std::to_wstring((int)(progress()*100))+T_(L"",L"%");
    text(end?wstring(T_(L"Her yer tamam, sırada bir süsleme",L"All built, next: a decoration")):T_(L"Köyde sırada: ",L"Next in the village: ")+wstring(stName(G.built)),x,y,w-P(80),P(30),20,TEXT,1);text(pc,x,y,w,P(30),20,ACC,1,DT_RIGHT);y+=P(38);
    bar(x,y,w,P(20),anim(0x80000u,progress()));y+=P(26);
    text(stageLine(),x,y,w,P(20),13,SUB);text(num(G.pts)+L" / "+num(nextCost())+T_(L" emek",L" effort"),x,y,w,P(20),13,SUB,0,DT_RIGHT);
    y+=P(34);
    int tc=0;for(auto&r:repos)tc+=r.commits;
    const wstring V[4]={num(G.total),num(tc),num((int)rank_.size()),num(dayKey==today()?dayAI:0)};const wchar_t*L[4]={T_(L"Toplam emek",L"Total effort"),T_(L"Commit",L"Commits"),T_(L"Proje",L"Projects"),T_(L"Bugün yapay zekâ",L"AI today")};
    static const int SI[4]={I_HAMMER,I_COMMIT,I_BOOK,I_SPARK};
    int g=P(10),tw=(w-3*g)/4;for(int i=0;i<4;i++){int X=x+i*(tw+g),X2=x+(i+1)*(tw+g)-g;if(i==3)X2=R;panel(X,y,X2-X,P(62));ptext(V[i],X+P(14),y+P(8),0xffdc94,0x1a100b);text(L[i],X+P(14),y+P(36),tw-P(18),P(20),13,SUB);icon(SI[i],X2-P(12)-IW(),y+P(11),0xa9774a,0x75502f);}y+=P(74);
    // koyun yolculugu: bitenler, suradaki ve bekleyenler
    {const int N=7;std::vector<int> K;for(int k=0;k<STAGE_N;k++)if(!skipS(k))K.push_back(k);int gi=(int)(std::lower_bound(K.begin(),K.end(),G.built)-K.begin()),first=(std::max)(0,(std::min)((int)K.size()-N,gi-3)),ph=P(108),q=(w-2*P(8))/N;panel(x,y,w,ph);
      for(int i=0;i<N;i++){int k=K[first+i],X=x+P(8)+i*q;bool now=k==G.built,lock=k>G.built;
        if(now){pbox(X+P(2),y+P(7),q-P(4),ph-P(14),0x54371f,0xb77d35,false);}
        else if(i<N-1&&K[first+i+1]!=G.built)fr(X+q-U()/2,y+P(20),U(),ph-P(40),0x4a3326);
        if(ST[k].spr>=0)thumb(ST[k].spr,X+P(12),y+P(13),q-P(24),P(56),lock);
        else{u32 c1=lock?0x53382a:k==5||k>=VN?0x9c7a52:0x9a9188,c2=lock?0x45301f:k==5||k>=VN?0x7d5f3e:0x787069;int u=U(),m=P(8);for(int a=0;a<3;a++)for(int b=0;b<4;b++)fr(X+q/2-2*m+b*m+(a&1?m/2:0)-m/4,y+P(13)+P(56)-(3-a)*m,m-u,m-u,(a+b)&1?c1:c2);}
        text(stName(k),X+P(5),y+P(74),q-P(10),P(22),12,now?(u32)ACC:lock?0x9c8168:(u32)SUB,now?1:0,DT_CENTER);}
      y+=ph;}
    y+=P(24);{int tk=decoTokens();text(T_(L"Süs dükkânı",L"Decoration shop"),x,y,w,P(26),17,TEXT,1);text(std::to_wstring(tk)+T_(L" jeton · her 250 emekte bir yenisi",tk==1?L" token · one more every 250 effort":L" tokens · one more every 250 effort"),x,y,w,P(26),13,ACC,1,DT_RIGHT);y+=P(30);
      text(placing>=0?T_(L"Köyde koymak istediğin yere tıkla. Vazgeçmek için sağ tıkla ya da aynı süse yeniden bas.",L"Click the spot in your hamlet. Right-click, or press the same item again, to cancel."):T_(L"Bir süs seç, sonra köyde yerini göster. Sağ üstteki çizgi sonuncusunu kaldırır, jetonu geri gelir.",L"Pick an item, then show its spot in your hamlet. The dash in the corner removes the last one and refunds it."),x,y,w,P(20),13,placing>=0?(u32)ACC:(u32)SUB);y+=P(28);
      int cols=8,q=(w-2*P(8))/cols,chh=P(104),rows=(DI_N+cols-1)/cols;panel(x,y,w,rows*chh+P(12));
      for(int i=0;i<DI_N;i++){int X=x+P(8)+(i%cols)*q,Y=y+P(6)+(i/cols)*chh;int n=0;for(auto&d:udeco)n+=d.k==i;bool can=tk>=DIS[i].cost,on=placing==i;bool hv=hit(X+P(3),Y,q-P(6),chh-P(4),SHOP_,i);
        if(on||hv)pbox(X+P(3),Y,q-P(6),chh-P(4),on?0x54371f:0x3a271d,on?0xb77d35:(u32)EDGE,false);thumb(DIS[i].spr,X+P(12),Y+P(8),q-P(24),P(46),!can&&!on);
        text(T_(DIS[i].tr,DIS[i].en),X+P(4),Y+P(56),q-P(8),P(20),12,can||on?(u32)TEXT:0x9c8168,1,DT_CENTER);text(std::to_wstring(DIS[i].cost)+T_(L" jeton",DIS[i].cost==1?L" token":L" tokens")+(n?L" · "+std::to_wstring(n):wstring()),X+P(4),Y+P(76),q-P(8),P(18),11,SUB,0,DT_CENTER);
        if(n){bool rh=hit(X+q-P(26),Y+P(4),P(20),P(18),SHOPRM_,i);fr(X+q-P(22),Y+P(12),P(12),2*U(),rh?(u32)RED:0xa8957a);}}
      y+=rows*chh+P(12);}}
  else if(page==1){
    static const wchar_t*HT[]={L"Dağınık",L"Yandan ayrık",L"Kısa kıvırcık",L"Yataktan kalkmış",L"Küt",L"Uzun",L"Topuz",L"Örgülü"},*HE[]={L"Messy",L"Side part",L"Short curls",L"Bedhead",L"Bob",L"Long",L"Bun",L"Pigtails"},*BT[]={L"Beden A",L"Beden B"},*BE[]={L"Body A",L"Body B"},*PT[]={L"Kedi 1",L"Kedi 2",L"Köpek 1",L"Köpek 2",L"Yok"},*PE[]={L"Cat 1",L"Cat 2",L"Dog 1",L"Dog 2",L"None"};
    int pw=P(250),ph=P(202);y-=P(6);liveR={x+P(10),y+P(10),x+pw-P(10),y+ph-P(10)};person(x+P(10),y+P(10),pw-P(20),ph-P(20));frame_(x,y,pw,ph);int fl=x+pw+P(24),fw=R-fl;
    field(0,T_(L"Köyün adı",L"Hamlet name"),fl,y,fw);field(1,T_(L"Senin köylünün adı",L"Your villager's name"),fl,y+P(71),fw);field(2,T_(L"Hayvanının adı",L"Pet name"),fl,y+P(142),fw);y+=ph+P(18);
    u32 a[12],b[12],c[6];auto k=[](const unsigned char*q){return (u32)(q[0]<<16|q[1]<<8|q[2]);};
    for(int i=0;i<12;i++){a[i]=k(HAIRC[i][3]);b[i]=k(CLOTHC[i][3]);}for(int i=0;i<6;i++)c[i]=k(SKINC[i][4]);
    int lx=x+P(130),lw=R-pad-lx;static int hb=0;int y0=y,hN=hb?hb:P(72),pH=6*P(43)+hN+P(11)+2*P(13)-P(11);panel(x,y0,w,pH);y+=P(13);
    auto l2=[&](const wchar_t*t){text(t,x+pad,y,P(110),P(32),14,SUB);};
    l2(T_(L"Beden",L"Body"));seg(TR?BT:BE,2,look.body,BODY,lx,y-P(1));y+=P(43);
    l2(T_(L"Ten",L"Skin"));swatches(c,6,look.skin,SKIN,lx,y+P(2));y+=P(43);
    l2(T_(L"Saç modeli",L"Hair style"));{int e=chips(TR?HT:HE,HAIR_N,look.hair,HAIR,lx,y,lw);if(hb!=e-y){hb=e-y;moving=true;}y=e+P(11);}
    l2(T_(L"Saç rengi",L"Hair color"));swatches(a,12,look.hairC,HAIRCOL,lx,y+P(2));y+=P(43);
    l2(T_(L"Üst",L"Shirt"));swatches(b,12,look.shirt,SHIRT,lx,y+P(2));y+=P(43);
    l2(T_(L"Pantolon",L"Pants"));swatches(b,12,look.pants,PANTS,lx,y+P(2));y+=P(43);
    l2(T_(L"Hayvanın",L"Your pet"));seg(TR?PT:PE,5,look.pet,PET,lx,y-P(1));y=y0+pH+P(16);
    button(T_(L"Rastgele giydir",L"Surprise me"),x,y,B_RANDOM,false,false,I_DICE);y+=P(36);}
  else if(page==2){
    const wchar_t*M[]={T_(L"Otomatik",L"Automatic"),T_(L"Kış",L"Winter"),T_(L"İlkbahar",L"Spring"),T_(L"Yaz",L"Summer"),T_(L"Sonbahar",L"Autumn")},*K[]={T_(L"Solda",L"Left"),T_(L"Ortada",L"Center"),T_(L"Sağda",L"Right")},*Z[]={T_(L"Her zaman",L"Always"),T_(L"Yalnızca masaüstünde",L"Only on the desktop")};
    title(NT[2],T_(L"Köyün nerede, ne zaman ve nasıl görüneceğini seç.",L"Choose where, when and how your hamlet appears."));
    struct{int ic;const wchar_t*t,*s,**l;int n,c,id;}Q[]={{I_EYE,T_(L"Ne zaman görünsün?",L"When to show"),T_(L"Masaüstü seçiliyse, önüne pencere gelince gizlenir",L"On the desktop, it hides behind windows"),Z,2,deskOnly,VIS},{I_PIN,T_(L"Konum",L"Position"),T_(OS_(L"Görev çubuğunun hangi tarafında dursun",L"Ekranın hangi tarafında dursun"),OS_(L"Which side of the taskbar it sits on",L"Which side of the screen it sits on")),K,3,pos,POS},{season?I_SCAN+season:I_SNOW,T_(L"Mevsim",L"Season"),T_(L"Otomatik, takvime uyar",L"Automatic follows the calendar"),M,5,seasonOpt,SEASON}};
    if(mons.empty())findMon();int nm=(std::min)(6,(int)mons.size()),H=P(78);panel(x,y,w,((nm>1?7:6)+OS_(1,0))*H);
    for(auto&q:Q){int sw_=segW(q.l,q.n);rowT(q.ic,q.t,q.s,H,sw_);seg(q.l,q.n,q.c,q.id,R-pad-sw_,y+(H-P(34))/2);y+=H;stitch(x+pad,y,w-2*pad);
      if(q.id==VIS&&OS_(true,false)){rowT(I_SCREEN,T_(L"Üçlü tıkla pencereyi öne al",L"Triple-click window to front"),T_(L"Bir pencereye 3 kez tıklamak (veya Ctrl+Alt+H) onu köyün üstüne alır",L"Triple-click a window (or press Ctrl+Alt+H) to bring it over the hamlet"),H,P(52));toggle(R-pad,y+(H-P(28))/2,tripleOn,W_TRIPLE);y+=H;stitch(x+pad,y,w-2*pad);}
      if(q.id==POS&&nm>1){wstring N_[6];const wchar_t*L[6];for(int i=0;i<nm;i++){N_[i]=(nm<4?wstring(T_(L"Ekran ",L"Screen ")):wstring())+std::to_wstring(i+1)+(mons[i].prim?T_(L" (ana)",L" (main)"):L"");L[i]=N_[i].c_str();}
        int mw=segW(L,nm);rowT(I_SCREEN,T_(L"Monitör",L"Monitor"),monLost?T_(L"Seçtiğin ekran takılı değil, köy ana ekranda bekliyor",L"Your chosen screen is unplugged, so it waits on the main one"):T_(L"Köyün duracağı ekran, soldan sağa",L"The screen it lives on, from left to right"),H,mw);seg(L,nm,monNow,MON,R-pad-mw,y+(H-P(34))/2);y+=H;stitch(x+pad,y,w-2*pad);}}
    {int sw_=stepW()-P(44);rowT(I_SCAN,T_(L"Köy boyutu",L"Hamlet size"),nm>1?T_(L"Her ekran kendi boyutunu hatırlar",L"Each screen remembers its own size"):T_(L"Küçültünce ekranda daha az yer kaplar",L"Smaller takes up less of your screen"),H,sw_);step(2,R-pad-stepW(),y+(H-P(40))/2,L"");y+=H;stitch(x+pad,y,w-2*pad);}
    {const wchar_t*F[]={T_(L"Tasarruflu",L"Saver"),T_(L"Dengeli",L"Balanced"),T_(L"Akıcı",L"Smooth")};int sw_=segW(F,3);rowT(I_SCREEN,T_(L"Akıcılık",L"Smoothness"),T_(L"Saniyede 15, 30 veya 60 kare",L"15, 30 or 60 frames per second"),H,sw_);seg(F,3,fpsOpt,FPS,R-pad-sw_,y+(H-P(34))/2);y+=H;stitch(x+pad,y,w-2*pad);}
    rowT(I_SIGN,T_(L"Proje tabelaları",L"Project signs"),T_(L"Evlerin önünde proje adları yazar. Ekran paylaşırken kapatabilirsin.",L"Repo names in front of the houses. Handy to turn off while sharing your screen."),H,P(52));toggle(R-pad,y+(H-P(28))/2,signsOn,W_SIGNS);y+=H;
    y+=P(16);{const wchar_t*E_[]={T_(L"Altta",L"Bottom"),T_(L"Üstte",L"Top")};int H2=P(78),ew=segW(E_,2);panel(x,y,w,6*H2+(wxOn?P(76):0));
      rowT(I_PIN,T_(L"Kenar",L"Edge"),T_(L"Köy ekranın altında ya da üstünde dursun",L"Keep the hamlet at the bottom or the top of the screen"),H2,ew);seg(E_,2,edgeOpt,EDGE_,R-pad-ew,y+(H2-P(34))/2);y+=H2;stitch(x+pad,y,w-2*pad);
      {int sw_=stepW()-P(44);rowT(I_PIN,T_(L"Dikey kaydırma",L"Vertical offset"),T_(L"Yukarı (+) veya aşağı (-) kaydır. Tekerlekle 1 px, sayıya tıkla: sıfırla",L"Nudge up (+) or down (-). Scroll for 1 px, click value to reset"),H2,sw_);step(3,R-pad-stepW(),y+(H2-P(40))/2,L"");y+=H2;stitch(x+pad,y,w-2*pad);}
      rowT(I_SUN,T_(L"Dağlar, kale ve değirmen",L"Hills, castle and windmill"),T_(L"Uzakta dağlar, tepede kale, dönen yel değirmeni, balonlar",L"Distant hills, a castle, a turning windmill, balloons"),H2,P(52));toggle(R-pad,y+(H2-P(28))/2,hillOn,W_HILL);y+=H2;stitch(x+pad,y,w-2*pad);
      rowT(I_SUN,T_(L"Boyalı gökyüzü",L"Painted sky"),T_(L"Saate göre renk değiştiren gök, güneş, bulutlar ve yıldızlar",L"A sky that follows the hour: sun, clouds and stars"),H2,P(52));toggle(R-pad,y+(H2-P(28))/2,skyOn,W_SKY);y+=H2;stitch(x+pad,y,w-2*pad);
      rowT(I_SNOW,T_(L"Yılbaşı",L"Holidays"),T_(L"15 Aralık - 6 Ocak: Noel Baba, elfler, uçan kızak, yılbaşı geri sayımı",L"15 December to 6 January: Santa, elves, a flying sleigh, a New Year countdown"),H2,P(52));toggle(R-pad,y+(H2-P(28))/2,elfOn,W_ELF);y+=H2;stitch(x+pad,y,w-2*pad);
      rowT(I_LEAF,T_(L"Gerçek hava durumu",L"Real weather"),wxOn&&wxSt==2?T_(L"Bu şehir bulunamadı, adını kontrol et",L"Could not find this city"):wxOn&&wxSt==3?T_(L"Hava bilgisine şu an ulaşılamadı",L"Could not reach the weather service"):T_(L"Yağmur, sis, kar ve fırtına şehrindeki gibi olur. Yalnızca şehrin adı Open-Meteo'ya gider.",L"Rain, fog, snow and storms follow your city. Only the city name goes to Open-Meteo."),H2,P(52));toggle(R-pad,y+(H2-P(28))/2,wxOn,W_WX);y+=H2;
      if(wxOn){field(3,T_(L"Şehir",L"City"),x+pad,y-P(4),w-2*pad);y+=P(76);}}}
  else if(page==3){
    {int bw=button(T_(L"Repo ekle",L"Add repo"),R,y-P(1),B_ADD,true,false,I_COMMIT,true);button(T_(L"Yeniden tara",L"Rescan"),R-bw-P(10),y-P(1),B_SCAN,true,false,I_SCAN);}
    bool am=!addMsg.empty()&&GetTickCount64()-addT<9000;
    if(am)text(addMsg,x,y+P(25),w,P(20),13,addBad?(u32)RED:(u32)GREEN);title(NT[3],am?L"":scanning?T_(L"Projeler taranıyor…",L"Scanning for projects…"):rank_.empty()?T_(L"Henüz proje bulunamadı. Kendin ekleyebilirsin.",L"No projects found yet. You can add your own."):T_(L"Her proje kendi evini yapar: commit, kod ve yapay zekâ ile.",L"Each project builds its own house with commits, code and AI."));
    static const u32 F[PLOT_N]={0x8e3f33,0x596b2a,0x6b4524,0x2f5c98,0x2c6a4b,0x66568f,0x55555f,0x8a6220,0x596b2a,0x8e3f33,0x2f5c98,0x6b4524,0x2c6a4b};
    {if(ops.empty())findOps();vector<const wchar_t*> F;for(auto&o:ops)F.push_back(o.name.c_str());static int oh=0;int H=P(74),T0=P(64),hh=oh?oh:P(34),y0=y;panel(x,y,w,T0+hh+P(16)+H);{int H0=H;H=T0;rowT(I_DOOR,T_(OS_(L"Ctrl + tık ile ne açılsın?",L"⌘ + tık ile ne açılsın?"),OS_(L"What should Ctrl + click open?",L"What should ⌘ + click open?")),T_(OS_(L"Ctrl basılıyken eve tıklayınca proje burada açılır",L"⌘ basılıyken eve tıklayınca proje burada açılır"),OS_(L"Hold Ctrl and click a house to open its project here",L"Hold ⌘ and click a house to open its project here")),H,0);H=H0;}
      int e=chips(F.data(),(int)F.size(),opNow(),OPEN_,x+pad+IW()+P(16),y0+T0,w-2*pad-IW()-P(16))-y0-T0;if(e!=oh){oh=e;moving=true;}y=y0+T0+e+P(16);stitch(x+pad,y,w-2*pad);
      rowT(I_COMMIT,T_(L"Unutulan işleri göster",L"Show forgotten work"),T_(L"Gönderilmemiş iş tabelada ünlem olur, 30 gün uğranmayan evi sarmaşık sarar",L"Unsent work puts a mark on the sign, 30 quiet days grow ivy on the house"),H,P(52));toggle(R-pad,y+(H-P(28))/2,markOn,W_MARK);y+=H+P(16);}
    if(!rank_.empty())panel(x,y,w,(int)rank_.size()*P(58)+P(8));int H=P(58);y+=P(4);
    for(size_t i=0;i<rank_.size();i++){if(y<ch&&y+H>0){auto&r=repos[rank_[i]];bool hs_=r.plot>=0;int lv=lvOf(r.emek);int X=x+pad,E=R-pad;wstring gt=markOn?gitText(r):L"";bool hv=hit(X,y+P(8),P(154),P(40),PROJ,(int)i);
        if(hs_){fr(X+P(20),y+P(3),U(),P(11),0x8f7553);fr(X+P(130),y+P(3),U(),P(11),0x8f7553);pbox(X,y+P(13),P(154),P(32),0xeed9ac,F[r.plot]);text(r.name,X+P(8),y+P(14),P(138),P(30),13,hv?0xa8431f:0x3a2414,3,DT_CENTER);thumb(lv?HS[r.plot][(std::min)(lv,HL)-1]:(int)S_wood,X+P(168),y+P(8),P(44),P(42),false);}
        else{pbox(X,y+P(13),P(154),P(32),0x2c1d15,EDGE,false);text(r.name,X+P(8),y+P(14),P(138),P(30),13,hv?(u32)ACC:(u32)SUB,3,DT_CENTER);}
        {int X1=X+P(hs_?224:170),W1=w-P(hs_?224:170)-P(250)-pad;if(hs_){text(lotName(r)+(lv>HL?L" +"+std::to_wstring(lv-HL):wstring()),X1,y+P(9),W1,P(21),14,TEXT,1);bool vn=markOn&&vined(r);text(!gt.empty()?gt:vn?wstring(T_(L"Uzun süredir sessiz",L"Quiet for a while")):T_(L"Sıradaki: ",L"Next: ")+lotNext(r),X1,y+P(30),W1,P(19),13,!gt.empty()?(u32)ACC:(u32)SUB);}
          else text(r.emek>0||r.man>0?T_(L"Boş arsa bekliyor",L"Waiting for a free plot"):T_(L"İlk commit'ini bekliyor",L"Waiting for its first commit"),X1,y,W1,H,14,0x9c8168);}
        if(hs_)bar(E-P(250),y+P(26),P(112),P(6),lvP(r.emek));text(num(r.commits)+(TR?L" commit":r.commits==1?L" commit":L" commits"),E-P(134),y+P(9),P(106),P(21),13,TEXT,1,DT_RIGHT);text(num(r.emek)+T_(L" emek",L" effort"),E-P(134),y+P(30),P(106),P(19),12,SUB,0,DT_RIGHT);{bool q=hit(E-P(22),y+P(17),P(24),P(24),HIDE_,rank_[i]);int X0=E-P(16),Y0=y+P(23),u=U();for(int k=0;k<5;k++){u32 c=q?(u32)RED:0x7d6350;fr(X0+k*u,Y0+k*u,u,u,c);fr(X0+(4-k)*u,Y0+k*u,u,u,c);}}}
      y+=H;if(i+1<rank_.size())stitch(x+pad,y,w-2*pad);}y+=P(4);}
  else if(page==4){
    toggle(R,y+P(4),aiOn,W_AI);title(NT[4],T_(L"Yalnızca yanıt sayısı tutulur. Konuşmaların saklanmaz, hiçbir yere gönderilmez.",L"Only response counts are kept. Conversations are never stored or sent."));
    int d=dayKey==today()?dayAI:0;{int z=Z()+(d>=70)+(d>=150),H=P(118),bx=x+pad+P(96),ww=R-pad-bx;panel(x,y,w,H);int fx_=x+pad,fy=y+P(17);pbox(fx_,fy,P(78),P(84),0x1f140e,EDGE,false);
      if(d&&aiOn){fl();float F_=(std::min)(1.f,.35f+d/200.f);for(int j=U();j<P(84)-U();j++)for(int i=U();i<P(78)-U();i++){int X=fx_+i,Y=fy+j;if(X<cl.left||X>=cl.right||Y<cl.top||Y>=cl.bottom)continue;float a=(i-P(39))/(float)P(44),b=(j-P(66))/(float)P(62),q=a*a+b*b;if(q<1){u32&p=cv->px[Y*cv->w+X];p=mix(p,0xff8a2c,(int)(110*F_*(1-q)));}}}
      setClip((std::max)(sw,fx_+U()),(std::max)(0,fy+U()),fx_+P(78)-U(),fy+P(84)-U());if(d&&aiOn){int f=flame();const Spr&q=SPR[f];sprite(f,fx_+P(39)-q.w*z/2,fy+P(78)-q.h*z,z);}else fr(fx_+P(22),fy+P(70),P(34),P(7),0x4a3325);setClip(sw,0,cw,ch);
      text(T_(L"Bugünün ateşi",L"Today's fire"),bx,y+P(21),ww,P(22),15,TEXT,1);text(std::to_wstring(d)+L" / 200"+T_(L" emek",L" effort"),bx,y+P(21),ww,P(22),15,ACC,1,DT_RIGHT);bar(bx,y+P(50),ww,P(20),anim(0x80001u,d/200.f));text(T_(L"Her 4 yanıt ateşe bir odun atar, yani 1 emek",L"Every 4 responses add a log, worth 1 effort"),bx,y+P(78),ww,P(20),13,SUB);y+=H+P(22);}
    {const wchar_t*F[]={T_(L"Yalnızca bayrak",L"Flag only"),T_(L"Bildirim",L"Notify"),T_(L"Bildirim ve çan",L"Notify and ring")};int H=P(74),sw_=segW(F,3);size_t nw=ntOn?(std::min)((size_t)4,waits.size()):0;panel(x,y,w,(ntOn?2:1)*H+(int)nw*P(48));
      rowT(I_PIN,T_(L"Seni bekleyen işler",L"Work waiting for you"),T_(L"İş bitince projenin evinde bayrak dalgalanır (Claude Code ve Codex)",L"A flag flies on the project's house when a task ends (Claude Code and Codex)"),H,P(52));toggle(R-pad,y+(H-P(28))/2,ntOn,W_NT);y+=H;
      if(ntOn){stitch(x+pad,y,w-2*pad);rowT(I_BELL,T_(L"Nasıl haber versin?",L"How to tell you"),T_(L"Odak turunda her zaman sessiz kalır",L"Always quiet during a focus round"),H,sw_);seg(F,3,ntHow,HOW,R-pad-sw_,y+(H-P(34))/2);y+=H;}
      for(size_t i=0;i<nw;i++){auto&q=waits[waits.size()-1-i];stitch(x+pad,y,w-2*pad);fr(x+pad+P(4),y+P(17),P(13),P(13),q.kind==2?0xf08a2c:0x4faa4a);int bw=button(T_(L"Git",L"Go"),R-pad,y+P(6),1000+(int)(waits.size()-1-i),true);int nx=x+pad+IW()+P(16),nl=(std::min)(P(200),measure(q.name,14,1)+P(12));text(q.name,nx,y,nl,P(48),14,TEXT,1);text(waitText(q),nx+nl,y,R-pad-bw-P(12)-nx-nl,P(48),13,SUB);y+=P(48);}y+=P(20);}
    {int H=P(74);panel(x,y,w,H);rowT(I_SELF,T_(L"Ajanlar köyde yaşasın",L"Agents live in the hamlet"),T_(L"Çalışan her oturum projesinin evinde çekiç sallar, seni beklerken baloncuk çıkar",L"Each running session hammers at its project's house and shows a bubble when it needs you"),H,P(52));toggle(R-pad,y+(H-P(28))/2,agentsOn,W_AGENT);y+=H+P(22);}
    vector<std::pair<const wchar_t*,int>> v;for(auto&s:seen)if(s.n)v.push_back({s.name,s.n});std::sort(v.begin(),v.end(),[](auto&a,auto&b){return a.second>b.second;});
    text(T_(L"Köy açıldığından beri",L"Since the hamlet opened"),x,y,w,P(22),15,TEXT,1);y+=P(30);
    int H=P(44);panel(x,y,w,(std::max)(1,(int)v.size())*H);
    if(v.empty()){text(T_(L"Henüz hareket yok. Bir araçla çalışmaya başlayınca burada görünür.",L"Nothing yet. Tools show up here once you use them."),x+pad,y,w-2*pad,H,13,SUB);y+=H;}
    for(size_t i=0;i<v.size();i++){auto&s=v[i];auto&q=seenOf(s.first);bool on=q.last&&GetTickCount64()-q.last<75000;fr(x+pad,y+P(18),P(8),P(8),on?(u32)ACC:0x7d6350);text(s.first,x+pad+P(20),y,P(170),H,14,TEXT,1);
      bar(x+pad+P(200),y+P(19),w-2*pad-P(320),P(6),s.second/(float)v[0].second);text(num(s.second)+T_(L" yanıt",L" responses"),x,y,w-pad,H,13,SUB,0,DT_RIGHT);y+=H;if(i+1<v.size())stitch(x+pad,y,w-2*pad);}
    y+=P(22);text(T_(L"Takip edilenler",L"Being watched"),x,y,w,P(22),15,TEXT,1);y+=P(30);
    vector<const wchar_t*> u;int X=x;auto put=[&](const wchar_t*n){for(auto q:u)if(!wcscmp(q,n))return;u.push_back(n);int q=measure(n,13)+P(20);if(X+q>R){X=x;y+=P(34);}pbox(X,y,q,P(27),0x3a271d,EDGE,false);text(n,X,y,q,P(27),13,SUB,0,DT_CENTER);X+=q+P(7);};
    for(auto*q:watches)if(q->h!=INVALID_HANDLE_VALUE)for(int t:q->tools)put(TOOLS[t].name);for(auto&a:APPS)put(a.name);y+=P(27);}
  else if(page==6){
    int b=P(10),h=(std::max)(P(170),(std::min)(P(250),ch-P(OS_(508,446))));y-=P(8);hearth_(x+b,y+b,w-2*b,h-2*b);frame_(x,y,w,h);y+=h+P(14);
    int H=P(98);panel(x,y,w,H);wchar_t d0[16];swprintf(d0,16,L"%02d:00",fSet[0]);wstring c=fState?fClock():wstring(d0);ptext(c,x+pad,y+P(16),fState==1&&!fHold?0xffdc94:0xd3bb9b,0x1a100b,2);
    int X=x+pad+ptw(c)*2+P(22),bx=R-pad;
    if(!fState)bx-=button(T_(L"Ocağı yak",L"Light the fire"),bx,y+P(18),B_FSTART,true,false,I_SPARK,true);
    else if(fState==1){bx-=button(T_(L"Bırak",L"Give up"),bx,y+P(18),B_FSTOP,true);bx-=P(8);bx-=button(fHold?T_(L"Devam et",L"Resume"):T_(L"Duraklat",L"Pause"),bx,y+P(18),B_FHOLD,true,false,-1,fHold);}
    else bx-=button(T_(L"Molayı bitir",L"End break"),bx,y+P(18),B_FSTOP,true);
    int tw=bx-X-P(12);int em=(std::max)(0,(std::min)(fState==1?fLen:fSet[0],200-fMinToday()));
    text(fState==1?(fHold?T_(L"Duraklatıldı",L"Paused"):T_(L"Odak zamanı",L"Time to focus")):fState==2?T_(L"Mola zamanı",L"Break time"):T_(L"Ocak seni bekliyor",L"The hearth is ready"),X,y+P(15),tw,P(24),17,TEXT,1);
    wstring sb=fState==1?(em?T_(L"Bitince +",L"Finish for +")+std::to_wstring(em)+T_(L" emek",L" effort"):wstring(T_(L"Bugünkü odak emeği doldu",L"Daily focus effort is full"))):fState==2?wstring(T_(L"Kalk, esne, bir su iç",L"Stand up, stretch, have some water")):std::to_wstring(fSet[0])+T_(L" dk odak, ",L" min focus, ")+std::to_wstring(fSet[1])+T_(L" dk mola",L" min break");
    text(sb,X,y+P(38),tw,P(20),13,SUB);bar(x+pad,y+H-P(26),w-2*pad,P(14),fState==1?fProg:fState==2?(float)(1-fLeft/(fBrk*60.)):0);y+=H+P(14);
    int h2=P(62);panel(x,y,w,OS_(3,2)*h2);int s1=R-pad-stepW(),s0=s1-stepW()-P(16);
    rowT(I_TIME,T_(L"Süreni kur",L"Set your time"),T_(L"Tekerlek 1 dk değiştirir",L"Scroll for 1 min steps"),h2,R-pad-s0);step(0,s0,y+(h2-P(40))/2,T_(L"Odak",L"Focus"));step(1,s1,y+(h2-P(40))/2,T_(L"Mola",L"Break"));y+=h2;stitch(x+pad,y,w-2*pad);
    rowT(I_BELL,T_(L"Çan sesi",L"Bell"),T_(L"Tur ve mola bitince yumuşak bir çan çalar",L"A soft bell when a round or break ends"),h2,P(52));toggle(R-pad,y+(h2-P(28))/2,fBell,W_BELL);y+=h2;
    if(OS_(true,false)){stitch(x+pad,y,w-2*pad);int b_=P(62);if(qOpt)b_+=button(T_(L"İzinli uygulamalar",L"Allowed apps"),R-pad-P(62),y+P(13),B_QUIET,true)+P(10);
      rowT(I_BELL,T_(L"Bildirimleri sustur",L"Silence notifications"),qErr?T_(L"Windows buna izin vermedi, odak normal sürer",L"Windows did not allow it, focus works as usual"):qOpt?T_(L"Turda yalnızca izinliler ulaşır",L"Only allowed apps get through"):T_(L"Odak turunda açılır, molada kapanır",L"On during a focus round, off for the break"),h2,b_);toggle(R-pad,y+(h2-P(28))/2,qOpt,W_QUIET);y+=h2;}y+=P(14);
    {const wchar_t*B_[]={T_(L"Kapalı",L"Off"),T_(L"30 dk",L"30 min"),T_(L"45 dk",L"45 min"),T_(L"60 dk",L"60 min"),T_(L"90 dk",L"90 min")};int bw=segW(B_,5),cur=brkMin==30?1:brkMin==45?2:brkMin==60?3:brkMin==90?4:0;panel(x,y,w,2*h2);
      rowT(I_TIME,T_(L"Mola hatırlatması",L"Break reminder"),T_(L"Bu kadar çalışınca köylün su içmeyi, esnemeyi hatırlatır",L"After this long your villager reminds you to drink water or stretch"),h2,bw);seg(B_,5,cur,BRK_,R-pad-bw,y+(h2-P(34))/2);y+=h2;stitch(x+pad,y,w-2*pad);
      rowT(I_SNOW,T_(L"Sessiz saatler",L"Quiet hours"),T_(L"22:00 ile 08:00 arası hatırlatma gelmez",L"No reminders between 22:00 and 08:00"),h2,P(52));toggle(R-pad,y+(h2-P(28))/2,qhOn,W_QH);y+=h2+P(14);}
    int n=fToday(),hh=P(70);panel(x,y,w,hh);text(T_(L"Bugünün odunları",L"Logs on the fire today"),x+pad,y+P(8),P(220),P(20),13,SUB);
    for(int i=0;i<8;i++)log_(x+pad+i*P(36),y+P(35),i<n);if(n>8)text(L"+"+std::to_wstring(n-8),x+pad+8*P(36),y+P(30),P(40),P(28),14,ACC,1);
    const wstring V[3]={std::to_wstring(fMinToday())+T_(L" dk",L" min"),std::to_wstring(fStreakNow())+T_(L" gün",fStreakNow()==1?L" day":L" days"),num(fTotal/60)+T_(L" sa ",L" h ")+std::to_wstring(fTotal%60)+T_(L" dk",L" min")};const wchar_t*VL[3]={T_(L"Bugün",L"Today"),T_(L"Üst üste",L"In a row"),T_(L"Toplam",L"Total")};
    int X3=x+pad+P(345),cw3=(R-pad-X3)/3;for(int i=0;i<3;i++){text(VL[i],X3+i*cw3,y+P(8),cw3,P(20),13,SUB);text(V[i],X3+i*cw3,y+P(31),cw3,P(26),17,0xffdc94,1);}y+=hh;}
  else{
    const wchar_t*L[]={T_(L"Otomatik",L"Automatic"),L"Türkçe",L"English"};title(NT[5],T_(L"Köyün çalışma düzeni ve dili.",L"How the hamlet runs, and its language."));
    int H=P(78);panel(x,y,w,5*H);
    rowT(I_EYE,T_(L"Köyü göster",L"Show the hamlet"),T_(L"Kapatınca köy gizlenir, emek birikmeye devam eder",L"When off the hamlet hides but keeps collecting effort"),H,P(52));toggle(R-pad,y+(H-P(28))/2,!paused,W_SHOW);y+=H;stitch(x+pad,y,w-2*pad);
    rowT(I_POWER,T_(OS_(L"Windows açılınca başlat",L"Mac açılınca başlat"),OS_(L"Start with Windows",L"Open at login")),T_(L"Köy sessizce açılır, bu pencere açılmaz",L"The hamlet starts quietly, without this window"),H,P(52));toggle(R-pad,y+(H-P(28))/2,autoOn(),W_AUTO);y+=H;stitch(x+pad,y,w-2*pad);
    rowT(I_SPARK,T_(L"Yeni sürümü haber ver",L"Tell me about new versions"),T_(L"Günde bir kez GitHub'a sorar, senden hiçbir bilgi göndermez",L"Asks GitHub once a day and sends nothing about you"),H,P(52));toggle(R-pad,y+(H-P(28))/2,updOn,W_UPD);y+=H;stitch(x+pad,y,w-2*pad);
    rowT(I_NOTE,T_(L"Sağ tıkla not yapıştır",L"Right-click to stick a note"),T_(L"Masaüstünde boş yere sağ tıklayınca küçük bir tabela çıkar",L"A small sign appears when you right-click an empty spot on the desktop"),H,P(52));toggle(R-pad,y+(H-P(28))/2,noteOn,W_NOTE);y+=H;stitch(x+pad,y,w-2*pad);
    int lw=segW(L,3);rowT(I_GLOBE,T_(L"Dil",L"Language"),T_(OS_(L"Otomatik, Windows diline uyar",L"Otomatik, Mac diline uyar"),OS_(L"Automatic follows Windows",L"Automatic follows your Mac")),H,lw);seg(L,3,langOpt,LANG_,R-pad-lw,y+(H-P(34))/2);y+=H+P(18);
    static int ab=0;int y0=y,aH=ab?ab:P(122);panel(x,y0,w,aH);y+=P(18);
    ptext(L"Desk Hamlet",x+pad,y-P(2),0xffdc94,0x1a100b);{int vx=x+pad+ptw(L"Desk Hamlet")+P(10);text(VER BETA,vx,y,P(OS_(50,90)),P(22),13,0xa98a6e);const wstring us=updSt==1?T_(L"Bakılıyor…",L"Checking…"):updSt==3||updSt==5?T_(L"İndiriliyor, köy birazdan yeniden açılacak",L"Downloading, the hamlet will reopen in a moment"):updSt==4?T_(L"Ulaşılamadı, biraz sonra yeniden dene",L"Could not reach it, try again later"):updSt==0&&updMan?T_(L"En yeni sürümü kullanıyorsun",L"You have the latest version"):L"";text(us,vx+P(OS_(54,94)),y,w-(vx-x)-P(OS_(54,94))-pad,P(22),13,updSt==4?(u32)RED:(u32)GREEN);}y+=P(32);
    y+=para(T_(L"Commit'lerinle büyüyen küçük bir köy. İnternete yalnızca yeni sürüm sormak için bağlanır. Kod MIT lisanslı, çizimler LPC sanatçılarına ait.",L"A tiny village that grows with your commits. It only goes online to check for new versions. MIT licensed code, art by LPC artists."),x+pad,y,w-2*pad,13,SUB)+P(14);
    int X=x+pad;X+=button(L"GitHub",X,y,B_GIT)+P(8);X+=button(T_(L"Hata bildir",L"Report a bug"),X,y,B_BUG,false,false,I_BUG)+P(8);button(T_(L"Kayıt klasörü",L"Data folder"),X,y,B_FOLDER);if(updSt!=1&&updSt!=3&&updSt!=5)button((updSt==2||(updSt==4&&!updVer.empty()))?updVer+T_(L" sürümüne güncelle",L": update now"):wstring(T_(L"Güncellemeye bak",L"Check for updates")),R-pad,y,B_UPD,true,false,I_SCAN,(updSt==2||(updSt==4&&!updVer.empty())));y+=P(36)+P(18);if(ab!=y-y0){ab=y-y0;moving=true;}
    y+=P(18);button(T_(L"Köyden çık",L"Quit Desk Hamlet"),x,y,B_EXIT,false,true,I_DOOR);if(!rmAsk)button(T_(L"Desk Hamlet'i kaldır",L"Uninstall Desk Hamlet"),x+w,y,B_RM,true);y+=P(36);
    if(rmAsk){y+=P(14);int y1=y,h1=rmH?rmH:P(150);panel(x,y1,w,h1);y+=P(18);text(T_(L"Her şey silinsin mi?",L"Remove everything?"),x+pad,y,w-2*pad,P(24),17,0xffdc94,1);y+=P(30);
      y+=para(T_(OS_(L"Köyün, ilerlemen, ayarların, Windows ile açılma kaydı ve uygulamanın kendisi bu bilgisayardan kalıcı olarak silinir. Geri alınamaz. Projelerine dokunulmaz.",L"Köyün, ilerlemen, ayarların, açılışta başlama kaydı ve uygulamanın kendisi bu Mac'ten kalıcı olarak silinir. Geri alınamaz. Projelerine dokunulmaz."),OS_(L"Your village, progress, settings, the start with Windows entry and the app itself are permanently deleted from this PC. This cannot be undone. Your projects are not touched.",L"Your village, progress, settings, the open at login entry and the app itself are permanently deleted from this Mac. This cannot be undone. Your projects are not touched.")),x+pad,y,w-2*pad,14,SUB)+P(14);
      int X=x+pad;X+=button(T_(L"Vazgeç",L"Keep it"),X,y,B_RMNO,false,false,-1,true)+P(8);button(T_(L"Evet, hepsini sil",L"Yes, remove everything"),X,y,B_RMYES,false,true);y+=P(36)+P(18);if(rmH!=y-y1){rmH=y-y1;moving=true;}}}
  maxY=(std::max)(0,y+sy+P(24)-ch);if(sy>maxY){sy=maxY;dirty_();}
  if(maxY>0){int bh=(std::max)(P(30),ch*ch/(ch+maxY));fr(cw-P(9),(ch-bh)*sy/maxY,P(5),bh,WOOD);}
  if(adt>0){ULONGLONG e=GetTickCount64()-pageT;if(e<150){fl();int k=255-(int)(e*255/150);vector<u32> b(cw);for(int j=cl.top;j<cl.bottom;j++){baseRow(b.data(),j,0,cw);for(int i=(std::max)(sw,(int)cl.left);i<cl.right;i++){u32&p=cv->px[j*cw+i];p=mix(p,b[i],k);}}moving=true;}}}

static void go(int p){rmAsk=false;if(p==3)ops.clear();if(p!=page){page=p;sy=0;pageT=GetTickCount64();}kf=-1;if(hA)SetFocus(hA);dirty_();}
static void commit(int i){
  if(!hE[i])return;wchar_t b[64];GetWindowTextW(hE[i],b,64);wstring t=b;size_t a=t.find_first_not_of(L' ');
  t=a==wstring::npos?L"":t.substr(a,t.find_last_not_of(L' ')-a+1);
  if(t.empty()&&i<3){SetWindowTextW(hE[i],NAMES[i]->c_str());return;}
  if(t!=*NAMES[i]){*NAMES[i]=t;if(i==3){wxChanged();save();dirty_();return;}applySelf();rebuild();save();}}
static void open(const wchar_t*u){ShellExecuteW(hA,L"open",u,0,0,SW_SHOWNORMAL);}
static void setPaused(bool p){paused=p;if(p)clearFront();if(hV)ShowWindow(hV,paused||away?SW_HIDE:SW_SHOWNOACTIVATE);full=true;dirty_();}
static void act(int id,int a){
  bool redo=false;
  switch(id){
    case NAV:go(a);return;
    case BODY:look.body=a;redo=true;break;case SKIN:look.skin=a;redo=true;break;case HAIR:look.hair=a;redo=true;break;case HAIRCOL:look.hairC=a;redo=true;break;
    case SHIRT:look.shirt=a;redo=true;break;case PANTS:look.pants=a;redo=true;break;case PET:look.pet=a;redo=true;break;case SEASON:seasonOpt=a;redo=true;break;
    case POS:pos=a;place();break;
    case MON:moveMon(a);break;
    case OPEN_:openBy=ops[a].id;break;case HOW:ntHow=a;if(a==2)chime(true,true);break;case HIDE_:repoHide(a);break;case PROJ:if(a<(int)rank_.size())openDir(rdir(repos[rank_[a]]));break;
    case VIS:deskOnly=a!=0;if(!deskOnly)tucked=false;else clearFront();break;
    case FPS:fpsOpt=a;break;case REG_:setRegion(a);break;case EDGE_:edgeOpt=a;place();break;case BRK_:{static const int V[5]={0,30,45,60,90};brkMin=V[a];useMin=0;break;}case SHOP_:if(placing==a)placeStop();else startPlace(a);break;case SHOPRM_:decoRemove(a);break;
    case FSTEP:{if(a==8){if(vOff){vOff=0;place();}break;}int i=a/2,d=a&1?1:-1;if(i==2){sizeBy(d);break;}if(i==3){int m=((vOff%4)+4)%4;d=d>0?4-m:-(m?m:4);stepBy(3,d);break;}if(!i){int v=fSet[0];d=d>0?5-v%5:-(v%5?v%5:5);}stepBy(i,d);break;}
    case LANG_:langOpt=a;setLang();ops.clear();tray(NIM_MODIFY);break;
    case SWITCH:if(a==W_SIGNS){signsOn=!signsOn;redo=true;}else if(a==W_AUTO)autoSet(!autoOn());else if(a==W_SHOW)setPaused(!paused);else if(a==W_BELL){fBell=!fBell;if(fBell)chime(true);else PlaySoundW(0,0,0);}else if(a==W_NT){ntOn=!ntOn;if(!ntOn){waits.clear();sess.clear();}flagsUp();}else if(a==W_MARK){markOn=!markOn;redo=true;}else if(a==W_UPD)updOn=!updOn;else if(a==W_NOTE){noteOn=!noteOn;noteTouch();}else if(a==W_AGENT){agentsOn=!agentsOn;agentPoll();}else if(a==W_ELF){elfOn=!elfOn;full=true;}else if(a==W_HILL){hillOn=!hillOn;redo=true;}else if(a==W_SKY){skyOn=!skyOn;skQ=-1;full=true;}else if(a==W_QH)qhOn=!qhOn;else if(a==W_WX){wxOn=!wxOn;wxChanged();}else if(a==W_QUIET){qOpt=!qOpt;qErr=false;quietSync();}else if(a==W_TRIPLE)tripleOn=!tripleOn;else aiOn=!aiOn;break;
    case BTN:if(a==B_RANDOM){look={ri(0,1),ri(0,HAIR_N-1),ri(0,11),ri(0,11),ri(0,11),ri(0,5),look.pet};redo=true;}
      else if(a>=1000){if(a-1000<(int)waits.size())waitGo(waits[a-1000].id);}else if(a==B_UPD){if(updSt==2||(updSt==4&&!updVer.empty()))updGet();else updCheck(true);}
      else if(a==B_FSTART)focusStart();else if(a==B_FSTOP)focusStop();else if(a==B_FHOLD)focusHold();
      else if(a==B_SCAN)startScan();else if(a==B_ADD)repoPick(hA);else if(a==B_FOLDER)open(DIR.c_str());else if(a==B_QUIET)open(L"ms-settings:notifications");
      else if(a==B_BUG)open(L"https://github.com/bugrahnd/desk-hamlet/issues/new");else if(a==B_GIT)open(L"https://github.com/bugrahnd/desk-hamlet");
      else if(a==B_EXIT){DestroyWindow(hMain);return;}else if(a==B_RMYES){wipe();return;}else if(a==B_RM||a==B_RMNO){rmAsk=a==B_RM;if(rmAsk)sy=99999;dirty_();return;}}
  if(redo){applySelf();rebuild();}save();dirty_();}
static const Hit* at(int x,int y){for(size_t i=hits.size();i-->0;)if(PtInRect(&hits[i].r,{x,y})&&(hits[i].id==NAV||x>=P(206)))return &hits[i];return 0;}
static LRESULT CALLBACK aProc(HWND h,UINT m,WPARAM w,LPARAM l){
  switch(m){
  case WM_PAINT:{PAINTSTRUCT p;HDC d=BeginPaint(h,&p);RECT r;GetClientRect(h,&r);
    if(r.right>0&&r.bottom>0&&hA){
#ifdef __APPLE__
      dpi=GetDpiForWindow(h);
#endif
      cw=r.right;ch=r.bottom;size(app,cw,ch);double t0=qms();lim=p.rcPaint;draw();lim={0,0,99999,99999};nP++;tP+=qms()-t0;if(moving)SetTimer(h,1,15,0);else KillTimer(h,1);setClip(0,0,cw,ch);BitBlt(d,p.rcPaint.left,p.rcPaint.top,p.rcPaint.right-p.rcPaint.left,p.rcPaint.bottom-p.rcPaint.top,app.dc,p.rcPaint.left,p.rcPaint.top,SRCCOPY);}EndPaint(h,&p);return 0;}
  case WM_ERASEBKGND:return 1;
  case WM_TIMER:dirty_();return 0;
  case WM_SIZE:dirty_();return 0;
  case WM_GETMINMAXINFO:((MINMAXINFO*)l)->ptMinTrackSize={P(940),P(520)};return 0;
  case WM_DPICHANGED:{dpi=HIWORD(w);RECT*r=(RECT*)l;for(HWND e:hE)SendMessageW(e,WM_SETFONT,(WPARAM)font(14),TRUE);SetWindowPos(h,0,r->left,r->top,r->right-r->left,r->bottom-r->top,SWP_NOZORDER|SWP_NOACTIVATE);dirty_();return 0;}
  case WM_MOUSEMOVE:{TRACKMOUSEEVENT t={sizeof t,TME_LEAVE,h,0};TrackMouseEvent(&t);const Hit*q=at((short)LOWORD(l),(short)HIWORD(l));int i=q?q->id:0,a=q?q->a:0;if(i!=hotId||a!=hotA){hotId=i;hotA=a;dirty_();}return 0;}
  case WM_MOUSELEAVE:hotId=0;dirty_();return 0;
  case WM_SETCURSOR:if(LOWORD(l)==HTCLIENT&&(HWND)w==h){SetCursor(LoadCursorW(0,hotId?IDC_HAND:IDC_ARROW));return TRUE;}break;
  case WM_LBUTTONDOWN:{SetFocus(h);kf=-1;const Hit*q=at((short)LOWORD(l),(short)HIWORD(l));if(q){Hit c=*q;prId=c.id;prA=c.a;prT=GetTickCount64();act(c.id,c.a);}else dirty_();return 0;}
  case WM_MOUSEWHEEL:{if(page==6||page==2){POINT q={(short)LOWORD(l),(short)HIWORD(l)};ScreenToClient(h,&q);for(int i=page==2?2:0,e=page==2?4:2;i<e;i++)if(PtInRect(&stR[i],q)){stepBy(i,GET_WHEEL_DELTA_WPARAM(w)>0?1:-1);return 0;}}int o=sy;sy=(std::max)(0,(std::min)(maxY,sy-GET_WHEEL_DELTA_WPARAM(w)*P(60)/120));if(o!=sy)dirty_();return 0;}
  case WM_KEYDOWN:
    if(w==VK_ESCAPE){PostMessageW(h,WM_CLOSE,0,0);return 0;}
    if(w==VK_TAB&&!hits.empty()){int n=(int)hits.size();kf=GetKeyState(VK_SHIFT)<0?(kf<=0?n-1:kf-1):(kf+1)%n;Hit&q=hits[kf];
      if(q.id!=NAV){if(q.r.top<0)sy=(std::max)(0,sy+(int)q.r.top-P(20));else if(q.r.bottom>ch)sy=(std::min)(maxY,sy+(int)q.r.bottom-ch+P(20));}dirty_();return 0;}
    if((w==VK_SPACE||w==VK_RETURN)&&kf>=0&&kf<(int)hits.size()){Hit c=hits[kf];act(c.id,c.a);return 0;}break;
  case WM_COMMAND:if(LOWORD(w)>=500&&LOWORD(w)<504){if(HIWORD(w)==EN_KILLFOCUS)commit(LOWORD(w)-500);if(HIWORD(w)==EN_KILLFOCUS||HIWORD(w)==EN_SETFOCUS)dirty_();}return 0;
#ifndef __APPLE__
  case WM_CTLCOLOREDIT:{static HBRUSH b=CreateSolidBrush(RGB(0x1f,0x14,0x0e));SetTextColor((HDC)w,RGB(0xfb,0xee,0xd3));SetBkColor((HDC)w,RGB(0x1f,0x14,0x0e));return (LRESULT)b;}
#endif
  case WM_CLOSE:for(int i=0;i<4;i++)commit(i);DestroyWindow(h);return 0;
  case WM_DESTROY:hA=0;for(auto&q:regB)vector<u32>().swap(q);for(HWND&e:hE)e=0;size(app,0,0);vector<Hit>().swap(hits);vector<u32>().swap(base);vector<size_t>().swap(baseR);vector<An>().swap(an);SetProcessWorkingSetSize(GetCurrentProcess(),(SIZE_T)-1,(SIZE_T)-1);return 0;}
  return DefWindowProcW(h,m,w,l);}
static void show(int p=-1){
  if(p>=0)go(p);
  if(hA){if(IsIconic(hA))ShowWindow(hA,SW_RESTORE);SetForegroundWindow(hA);return;}
#ifdef __APPLE__
  sy=0;hotId=0;kf=-1;HWND n=w_make(2,aProc,0,0,L"Desk Hamlet",0,0,976,756);dpi=GetDpiForWindow(n);for(int i=0;i<4;i++)hE[i]=w_make(4,0,n,500+i,*NAMES[i],0,0,10,10);
#else
  HDC s=GetDC(0);dpi=GetDeviceCaps(s,LOGPIXELSX);ReleaseDC(0,s);RECT r;SystemParametersInfoW(SPI_GETWORKAREA,0,&r,0);int aw=r.right-r.left,ah=r.bottom-r.top;
  int w=(std::min)(P(976),aw),h=(std::min)(P(784),ah),y=r.top+(std::max)(0,(ah-P(120)-h)/2);sy=0;hotId=0;kf=-1;
  HWND n=CreateWindowExW(0,L"KoyApp",L"Desk Hamlet",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,(r.left+r.right-w)/2,y,w,h,0,0,hI,0);if(!n)return;
  UINT d=GetDpiForWindow(n);if(d)dpi=d;BOOL on=TRUE;DwmSetWindowAttribute(n,20,&on,sizeof on);COLORREF c=RGB(0x22,0x16,0x0f);DwmSetWindowAttribute(n,35,&c,sizeof c);
  for(int i=0;i<4;i++){hE[i]=CreateWindowExW(0,L"EDIT",NAMES[i]->c_str(),WS_CHILD|ES_AUTOHSCROLL,0,0,10,10,n,(HMENU)(INT_PTR)(500+i),hI,0);SendMessageW(hE[i],EM_LIMITTEXT,i==3?40:24,0);SendMessageW(hE[i],WM_SETFONT,(WPARAM)font(14),0);}
#endif
  hA=n;ShowWindow(hA,SW_SHOW);SetForegroundWindow(hA);}
static bool live(){return hA&&(page<2||page==6)&&!IsIconic(hA);} // canli goruntu isteyen sayfalar
static void tick(ULONGLONG now){static ULONGLONG t=0;static int wf=-1;if(!hA||IsIconic(hA))return; // canli alan her karede, gerisi arada bir
  if(page==0||page==6||(page==1&&wf!=(int)(now/120))){wf=(int)(now/120);RECT r=liveR;if(r.right>r.left)InvalidateRect(hA,&r,FALSE);}
  if(now-t>=(GetForegroundWindow()==hA?130u:400u)){t=now;dirty_();}}
// ad kutularinda Enter kaydeder, Esc vazgecer, Tab ilerler
static bool key(const MSG&m){
  if(!hA||m.message!=WM_KEYDOWN||(m.wParam!=VK_RETURN&&m.wParam!=VK_TAB&&m.wParam!=VK_ESCAPE))return false;
  for(int i=0;i<4;i++)if(m.hwnd==hE[i]){if(m.wParam==VK_ESCAPE)SetWindowTextW(hE[i],NAMES[i]->c_str());int n=i+(GetKeyState(VK_SHIFT)<0?-1:1);SetFocus(m.wParam==VK_TAB&&i<3&&n>=0&&n<3?hE[n]:hA);return true;}
  return false;}

// --- simge menusu: koyu, ikonlu ---
enum{M_WAIT=20,M_UPD,M_REG,M_NOTE,M_NEWS,M_GIF,M_FRONT,M_OPEN=1,M_FOCUS,M_MON,M_PAUSE,M_DESK,M_SELF,M_PROJ,M_SET,M_BUG,M_EXIT};
struct Item{int ic;u32 col;wstring t;int id;bool on;};
static vector<Item> items; static int sel=-1;
static int itemY(int k){int y=P(6);for(int i=0;i<k;i++)y+=!items[i].id?P(11):items[i].id==M_OPEN?P(64):P(36);return y;}
static int itemAt(int y){for(size_t i=0;i<items.size();i++)if(items[i].id&&y>=itemY((int)i)&&y<itemY((int)i+1))return (int)i;return -1;}
static void fill(){
  const Item sep={0,0,L"",0,false};
  items={{I_HOME,ACC,vName,M_OPEN,false},sep,
    {I_TIME,ACC,fState==0?T_(L"Odaklan · ",L"Focus · ")+std::to_wstring(fSet[0])+T_(L" dk",L" min"):fState==1?T_(L"Odağı bırak · ",L"Stop focus · ")+fShort():T_(L"Molayı bitir · ",L"End break · ")+fShort(),M_FOCUS,false},
    {I_NOTE,SUB,T_(L"Masaüstüne not yapıştır",L"Stick a note on the desktop"),M_NOTE,false},
    {I_EYE,SUB,paused?T_(L"Köyü göster",L"Show the hamlet"):T_(L"Köyü gizle",L"Hide the hamlet"),M_PAUSE,false},
    {I_SCREEN,SUB,T_(L"Yalnızca masaüstünde göster",L"Only show on the desktop"),M_DESK,deskOnly},
    {I_SELF,SUB,T_(L"Köyü kişiselleştir",L"Personalize"),M_SELF,false},{I_BOOK,SUB,T_(L"Projeler",L"Projects"),M_PROJ,false},{I_GEAR,SUB,T_(L"Ayarlar",L"Settings"),M_SET,false},sep,{I_BOOK,SUB,T_(L"Bugünün gazetesi",L"Today's gazette"),M_NEWS,false},{I_SCREEN,SUB,T_(L"Köyün GIF'ini kaydet",L"Save a GIF of the hamlet"),M_GIF,false},sep,
    {I_BUG,SUB,T_(L"Hata bildir",L"Report a bug"),M_BUG,false},{I_DOOR,RED,T_(L"Çıkış",L"Exit"),M_EXIT,false}};
  findMon();if(mons.size()>1)items.insert(items.begin()+5,{I_PIN,SUB,mons.size()==2?wstring(T_(L"Diğer ekrana taşı",L"Move to the other screen")):T_(L"Sonraki ekrana taşı · ",L"Move to next screen · ")+std::to_wstring((monNow+1)%mons.size()+1),M_MON,false});
  if(opened(1)){int r=RG+1;if(r>4||!opened(r))r=0;items.insert(items.begin()+4,{I_HOME,SUB,wstring(T_(L"Göster: ",L"Show: "))+rgName(r),M_REG,false});}
  if(frontWin)items.insert(items.begin()+2,{I_EYE,ACC,T_(L"Köyü öne al",L"Bring hamlet to front"),M_FRONT,false});
  if(updSt==2)items.insert(items.begin()+2,{I_SCAN,GREEN,updVer+T_(L" sürümüne güncelle",L": update now"),M_UPD,false});
  if(!waits.empty()){auto&q=waits.back();wstring n=q.name.size()>12?q.name.substr(0,11)+L"\u2026":q.name;items.insert(items.begin()+2,{I_BELL,q.kind==2?0xf08a2cu:(u32)GREEN,n+(q.kind==2?T_(L" onay bekliyor",L" needs approval"):T_(L" seni bekliyor",L" is ready")),M_WAIT,false});}}
static void drawPop(int w,int h){
  cv=&pop;size(pop,w,h);setClip(0,0,w,h);fr(0,0,w,h,0x2e1f18);fr(0,0,P(42),h,0x3a271d);{int u=U();fr(0,0,w,u,WOOD);fr(0,h-u,w,u,WOODE);fr(0,0,u,h,WOOD);fr(w-u,0,u,h,WOODE);}
  for(size_t i=0;i<items.size();i++){auto&t=items[i];int y=itemY((int)i),u=U();bool on=(int)i==sel;
    if(!t.id){stitch(P(52),y+P(5),w-P(64));continue;}
    if(t.id==M_OPEN){pbox(P(5),y,w-P(10),P(62),on?0x7a5033:0x5c3c28);DrawIconEx(pop.dc,P(12),y+P(14),(HICON)LoadImageW(hI,MAKEINTRESOURCEW(1),IMAGE_ICON,48,48,LR_SHARED),P(34),P(34),0,0,DI_NORMAL);gdi=true;
      int X=P(56),W_=w-X-P(16);wstring n=t.t;while(n.size()>1&&ptw(n)>W_)n.pop_back();ptext(n,X,y+P(7),0xfff6dd,0x2f1c11);
      text(stageLine(),X,y+P(30),W_-P(34),P(16),12,SUB);text(T_(L"%",L"")+std::to_wstring((int)(progress()*100))+T_(L"",L"%"),X,y+P(30),W_,P(16),12,ACC,1,DT_RIGHT);bar(X,y+P(49),W_,P(5),progress());continue;}
    if(on)pbox(P(5),y,w-P(10),P(36),0x6d4830);
    icon(t.ic,P(13),y+(P(36)-IW())/2,t.id==M_EXIT?t.col:on?(u32)ACC:t.col,t.id==M_EXIT?0x9a4a3c:0x8c6443);
    text(t.t,P(54),y,w-P(92),P(36),14,TEXT);if(t.on){int X=w-P(30),Y=y+P(17);for(int k=0;k<3;k++)fr(X+k*u,Y+k*u,u,2*u,ACC);for(int k=0;k<4;k++)fr(X+(3+k)*u,Y+(1-k)*u,u,2*u,ACC);}}}
static void choose(int id){
  if(hP)DestroyWindow(hP);
  switch(id){case M_WAIT:if(!waits.empty())waitGo(waits.back().id);break;case M_UPD:updGet();show(5);break;case M_FRONT:clearFront();break;case M_OPEN:show();break;case M_REG:setRegion(RG+1>4||!opened(RG+1)?0:RG+1);dirty_();break;case M_MON:moveMon((monNow+1)%(int)mons.size());dirty_();break;case M_NOTE:noteTray();break;case M_NEWS:showPaper();break;case M_GIF:gifStart();break;case M_FOCUS:if(fState)focusStop();else focusStart();dirty_();break;case M_PAUSE:setPaused(!paused);break;case M_DESK:act(VIS,!deskOnly);break;case M_SELF:show(1);break;case M_PROJ:show(3);break;case M_SET:show(5);break;case M_BUG:act(BTN,B_BUG);break;case M_EXIT:DestroyWindow(hMain);}}
static LRESULT CALLBACK pProc(HWND h,UINT m,WPARAM w,LPARAM l){
  switch(m){
  case WM_PAINT:{PAINTSTRUCT p;HDC d=BeginPaint(h,&p);RECT r;GetClientRect(h,&r);UINT o=dpi,q=GetDpiForWindow(h);if(q)dpi=q;drawPop(r.right,r.bottom);dpi=o;BitBlt(d,0,0,r.right,r.bottom,pop.dc,0,0,SRCCOPY);EndPaint(h,&p);return 0;}
  case WM_ERASEBKGND:return 1;
  case WM_MOUSEMOVE:{int s=itemAt((short)HIWORD(l));if(s!=sel){sel=s;InvalidateRect(h,0,FALSE);}return 0;}
  case WM_LBUTTONUP:case WM_RBUTTONUP:{int s=itemAt((short)HIWORD(l));if(s>=0)choose(items[s].id);return 0;}
  case WM_KEYDOWN:{int n=(int)items.size();
    if(w==VK_ESCAPE)DestroyWindow(h);else if((w==VK_RETURN||w==VK_SPACE)&&sel>=0)choose(items[sel].id);
    else if(w==VK_DOWN||w==VK_UP){int d=w==VK_DOWN?1:n-1;if(sel<0)sel=w==VK_DOWN?n-1:0;do sel=(sel+d)%n;while(!items[sel].id);InvalidateRect(h,0,FALSE);}return 0;}
  case WM_ACTIVATE:if(LOWORD(w)==WA_INACTIVE&&hP)DestroyWindow(h);return 0;
  case WM_DESTROY:hP=0;popT=GetTickCount64();size(pop,0,0);return 0;}
  return DefWindowProcW(h,m,w,l);}
static void popup(){
  if(hP){DestroyWindow(hP);return;}if(GetTickCount64()-popT<250)return;
#ifdef __APPLE__
  POINT p;GetCursorPos(&p);HWND n=w_make(3,pProc,0,0,L"Desk Hamlet",p.x,p.y,10,10);int o=dpi;dpi=GetDpiForWindow(n);fill();sel=-1;int w=P(284),h=itemY((int)items.size())+P(5),q=dpi;dpi=hA?o:dpi;
  int lw=w*96/q,lh=h*96/q;RECT r=mons[0].all;for(auto&m:mons)if(PtInRect(&m.all,p))r=m.all;hP=n;SetWindowPos(n,0,(std::max)((int)r.left+4,(std::min)((int)p.x-10,(int)r.right-lw-4)),(std::max)((int)p.y+10,(int)r.top+28),lw,lh,SWP_SHOWWINDOW);InvalidateRect(n,0,FALSE);}
static void reg(){}
#else
  POINT p;GetCursorPos(&p);MONITORINFO mi={sizeof mi};GetMonitorInfoW(MonitorFromPoint(p,MONITOR_DEFAULTTONEAREST),&mi);
  HWND n=CreateWindowExW(WS_EX_TOPMOST|WS_EX_TOOLWINDOW,L"KoyMenu",L"Desk Hamlet",WS_POPUP,p.x,p.y,10,10,hMain,0,hI,0);if(!n)return;
  UINT d=GetDpiForWindow(n);if(d&&!hA)dpi=d;fill();sel=-1;int w=P(284),h=itemY((int)items.size())+P(5);RECT r=mi.rcWork;
  int x=(std::max)((int)r.left+4,(std::min)((int)p.x-P(10),(int)r.right-w-4)),y=(int)p.y-h-P(8);if(y<r.top+4)y=(int)p.y+8;y=(std::min)(y,(int)r.bottom-h-P(6));
  int rc=1;DwmSetWindowAttribute(n,33,&rc,sizeof rc);COLORREF c=RGB(0x16,0x0d,0x08);DwmSetWindowAttribute(n,34,&c,sizeof c);
  hP=n;SetWindowPos(n,HWND_TOPMOST,x,y,w,h,SWP_SHOWWINDOW);SetForegroundWindow(n);}
static void reg(){
  WNDCLASSW c={};c.hInstance=hI;c.hCursor=LoadCursorW(0,IDC_ARROW);c.hIcon=LoadIconW(hI,MAKEINTRESOURCEW(1));
  c.lpfnWndProc=aProc;c.lpszClassName=L"KoyApp";RegisterClassW(&c);c.lpfnWndProc=pProc;c.lpszClassName=L"KoyMenu";c.style=CS_DROPSHADOW;RegisterClassW(&c);}
#endif
#ifdef KOYTEST
static void shot(const wchar_t*f,int p,int w,int h,int d){
  dpi=d;cw=w;ch=h;if(p<9){size(app,w,h);page=p;draw();draw();}else{fill();sel=4;w=P(284);h=itemY((int)items.size())+P(5);drawPop(w,h);}
  GdiFlush();Cv&c=p<9?app:pop;BITMAPFILEHEADER q={0x4d42,(DWORD)(54+w*h*4),0,0,54};BITMAPINFOHEADER b={40,w,-h,1,32};
  HANDLE o=CreateFileW(f,GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);DWORD n;WriteFile(o,&q,14,&n,0);WriteFile(o,&b,40,&n,0);WriteFile(o,c.px,w*h*4,&n,0);CloseHandle(o);}
#endif
}
