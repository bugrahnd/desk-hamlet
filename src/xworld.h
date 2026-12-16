// 3.4: koyun yeni canlari. Ajanlar, evcil hayvanin oyunu, mola balonu, gazete, ay, sis, firtina, havai fisek, bayram, balonlar, susler.
// Burada yalnizca koyun icinde olan biter; ne zaman olacagina koy.cpp tarafi (extra.h) karar verir.
#pragma once
// --- ajanlar: her calisan yapay zeka oturumu koyde bir koylu olur
struct Ag{unsigned long long id;int x;int st;int tool;std::wstring who,proj;bool side;float ring;}; // st 1 calisiyor 2 onay bekliyor 3 isi bitti; tool 0 Claude 1 Codex 2 diger
static std::vector<Ag> agents; static bool agentsOn=true;
static Ag* agOf(unsigned long long id){for(auto&a:agents)if(a.id==id)return &a;return 0;}
static void agentSync(){if(!agentsOn)agents.clear();
  for(size_t i=npc.size();i-->0;)if(npc[i].own>=3&&!agOf(npc[i].aid)){npc.erase(npc.begin()+i);}
  for(auto&a:agents){bool h=false;for(auto&q:npc)if(q.own>=3&&q.aid==a.id)h=true;if(h)continue;Npc q;q.kind=0;q.own=a.side?4:3;q.aid=a.id;q.v=a.side?3+(int)(a.id%9):(int)(a.id%3);
    q.x=(float)(std::max)(16,(std::min)(W-16,a.x+(a.id&1?-70:70)));q.y=HH-4.f;q.spd=a.side?40.f:34.f;q.act=A_IDLE;q.t=.1f;npc.push_back(q);}
  full=true;}
static void agentThink(Npc&n){Ag*a=agOf(n.aid);if(!a){n.act=A_IDLE;n.t=2;return;}int off=(int)(n.aid%5)*9-18;
  if(n.own==4){Ag*p=0;for(auto&q:agents)if(!q.side&&(q.id^0x5151)==a->id)p=&q;int X=(p?p->x:a->x)+(rnd()&1?-26:26)+ri(-6,6);go(n,(float)X,HH-2.f-ri(0,3),A_IDLE,2);return;}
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
  {S_well,12,3,L"Kuyu",L"Well"},{S_veg,11,3,L"Sebze tezgâhı",L"Veg stall"},{S_snowman,9,2,L"Kardan adam",L"Snowman"},{S_kiosk,12,4,L"Büfe",L"Kiosk"}};
const int DI_N=sizeof DIS/sizeof*DIS;
struct UDeco{int k,x;}; static std::vector<UDeco> udeco; static int placing=-1,ghostX=-1;
static int decoSpent(){int s=0;for(auto&d:udeco)s+=DIS[d.k].cost;return s;}
static int decoTokens(){return G.total/250+3-decoSpent();}
static void userDeco(){if(RG)return;for(auto&d:udeco)if(d.x>10&&d.x<W-10){add(DIS[d.k].spr,d.x,DIS[d.k].dy);if(DIS[d.k].spr==S_lamp)lights.push_back({d.x,HH-46,54,1.f});}}
// uzak daglar: iki kat, ucta kaybolur; kisin ve yuksek tepelerde kar
static void hills(std::vector<u32>&b){if(!hillOn||RG)return;for(int L=0;L<2;L++)for(int x=0;x<W;x++){float f=(float)x;float h=L?62+20*sinf(f*.011f+3)+9*sinf(f*.031f+1)+4*sinf(f*.09f):98+34*sinf(f*.0061f+1)+17*sinf(f*.017f)+7*sinf(f*.047f+2)+3*sinf(f*.13f);int top=HH-34-(int)h;
    float e=(std::min)(x,W-1-x)/90.f;e=e<0?0:e>1?1:e*e*(3-2*e);if(e<=0)continue;u32 c=L?(season==0?0xa9bccd:season==3?0x8c8a78:0x6f8d96):(season==0?0xc3d2e0:0x9db3c9);
    for(int y=(std::max)(0,top);y<HH-26;y++){u32 k=c;int d=y-top;if(!L&&(d<(int)(h-110)/2+3||(season==0&&d<9))&&hsh(x/2,y)%7)k=0xf1f5fa;if(L&&season==0&&d<4)k=0xeef3f8;if(!L&&d>4&&(int)(hsh(x/3,y/4)%11)==0)k=mul(0xff000000|k,236)&0xffffff;
      float a=(L?.62f:.5f)*e*(std::min)(1.f,(HH-26-y)/18.f);if(L&&season==0)a*=.85f;int A=(int)(a*255);if(A<4)continue;u32&p=b[y*W+x];p=over((u32)A<<24|(((k>>16)&255)*A/255)<<16|(((k>>8)&255)*A/255)<<8|((k&255)*A/255),p);}}}
// gecede ay: evrelerine gore; dolunayda hale daha buyuk
static void moonDraw(const Rc&r){if(!night||moonP<0||RG)return;int R=8,cx=moonX,cy=HH-226;if(cx+30<r.l||cx-30>r.r||cy+30<r.t||cy-30>r.b)return;bool fullM=fabsf(moonP-.5f)<.035f;int G2=fullM?26:18;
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
static void xSim(float dt){
  if(flashT>0){flashT-=dt;if(flashT<=0)full=true;}
  if(stormA>.5f&&flashT<=0&&rnd()%(int)(9/(std::max)(dt,.005f)+1)==0){flashT=.22f;full=true;bolt.clear();int x=ri(40,(std::max)(60,W-40)),y=HH-250;while(y<HH-120){bolt.push_back({x,y});y++;if(rnd()%3==0)x+=ri(-1,1);if(rnd()%26==0)for(int q=0,xx=x,yy=y;q<18;q++){bolt.push_back({xx,yy});xx+=1;yy+=1;}}}
  {float d=fogTo-fogA,m=dt*.05f;float o=fogA;fogA+=d>m?m:d<-m?-m:d;if((int)(o*40)!=(int)(fogA*40))full=true;}
  if(night&&meteorN&&rnd()%(int)(4/(std::max)(dt,.005f)+1)==0)part(13,(float)ri(20,(std::max)(40,W-160)),(float)(HH-ri(200,250)),190+rf()*40,60,.7f,0xfff6d8);
  if(fireN&&night){static float tf=0;tf-=dt;if(tf<0){tf=.7f+rf()*1.6f;part(15,(float)ri(60,(std::max)(80,W-60)),(float)(HH-20),rf()*10-5,-150-rf()*30,.9f+rf()*.3f,0xffe8b0);}}
  for(size_t i=0,n=parts.size();i<n;i++){auto&p=parts[i];if(p.type==16){p.vy+=36*dt;p.vx*=1-.8f*dt;}if(p.type==15&&p.lk==0&&p.t+dt>=p.life){p.lk=1;sparkSpawn(p.x,p.y);}}
  if(hillOn&&!night&&rain<.1f&&!RG){static float tb=8;tb-=dt;if(tb<0){tb=50+rf()*60;static const u32 C[4]={0xd8504a,0xe8b53a,0x4a8ad0,0x9a6ac0};part(14,-20,(float)(HH-ri(236,206)),5+rf()*4,0,(W+60)/6.f,C[rnd()%4]);}}
  for(auto&a:agents)if(a.ring>0)a.ring-=dt;
  if(sayLeft>0)sayLeft-=dt;if(paperLeft>0){paperLeft-=dt;if(paperLeft<=0)full=true;}if(petFollowT>0)petFollowT-=dt;
  if(petAir&&!petDrag){Npc*p=petNpc();if(!p)petAir=false;else{petVy+=620*dt;p->y+=petVy*dt;if(p->y>=HH-.5f){p->y=HH-.5f;if(petVy>140){petVy=-petVy*.38f;for(int k=0;k<3;k++)part(5,p->x+ri(-6,6),p->y-2,rf()*30-15,-20-rf()*20,.5f,0xc8a070);}else{petAir=false;petVy=0;p->act=A_IDLE;p->t=.6f;part(7,p->x,p->y-20,0,-8,1.6f,0xff6f8e);}}}}}
static void xMark(){for(auto&n:npc)if(n.own>=3&&n.act!=A_HOME)mark((int)n.x-16,(int)n.y-66,40,32);if(sayLeft>0||sayT.w){for(auto&n:npc)if(n.own==1)mark((int)n.x-sayT.w/2-10,(int)n.y-90,sayT.w+20,44);if(sayLeft<=0)sayT=Txt();}
  if(paperLeft>0)mark(paperX-6,HH-176,(std::max)(paperH.w,paperB.w)+40,(paperH.h+paperB.h)+40);for(auto&p:parts)if(p.type==14)mark((int)p.x-14,(int)p.y-4,30,30);if(ghostX>=0&&placing>=0){static int lg=-1;if(lg>=0)mark(lg-50,HH-120,100,120);mark(ghostX-50,HH-120,100,120);lg=ghostX;}
  if(flashT>0)mark(0,HH-256,W,256);}
static void bubble(int x,int y,u32 c,int k){rect(x-1,y-1,13,13,0x2a1a10,255,true);rect(x,y,11,11,0xfff8e6,255,true);rect(x+2,y+11,3,2,0x2a1a10,255,true);rect(x+3,y+11,1,1,0xfff8e6,255,true);
  if(k==2){rect(x+5,y+2,2,5,c,255,true);rect(x+5,y+8,2,2,c,255,true);}else{static const int Y[6]={6,7,8,7,6,5};for(int i=0;i<6;i++){rect(x+2+i,y+Y[i]-1,1,2,0x3f9a46,255,true);}}}
static void bell(int x,int y,float t){int s=(int)(sinf(t*14)*2);rect(x+s+2,y,3,1,0x6a4a14,255,true);rect(x+s+1,y+1,5,4,0xf2c040,255,true);rect(x+s,y+5,7,2,0xd89a20,255,true);rect(x+s+3,y+7,1,1,0x6a4a14,255,true);}
static void inkText(const Txt&t,int x,int y,u32 c){for(int j=0;j<t.h;j++){int Y=y+j;if(Y<clip.t||Y>=clip.b)continue;for(int i=0;i<t.w;i++)if(t.m[j*t.w+i]){int X=x+i;if(X>=clip.l&&X<clip.r){fb[Y*W+X]=0xff000000|c;em[Y*W+X]=1;}}}}
static void xDraw(const Rc&r){fogDraw(r);flashDraw(r);buntDraw(r);
  for(auto&p:parts){if(p.type==14){int x=(int)p.x,y=(int)p.y;if(x+16>r.l&&x-16<r.r&&y+24>r.t&&y-2<r.b)balloonDraw(x,y,p.c);}
    else if(p.type==15){int x=(int)p.x,y=(int)p.y;rect(x,y,1,3,0xffe8b0,255,true);rect(x,y+3,1,3,0xff9a3c,160,true);}
    else if(p.type==16){float q=p.t/p.life;int x=(int)p.x,y=(int)p.y;rect(x,y,1,1,p.c,(int)(255*(1-q*q)),true);if(q<.4f)rect(x-1,y,3,1,p.c,(int)(90*(1-q)),true);}}
  if(placing>=0&&ghostX>=0){const DI&d=DIS[placing];blit(fb,d.spr,ghostX,HH-d.dy,1,true);int y=HH-d.dy-SPR[d.spr].ay-8;for(int k=0;k<4;k++)rect(ghostX-k,y-k,2*k+1,1,0xffd25a,255,true);}
  for(auto&n:npc){if(n.own<3||n.act==A_HOME)continue;Ag*a=agOf(n.aid);if(!a)continue;int x=(int)n.x,y=(int)n.y;if(x+20<r.l||x-20>r.r)continue;u32 c=agCol(a->tool);
    int ty=y-(n.act==A_SIT?40:47)+((int)(simT*2+n.aid)%2);if(a->side){rect(x-2,ty,5,5,0x2a1a10,255,true);rect(x-1,ty+1,3,3,c,255,true);}else{rect(x-3,ty-1,7,7,0x2a1a10,255,true);rect(x-2,ty,5,5,c,255,true);rect(x-1,ty+1,3,1,0xffffff,255,true);rect(x-1,ty+3,3,1,0xffffff,255,true);rect(x-1,ty+2,1,1,0xffffff,255,true);rect(x,ty+6,1,2,0x2a1a10,255,true);}
    if(!a->side&&a->st>=2)bubble(x+5,y-58,a->st==2?0xe0742c:0x3f9a46,a->st);if(a->ring>0)bell(x-13,y-56,a->ring);}
  for(auto&n:npc)if(n.own==1&&sayLeft>0&&sayT.w&&n.act!=A_HOME){int x=(int)n.x-sayT.w/2,y=(int)n.y-58-sayT.h;drawText(sayT,x,y,0x3a2414,true);rect((int)n.x-2,y+sayT.h+5,5,2,0x2b1a10,255,true);rect((int)n.x-1,y+sayT.h+7,3,2,0x2b1a10,255,true);rect((int)n.x-1,y+sayT.h+5,3,1,0xf1dfb4,255,true);}
  if(paperLeft>0&&paperH.w){int w=(std::max)(paperH.w,paperB.w)+28,h=paperH.h+paperB.h+26,x=paperX,y=HH-150-h/2+(int)(paperLeft>24.5f?(paperLeft-24.5f)*120:0);rect(x+3,y+3,w,h,0x1a100a,90,true);rect(x-1,y-1,w+2,h+2,0x3a2a1c,255,true);rect(x,y,w,h,0xf3ead2,255,true);
    for(int k=0;k<w;k+=3)rect(x+k,y+h-2,2,1,0xd9cba8,255,true);inkText(paperH,x+(w-paperH.w)/2,y+6,0x2a1a10);rect(x+8,y+paperH.h+9,w-16,1,0x2a1a10,255,true);rect(x+8,y+paperH.h+11,w-16,1,0x2a1a10,255,true);inkText(paperB,x+14,y+paperH.h+16,0x3a2a1c);}}
// gokte: ay (koyun arkasinda kalir)
static void xSky(const Rc&r){moonDraw(r);}
