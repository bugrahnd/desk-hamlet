// 3.4: koyun yeni isleri. Ajanlari izlemek, mola, gazete, GIF, gercek hava, not alarmi, susleri yerlestirmek.
#pragma once
// --- ayarlar
static int dDay=0,dCommits=0,dStart=0,dShown=0; static wstring dNews;
static float clockHour();
// --- ajanlar -------------------------------------------------------------------------------
static vector<std::pair<unsigned long long,ULONGLONG>> sideT;
static void sideSeen(unsigned long long id){ULONGLONG n=GetTickCount64();for(auto&s:sideT)if(s.first==id){s.second=n;return;}if(sideT.size()>40)sideT.erase(sideT.begin());sideT.push_back({id,n});}
// ajanin son araci: okuma, komut ya da duzenleme
static vector<std::pair<unsigned long long,int>> jobs;
static void jobSeen(unsigned long long id,const std::string&s){size_t i=s.rfind("\"type\":\"tool_use\"");if(i==std::string::npos)return;size_t k=s.find("\"name\":\"",i);if(k==std::string::npos||k-i>400)return;k+=8;size_t e=s.find('"',k);if(e==std::string::npos)return;std::string n=s.substr(k,e-k);
  int j=n=="Read"||n=="Grep"||n=="Glob"||n=="WebFetch"||n=="WebSearch"||n=="LS"?1:n=="Bash"||n=="PowerShell"||n=="BashOutput"?2:0;for(auto&q:jobs)if(q.first==id){q.second=j;return;}if(jobs.size()>40)jobs.erase(jobs.begin());jobs.push_back({id,j});}
static int jobOf(unsigned long long id){for(auto&q:jobs)if(q.first==id)return q.second;return 0;}
static void sideCheck(const wstring&p,const std::string&s,unsigned long long id){if(p.find(L"\\subagents\\")==wstring::npos)jobSeen(id,s);size_t k=p.find(L"\\subagents\\");if(k!=wstring::npos&&k>0){size_t a=p.rfind(L'\\',k-1);if(a!=wstring::npos)sideSeen(hs(p.substr(a+1,k-a-1)));return;}if(s.find("\"isSidechain\":true")!=std::string::npos)sideSeen(id);}
static int agX(const wstring&dir){int h=houseOf(repoOf(dir));if(h>=0)return houses[h].x;for(auto&o:objs)if(o.spr==S_board)return o.x;return siteOn?siteX:hearthX;}
static void agentPoll(){if(!agentsOn||RG){if(!agents.empty()){agents.clear();agentSync();}return;}vector<Ag> v;ULONGLONG now=GetTickCount64();
  auto put=[&](unsigned long long id,const wstring&dir,int st,int tool,const wstring&who){if(v.size()>=6)return;for(auto&q:v)if(q.id==id)return;Ag a;a.id=id;a.x=dir.empty()?(siteOn?siteX:hearthX):agX(dir);a.st=st;a.tool=tool;a.who=who;int r=dir.empty()?-1:repoOf(dir);a.proj=r>=0?repos[r].name:dir.empty()?L"":dir.substr(dir.find_last_of(L"\\/")+1);a.side=false;a.ring=0;a.job=jobOf(id);v.push_back(a);};
  for(auto&s:sess){if(!s.id||s.dir.empty())continue;const Wait*w=0;for(auto&q:waits)if(q.id==s.id)w=&q;int st=s.st==1?1:s.st==3?2:w?3:0;if(st)put(s.id,s.dir,st,0,L"Claude Code");}
  for(auto&w:waits)put(w.id,w.dir,w.kind==2?2:3,!wcscmp(w.tool,L"Codex")?1:0,w.tool);
  for(auto&s:seen)if(s.last&&now-s.last<75000){bool cc=!wcscmp(s.name,L"Claude Code");if(cc&&!sess.empty())continue;bool have=false;for(auto&q:v)if(q.who==s.name)have=true;if(!have)put(hs(s.name)|1,L"",1,cc?0:!wcscmp(s.name,L"Codex")?1:2,s.name);}
  size_t n=v.size();for(size_t i=0;i<n;i++)if(v[i].st==1)for(auto&q:sideT)if(q.first==v[i].id&&now-q.second<45000&&v.size()<9){Ag a=v[i];a.id^=0x5151;a.side=true;a.who=T_(L"Çırak",L"Apprentice");v.push_back(a);}
  bool ch=v.size()!=agents.size();for(auto&a:v){Ag*o=agOf(a.id);if(!o){ch=true;continue;}a.ring=o->ring;if(o->st!=a.st){ch=true;if(a.st>=2)a.ring=3.5f;if(a.st==3&&!a.side)pigeonSend(a.x,a.who+(a.proj.empty()?wstring():L" · "+a.proj)+T_(L"\nİşini bitirdi, seni bekliyor",L"\nFinished, waiting for you"));}if(o->x!=a.x||o->job!=a.job)ch=true;}
  if(!ch)return;vector<unsigned long long> moved;for(auto&a:v){Ag*o=agOf(a.id);if(o&&(o->st!=a.st||o->x!=a.x||o->job!=a.job))moved.push_back(a.id);}agents.swap(v);agentSync();for(auto&q:npc)if(q.own>=3&&std::find(moved.begin(),moved.end(),q.aid)!=moved.end())q.t=(std::min)(q.t,.2f);}
static wstring agText(const Ag&a){wstring s=a.who+(a.proj.empty()?L"":L" · "+a.proj)+L"\n";if(a.side)return s+T_(L"Ustasına yardım ediyor",L"Helping out");return s+(a.st==1?a.job==1?T_(L"Dosyaları okuyor",L"Reading files"):a.job==2?T_(L"Atölyede komut çalıştırıyor",L"Running commands in the workshop"):T_(L"Projesini inşa ediyor",L"Building the project"):a.st==2?T_(L"Onayını bekliyor",L"Needs your approval"):T_(L"İşini bitirdi",L"Finished"));}
// --- evcil hayvan ve sus yerlestirme: ikisi de fareyi kisa sure koye alir -----------------------
static bool lbDown(){
#ifdef __APPLE__
  return mac_btn();
#else
  return GetAsyncKeyState(VK_LBUTTON)<0;
#endif
}
static void placeStop(){vendDisc=false;placing=-1;ghostX=-1;full=true;setGrab(-1);
#ifndef __APPLE__
  if(ui::hA&&IsIconic(ui::hA))ShowWindow(ui::hA,SW_RESTORE);
#endif
}
static void startPlace(int k){if(k<0||k>=DI_N||decoTokens()<DIS[k].cost||udeco.size()>=40)return;placing=k;placeT=GetTickCount64();
#ifndef __APPLE__
  if(ui::hA)ShowWindow(ui::hA,SW_MINIMIZE);
#endif
  floatMsg(T_(L"Koymak istediğin yere tıkla",L"Click where it should go"),0xffe27a);}
static void placeDrop(){if(placing<0||ghostX<0)return;if(vendDisc){vendDisc=false;vendDay=today();decoBonus++;}udeco.push_back({placing,ghostX});placeStop();rebuild();save();floatMsg(T_(L"Süs yerleşti!",L"Placed!"),0xbff08a);ui::dirty_();}
static void decoRemove(int k){for(size_t i=udeco.size();i-->0;)if(udeco[i].k==k){udeco.erase(udeco.begin()+i);rebuild();save();return;}}
static void interact(int);static void viewClick(int q){if(q<=-10){interact(q);return;}if(q==-3){if(petNpc()){petDrag=true;petAir=false;}return;}if(q==-4){placeDrop();return;}houseGo(q);}
static void petTick(){if(!petDrag)return;Npc*p=petNpc();if(!p||!lbDown()){petDrag=false;if(p){petAir=true;petVy=0;}return;}POINT c;GetCursorPos(&c);float x=(c.x-wp.x)*100.f/z2+vX,y=(c.y-wp.y)*100.f/z2+16;p->x=(std::max)(14.f,(std::min)(W-14.f,x));p->y=(std::max)(30.f,(std::min)(HH-.5f,y));p->act=A_IDLE;p->dir=2;p->t=1;}
// --- mola balonu --------------------------------------------------------------------------
static double idleSec(){
#ifdef __APPLE__
  return mac_idle();
#else
  LASTINPUTINFO l={sizeof l};GetLastInputInfo(&l);return (GetTickCount()-l.dwTime)/1000.0;
#endif
}
static bool quietNow(){if(!qhOn)return false;float h=clockHour();return h>=22||h<8;}
static void sayNow(int k){static const wchar_t*M[][2]={{L"Bir bardak su iç, köy burada",L"Have a glass of water, the hamlet will wait"},{L"Gözlerini dinlendir: 20 saniye uzağa bak",L"Rest your eyes: look far away for 20 seconds"},{L"Kalk biraz esne, omuzlarını gevşet",L"Stand up, stretch your shoulders"},{L"Derin bir nefes al, sonra devam",L"Take a deep breath, then carry on"}};
  sayT=mkText(T_(M[k%4][0],M[k%4][1]));sayLeft=14;for(auto&n:npc)if(n.own==1&&n.act==A_HOME){n.act=A_IDLE;n.t=14;n.y=HH-3.f;}full=true;}
static void breakTick(){double id=idleSec();if(id>300){useMin=0;return;}if(id<120)useMin++;if(!brkMin||useMin<brkMin||fState==1||quietNow()||paused||covered)return;useMin=0;static int k=0;sayNow(k++);}
// --- gunun gazetesi ----------------------------------------------------------------------
static void dayRoll(){int t=today();if(dDay!=t){dDay=t;dCommits=0;dStart=G.total;dShown=0;dNews.clear();}}
static void fireworks(int);static void dayCount(int n){dayRoll();dCommits+=n;if(n>0&&night&&skyOn)fireworks((std::min)(5,1+n));}
static void dayNews(const wstring&s){dayRoll();dNews=s;}
static void showPaper(){dayRoll();SYSTEMTIME s;GetLocalTime(&s);static const wchar_t*AY[]={L"Ocak",L"Şubat",L"Mart",L"Nisan",L"Mayıs",L"Haziran",L"Temmuz",L"Ağustos",L"Eylül",L"Ekim",L"Kasım",L"Aralık"},*MO[]={L"January",L"February",L"March",L"April",L"May",L"June",L"July",L"August",L"September",L"October",L"November",L"December"};
  wstring h=T_(L"KÖY GAZETESİ · ",L"THE HAMLET GAZETTE · ")+(TR?std::to_wstring(s.wDay)+L" "+AY[s.wMonth-1]:wstring(MO[s.wMonth-1])+L" "+std::to_wstring(s.wDay));
  int nd=nDay==today()?nToday:0,fm=fMinToday(),ef=(std::max)(0,G.total-dStart);wstring f=fm>=60?std::to_wstring(fm/60)+T_(L" sa ",L" h ")+std::to_wstring(fm%60)+T_(L" dk",L" min"):std::to_wstring(fm)+T_(L" dk",L" min");
  wstring b=T_(L"Bugün: ",L"Today: ")+std::to_wstring(dCommits)+L" commit · "+std::to_wstring(nd)+T_(L" not · ",nd==1?L" note · ":L" notes · ")+f+T_(L" odak",L" of focus")+L"\n"+T_(L"Köy ",L"The hamlet earned ")+std::to_wstring(ef)+T_(L" emek kazandı · yapay zekâ ",L" effort · AI ")+std::to_wstring(dayKey==today()?dayAI:0)+L"\n";
  b+=!dNews.empty()?T_(L"Manşet: ",L"Headline: ")+dNews:dCommits+nd+fm?wstring(T_(L"Manşet: Sessiz ama verimli bir gün",L"Headline: A quiet, productive day")):wstring(T_(L"Manşet: Köyde sakin bir gün, ocak yanıyor",L"Headline: A calm day, the fire is lit"));
  paperH=mkText(h);paperB=mkText(b,true);int w=(std::max)(paperH.w,paperB.w)+28;paperX=(std::max)(vX+8,(std::min)(vX+vW-w-8,vX+vW/2-w/2));paperLeft=25;full=true;}
// --- GIF: 4 saniyelik kayit, koyun gorunen kismi, iki kat buyutulur ---------------------------
static int gifN=-1,gifW=0,gifH=0,gifX0=0,gifY0=0; static ULONGLONG gifT=0; static vector<vector<u32>> gifF;
struct GifJob{vector<vector<u32>> f;int w,h;wstring path;};
static void gifStart(){if(gifN>=0||!hV||paused)return;int w=(std::min)(vW,800);gifX0=vX+(vW-w)/2;gifW=w;gifH=176;gifY0=HH-gifH;gifF.clear();gifN=0;gifT=0;}
static DWORD WINAPI gifThread(void*q){GifJob*j=(GifJob*)q;int W2=j->w*2,H2=j->h*2;
  // renk paleti: 15 bitlik renk sayimi, ortanca kesme
  vector<int> cnt(32768,0);for(auto&f:j->f)for(size_t i=0;i<f.size();i+=2){u32 c=f[i];cnt[(c>>19&31)<<10|(c>>11&31)<<5|(c>>3&31)]++;}
  struct Bx{vector<int> c;};vector<Bx> bx(1);for(int i=0;i<32768;i++)if(cnt[i])bx[0].c.push_back(i);
  while(bx.size()<254){int bi=-1;long long bs=-1;int ch=0;for(size_t k=0;k<bx.size();k++){if(bx[k].c.size()<2)continue;int lo[3]={31,31,31},hi[3]={0,0,0};long long n=0;for(int c:bx[k].c){int v[3]={c>>10,(c>>5)&31,c&31};for(int z=0;z<3;z++){lo[z]=(std::min)(lo[z],v[z]);hi[z]=(std::max)(hi[z],v[z]);}n+=cnt[c];}int r=0,cz=0;for(int z=0;z<3;z++)if(hi[z]-lo[z]>r){r=hi[z]-lo[z];cz=z;}long long s=(long long)r*r*(long long)(std::min)(n,(long long)100000);if(s>bs){bs=s;bi=(int)k;ch=cz;}}
    if(bi<0||bs<=0)break;auto&v=bx[bi].c;int sh=ch==0?10:ch==1?5:0;std::sort(v.begin(),v.end(),[&](int a,int b){return (a>>sh&31)<(b>>sh&31);});long long tot=0,acc=0;for(int c:v)tot+=cnt[c];size_t m=1;for(;m<v.size()-1;m++){acc+=cnt[v[m-1]];if(acc*2>=tot)break;}Bx nb;nb.c.assign(v.begin()+m,v.end());v.resize(m);bx.push_back(nb);}
  vector<u32> pal;for(auto&b:bx){long long r=0,g=0,bl=0,n=0;for(int c:b.c){long long k=cnt[c];r+=(c>>10)*k;g+=((c>>5)&31)*k;bl+=(c&31)*k;n+=k;}if(!n)n=1;pal.push_back((u32)((r*255/31/n)<<16|(g*255/31/n)<<8|(bl*255/31/n)));}while(pal.size()<256)pal.push_back(0);
  vector<u8> map(32768);for(int i=0;i<32768;i++){if(!cnt[i])continue;int r=(i>>10)*255/31,g=((i>>5)&31)*255/31,b=(i&31)*255/31,best=0,bd=1<<30;for(int k=0;k<(int)bx.size();k++){u32 p=pal[k];int d=(int)((p>>16&255)-r)*((p>>16&255)-r)+(int)((p>>8&255)-g)*((p>>8&255)-g)+(int)((p&255)-b)*((p&255)-b);if(d<bd){bd=d;best=k;}}map[i]=(u8)best;}
  std::string o="GIF89a";auto w16=[&](int v){o+=(char)(v&255);o+=(char)(v>>8&255);};w16(W2);w16(H2);o+=(char)0xf7;o+=(char)0;o+=(char)0;for(u32 p:pal){o+=(char)(p>>16&255);o+=(char)(p>>8&255);o+=(char)(p&255);}
  o+="\x21\xff\x0bNETSCAPE2.0\x03\x01";w16(0);o+=(char)0;
  vector<u8> idx((size_t)W2*H2),prev((size_t)j->w*j->h,255);bool first=true;for(auto&f:j->f){for(int y=0;y<H2;y++)for(int x=0;x<W2;x++){u32 c=f[(size_t)(y/2)*j->w+x/2];u8 v=map[(c>>19&31)<<10|(c>>11&31)<<5|(c>>3&31)];u8&pv=prev[(size_t)(y/2)*j->w+x/2];idx[(size_t)y*W2+x]=!first&&pv==v?(u8)255:v;if((x&1)&&(y&1))pv=v;}first=false;
    o+="\x21\xf9\x04";o+=(char)5;w16(7);o+=(char)255;o+=(char)0;o+=(char)0x2c;w16(0);w16(0);w16(W2);w16(H2);o+=(char)0;o+=(char)8;
    // LZW
    std::string d;unsigned acc=0;int nb=0,cs=9,next=258;vector<short> dict((size_t)4096*256,-1);auto emit=[&](int c){acc|=(unsigned)c<<nb;nb+=cs;while(nb>=8){d+=(char)(acc&255);acc>>=8;nb-=8;}};
    emit(256);int pre=idx[0];for(size_t i=1;i<idx.size();i++){int k=pre<<8|idx[i];if(dict[k]>=0){pre=dict[k];continue;}emit(pre);if(next<4096){dict[k]=(short)next++;if(next>(1<<cs)&&cs<12)cs++;}else{emit(256);std::fill(dict.begin(),dict.end(),(short)-1);next=258;cs=9;}pre=idx[i];}
    emit(pre);emit(257);if(nb)d+=(char)(acc&255);for(size_t i=0;i<d.size();i+=255){size_t n=(std::min)((size_t)255,d.size()-i);o+=(char)n;o.append(d,i,n);}o+=(char)0;}
  o+=(char)0x3b;HANDLE h=CreateFileW(j->path.c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);bool ok=h!=INVALID_HANDLE_VALUE;if(ok){DWORD n;ok=WriteFile(h,o.data(),(DWORD)o.size(),&n,0)&&n==o.size();CloseHandle(h);}
  PostMessageW(hMain,WM_APP+10,ok,(LPARAM)new wstring(j->path));delete j;return 0;}
static wstring picDir(){wchar_t b[MAX_PATH];DWORD n=GetEnvironmentVariableW(OS_(L"USERPROFILE",L"HOME"),b,MAX_PATH);if(!n||n>=MAX_PATH)return DIR;wstring d=wstring(b)+L"\\Pictures";CreateDirectoryW(d.c_str(),0);d+=L"\\Desk Hamlet";CreateDirectoryW(d.c_str(),0);return d;}
static void gifTick(ULONGLONG now){if(gifN<0||now-gifT<66)return;gifT=now;vector<u32> f((size_t)gifW*gifH);u32 a=night?0x141a2c:sunW>0?0x7d6a94:season==0?0x86a9c4:0x7fb2dc,b=night?0x35405f:sunW>0?0xf0b183:season==0?0xdce8f0:0xd9edf5;
  for(int y=0;y<gifH;y++){int k=y*255/gifH;u32 s=0xff000000|((a>>16&255)*(255-k)+(b>>16&255)*k)/255<<16|((a>>8&255)*(255-k)+(b>>8&255)*k)/255<<8|((a&255)*(255-k)+(b&255)*k)/255;for(int x=0;x<gifW;x++){int X=gifX0+x;u32 c=X>=0&&X<W?fb[(size_t)(gifY0+y)*W+X]:0;f[(size_t)y*gifW+x]=over(c,s)&0xffffff;}}
  gifF.push_back(std::move(f));if(++gifN<60)return;gifN=-1;SYSTEMTIME s;GetLocalTime(&s);wchar_t n[64];swprintf(n,64,L"\\koy-%04d%02d%02d-%02d%02d%02d.gif",s.wYear,s.wMonth,s.wDay,s.wHour,s.wMinute,s.wSecond);
  auto*j=new GifJob{std::move(gifF),gifW,gifH,picDir()+n};gifF.clear();HANDLE h=CreateThread(0,0,gifThread,j,0,0);if(h)CloseHandle(h);else delete j;}
static void gifDone(bool ok,const wstring&p){if(!ok){floatMsg(T_(L"GIF kaydedilemedi",L"Could not save the GIF"),0xff9480);return;}floatMsg(T_(L"GIF Resimler klasörüne kaydedildi",L"GIF saved to Pictures"),0xbff08a);
#ifdef __APPLE__
  ShellExecuteW(0,L"explore",p.substr(0,p.rfind(L'\\')).c_str(),0,0,SW_SHOWNORMAL);
#else
  ShellExecuteW(0,L"open",L"explorer.exe",(L"/select,\""+p+L"\"").c_str(),0,SW_SHOWNORMAL);
#endif
}
// --- gercek hava: yalnizca sehir adi ve koordinat Open-Meteo'ya gider -------------------------
static DWORD WINAPI wxThread(void*c_){wstring*c=(wstring*)c_;std::string s;int code=-1;
  if(wxGeo!=*c){if(http(L"https://geocoding-api.open-meteo.com/v1/search?count=1&format=json&name="+urlEnc(*c),s,1<<16)){size_t i=s.find("\"latitude\":"),j=s.find("\"longitude\":");if(i!=std::string::npos&&j!=std::string::npos){wxLat=atof(s.c_str()+i+11);wxLon=atof(s.c_str()+j+12);wxGeo=*c;}else code=-2;}}
  if(wxGeo==*c){wchar_t u[300];swprintf(u,300,L"https://api.open-meteo.com/v1/forecast?latitude=%.3f&longitude=%.3f&current=weather_code",wxLat,wxLon);if(http(u,s,1<<16)){size_t i=s.find("\"current\":{");if(i!=std::string::npos){size_t k=s.find("\"weather_code\":",i);if(k!=std::string::npos)code=atoi(s.c_str()+k+15);}}}
  delete c;PostMessageW(hMain,WM_APP+11,(WPARAM)(code+2),0);InterlockedExchange(&wxBusy,0);return 0;}
static void wxFetch(){if(!wxOn||wxCity.empty()){wxReal=-1;return;}if(InterlockedExchange(&wxBusy,1))return;wxNext=GetTickCount64()+1800000;HANDLE h=CreateThread(0,0,wxThread,new wstring(wxCity),0,0);if(h)CloseHandle(h);else InterlockedExchange(&wxBusy,0);}
static void wxGot(int c){if(c==-2){wxSt=2;wxReal=-1;}else if(c<0)wxSt=3;else{wxSt=1;wxReal=c<=1?0:c<=3?5:c==45||c==48?3:(c>=51&&c<=67)||(c>=80&&c<=82)?1:(c>=71&&c<=77)||c==85||c==86?4:c>=95?2:0;}full=true;ui::dirty_();}
static void wxChanged(){wxGeo.clear();wxSt=0;wxReal=-1;wxFetch();}
// --- ay, kayan yildiz geceleri, bayramlar --------------------------------------------------
static void skyTick(){SYSTEMTIME s;GetLocalTime(&s);{int md_=s.wMonth*100+s.wDay;elfSeason=md_>=1215||md_<=106;
    wstring ny;if(elfSeason&&elfOn&&skyOn){if(md_==1231&&s.wHour>=18){int left=(24-s.wHour)*60-s.wMinute;ny=left>=60?wstring(T_(L"Yeni yıla ",L"New Year in "))+std::to_wstring(left/60)+T_(L" sa ",L" h ")+std::to_wstring(left%60)+T_(L" dk",L" min"):wstring(T_(L"Yeni yıla ",L"New Year in "))+std::to_wstring(left)+T_(L" dakika!",L" minutes!");}
      else if(md_==101&&s.wHour<2)ny=wstring(T_(L"Mutlu yıllar ",L"Happy New Year "))+std::to_wstring(s.wYear)+L"!";}
    nyBoom=elfSeason&&elfOn&&md_==101&&s.wHour==0&&s.wMinute<15;
    static wstring lny=L"-";if(ny!=lny){lny=ny;nyT=ny.empty()?Txt():mkText(ny);nyV++;}}double d=(time(0)-947182440)/86400.0;double p=fmod(d/29.530588853,1.0);if(p<0)p+=1;moonP=(float)p;moonX=vX+vW*3/4;skL=vX;skW=vW;
  int md=s.wMonth*100+s.wDay;float h=s.wHour+s.wMinute/60.f;meteorN=(md>=811&&md<=813)||(md>=1212&&md<=1215)||(md>=103&&md<=104);fireN=(md==1231&&h>=20)||(md==101&&h<3)||(TR&&md==1029&&h>=19);
  int ymd=s.wYear*10000+md;static const int B[][2]={{20260320,20260322},{20260527,20260530},{20270309,20270311},{20270516,20270519},{20280226,20280228},{20280504,20280507},{20290214,20290216},{20290423,20290426}};
  bool bay=false;for(auto&b:B)if(ymd>=b[0]&&ymd<=b[1])bay=true;bool cum=md==1029||md==423||md==519||md==830;bool nb=TR&&(bay||cum);if(nb!=bunting||redWhite!=cum){bunting=nb;redWhite=cum;full=true;}}
// --- not alarmi: yazida "15:00" ya da "15.00" varsa o saatte not sallanir ve can calar -----------
static int noteTimes(const wstring&t,int*o,int mx){int k=0;size_t n=t.size();for(size_t i=0;i<n&&k<mx;i++){if(!iswdigit(t[i])||(i&&(iswdigit(t[i-1])||t[i-1]=='.'||t[i-1]==':')))continue;size_t j=i;int h=0;while(j<n&&iswdigit(t[j])&&j-i<2)h=h*10+(t[j++]-'0');
    if(j+2>=n||(t[j]!=':'&&t[j]!='.')||!iswdigit(t[j+1])||!iswdigit(t[j+2]))continue;if(j+3<n&&(iswdigit(t[j+3])||((t[j+3]=='.'||t[j+3]==':')&&j+4<n&&iswdigit(t[j+4]))))continue;
    int m=(t[j+1]-'0')*10+(t[j+2]-'0');if(h>23||m>59)continue;o[k++]=h*100+m;i=j+2;}return k;}
static void noteRing(Note*n,ULONGLONG now){n->ring=now;
#ifndef __APPLE__
  SetWindowPos(n->hw,HWND_TOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
#endif
  chime(true,true);wstring l=n->text.substr(0,n->text.find(L'\n'));if(l.size()>60)l=l.substr(0,59)+L"\u2026";tray(NIM_MODIFY,T_(L"Not hatırlatması",L"Note reminder"),l.c_str());InvalidateRect(n->hw,0,FALSE);}
static void noteAlarmTick(ULONGLONG now){static int lastM=-1;SYSTEMTIME s;GetLocalTime(&s);int hm=s.wHour*100+s.wMinute,key=today()%100000*10000+hm;
  if(hm!=lastM){lastM=hm;for(auto*n:notes){if(n->st)continue;int t[8];int k=noteTimes(n->text,t,8);for(int i=0;i<k;i++)if(t[i]==hm&&n->alarm!=key){n->alarm=key;noteRing(n,now);}}}
  for(auto*n:notes){if(!n->ring)continue;ULONGLONG e=now-n->ring;if(n->st||n->act||e>180000){n->ring=0;notePlace(n);
#ifndef __APPLE__
      SetWindowPos(n->hw,HWND_NOTOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
#endif
      InvalidateRect(n->hw,0,FALSE);continue;}
    ULONGLONG q=e%20000;if(q<1600){int dx=(int)(sinf(q*.045f)*6*(1-q/1600.f));SetWindowPos(n->hw,0,n->x+dx,n->y,0,0,SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);}else if(q<1700)SetWindowPos(n->hw,0,n->x,n->y,0,0,SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);}}
// --- her saniye ve her dakika -----------------------------------------------------------
static void xTick(ULONGLONG now){static ULONGLONG s1=0,s60=0;if(now-s1<250)return;s1=now;noteAlarmTick(now);
  if(now-s60>=60000||!s60){bool first=!s60;s60=now;skyTick();dayRoll();if(!first)breakTick();
    if(!dShown&&clockHour()>=18&&!covered&&!paused&&hV&&fState!=1&&!tucked){dShown=1;showPaper();save();}}
  if(wxOn&&!wxCity.empty()&&now>=wxNext)wxFetch();}
// --- kayit ------------------------------------------------------------------------------
static std::string xSave(){std::string o="ek34 "+std::to_string(agentsOn)+" "+std::to_string(hillOn)+" "+std::to_string(edgeOpt)+" "+std::to_string(brkMin)+" "+std::to_string(qhOn)+" "+std::to_string(wxOn)+" "+std::to_string(skyOn)+" "+std::to_string(elfOn)+"\nkonum "+std::to_string(vOff)+" "+std::to_string(tripleOn)+"\netk "+std::to_string(petFed)+" "+std::to_string(logDay)+" "+std::to_string(logN)+" "+std::to_string(vendDay)+" "+std::to_string(decoBonus)+"\nhava "+u8s(wxCity)+"\ngunluk "+std::to_string(dDay)+" "+std::to_string(dCommits)+" "+std::to_string(dStart)+" "+std::to_string(dShown)+"\n";
  for(auto&d:udeco)o+="susle "+std::to_string(d.k)+" "+std::to_string(d.x)+"\n";return o;}
static bool xLoad(const std::string&l){int v[8];if(!l.compare(0,5,"ek34 ")){v[6]=1;v[7]=1;if(sscanf(l.c_str()+5,"%d %d %d %d %d %d %d %d",v,v+1,v+2,v+3,v+4,v+5,v+6,v+7)>=6){skyOn=v[6]!=0;elfOn=v[7]!=0;agentsOn=v[0]!=0;hillOn=v[1]!=0;edgeOpt=v[2]==1;brkMin=v[3]==30||v[3]==45||v[3]==60||v[3]==90?v[3]:0;qhOn=v[4]!=0;wxOn=v[5]!=0;}return true;}
  if(!l.compare(0,6,"konum ")){int a=0,b=1;if(sscanf(l.c_str()+6,"%d %d",&a,&b)>=1){vOff=(std::max)(-200,(std::min)(200,a));tripleOn=b!=0;}return true;}
  if(!l.compare(0,4,"etk ")){int e[5];if(sscanf(l.c_str()+4,"%d %d %d %d %d",e,e+1,e+2,e+3,e+4)==5){petFed=e[0];logDay=e[1];logN=(std::max)(0,(std::min)(3,e[2]));vendDay=e[3];decoBonus=(std::max)(0,(std::min)(500,e[4]));}return true;}
  if(!l.compare(0,5,"hava ")){wxCity=u16(l.substr(5));if(wxCity.size()>40)wxCity.resize(40);return true;}
  if(!l.compare(0,7,"gunluk ")){if(sscanf(l.c_str()+7,"%d %d %d %d",v,v+1,v+2,v+3)==4){dDay=v[0];dCommits=(std::max)(0,v[1]);dStart=(std::max)(0,v[2]);dShown=v[3]!=0;}return true;}
  if(!l.compare(0,6,"susle ")){if(sscanf(l.c_str()+6,"%d %d",v,v+1)==2&&v[0]>=0&&v[0]<DI_N&&v[1]>0&&v[1]<8000&&udeco.size()<40)udeco.push_back({v[0],v[1]});return true;}
  return false;}

// --- koyle etkilesim: fare bir seyin ustune gelince koy o tiklamayi alir
static const wchar_t*LINES[][2]={{L"Merhaba!",L"Hello!"},{L"Güzel bir gün, değil mi?",L"Lovely day, isn't it?"},{L"Commit'lerin köyü büyütüyor",L"Your commits grow the hamlet"},{L"Ocak sıcak, gel otur biraz",L"The fire is warm, sit a while"},{L"Bugün çok çalıştın",L"You worked hard today"},{L"Tepedeki kaleyi gördün mü?",L"Seen the castle on the hill?"},{L"Değirmen bugün çok hızlı",L"The mill is busy today"},{L"Su içmeyi unutma",L"Remember to drink water"},{L"Yeni bir ev mi geliyor?",L"Is a new house coming?"},{L"Kedi yine çatıda uyuyor",L"The cat is asleep on the roof again"}};
static void sayNpc(int n,const wstring&s,float sec){if(says.size()>4)says.erase(says.begin());Say q;q.n=n;q.x=0;q.y=0;q.t=mkText(s);q.left=sec;says.push_back(std::move(q));}
static void sayXY(float x,float y,const wstring&s,float sec){if(says.size()>4)says.erase(says.begin());Say q;q.n=-1;q.x=x;q.y=y;q.t=mkText(s);q.left=sec;says.push_back(std::move(q));}
static void hopNpc(int i){for(auto&h:hops)if(h.n==i)return;if(i>=0&&i<(int)npc.size())hops.push_back({i,0,npc[i].y});}
static int vendItem(){return (int)(hsh(today(),17)%DI_N);}
static bool treeAt(int x,int y,int&tx,int&ty){for(size_t i=objs.size();i-->0;){auto&o=objs[i];if(!isTree(o.spr))continue;const Spr&s=SPR[o.spr];int l=o.x-s.ax,t=o.y-s.ay;if(x>=l+4&&x<l+s.w-4&&y>=t+4&&y<o.y-16){tx=o.x;ty=t+s.h/3;return true;}}return false;}
static int hoverIt(int x,int y,wstring&t){if(RG)return -1;
  for(size_t i=0;i<pigs.size();i++){auto&p=pigs[i];if(p.st==1&&abs(x-(int)p.x)<10&&y>p.y-16&&y<p.y+4){itN=(int)i;t=T_(L"Güvercin postası\nTıkla: mektubu oku",L"Pigeon post\nClick: read the letter");return -21;}}
  for(size_t i=0;i<npc.size();i++){auto&n=npc[i];if(n.act==A_HOME)continue;if(n.own==5&&x>n.x-10&&x<n.x+44&&y<=n.y+1&&y>n.y-40){itN=(int)i;int k=vendItem();t=wstring(T_(L"Gezgin satıcı\nBugün: ",L"Travelling vendor\nToday: "))+T_(DIS[k].tr,DIS[k].en)+T_(L" · 1 jeton indirim",L" · 1 token off");return -14;}
    if(abs(x-(int)n.x)>=11||y>n.y+1||y<=n.y-(n.own==2?22:40))continue;itN=(int)i;
    if(n.own>=3&&n.own<=4){if(Ag*a=agOf(n.aid)){t=agText(*a)+T_(L"\nTıkla: projeyi aç",L"\nClick: open the project");return -11;}}
    if(n.own==7){t=T_(L"Noel Baba\nTıkla: dilek tut",L"Santa Claus\nClick: make a wish");return -24;}
    if(n.own==6){t=T_(L"Yılbaşı elfi\nTıkla: selam ver",L"Holiday elf\nClick: say hello");return -22;}
    if(n.own==2){t=pName+(petFed==today()?wstring(T_(L"\nTıkla: sev",L"\nClick: pet")):wstring(T_(L"\nTıkla: sev ve mama ver",L"\nClick: pet and feed")));return -12;}
    if(n.own==1||n.own==0){t=(n.own==1?hName:wstring(T_(L"Köylü",L"Villager")))+T_(L"\nTıkla: selam ver",L"\nClick: say hello");return -10;}}
  if(fly.on&&x>fly.x-96&&x<fly.x+12&&y>fly.y-16&&y<fly.y+10){t=T_(L"Ren geyikli kızak\nTıkla: hediye at",L"Santa's sleigh\nClick: drop a present");return -25;}
  for(size_t i=0;i<gifts.size();i++){auto&g=gifts[i];if(!g.open&&abs(x-g.x)<6&&y<=g.y+1&&y>g.y-10){itN=(int)i;t=T_(L"Hediye paketi\nTıkla: aç",L"A present\nClick: open it");return -23;}}
  if(catSt==0&&catX>=0&&!night&&abs(x-catX)<11&&y<catY+2&&y>catY-16){t=T_(L"Çatıdaki kedi\nTıkla: uyandır",L"Cat on the roof\nClick: wake it up");return -13;}
  if(night&&moonP>=0&&!RG&&(x-moonX)*(x-moonX)+(y-(HH-226))*(y-(HH-226))<144){t=T_(L"Ay\nTıkla: havai fişek",L"The moon\nClick: fireworks");return -15;}
  if(skyOn)for(size_t i=0;i<clouds.size()&&i<16;i++){int s;if(cloudPix(clouds[i],x,y,s)){itN=(int)i;t=T_(L"Bulut\nTıkla: yağmur yağdır",L"Cloud\nClick: make it rain");return -16;}}
  if(abs(x-hearthX)<10&&y>HH-34&&y<HH-4){t=T_(L"Ocak\nTıkla: odun at",L"Fire\nClick: add a log");return -17;}
  if(hillOn&&wmX>=0&&abs(x-wmX)<24&&y>wmY-26&&y<wmY+16&&(fb[y*W+x]>>24)>60){t=T_(L"Yel değirmeni\nTıkla: hızlandır",L"Windmill\nClick: speed it up");return -18;}
  if(hillOn&&cbX>=0&&abs(x-cbX)<38&&y>cbY-76&&y<cbY-24&&(fb[y*W+x]>>24)>60){t=T_(L"Tepedeki kale\nTıkla: bayrak ve boru",L"Castle on the hill\nClick: flag and horn");return -19;}
  {int tx,ty;if(treeAt(x,y,tx,ty)){itN=tx;t=season==0?T_(L"Ağaç\nTıkla: karı silkele",L"Tree\nClick: shake off the snow"):T_(L"Ağaç\nTıkla: salla",L"Tree\nClick: shake it");return -20;}}
  return -1;}
static void birdsNear(int x,int y,bool in){if(!in)return;for(auto&b:perches)if(b.away<=0&&abs(x-b.x)<34&&abs(y-b.y)<30){b.away=60+rf()*60;for(int k=0;k<1;k++)part(4,(float)b.x,(float)(b.y-4),x<b.x?40.f:-40.f,-22,(W+40)/40.f);}}
static void fireworks(int n){for(int k=0;k<n;k++)part(15,(float)ri(skL+40,(std::max)(skL+60,skL+(skW?skW:W)-40)),(float)(HH-20),rf()*10-5,-150-rf()*30,.9f+rf()*.3f,0xffe8b0);}
static void interact(int q){int i=itN;switch(q){
  case -10:if(i<(int)npc.size()){hopNpc(i);static int k=0;k=(k+1+(int)(rnd()%3))%10;Npc&n=npc[i];n.act=A_IDLE;n.dir=2;n.t=4;sayNpc(i,T_(LINES[k][0],LINES[k][1]),3.5f);}break;
  case -11:if(i<(int)npc.size()){Ag*a=agOf(npc[i].aid);if(a){int hi=-1;for(size_t h=0;h<houses.size();h++)if(houses[h].x==a->x)hi=(int)h;if(hi>=0)houseGo(hi);else sayNpc(i,agText(*a),4);}}break;
  case -12:if(Npc*p=petNpc()){for(int k=0;k<3;k++)part(7,p->x+ri(-6,6),p->y-20-k*4,rf()*10-5,-10,1.6f,0xff6f8e);petJump();if(petFed!=today()){petFed=today();petFollowT=120;int pi=(int)(p-&npc[0]);sayNpc(pi,T_(L"Mama! Bir süre peşinden ayrılmaz",L"Food! It will follow you for a while"),4);save();}}break;
  case -13:if(catSt==0){catSt=1;catT=.7f;}break;
  case -14:if(i<(int)npc.size()){Npc&n=npc[i];n.act=A_IDLE;n.t=6;n.dir=2;int k=vendItem();if(vendDay==today()){sayNpc(i,T_(L"Bugünlük indirim bitti, yarın gel!",L"That's today's deal, come back tomorrow!"),4);break;}
      int cost=(std::max)(1,DIS[k].cost-1);if(decoTokens()<cost){sayNpc(i,wstring(T_(L"Jetonun yetmiyor: ",L"Not enough tokens: "))+std::to_wstring(cost)+T_(L" gerekli",L" needed"),4);break;}
      sayNpc(i,wstring(T_(L"Al bakalım: ",L"Here you go: "))+T_(DIS[k].tr,DIS[k].en)+T_(L"! Yerini göster",L"! Show me where"),4);vendDisc=true;placing=k;placeT=GetTickCount64();}break;
  case -15:fireworks(4);break;
  case -16:if(i<16)cloudRain[i]=8;full=true;break;
  case -17:fireT=6;if(fState==1){if(logDay!=today()){logDay=today();logN=0;}if(logN<3){logN++;award(1);floatMsg(T_(L"+1 emek: ocak harlandı",L"+1 effort: the fire roars"),0xffc45a);save();}}break;
  case -18:wmBoost=6;break;
  case -19:castT=4;chime(true,true);for(int k=0;k<4;k++)part(18,(float)(cbX+ri(-10,10)),(float)(cbY-60),rf()*12-6,-14,2.2f,0x3a2a1c);break;
  case -20:{int tx=i,ty=HH-80;for(auto&o:objs)if(isTree(o.spr)&&o.x==tx){ty=o.y-SPR[o.spr].ay+SPR[o.spr].h/3;break;}
      for(int k=0;k<10;k++){u32 c=season==0?0xf4f8fc:season==3?(rnd()%2?0xe0722c:0xd9a520):season==1?(rnd()%2?0xf7b6cc:0x86b83a):0x6a9a2a;part(season==0?6:1,(float)(tx+ri(-16,16)),(float)(ty+ri(-12,12)),rf()*14-7,12+rf()*10,3.5f,c);}
      if(season>=2)for(int k=0;k<ri(1,3);k++)part(5,(float)(tx+ri(-12,12)),(float)(ty+ri(0,10)),rf()*16-8,-10,1.2f,0xd8302a);
      if(season>=2){int bi=-1;float bd=1e9f;for(size_t j=0;j<npc.size();j++){auto&n=npc[j];if(n.own||n.kind||n.act==A_HOME||n.act==A_SIT)continue;float d=fabsf(n.x-tx);if(d<bd){bd=d;bi=(int)j;}}if(bi>=0&&bd<260){go(npc[bi],(float)tx+8,HH-2.f,A_IDLE,2);sayNpc(bi,T_(L"Elma!",L"Apples!"),2.5f);}}
      break;}
  case -22:if(i<(int)npc.size()){static const wchar_t*EL[][2]={{L"Mutlu yıllar!",L"Happy New Year!"},{L"Hediyen yolda!",L"Your present is on its way!"},{L"Bu yıl uslu durdun mu?",L"Have you been good this year?"},{L"Kızak dolu, iş çok!",L"The sleigh is full, so much to do!"},{L"Listede adın var!",L"Your name is on the list!"},{L"Ho ho ho! Şaka, ben elfim",L"Ho ho ho! Just kidding, I'm an elf"}};static int k=0;k=(k+1+(int)(rnd()%2))%6;hopNpc(i);sayNpc(i,T_(EL[k][0],EL[k][1]),3.5f);for(int q=0;q<6;q++)part(2,npc[i].x+ri(-8,8),npc[i].y-ri(18,30),rf()*30-15,-20-rf()*20,.7f,q&1?0xffe08a:0xf2f2ee);}break;
  case -24:if(i<(int)npc.size()){static const wchar_t*SL[][2]={{L"Ho ho ho! Mutlu yıllar!",L"Ho ho ho! Merry Christmas!"},{L"Dileğin listeye yazıldı",L"Your wish is on the list"},{L"Bu yıl çok çalıştın, aferin!",L"You worked hard this year, well done!"},{L"Elflerim iyi iş çıkarıyor",L"My elves are doing great work"},{L"Commit'lerin hediye listemde",L"Your commits are on my list"},{L"Rudolf'un burnu bu gece parlak",L"Rudolph's nose is bright tonight"}};static int k=0;k=(k+1+(int)(rnd()%2))%6;Npc&n=npc[i];n.act=A_IDLE;n.t=5;n.dir=2;sayNpc(i,T_(SL[k][0],SL[k][1]),4);for(int q=0;q<10;q++)part(2,n.x+ri(-10,10),n.y-ri(30,50),rf()*40-20,-20-rf()*30,.9f,q&1?0xffe08a:0xffffff);
      bool has=false;for(auto&g:gifts)if(abs(g.x-(int)n.x-12)<8)has=true;if(!has&&gifts.size()<16){gifts.push_back({(int)n.x+12,HH-3,0xd8402a,false});giftV++;}}break;
  case -25:if(drops.size()<4){static const u32 GC[4]={0xd8402a,0x3f7fd0,0x4aa84e,0xe8b53a};drops.push_back({fly.x-58,fly.y+6,GC[rnd()%4]});sayXY(fly.x-60,fly.y-14,L"Ho ho ho!",2.5f);}break;
  case -23:if(i<(int)gifts.size()){auto&g=gifts[i];g.open=true;giftV++;for(int q=0;q<14;q++)part(5,(float)g.x+ri(-3,3),(float)(g.y-6),rf()*50-25,-40-rf()*40,1.2f,q%3==0?0xe8c04a:q%3==1?0xd8402a:0x4aa84e);
      static int gd=0,gn=0;if(gd!=today()){gd=today();gn=0;}if(gn<1){gn++;decoBonus++;sayXY((float)g.x,(float)(g.y-16),T_(L"Hediye: 1 süs jetonu!",L"A present: 1 decoration token!"),4);save();}else sayXY((float)g.x,(float)(g.y-16),T_(L"İçinden kar tanesi çıktı",L"A snowflake was inside"),3);}break;
  case -21:if(i<(int)pigs.size()){auto&p=pigs[i];sayXY(p.x,p.y-18,p.msg,7);p.st=2;p.t=0;}break;}}
