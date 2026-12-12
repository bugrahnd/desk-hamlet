// Desk Hamlet - gorev cubugunun ustunde yasayan piksel koy. Saf Win32, harici kutuphane yok.
#define _CRT_SECURE_NO_WARNINGS
#include "world.h"
#include <shellapi.h>
#include <psapi.h>
#include <compressapi.h>
#include <time.h>
#include <stdio.h>
using std::wstring; using std::vector;
u32* ATL;
static HWND hMain,hV; static HINSTANCE hI; static bool paused=false,covered=false; static int pos=0; /* 0 sol 1 orta 2 sag */ static wstring DIR; static UINT WM_TBC;
static int shotN=-1; static float hourForce=-1;

// --- metin ----------------------------------------------------------------
static Txt mkText(const wstring&s){Txt t;HDC dc=CreateCompatibleDC(0);static HFONT f=CreateFontW(-11,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,NONANTIALIASED_QUALITY,0,L"Tahoma");
  HGDIOBJ of=SelectObject(dc,f);RECT r={0,0,600,0};DrawTextW(dc,s.c_str(),-1,&r,DT_CALCRECT|DT_NOPREFIX);t.w=r.right+1;t.h=r.bottom;BITMAPINFO b={};b.bmiHeader={sizeof(BITMAPINFOHEADER),t.w,-t.h,1,32};u32*p;HBITMAP m=CreateDIBSection(dc,&b,0,(void**)&p,0,0);HGDIOBJ om=SelectObject(dc,m);
  SetTextColor(dc,0xffffff);SetBkMode(dc,TRANSPARENT);DrawTextW(dc,s.c_str(),-1,&r,DT_NOPREFIX);GdiFlush();t.m.resize(t.w*t.h);for(int i=0;i<t.w*t.h;i++)t.m[i]=(p[i]&0xff)>100;SelectObject(dc,om);SelectObject(dc,of);DeleteObject(m);DeleteDC(dc);return t;}
// --- kisisel: adlar, gorunum, mevsim ---
static wstring vName,hName,pName; static int seasonOpt=0; // 0 otomatik, 1-4 kis/ilkbahar/yaz/sonbahar
static void defaults(){if(vName.empty())vName=T_(L"Bizim Köy",L"Our Hamlet");if(hName.empty())hName=T_(L"Sen",L"You");if(pName.empty())pName=T_(L"Pamuk",L"Mochi");}
static int curMonth(){SYSTEMTIME s;GetLocalTime(&s);return s.wMonth;}
static void applySelf(int m=0){defaults();nameT=mkText(vName);setSeason(m?m:curMonth(),seasonOpt);}
static void floatMsg(const wstring&s,u32 c){Float f;f.t=mkText(s);f.x=(float)(std::max)(4,(std::min)(W-f.t.w-4,siteX-f.t.w/2));f.y=(float)(HH-120-(int)floats.size()*15);f.life=5;f.c=c;floats.push_back(std::move(f));}

// --- takip: git reflog + yapay zeka araclarinin oturum dosyalari ---------------------
struct Repo{wstring path,name;int commits=0;long long last=0;ULONGLONG sig=0;}; // path: .git klasoru
static vector<Repo> repos; static vector<int> rank_; static CRITICAL_SECTION cs; static volatile LONG scanning=0,scanDone=0;
static int dayKey=0,dayAI=0; static long long lastAI=0;
static int today(){SYSTEMTIME s;GetLocalTime(&s);return s.wYear*10000+s.wMonth*100+s.wDay;}
static bool readFrom(const wstring&p,ULONGLONG off,std::string&o,ULONGLONG*size=0){HANDLE h=CreateFileW(p.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,0,OPEN_EXISTING,0,0);if(h==INVALID_HANDLE_VALUE)return false;LARGE_INTEGER z;GetFileSizeEx(h,&z);if(size)*size=z.QuadPart;o.clear();if((ULONGLONG)z.QuadPart>off){LARGE_INTEGER m;m.QuadPart=off;SetFilePointerEx(h,m,0,FILE_BEGIN);DWORD n=(DWORD)(std::min)((ULONGLONG)z.QuadPart-off,(ULONGLONG)(8<<20)),g=0;o.resize(n);ReadFile(h,&o[0],n,&g,0);o.resize(g);}CloseHandle(h);return true;}
static ULONGLONG sigOf(const wstring&p){WIN32_FILE_ATTRIBUTE_DATA a;if(!GetFileAttributesExW(p.c_str(),GetFileExInfoStandard,&a))return 0;return ((ULONGLONG)a.ftLastWriteTime.dwHighDateTime<<32|a.ftLastWriteTime.dwLowDateTime)+a.nFileSizeLow;}
static vector<wstring> logsOf(const wstring&git){vector<wstring> v={git+L"\\logs\\HEAD"};WIN32_FIND_DATAW d;HANDLE h=FindFirstFileW((git+L"\\worktrees\\*").c_str(),&d);if(h!=INVALID_HANDLE_VALUE){do if(d.cFileName[0]!='.')v.push_back(git+L"\\worktrees\\"+d.cFileName+L"\\logs\\HEAD");while(FindNextFileW(h,&d));FindClose(h);}return v;}
// since'ten yeni commit ve merge sayisi
static void readRepo(const Repo&r,long long since,int&nc,int&nm,long long&last){nc=nm=0;last=since;std::string s;for(auto&f:logsOf(r.path)){if(!readFrom(f,0,s))continue;size_t i=0;while(i<s.size()){size_t e=s.find('\n',i);if(e==std::string::npos)e=s.size();size_t t=s.find('\t',i);if(t<e){size_t z=s.rfind(' ',t),q=z==std::string::npos?z:s.rfind(' ',z-1);if(q!=std::string::npos&&q>=i){long long ts=_atoi64(s.c_str()+q+1);const char*m=s.c_str()+t+1;bool c=!strncmp(m,"commit",6)&&strncmp(m,"commit (amend)",14)!=0,g=!strncmp(m,"merge ",6)||!strncmp(m,"commit (merge)",14);if(ts>since){if(c&&!g)nc++;else if(g)nm++;if((c||g)&&ts>last)last=ts;}}}i=e+1;}}}
static void walk(const wstring&d,int depth,vector<Repo>&out){WIN32_FIND_DATAW f;HANDLE h=FindFirstFileExW((d+L"\\*").c_str(),FindExInfoBasic,&f,FindExSearchNameMatch,0,FIND_FIRST_EX_LARGE_FETCH);if(h==INVALID_HANDLE_VALUE)return;vector<wstring> sub;bool git=false;
  do{if(!(f.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)||f.dwFileAttributes&FILE_ATTRIBUTE_REPARSE_POINT)continue;wstring n=f.cFileName;if(n==L".git"){git=true;continue;}if(n[0]=='.'||n[0]=='$'||n==L"node_modules"||n==L"AppData"||n==L"Windows"||n==L"Library"||n==L"System Volume Information"||!n.compare(0,13,L"Program Files")||n==L"ProgramData")continue;sub.push_back(n);}while(FindNextFileW(h,&f));FindClose(h);
  if(git){Repo r;r.path=d+L"\\.git";size_t k=d.rfind(L'\\');r.name=d.substr(k+1);out.push_back(r);} if(depth>0)for(auto&n:sub)walk(d+L"\\"+n,depth-1,out);}
static vector<Repo> found;
static DWORD WINAPI scanT(void*){SetThreadPriority(GetCurrentThread(),THREAD_MODE_BACKGROUND_BEGIN);vector<Repo> v;DWORD m=GetLogicalDrives();for(int i=2;i<26;i++)if(m>>i&1){wchar_t r[4]={wchar_t('A'+i),L':',L'\\',0};if(GetDriveTypeW(r)==DRIVE_FIXED)walk(wstring(r,2),i==2?6:5,v);}
  EnterCriticalSection(&cs);found.swap(v);LeaveCriticalSection(&cs);InterlockedExchange(&scanDone,1);PostMessageW(hMain,WM_APP+2,0,0);return 0;}
static void startScan(){if(InterlockedExchange(&scanning,1))return;CloseHandle(CreateThread(0,0,scanT,0,0,0));}

static wstring u16(const std::string&s){int n=MultiByteToWideChar(CP_UTF8,0,s.c_str(),(int)s.size(),0,0);wstring w(n,0);MultiByteToWideChar(CP_UTF8,0,s.c_str(),(int)s.size(),&w[0],n);return w;}
static std::string u8s(const wstring&s){int n=WideCharToMultiByte(CP_UTF8,0,s.c_str(),(int)s.size(),0,0,0,0);std::string w(n,0);WideCharToMultiByte(CP_UTF8,0,s.c_str(),(int)s.size(),&w[0],n,0,0);return w;}
static bool seeded=false;
static void save(){if(shotN>=0)return;std::string o="koy 1\nbuilt "+std::to_string(G.built)+"\npts "+std::to_string(G.pts)+"\ntotal "+std::to_string(G.total)+"\nseeded "+std::to_string(seeded)+"\nday "+std::to_string(dayKey)+" "+std::to_string(dayAI)+"\npos "+std::to_string(pos)+"\nvname "+u8s(vName)+"\nhname "+u8s(hName)+"\npname "+u8s(pName)+"\nlook "+std::to_string(look.body)+" "+std::to_string(look.hair)+" "+std::to_string(look.hairC)+" "+std::to_string(look.shirt)+" "+std::to_string(look.pants)+" "+std::to_string(look.skin)+" "+std::to_string(look.pet)+"\nseason "+std::to_string(seasonOpt)+"\n";for(auto&r:repos)o+="repo "+std::to_string(r.commits)+" "+std::to_string(r.last)+" "+u8s(r.path)+"\n";
  wstring p=DIR+L"\\koy.sav",t=p+L".tmp";HANDLE h=CreateFileW(t.c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);if(h==INVALID_HANDLE_VALUE)return;DWORD n;WriteFile(h,o.data(),(DWORD)o.size(),&n,0);CloseHandle(h);MoveFileExW(t.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING);}
static wstring nameOf(const wstring&git){wstring d=git.substr(0,git.size()-5);return d.substr(d.rfind(L'\\')+1);}
static void load(){std::string s;if(!readFrom(DIR+L"\\koy.sav",0,s))return;size_t i=0;while(i<s.size()){size_t e=s.find('\n',i);if(e==std::string::npos)e=s.size();std::string l=s.substr(i,e-i);i=e+1;int a=0,b=0;if(!l.empty()&&l.back()=='\r')l.pop_back();
  if(!l.compare(0,6,"vname "))vName=u16(l.substr(6));else if(!l.compare(0,6,"hname "))hName=u16(l.substr(6));else if(!l.compare(0,6,"pname "))pName=u16(l.substr(6));
  else if(!l.compare(0,5,"look ")){int v[7]={0};if(sscanf(l.c_str()+5,"%d %d %d %d %d %d %d",v,v+1,v+2,v+3,v+4,v+5,v+6)==7){static const int M[7]={2,HAIR_N,12,12,12,6,5};for(int q=0;q<7;q++)if(v[q]<0||v[q]>=M[q])v[q]=0;look={v[0],v[1],v[2],v[3],v[4],v[5],v[6]};}}
  else if(sscanf(l.c_str(),"season %d",&a)==1)seasonOpt=a<0||a>4?0:a;
  else if(sscanf(l.c_str(),"built %d",&a)==1)G.built=(std::max)(1,(std::min)(STAGE_N,a));else if(sscanf(l.c_str(),"pts %d",&a)==1)G.pts=a;else if(sscanf(l.c_str(),"total %d",&a)==1)G.total=a;else if(sscanf(l.c_str(),"seeded %d",&a)==1)seeded=a!=0;else if(sscanf(l.c_str(),"day %d %d",&a,&b)==2){dayKey=a;dayAI=b;}else if(sscanf(l.c_str(),"pos %d",&a)==1)pos=a<0||a>2?0:a;else{long long t;int n=0;if(sscanf(l.c_str(),"repo %d %lld %n",&a,&t,&n)>=2&&n>0&&(size_t)n<l.size()){Repo r;r.commits=a;r.last=t;r.path=u16(l.substr(n));if(r.path.size()>5){r.name=nameOf(r.path);repos.push_back(r);}}}}}
static void rankRepos(){rank_.clear();for(size_t i=0;i<repos.size();i++)if(repos[i].commits>0)rank_.push_back((int)i);std::sort(rank_.begin(),rank_.end(),[](int a,int b){return repos[a].commits>repos[b].commits;});}
static void tray(DWORD op,const wchar_t*t=0,const wchar_t*m=0); static void rebuild();
static void award(int pts){G.pts+=pts;G.total+=pts;bool up=false;while(G.built<STAGE_N&&G.pts>=stageCost(G.built)){G.pts-=stageCost(G.built);G.built++;up=true;}
  if(up){rebuild();floatMsg(wstring(T_(L"Tamamlandı: ",L"Finished: "))+stName(G.built-1)+L"!",0xffe27a);tray(NIM_MODIFY,T_(L"Köy büyüdü!",L"The village grew!"),stName(G.built-1));}else{buildWorld();buildLight(hourNow);}full=true;save();tray(NIM_MODIFY);}
static void pollRepos(bool force=false){int nc=0,nm=0;wstring who;for(auto&r:repos){ULONGLONG s=0;for(auto&f:logsOf(r.path))s=s*31+sigOf(f);if(s==r.sig&&!force)continue;r.sig=s;int c,m;long long l;readRepo(r,r.last,c,m,l);r.last=l;if(c||m){r.commits+=c;nc+=c;nm+=m;who=r.name;}}
  if(nc||nm){int p=0;for(int i=0;i<nc;i++)p+=i<12?25:5;p+=(std::min)(nm,5)*15;rankRepos();if(nc){cheerT=2.6f;wchar_t b[200];swprintf(b,200,nc>1?L"%d commit · %.60s  +%d":L"commit · %.0d%.60s  +%d",nc>1?nc:0,who.c_str(),p);floatMsg(b,0xbff08a);}else floatMsg(L"merge · "+who,0xbff08a);award(p);}}
static void onScan(){EnterCriticalSection(&cs);vector<Repo> v;v.swap(found);LeaveCriticalSection(&cs);int old=0;long long now=_time64(0);
  for(auto&n:v){bool have=false;for(auto&r:repos)if(!_wcsicmp(r.path.c_str(),n.path.c_str()))have=true;if(have)continue;int c,m;long long l;readRepo(n,0,c,m,l);
    // ayni gecmisin kopyasi (tasinmis/kopyalanmis depo) iki kez sayilmasin
    bool dup=false;if(c)for(auto&r:repos)if(r.name==n.name&&r.commits==c)dup=true; n.commits=dup?0:c;n.last=(std::max)(l,seeded?now-60:l);if(!seeded)n.last=l;old+=n.commits;repos.push_back(n);}
  rankRepos();if(!seeded){seeded=true;G.built=1;G.pts=0;award(old*10);}pollRepos(true);save();InterlockedExchange(&scanning,0);full=true;}
#include "agents.h"
// yanitlari emege cevir: 4 yanit = 1 emek, tum araclar birlikte gunde en cok 200
static void payAI(){if(!aiNew)return;if(today()!=dayKey){dayKey=today();dayAI=0;}static int acc=0,pend=0;acc+=aiNew;aiNew=0;int p=acc/4;acc%=4;p=(std::min)(p,200-dayAI);if(p<=0)return;dayAI+=p;pend+=p;if(pend<5)return;int q=pend;pend=0;
  if(G.built<STAGE_N&&G.pts+q>=stageCost(G.built))award(q);else{G.pts+=q;G.total+=q;if(!covered&&floats.size()<2)floatMsg(wstring(aiName)+L"  +"+std::to_wstring(q),0x9fd8ff);}}

// --- pencere: gorev cubugunun hemen ustunde, saydam, tiklama geciren serit ---
static HBITMAP hB; static HDC hM; static u32*dib; static int dW,dH; static float fade=1,fadeTo=1; static POINT wp;
static LRESULT CALLBACK vProc(HWND h,UINT m,WPARAM w,LPARAM l){if(m==WM_NCHITTEST)return HTTRANSPARENT;if(m==WM_DESTROY&&h==hV)hV=0;return DefWindowProcW(h,m,w,l);}
static void place(){ if(!hV)return;RECT r;SystemParametersInfoW(SPI_GETWORKAREA,0,&r,0);wp.x=pos==0?r.left+8:pos==2?r.right-W-8:(r.left+r.right-W)/2;wp.y=r.bottom-HH;
  if(!hM)hM=CreateCompatibleDC(0);if(dW!=W||dH!=HH){if(hB){DeleteDC(hM);DeleteObject(hB);hM=CreateCompatibleDC(0);}BITMAPINFO b={};b.bmiHeader={sizeof(BITMAPINFOHEADER),W,-HH,1,32};hB=CreateDIBSection(hM,&b,0,(void**)&dib,0,0);SelectObject(hM,hB);dW=W;dH=HH;}
  full=true;}
static void rebuild(){buildWorld();buildLight(hourNow);syncNpc();place();}
static void present(){ static int la=-1;static POINT lp={-1,-1};int al=(int)(fade*255);if(dirty.empty()&&al==la&&lp.x==wp.x&&lp.y==wp.y)return;Rc u={W,HH,0,0};for(auto&r:dirty){for(int y=r.t;y<r.b;y++)memcpy(dib+y*W+r.l,&fb[y*W+r.l],(r.r-r.l)*4);u.l=(std::min)(u.l,r.l);u.t=(std::min)(u.t,r.t);u.r=(std::max)(u.r,r.r);u.b=(std::max)(u.b,r.b);}
  if(u.l>=u.r)u={0,0,1,1};GdiFlush();SIZE s={W,HH};POINT z={0,0};BLENDFUNCTION f={AC_SRC_OVER,0,(BYTE)al,AC_SRC_ALPHA};static SIZE ls={0,0};RECT d={u.l,u.t,u.r,u.b};UPDATELAYEREDWINDOWINFO i={sizeof i};i.pptDst=&wp;i.psize=&s;i.hdcSrc=hM;i.pptSrc=&z;i.pblend=&f;i.dwFlags=ULW_ALPHA;if(ls.cx==W&&lp.x==wp.x&&lp.y==wp.y)i.prcDirty=&d;UpdateLayeredWindowIndirect(hV,&i);la=al;lp=wp;ls=s;}
static void openView(){ if(hV){HWND h=hV;hV=0;DestroyWindow(h);}hV=CreateWindowExW(WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_TOPMOST|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,L"KoyView",L"Desk Hamlet",WS_POPUP,0,0,W,HH,0,0,hI,0);if(!hV)return;rebuild();frame();present();if(!paused)ShowWindow(hV,SW_SHOWNOACTIVATE);}
// koyun hemen ustundeki ekran seridinin ortalama rengi (yalnizca bellekte, 3 sayi)
static void senseEnv(){static HDC m=0;static u32*px;if(!m){m=CreateCompatibleDC(0);BITMAPINFO b={};b.bmiHeader={sizeof(BITMAPINFOHEADER),16,-2,1,32};HBITMAP h=CreateDIBSection(m,&b,0,(void**)&px,0,0);SelectObject(m,h);SetStretchBltMode(m,HALFTONE);}
  HDC s=GetDC(0);bool ok=StretchBlt(m,0,0,16,2,s,wp.x,wp.y-34,W,30,SRCCOPY);ReleaseDC(0,s);if(!ok)return;GdiFlush();float a[3]={0,0,0};for(int i=0;i<32;i++){a[0]+=(px[i]>>16)&255;a[1]+=(px[i]>>8)&255;a[2]+=px[i]&255;}float d=0;for(int c=0;c<3;c++){a[c]/=32*255.f;d+=fabsf(a[c]-env[c]);}if(d<.05f)return;for(int c=0;c<3;c++)env[c]+=(a[c]-env[c])*.5f;buildLight(hourNow);full=true;}
// tam ekran oyun/film varken gizlen
static bool isCovered(){HWND f=GetForegroundWindow();if(!f)return false;wchar_t c[32]=L"";GetClassNameW(f,c,32);if(!wcscmp(c,L"Progman")||!wcscmp(c,L"WorkerW"))return false;RECT r;GetWindowRect(f,&r);MONITORINFO mi={sizeof mi};GetMonitorInfoW(MonitorFromPoint({0,0},MONITOR_DEFAULTTOPRIMARY),&mi);RECT q=mi.rcMonitor;return r.left<=q.left&&r.top<=q.top&&r.right>=q.right&&r.bottom>=q.bottom;}
// fare koyun ustunden gecerken koy saydamlasir; bir evin ustunde durursan bilgisi cikar
static void hover(float dt){static POINT lp={-1,-1};static float still=0;static int lk=-9;POINT p;GetCursorPos(&p);if(p.x!=lp.x||p.y!=lp.y)still=0;else still+=dt;lp=p;int x=p.x-wp.x,y=p.y-wp.y;bool in=x>=0&&x<W&&y>=0&&y<HH;bool hit=in&&(fb[y*W+x]>>24)>60;if(!in||y<HH-200)hit=false;
  int key=-1;wstring t; if(hit&&(still>.6f||tipOn)){
    for(auto&n:npc)if(n.own&&n.act!=A_HOME&&abs(x-(int)n.x)<(n.own==1?13:12)&&y<=n.y+1&&y>n.y-(n.own==1?38:20)){key=20000+n.own;t=n.own==1?hName:pName;}
    if(key>=0);else if(siteOn&&ST[G.built].spr>=0&&x>=site.l&&x<site.r&&y>=site.t&&y<site.b){key=100+G.pts;t=wstring(T_(L"İnşaat: ",L"Building: "))+stName(G.built)+L"\n%"+std::to_wstring((int)(progress()*100))+L"  ("+std::to_wstring(G.pts)+L"/"+std::to_wstring(stageCost(G.built))+T_(L" emek)",L" effort)");}
    else for(auto&o:objs)if(o.spr==S_board&&abs(x-o.x)<17&&y<o.y&&y>o.y-32){key=10000+G.total;t=wstring(T_(L"KÖY PANOSU\nAşama ",L"VILLAGE BOARD\nStage "))+std::to_wstring(G.built)+L"/"+std::to_wstring(STAGE_N)+T_(L"\nToplam emek: ",L"\nTotal effort: ")+std::to_wstring(G.total)+(siteOn?wstring(T_(L"\nSıradaki: ",L"\nNext: "))+stName(G.built)+L" %"+std::to_wstring((int)(progress()*100)):L"")+T_(L"\nBugün yapay zekâ: ",L"\nAI today: ")+std::to_wstring(dayAI)+L"/200";}
    if(key<0)for(size_t i=houses.size();i-->0;){auto&h=houses[i];const Spr&s=SPR[h.spr];if(abs(x-PX[h.plot])<s.w/2-6&&y>HH-13-s.h+8){key=(int)i;t=stName(h.stage);if(i<rank_.size()){auto&r=repos[rank_[i]];t+=L"\n"+r.name+L"\n"+std::to_wstring(r.commits)+L" commit";}break;}}}
  if(key>=0&&key!=lk)tip=mkText(t);tipOn=key>=0;lk=key;if(tipOn){tipX=(std::max)(8,(std::min)(W-tip.w-10,x-tip.w/2));tipY=(std::max)(6,y-tip.h-18);}
  fadeTo=tipOn||!hit?1.f:.35f;float d=fadeTo-fade,m=dt*5;fade+=d>m?m:d<-m?-m:d;}
static void tray(DWORD op,const wchar_t*t,const wchar_t*m){if(shotN>=0)return;NOTIFYICONDATAW n={sizeof n};n.hWnd=hMain;n.uID=1;n.uFlags=NIF_MESSAGE|NIF_ICON|NIF_TIP|NIF_SHOWTIP;n.uCallbackMessage=WM_APP+1;n.hIcon=LoadIconW(hI,MAKEINTRESOURCEW(1));swprintf(n.szTip,128,G.built<STAGE_N?T_(L"Köy · aşama %d/%d\nSıradaki: %s (%%%d)",L"Desk Hamlet · stage %d/%d\nNext: %s (%d%%)"):T_(L"Köy · aşama %d/%d, tamamlandı",L"Desk Hamlet · stage %d/%d, complete"),G.built,STAGE_N,G.built<STAGE_N?stName(G.built):L"",(int)(progress()*100));if(t){n.uFlags|=NIF_INFO;wcsncpy(n.szInfoTitle,t,63);wcsncpy(n.szInfo,m,255);n.dwInfoFlags=NIIF_USER|NIIF_NOSOUND;}Shell_NotifyIconW(op,&n);}
static const wchar_t*RUN=L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
static bool autoOn(){return RegGetValueW(HKEY_CURRENT_USER,RUN,L"Koy",RRF_RT_REG_SZ,0,0,0)==0;}
static void autoSet(bool on){if(on){wchar_t p[MAX_PATH];GetModuleFileNameW(0,p,MAX_PATH);wstring q=L"\""+wstring(p)+L"\"";RegSetKeyValueW(HKEY_CURRENT_USER,RUN,L"Koy",REG_SZ,q.c_str(),(DWORD)(q.size()+1)*2);}else RegDeleteKeyValueW(HKEY_CURRENT_USER,RUN,L"Koy");}
// ad sorma kutusu (koy.rc, 100)
static INT_PTR CALLBACK askP(HWND h,UINT m,WPARAM w,LPARAM l){static wstring*s;if(m==WM_INITDIALOG){s=((wstring**)l)[0];SetWindowTextW(h,((const wchar_t**)l)[1]);SetDlgItemTextW(h,1,T_(L"Tamam",L"OK"));SetDlgItemTextW(h,2,T_(L"Vazgeç",L"Cancel"));SendDlgItemMessageW(h,101,EM_LIMITTEXT,24,0);SetDlgItemTextW(h,101,s->c_str());SetForegroundWindow(h);return TRUE;}
  if(m==WM_COMMAND&&LOWORD(w)==1){wchar_t b[32];GetDlgItemTextW(h,101,b,32);wstring t=b;size_t a=t.find_first_not_of(L' ');t=a==wstring::npos?L"":t.substr(a,t.find_last_not_of(L' ')-a+1);if(!t.empty())*s=t;EndDialog(h,1);return TRUE;}if(m==WM_COMMAND&&LOWORD(w)==2){EndDialog(h,0);return TRUE;}return FALSE;}
static bool ask(wstring&s,const wchar_t*title){const void*a[2]={&s,title};return DialogBoxParamW(hI,MAKEINTRESOURCEW(100),hMain,askP,(LPARAM)a)==1;}
static HMENU listMenu(const wchar_t*const*tr,const wchar_t*const*en,int n,int base,int cur){HMENU m=CreatePopupMenu();for(int i=0;i<n;i++)AppendMenuW(m,i==cur?MF_CHECKED:0,base+i,T_(tr[i],en[i]));return m;}
static HMENU selfMenu(){
  static const wchar_t*HT[]={L"Dağınık",L"Yandan ayrık",L"Kısa kıvırcık",L"Yataktan kalkmış",L"Küt",L"Uzun",L"Topuz",L"Örgülü"},*HE[]={L"Messy",L"Side part",L"Short curls",L"Bedhead",L"Bob",L"Long",L"Bun",L"Pigtails"};
  static const wchar_t*CT[]={L"Siyah",L"Koyu kahve",L"Kestane",L"Sarı",L"Kızılımsı",L"Kızıl",L"Beyaz",L"Gri",L"Pembe",L"Mor",L"Mavi",L"Yeşil"},*CE[]={L"Black",L"Dark brown",L"Chestnut",L"Blonde",L"Ginger",L"Red",L"White",L"Gray",L"Pink",L"Purple",L"Blue",L"Green"};
  static const wchar_t*KT[]={L"Kırmızı",L"Turuncu",L"Sarı",L"Yeşil",L"Camgöbeği",L"Gök mavisi",L"Mavi",L"Mor",L"Pembe",L"Beyaz",L"Kahverengi",L"Siyah"},*KE[]={L"Red",L"Orange",L"Yellow",L"Green",L"Teal",L"Sky blue",L"Blue",L"Purple",L"Pink",L"White",L"Brown",L"Black"};
  static const wchar_t*ST_[]={L"Ten 1 (en açık)",L"Ten 2",L"Ten 3",L"Ten 4",L"Ten 5",L"Ten 6 (en koyu)"},*SE[]={L"Skin 1 (lightest)",L"Skin 2",L"Skin 3",L"Skin 4",L"Skin 5",L"Skin 6 (darkest)"};
  static const wchar_t*BT[]={L"Beden A",L"Beden B"},*BE[]={L"Body A",L"Body B"};
  static const wchar_t*PT[]={L"Kedi 1",L"Kedi 2",L"Köpek 1",L"Köpek 2",L"Yok"},*PE[]={L"Cat 1",L"Cat 2",L"Dog 1",L"Dog 2",L"None"};
  static const wchar_t*MT[]={L"Otomatik (takvime göre)",L"Kış",L"İlkbahar",L"Yaz",L"Sonbahar"},*ME[]={L"Automatic (by calendar)",L"Winter",L"Spring",L"Summer",L"Autumn"};
  HMENU m=CreatePopupMenu(),h=CreatePopupMenu(),p=CreatePopupMenu();auto sub=[](HMENU a,HMENU b,const wchar_t*t){AppendMenuW(a,MF_POPUP,(UINT_PTR)b,t);};
  AppendMenuW(m,0,200,(wstring(T_(L"Köyün adı: ",L"Village name: "))+vName+L"…").c_str());
  AppendMenuW(h,0,201,(wstring(T_(L"Adı: ",L"Name: "))+hName+L"…").c_str());sub(h,listMenu(BT,BE,2,210,look.body),T_(L"Beden",L"Body"));sub(h,listMenu(ST_,SE,6,220,look.skin),T_(L"Ten",L"Skin"));sub(h,listMenu(HT,HE,HAIR_N,230,look.hair),T_(L"Saç modeli",L"Hair style"));sub(h,listMenu(CT,CE,12,240,look.hairC),T_(L"Saç rengi",L"Hair color"));sub(h,listMenu(KT,KE,12,260,look.shirt),T_(L"Üst rengi",L"Shirt color"));sub(h,listMenu(KT,KE,12,280,look.pants),T_(L"Pantolon rengi",L"Pants color"));
  sub(m,h,T_(L"Senin köylün",L"Your villager"));AppendMenuW(p,0,202,(wstring(T_(L"Adı: ",L"Name: "))+pName+L"…").c_str());AppendMenuW(p,MF_SEPARATOR,0,0);for(int i=0;i<5;i++)AppendMenuW(p,look.pet==i?MF_CHECKED:0,300+i,T_(PT[i],PE[i]));sub(m,p,T_(L"Evcil hayvanın",L"Your pet"));sub(m,listMenu(MT,ME,5,310,seasonOpt),T_(L"Mevsim",L"Season"));return m;}
static void selfCmd(int c){bool ok=true;if(c==200)ok=ask(vName,T_(L"Köyün adı",L"Village name"));else if(c==201)ok=ask(hName,T_(L"Köylünün adı",L"Villager name"));else if(c==202)ok=ask(pName,T_(L"Hayvanının adı",L"Pet name"));
  else if(c>=310)seasonOpt=c-310;else if(c>=300)look.pet=c-300;else if(c>=280)look.pants=c-280;else if(c>=260)look.shirt=c-260;else if(c>=240)look.hairC=c-240;else if(c>=230)look.hair=c-230;else if(c>=220)look.skin=c-220;else look.body=c-210;
  if(ok){applySelf();rebuild();save();}}
static void menu(){HMENU m=CreatePopupMenu();wchar_t b[160];if(G.built<STAGE_N)swprintf(b,160,T_(L"Aşama %d/%d · %s %%%d",L"Stage %d/%d · %s %d%%"),G.built,STAGE_N,stName(G.built),(int)(progress()*100));else swprintf(b,160,T_(L"Köy tamamlandı (%d/%d)",L"Village complete (%d/%d)"),G.built,STAGE_N);AppendMenuW(m,MF_GRAYED,0,b);AppendMenuW(m,MF_SEPARATOR,0,0);AppendMenuW(m,MF_POPUP,(UINT_PTR)selfMenu(),T_(L"Kişiselleştir",L"Personalize"));AppendMenuW(m,paused?MF_CHECKED:0,1,T_(L"Duraklat (köyü gizle)",L"Pause (hide the village)"));HMENU k=CreatePopupMenu();AppendMenuW(k,pos==0?MF_CHECKED:0,10,T_(L"Solda",L"Left"));AppendMenuW(k,pos==1?MF_CHECKED:0,11,T_(L"Ortada",L"Center"));AppendMenuW(k,pos==2?MF_CHECKED:0,12,T_(L"Sağda",L"Right"));AppendMenuW(m,MF_POPUP,(UINT_PTR)k,T_(L"Konum",L"Position"));AppendMenuW(m,autoOn()?MF_CHECKED:0,3,T_(L"Windows açılınca başlat",L"Start with Windows"));AppendMenuW(m,0,4,T_(L"Git depolarını yeniden tara",L"Rescan git repositories"));AppendMenuW(m,MF_SEPARATOR,0,0);AppendMenuW(m,0,9,T_(L"Çıkış",L"Exit"));POINT p;GetCursorPos(&p);SetForegroundWindow(hMain);int c=TrackPopupMenu(m,TPM_RETURNCMD|TPM_RIGHTBUTTON,p.x,p.y,0,hMain,0);DestroyMenu(m);
  if(c>=200){selfCmd(c);return;}
  switch(c){case 1:paused=!paused;if(hV)ShowWindow(hV,paused?SW_HIDE:SW_SHOWNOACTIVATE);full=true;break;case 10:case 11:case 12:pos=c-10;place();save();break;case 3:autoSet(!autoOn());break;case 4:startScan();break;case 9:DestroyWindow(hMain);}}
static float clockHour(){if(hourForce>=0)return hourForce;SYSTEMTIME s;GetLocalTime(&s);return s.wHour+s.wMinute/60.f;}
static LRESULT CALLBACK mProc(HWND h,UINT m,WPARAM w,LPARAM l){if(WM_TBC&&m==WM_TBC){tray(NIM_ADD);place();return 0;}switch(m){case WM_APP+1:if(LOWORD(l)==WM_RBUTTONUP||LOWORD(l)==WM_LBUTTONUP)menu();return 0;case WM_APP+2:onScan();return 0;case WM_DISPLAYCHANGE:case WM_SETTINGCHANGE:place();return 0;case WM_ENDSESSION:save();return 0;case WM_DESTROY:save();tray(NIM_DELETE);PostQuitMessage(0);return 0;}return DefWindowProcW(h,m,w,l);}
static void bmp(const wstring&p){BITMAPFILEHEADER f={0x4d42,(DWORD)(54+W*HH*4),0,0,54};BITMAPINFOHEADER b={40,W,-HH,1,32};HANDLE h=CreateFileW(p.c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);DWORD n;WriteFile(h,&f,14,&n,0);WriteFile(h,&b,40,&n,0);WriteFile(h,fb.data(),W*HH*4,&n,0);CloseHandle(h);}

int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,LPWSTR cmd,int){hI=hi;wchar_t b[MAX_PATH];GetModuleFileNameW(0,b,MAX_PATH);DIR=b;DIR.resize(DIR.rfind(L'\\'));rs^=GetTickCount()|1;InitializeCriticalSection(&cs);TR=PRIMARYLANGID(GetUserDefaultUILanguage())==LANG_TURKISH;
  {HRSRC r=FindResourceW(0,MAKEINTRESOURCEW(1),RT_RCDATA);DECOMPRESSOR_HANDLE d;SIZE_T n=ATLAS_W*ATLAS_H*4;ATL=(u32*)VirtualAlloc(0,n,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);if(!r||!CreateDecompressor(COMPRESS_ALGORITHM_LZMS,0,&d)||!Decompress(d,LockResource(LoadResource(0,r)),SizeofResource(0,r),ATL,n,&n))return 2;CloseDecompressor(d);}
  // test: DeskHamlet.exe --shot dosya.bmp asama saat saniye ay(0=bugun) kayitli-gorunum(0/1) calisiyor
  if(wcsstr(cmd,L"--shot")){int c;LPWSTR*a=CommandLineToArgvW(GetCommandLineW(),&c);if(c<9)return 3;shotN=_wtoi(a[3]);if(_wtoi(a[7]))load();G.built=shotN;G.pts=G.built<STAGE_N?stageCost(G.built)*55/100:0;hourForce=hourNow=(float)_wtof(a[4]);working=_wtoi(a[8])!=0;applySelf(_wtoi(a[6]));buildWorld();buildLight(hourNow);syncNpc();int N=(int)(_wtof(a[5])*20);for(int i=0;i<N;i++){sim(.05f);frame();}full=true;frame();bmp(a[2]);return 0;}
#ifdef KOYTEST
  if(wcsstr(cmd,L"--ask")){shotN=0;applySelf();HMENU m=selfMenu();int n=GetMenuItemCount(m);DestroyMenu(m);bool ok=ask(vName,T_(L"Köyün adı",L"Village name"));HANDLE h=CreateFileW((DIR+L"\\ask.txt").c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);std::string o=std::to_string(n)+" "+std::to_string(ok)+" "+u8s(vName);DWORD w;WriteFile(h,o.data(),(DWORD)o.size(),&w,0);CloseHandle(h);return 0;}
#endif
  // teshis: DeskHamlet.exe --tools rapor.txt saniye  -> hangi arac goruluyor, kac yanit/hareket sayildi
  if(wcsstr(cmd,L"--tools")){int c;LPWSTR*a=CommandLineToArgvW(GetCommandLineW(),&c);if(c<4)return 3;openWatches();ULONGLONG t=GetTickCount64()+_wtoi(a[3])*1000ull;while(GetTickCount64()<t){pollWatches();Sleep(66);}std::string o;for(auto*w:watches)if(w->h!=INVALID_HANDLE_VALUE)o+="watching "+u8s(w->dir)+"\n";for(auto&s:seen)o+=u8s(s.name)+" "+std::to_string(s.n)+"\n";HANDLE h=CreateFileW(a[2],GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);DWORD n;WriteFile(h,o.data(),(DWORD)o.size(),&n,0);CloseHandle(h);return 0;}
  HANDLE mx=CreateMutexW(0,FALSE,L"KoyTekOrnek");if(GetLastError()==ERROR_ALREADY_EXISTS)return 0;
  load();applySelf();rankRepos();hourNow=clockHour();WNDCLASSW c={};c.hInstance=hi;c.lpfnWndProc=mProc;c.lpszClassName=L"KoyMain";RegisterClassW(&c);c.lpfnWndProc=vProc;c.lpszClassName=L"KoyView";c.hCursor=LoadCursorW(0,IDC_ARROW);c.hIcon=LoadIconW(hi,MAKEINTRESOURCEW(1));RegisterClassW(&c);
  WM_TBC=RegisterWindowMessageW(L"TaskbarCreated");hMain=CreateWindowExW(WS_EX_TOOLWINDOW,L"KoyMain",L"Desk Hamlet",WS_POPUP,0,0,0,0,0,0,hi,0);if(autoOn())autoSet(true);tray(NIM_ADD);openView();openWatches();startScan();
  ULONGLONG last=GetTickCount64(),tS=last,tR=last,tL=0,tT=last,tE=0;
  for(;;){DWORD wait=(covered||paused||!hV)?1000:66;ULONGLONG now=GetTickCount64();DWORD el=(DWORD)(now-last);if(el<wait)MsgWaitForMultipleObjects(0,0,FALSE,wait-el,QS_ALLINPUT);
    MSG m;while(PeekMessageW(&m,0,0,0,PM_REMOVE)){if(m.message==WM_QUIT)return 0;TranslateMessage(&m);DispatchMessageW(&m);}
    now=GetTickCount64();if(now-last<wait)continue;float dt=(std::min)(.2f,(now-last)/1000.f);last=now;pollWatches();payAI();
    working=_time64(0)-lastAI<75;
    if(now-tS>700){tS=now;bool c=isCovered();if(c!=covered&&!paused&&hV)ShowWindow(hV,c?SW_HIDE:SW_SHOWNOACTIVATE);if(covered&&!c)full=true;covered=c;if(hV&&!c&&!paused)SetWindowPos(hV,HWND_TOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);}
    if(now-tE>3000&&hV&&!covered&&!paused){tE=now;senseEnv();}
    if(now-tR>10000){tR=now;pollRepos();pollRepoAgents();if(!hV)openView();}
    if(now-tL>60000){tL=now;openWatches();hourNow=clockHour();static float pa[3]={9};static bool pn=false;static int pl=-1;int os=season;bool ox=xmas;setSeason(curMonth(),seasonOpt);if(os!=season||ox!=xmas)rebuild();else buildLight(hourNow);if(memcmp(pa,amb,12)||pn!=night||pl!=litPct||G.built>=STAGE_N)full=true;memcpy(pa,amb,12);pn=night;pl=litPct;save();SetProcessWorkingSetSize(GetCurrentProcess(),(SIZE_T)-1,(SIZE_T)-1);}
    if(now-tT>3600000){tT=now;startScan();}
    if(covered||paused||!hV)continue;
    sim(dt);hover(dt);frame();present();}
}
