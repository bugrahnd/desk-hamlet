// Koyden sonraki bolgeler: ciftlik, liman, kale, eski sehir. Yalnizca goruntulenen bolgenin sahnesi ve cizimleri bellektedir.
#pragma once
static const wchar_t*const RNAME[5][2]={{L"Köy",L"Village"},{L"Çiftlik",L"Farm"},{L"Liman",L"Harbour"},{L"Kale",L"Castle"},{L"Eski Şehir",L"Old Town"}};
static const wchar_t* rgName(int r){return T_(RNAME[r][0],RNAME[r][1]);}
struct Foot{int x,hw;bool solid;}; static std::vector<Foot> feet; // agaclarin dikilmeyecegi yerler
static bool has(int k){return done(regStart(RG)+k);} // gosterilen bolgenin k. asamasi bitti mi
// ekinlerin mevsimi: kis bicilmis, ilkbahar filiz, yaz yesil, sonbahar olgun
static void field(int x0,int x1,int k0,int rows){static const int C[5]={S_f_cr0_0,S_f_cr1_0,S_f_cr2_0,S_f_cr3_0,S_f_cr4_0};int g=season==0?3:season==1?0:season==2?1:2;
  for(int r=0;r<rows;r++)for(int x=x0;x<=x1;x+=15){int c=(x-x0)*3/(x1-x0+1);add(C[(k0+c)%5]+g,x+(r&1?5:0),28-r*7,0,1,(u32)x);objs.back().y-=0;}}
static void pen(int l,int r){add(S_fl1,(l+r)/2,28,11,1,(u32)(r-l));add(S_fl1,(l+r)/2,10,17,1,(u32)(r-l));feet.push_back({(l+r)/2,(r-l)/2+4,true});}
// sonsuz suslemeler: her bolgede on yer; yerler dolunca heykeller bronz, sonra altin olur
enum{DT_ST,DT_VAN=5,DT_TREE,DT_PET,DT_BOAT};
struct DSlot{int t,x;};
static const DSlot DS[5][10]={
 {{0,690},{DT_VAN,892},{1,452},{DT_PET,0},{2,1030},{DT_TREE,1218},{3,322},{DT_PET,0},{4,1306},{DT_PET,0}},
 {{0,150},{DT_VAN,792},{1,476},{DT_PET,0},{2,740},{DT_TREE,1182},{3,590},{DT_PET,0},{4,880},{DT_PET,0}},
 {{0,180},{DT_VAN,262},{DT_BOAT,960},{1,600},{DT_BOAT,850},{DT_TREE,420},{2,660},{DT_BOAT,1230},{3,498},{4,300}},
 {{0,212},{DT_VAN,920},{1,592},{DT_PET,0},{2,470},{DT_TREE,1060},{3,330},{DT_PET,0},{4,700},{DT_PET,0}},
 {{0,166},{DT_VAN,742},{1,440},{DT_PET,0},{2,920},{DT_TREE,1034},{3,328},{DT_PET,0},{4,1252},{DT_PET,0}}};
static const int DCAP=20; static int pets(){int n=(std::min)(10,G.dc[RG]),k=0;for(int i=0;i<n;i++)k+=DS[RG][i].t==DT_PET;return k;}
static void decos(){int n=G.dc[RG],s=0;for(int i=0;i<10&&i<n;i++){auto&d=DS[RG][i];if(d.t<5){int lv=(n>10+s)+(n>15+s);add(S_d_st0+d.t,d.x,9,16,1,(u32)lv);s++;}else if(d.t==DT_VAN)add(S_d_van,d.x,10,16);else if(d.t==DT_TREE)add(S_d_tree,d.x,11,16);else if(d.t==DT_BOAT)add(S_h_row2,d.x,13,13);}}
static int regBoard(){static const int B[5]={0,168,232,104,196};return B[RG];}
static void regWorld(){ seaL=0; int st=regStart(RG);
  auto hs=[&](int k,int spr,int x,int dy=13,bool ch=true){if(!has(k))return;add(spr,x,dy,0,1,(u32)(k*7+3));const Spr&s=SPR[spr];houses.push_back({-1,spr,st+k,x});feet.push_back({x,s.w/2+14,true});poi.push_back(x);for(int q=-1;q<2;q+=s.w>70?1:2)lights.push_back({x+q*s.w/3,HH-38,40,.5f});if(ch)chim.push_back({x-s.w/5,HH-dy-s.h+14});};
  auto it=[&](int k,int spr,int x,int dy,int hw=0){if(!has(k))return;add(spr,x,dy);if(hw)feet.push_back({x,hw,true});};
  auto fire=[&](int x,int dy=9){add(S_fire0,x,dy,1);lights.push_back({x,HH-18,70,1.1f});poi.push_back(x-20);};
  poi.push_back(120);poi.push_back((std::min)(W-60,260));
  if(RG==1){
    hs(2,S_f_barn,90,13,false); if(has(3)){add(S_f_coop,178,14);feet.push_back({178,24,true});poi.push_back(186);} 
    if(has(0)&&!has(1))pen(214,346); if(has(1)){pen(214,346);field(224,334,0,3);add(S_scare,280,24);poi.push_back(280);}
    if(has(4)){pen(362,492);add(S_f_trough,456,24);poi.push_back(425);} 
    if(has(5)){field(508,590,2,3);feet.push_back({549,48,true});poi.push_back(549);}
    if(has(6)){pen(610,722);add(S_f_hayt,640,24);poi.push_back(665);}
    if(has(7)){add(S_f_hayb,766,13);feet.push_back({766,30,true});add(S_f_hay,806,12);add(S_f_bale,734,9);poi.push_back(766);}
    if(has(8)){hs(8,S_f_mill,850,13,false);add(S_fl1,850,8,14);}
    if(has(9)){pen(908,1052);add(S_f_hayt,934,24);poi.push_back(980);}
    if(has(10)){for(int k=0;k<8;k++)add(S_f_orch,1072+(k%4)*30+(k/4)*14,k/4?16:26,0,1,(u32)(k*2+1));feet.push_back({1124,68,true});poi.push_back(1120);add(S_f_hayc,1128,9);}
    hs(11,S_c_big,1272); if(has(11)){lights.push_back({1272,HH-30,60,.6f});add(S_bench,1216,9);seatX.push_back(1216);} if(has(3)){add(S_bench,498,9);seatX.push_back(498);}
    fire(has(5)?600:190);}
  else if(RG==2){ seaL=has(0)?740:0;
    hs(2,S_h_hut,106); if(has(3)){add(S_h_stall,196,12);poi.push_back(196);lights.push_back({196,HH-30,40,.6f});}
    hs(7,S_h_inn,330); if(has(8)){add(S_h_anchor,434,10);poi.push_back(434);}
    hs(10,S_h_ware,540,13,false); if(has(5)){add(S_h_crane,672,12);add(S_h_crates,612,9);poi.push_back(650);}
    if(has(4)){add(S_h_light,724,15);feet.push_back({724,26,true});add(S_fl1,724,15,15);lights.push_back({724,HH-15-SPR[S_h_light].h+36,90,1.2f});poi.push_back(700);}
    if(has(1)){add(S_h_row,790,13,13);poi.push_back(790);} if(has(6)){add(S_h_sail,884,14,13);poi.push_back(880);}
    if(has(9)){add(S_h_merc,1080,15,13);poi.push_back(1080);} if(has(11)){add(S_h_gall,1362,15,13);poi.push_back(1340);}
    if(has(0)){for(int x:{150,262,452,620,838,992,1196})lampAt(x);add(S_h_rope,764,5);for(int x:{470,930})if(x<EXT-40){add(S_bench,x,10);seatX.push_back(x);}}else fire(200);}
  else if(RG==3){
    if(has(0)){add(S_k_tent,66,12);feet.push_back({66,40,true});poi.push_back(80);} fire(has(0)?124:200);
    if(has(9)){add(S_k_hall,274,24,0,1,9);houses.push_back({-1,S_k_hall,st+9,274});feet.push_back({274,80,true});}
    if(has(11)){add(S_k_keep,532,24,0,1,12);houses.push_back({-1,S_k_keep,st+11,532});feet.push_back({532,70,true});}
    auto wl=[&](int k,int spr,int x,int dy){if(!has(k))return;add(spr,x,dy,0,1,(u32)(k*5+1));feet.push_back({x,SPR[spr].w/2+10,true});poi.push_back(x);lights.push_back({x,HH-40,46,.5f});};
    wl(2,S_k_wall,268,14);wl(4,S_k_wall,540,14);wl(1,S_k_tower,162,13);wl(5,S_k_tower,648,13);wl(3,S_k_gate,404,12);
    if(has(6)){static const int B[5]={S_k_ban_r,S_k_ban_b,S_k_ban_g,S_k_ban_p,S_k_ban_t};int k=0;for(int x:{208,268,328,480,540,600}){if((x<360&&!has(2))||(x>440&&!has(4)))continue;add(B[k++%5],x,12,12,1,28);}add(S_k_ban_r,162,11,12,1,72);add(S_k_ban_r,648,11,12,1,72);}
    if(has(7)){add(S_k_smith,756,13);feet.push_back({756,30,true});add(S_k_anvil,786,10);add(S_wood,722,10);add(S_fire0,756,14,1);lights.push_back({756,HH-24,70,1.f});poi.push_back(790);}
    if(has(8)){add(S_k_targ,850,14);add(S_k_targ2,822,17);add(S_k_rack,884,15);add(S_k_bows,912,16);feet.push_back({866,60,true});poi.push_back(850);poi.push_back(880);}
    if(has(10)){add(S_mfount,1000,11);for(int x:{950,1050}){add(S_topi,x,10);add(S_bedred,x+(x<1000?20:-20),9);}add(S_bench,972,9);seatX.push_back(972);feet.push_back({1000,70,true});poi.push_back(1000);}
    if(has(3))for(int x:{120,346,462,704,800,932})lampAt(x);}
  else if(RG==4){
    hs(1,S_o_brick,92); if(has(2)){add(S_o_st_o,176,12);poi.push_back(176);lights.push_back({176,HH-30,40,.6f});}
    hs(3,S_o_stone,270);hs(4,S_o_bake,380); if(has(5)){add(S_clock,458,12);poi.push_back(458);lights.push_back({458,HH-50,40,.8f});}
    if(has(6)){add(S_o_tent_g,506,14);add(S_o_st_g,552,12);feet.push_back({530,50,true});poi.push_back(530);}
    hs(7,S_o_cloth,836); if(has(8)){add(S_o_tent_o,604,16);add(S_o_st_w,646,12);add(S_o_tent_b,692,14);add(S_veg,604,9);add(S_o_cart,712,8);add(S_flowst,580,8);feet.push_back({650,66,true});poi.push_back(610);poi.push_back(660);lights.push_back({640,HH-30,70,.8f});}
    hs(9,S_o_libr,1140); if(has(10)){add(S_o_bell,1272,13);feet.push_back({1272,30,true});poi.push_back(1272);lights.push_back({1272,HH-150,40,.8f});} hs(11,S_o_hall,1370,13,false);
    if(has(0))for(int x:{150,212,438,478,726,930,1026,1240,1300,1444})lampAt(x); if(has(4))for(int x:{330,760,960})if(x<EXT-40){add(S_bench,x,9);seatX.push_back(x);} if(!has(6))fire(has(3)?560:240);}
  decos();
  if(siteOn)feet.push_back({ST[G.built].x,ST[G.built].spr<0?20:SPR[ST[G.built].spr].w/2+14,true});}
// denizin ve iskelenin zemini
static void seaGround(){if(RG!=2||!has(0))return;
  for(int x=160;x<W;x++)for(int y=HH-11;y<HH;y++){int p=x/9,e=x%9;u32 h=hsh(p,77);int m=236+(int)(h%40);u32 c=y==HH-11?0xffb98a58:e==0?0xff4a3120:y==HH-10?0xffa87a4c:(hsh(x/3+p,y)%9==0)?0xff7f5836:0xff946844;if((y==HH-8||y==HH-3)&&(e==2||e==7))c=0xff3a2a20;gnd[y*W+x]=mul(c,m);}
  for(int y=HH-34;y<HH-11;y++){int sh=seaL+(int)(3*sinf(y*.7f))+(HH-y)/5;for(int x=sh;x<W;x++){int d=y-(HH-34);float w=sinf(x*.09f+y*1.3f)+sinf(x*.041f-y*.8f);u32 c=0xff000000|(u32)(64-d)<<16|(u32)(142-d*2)<<8|(u32)(176-d);if(d==0)c=0xffa8dbe8;else if(d==1)c=0xff6fb4cc;else if(w>1.25f)c=mul(c,320);else if(w<-1.3f)c=mul(c,222);if(x<sh+3)c=0xffd8eef2;if(y>=HH-13)c=mul(c,150);gnd[y*W+x]=c;}}}
static bool isSea(int x,int y){return seaL&&x>=seaL-2&&HH-y>11;}
// cit: direkler ve iki kiris
static void fence(int x,int y,int w){int l=x-w/2;rect(l,y-11,w,3,0x3a2414);rect(l,y-11,w,2,0xa8744a);rect(l,y-6,w,3,0x3a2414);rect(l,y-6,w,2,0x8f6038);for(int k=0;k<=w/16;k++){int X=l+k*(w-4)/(w/16);rect(X-1,y-15,5,16,0x3a2414);rect(X,y-14,3,14,0x9c6b40);rect(X,y-14,1,14,0xc08c58);if(season==0)rect(X-1,y-16,5,2,0xf2f7ff);}if(season==0)rect(l,y-12,w,1,0xe6eefa);}
static int millK(){return (int)(simT*8);} static int millY(){return HH-13-SPR[S_f_mill].h+42;}
static void mill(int x){int y=millY();float a0=millK()*.06f;for(int k=0;k<4;k++){float a=a0+k*1.5708f,c=cosf(a),s=sinf(a);for(float t=8;t<44;t+=.7f)for(float q=1;q<10;q+=.7f){bool rib=((int)t%7)==0||q>8.6f||t>42.6f;rect((int)(x+c*t-s*q),(int)(y+s*t+c*q),1,1,rib?0x8a6238:((int)(t+q)&1)?0xf0e6cc:0xe4d8ba);}for(float t=0;t<45;t+=.5f)rect((int)(x+c*t-s*.5f),(int)(y+s*t+c*.5f),2,2,0x4a2f1c);}rect(x-3,y-3,7,7,0x2f1d12);rect(x-2,y-2,5,5,0xb08050);}
// deniz feneri: gece donen huzme
static int beamK(){return night?(int)(simT*10):0;} static int lampY(){return HH-15-SPR[S_h_light].h+36;}
static void beam(int x){if(!night)return;int y=lampY();float p=beamK()*.05f,c=cosf(p);int n=(int)(150*fabsf(c)),d=c<0?-1:1;for(int i=6;i<n;i++){int h=2+i/9;float e=1-i/(float)n;rect(d>0?x+i:x-i,y-h,1,h*2,0xffe6a0,(int)(74*e),true);}int g=3+(int)(5*(1-fabsf(c)));rect(x-g-3,y-g,g*2+6,g*2,0xfff0b8,90,true);rect(x-4,y-5,8,10,0xfff6dc,235,true);}
