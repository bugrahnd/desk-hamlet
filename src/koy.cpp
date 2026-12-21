// Desk Hamlet - gorev cubugunun ustunde yasayan piksel koy. Saf Win32, harici kutuphane yok.
#define _CRT_SECURE_NO_WARNINGS
#include "world.h"
#ifndef __APPLE__
#include <shellapi.h>
#include <psapi.h>
#include <compressapi.h>
#include <dwmapi.h>
#include <mmsystem.h>
#define OS_(w,m) w // isletim sistemine gore degisen sozcukler
#else
#define OS_(w,m) m
#endif
#include <filesystem>
#include <time.h>
#include <stdio.h>
#define VER L"3.7.0"
#ifdef __APPLE__
#define BETA L" beta 8"
#else
#define BETA L""
#endif
using std::wstring; using std::vector;
u32* ATL;
static HWND hMain,hV; static HINSTANCE hI; static bool paused=false,covered=false; static int pos=0; /* 0 sol 1 orta 2 sag */ static wstring DIR,exePath; static UINT WM_TBC;
static bool aiOn=true; static int langOpt=0; /* 0 otomatik 1 tr 2 en */ static void setLang(){TR=langOpt?langOpt==1:
#ifdef __APPLE__
  mac_turkish();}
#else
  PRIMARYLANGID(GetUserDefaultUILanguage())==LANG_TURKISH;}
#endif
static int fpsOpt=OS_(2,1); static const int FPS_[3]={15,30,60}; static double qms(){static LARGE_INTEGER f={};LARGE_INTEGER n;if(!f.QuadPart)QueryPerformanceFrequency(&f);QueryPerformanceCounter(&n);return n.QuadPart*1000.0/f.QuadPart;}
static int noteOpen_(); static void phoFile(int,const wstring&); static int brkMin=0; static bool qhOn=true; static int useMin=0; static bool wxOn=false; static wstring wxGeo; static double wxLat=0,wxLon=0; static volatile LONG wxBusy=0; static ULONGLONG wxNext=0; static int wxSt=0; static int edgeOpt=0,vOff=0; static bool tripleOn=true; static HWND frontWin=0; static ULONGLONG clickT=0; static void onLeftClick(POINT),clearFront(); static wstring wxCity; static ULONGLONG placeT=0; static void showPaper(),gifStart(),startPlace(int),placeStop(),wxChanged(),decoRemove(int),viewClick(int),dayCount(int),dayNews(const wstring&),sideCheck(const wstring&,const std::string&,unsigned long long),sayNow(int),agentPoll(); static std::string xSave(); static bool xLoad(const std::string&); static wstring agText(const Ag&); static int noteTimes(const wstring&,int*,int); static int hoverIt(int,int,wstring&); static void birdsNear(int,int,bool); static bool deskOnly=false,tucked=false,away=false; static int shotN=-1; static float hourForce=-1;

// --- metin ----------------------------------------------------------------
static Txt mkText(const wstring&s,bool tiny=false){Txt t;HDC dc=CreateCompatibleDC(0);static HFONT fs=CreateFontW(-10,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,NONANTIALIASED_QUALITY,0,L"Tahoma"),fb_=CreateFontW(-11,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,NONANTIALIASED_QUALITY,0,L"Tahoma");
  HGDIOBJ of=SelectObject(dc,tiny?fs:fb_);RECT r={0,0,600,0};DrawTextW(dc,s.c_str(),-1,&r,DT_CALCRECT|DT_NOPREFIX);t.w=r.right+1;t.h=r.bottom;BITMAPINFO b={};b.bmiHeader={sizeof(BITMAPINFOHEADER),t.w,-t.h,1,32};u32*p;HBITMAP m=CreateDIBSection(dc,&b,0,(void**)&p,0,0);HGDIOBJ om=SelectObject(dc,m);
  SetTextColor(dc,0xffffff);SetBkMode(dc,TRANSPARENT);DrawTextW(dc,s.c_str(),-1,&r,DT_NOPREFIX);GdiFlush();t.m.resize(t.w*t.h);for(int i=0;i<t.w*t.h;i++)t.m[i]=(p[i]&0xff)>100;SelectObject(dc,om);SelectObject(dc,of);DeleteObject(m);DeleteDC(dc);return t;}
// --- kisisel: adlar, gorunum, mevsim ---
static wstring vName,hName,pName; static int seasonOpt=0; // 0 otomatik, 1-4 kis/ilkbahar/yaz/sonbahar
static void defaults(){if(vName.empty())vName=T_(L"Bizim Köy",L"Our Hamlet");if(hName.empty())hName=T_(L"Sen",L"You");if(pName.empty())pName=T_(L"Pamuk",L"Mochi");}
static int curMonth(){SYSTEMTIME s;GetLocalTime(&s);return s.wMonth;}
static void applySelf(int m=0){defaults();nameT=mkText(RG?wstring(rgName(RG)):vName);setSeason(m?m:curMonth(),seasonOpt);}
static void floatMsg(const wstring&s,u32 c){if(fState==1)return;Float f;f.t=mkText(s);f.x=(float)(std::max)(4,(std::min)(W-f.t.w-4,siteX-f.t.w/2));f.y=(float)(HH-120-(int)floats.size()*15);f.life=5;f.c=c;floats.push_back(std::move(f));}

// --- takip: git reflog + yapay zeka araclarinin oturum dosyalari ---------------------
struct Repo{wstring path,name;int commits=0;long long last=0;ULONGLONG sig=0;int ahead=0,dirty=0;long long dnew=0;ULONGLONG gs=0,gt=0;int hist=0,man=0;long long act=0;bool net=false,up=true;int emek=0,aiN=0,plot=-1;long long w=0;}; // path: .git klasoru; commits/last: sayim basladigindan beri; hist/act: tum gecmisin sayisi ve son commit; man 1 elle eklendi, -1 gizlendi; net: ag surucusu, up: su an ulasiliyor
static vector<Repo> repos; static vector<int> rank_; static CRITICAL_SECTION cs; static volatile LONG scanning=0,scanDone=0;
static int dayKey=0,dayAI=0; static long long lastAI=0;
static int today(){SYSTEMTIME s;GetLocalTime(&s);return s.wYear*10000+s.wMonth*100+s.wDay;}
static bool readFrom(const wstring&p,ULONGLONG off,std::string&o,ULONGLONG*size=0){HANDLE h=CreateFileW(p.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,0,OPEN_EXISTING,0,0);if(h==INVALID_HANDLE_VALUE)return false;LARGE_INTEGER z;GetFileSizeEx(h,&z);if(size)*size=z.QuadPart;o.clear();if((ULONGLONG)z.QuadPart>off){LARGE_INTEGER m;m.QuadPart=off;SetFilePointerEx(h,m,0,FILE_BEGIN);DWORD n=(DWORD)(std::min)((ULONGLONG)z.QuadPart-off,(ULONGLONG)(8<<20)),g=0;o.resize(n);ReadFile(h,&o[0],n,&g,0);o.resize(g);}CloseHandle(h);return true;}
static ULONGLONG sigOf(const wstring&p){WIN32_FILE_ATTRIBUTE_DATA a;if(!GetFileAttributesExW(p.c_str(),GetFileExInfoStandard,&a))return 0;return ((ULONGLONG)a.ftLastWriteTime.dwHighDateTime<<32|a.ftLastWriteTime.dwLowDateTime)+a.nFileSizeLow;}
static vector<wstring> logsOf(const wstring&git){vector<wstring> v={git+L"\\logs\\HEAD"};WIN32_FIND_DATAW d;HANDLE h=FindFirstFileW((git+L"\\worktrees\\*").c_str(),&d);if(h!=INVALID_HANDLE_VALUE){do if(d.cFileName[0]!='.')v.push_back(git+L"\\worktrees\\"+d.cFileName+L"\\logs\\HEAD");while(FindNextFileW(h,&d));FindClose(h);}return v;}
// since'ten yeni commit ve merge sayisi
static void readRepo(const Repo&r,long long since,int&nc,int&nm,long long&last){nc=nm=0;last=since;std::string s;for(auto&f:logsOf(r.path)){if(!readFrom(f,0,s))continue;size_t i=0;while(i<s.size()){size_t e=s.find('\n',i);if(e==std::string::npos)e=s.size();size_t t=s.find('\t',i);if(t<e){size_t z=s.rfind(' ',t),q=z==std::string::npos?z:s.rfind(' ',z-1);if(q!=std::string::npos&&q>=i){long long ts=_atoi64(s.c_str()+q+1);const char*m=s.c_str()+t+1;bool c=!strncmp(m,"commit",6)&&strncmp(m,"commit (amend)",14)!=0,g=!strncmp(m,"merge ",6)||!strncmp(m,"commit (merge)",14);if(ts>since){if(c&&!g)nc++;else if(g)nm++;if((c||g)&&ts>last)last=ts;}}}i=e+1;}}}
static void walk(const wstring&d,int depth,vector<Repo>&out){WIN32_FIND_DATAW f;HANDLE h=FindFirstFileExW((d+L"\\*").c_str(),FindExInfoBasic,&f,FindExSearchNameMatch,0,FIND_FIRST_EX_LARGE_FETCH);if(h==INVALID_HANDLE_VALUE)return;vector<wstring> sub;bool git=false;
  do{if(!(f.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)||f.dwFileAttributes&FILE_ATTRIBUTE_REPARSE_POINT)continue;wstring n=f.cFileName;if(n==L".git"){git=true;continue;}if(n[0]=='.'||n[0]=='$'||n==L"node_modules"||n==L"AppData"||n==L"Windows"||n==L"Library"||n==OS_(L"Windows",L"Pictures")||n==OS_(L"Windows",L"Music")||n==OS_(L"Windows",L"Movies")||n==OS_(L"Windows",L"Applications")||n==L"System Volume Information"||!n.compare(0,13,L"Program Files")||n==L"ProgramData")continue;sub.push_back(n);}while(FindNextFileW(h,&f));FindClose(h);
  if(git){Repo r;r.path=d+L"\\.git";size_t k=d.rfind(L'\\');r.name=d.substr(k+1);out.push_back(r);} if(depth>0)for(auto&n:sub)walk(d+L"\\"+n,depth-1,out);}
static vector<Repo> found;
static DWORD WINAPI scanT(void*){SetThreadPriority(GetCurrentThread(),THREAD_MODE_BACKGROUND_BEGIN);vector<Repo> v;DWORD m=OS_(GetLogicalDrives(),1);
#ifdef KOYTEST
  wchar_t q[MAX_PATH];if(GetEnvironmentVariableW(L"KOYTARA",q,MAX_PATH)){m=0;walk(q,4,v);}
#endif
#ifdef __APPLE__
  wchar_t hb[MAX_PATH];if(m&&GetEnvironmentVariableW(L"USERPROFILE",hb,MAX_PATH))walk(hb,6,v);
#else
  for(int i=2;i<26;i++)if(m>>i&1){wchar_t r[4]={wchar_t('A'+i),L':',L'\\',0};if(GetDriveTypeW(r)==DRIVE_FIXED)walk(wstring(r,2),i==2?6:5,v);}
#endif
  EnterCriticalSection(&cs);found.swap(v);LeaveCriticalSection(&cs);InterlockedExchange(&scanDone,1);PostMessageW(hMain,WM_APP+2,0,0);return 0;}
static void startScan(){if(InterlockedExchange(&scanning,1))return;CloseHandle(CreateThread(0,0,scanT,0,0,0));}

#ifdef __APPLE__
static wstring u16(const std::string&s){return w_u16(s);}
static std::string u8s(const wstring&s){return w_u8(s);}
#else
static wstring u16(const std::string&s){int n=MultiByteToWideChar(CP_UTF8,0,s.c_str(),(int)s.size(),0,0);wstring w(n,0);MultiByteToWideChar(CP_UTF8,0,s.c_str(),(int)s.size(),&w[0],n);return w;}
static std::string u8s(const wstring&s){int n=WideCharToMultiByte(CP_UTF8,0,s.c_str(),(int)s.size(),0,0,0,0);std::string w(n,0);WideCharToMultiByte(CP_UTF8,0,s.c_str(),(int)s.size(),&w[0],n,0,0);return w;}
#endif
// odak turlari: gun, bugunku tur ve dakika, ust uste gun, toplam dakika, sure secimi, can
static int fDay=0,fRounds=0,fMin=0,fStreak=0,fTotal=0,fSet[2]={25,5}; static bool fBell=true; static long long lastCommit=0;
// seni bekleyen isler (bayrak; 0 sessiz 1 bildirim 2 bildirim+can), unutulan isler, guncelleme, proje acma
static bool ntOn=true,markOn=true,updOn=true; static int ntHow=0,updDay=0; static wstring openBy,updSeen; static void chime(bool,bool force=false); static int kk(){return (int)(_time64(0)/86400);}
static wstring cleanP; static float cleanT=0; static void cleanStart(const wstring&); static bool marksUp(); static void flagsUp(); // sarmasigi temizlenen proje
static bool oldRepo(const Repo&r){return r.act>0&&_time64(0)-r.act>30*86400ll;}
// her monitorun koy boyutu, yuzde. Dordun katina bolunur kaldigi icin kirpma yerleri hep tam piksele oturur
static const int SZ[]={75,100,125,150,175,200,250,300}; static const int SZ_N=8;
struct MonZ{wstring id;int z;}; static vector<MonZ> monZ;
static long long instT=0; static bool oldCount=false; // sayimin basladigi an; 1.6 ve oncesinden gelen koylerde eski commit'ler de sayilmistir
#ifdef __APPLE__
static bool isNet(const wstring&){return false;}
#else
static bool isNet(const wstring&p){if(p.size()>1&&p[0]=='\\'&&p[1]=='\\')return true;wchar_t r[4]={p[0],':','\\',0};return GetDriveTypeW(r)==DRIVE_REMOTE;}
#endif
static wstring monId; // bos: ana ekran. Doluysa secilen monitorun kalici kimligi
static bool seeded=false; static int deskOnly_(); static int rgSaved=-1; /* kayitli bolge; -1: 1.x kaydi */ static void setDesk(int);
static bool qOpt=false,qOn=false,qErr=false; // odakta susturma: secenek, modu biz mi actik (kayitta durur, cokmeden sonra geri alinir), son deneme olmadi
static bool wiped=false; // kaldirildi: artik hicbir sey yazma
static void save(){if(shotN>=0||wiped)return;std::string o="koy 1\nbuilt "+std::to_string(G.built)+"\npts "+std::to_string(G.pts)+"\ntotal "+std::to_string(G.total)+"\nseeded "+std::to_string(seeded)+"\nday "+std::to_string(dayKey)+" "+std::to_string(dayAI)+"\npos "+std::to_string(pos)+"\nvname "+u8s(vName)+"\nhname "+u8s(hName)+"\npname "+u8s(pName)+"\nlook "+std::to_string(look.body)+" "+std::to_string(look.hair)+" "+std::to_string(look.hairC)+" "+std::to_string(look.shirt)+" "+std::to_string(look.pants)+" "+std::to_string(look.skin)+" "+std::to_string(look.pet)+"\nseason "+std::to_string(seasonOpt)+"\nsigns "+std::to_string(signsOn)+"\ndesk "+std::to_string(deskOnly_())+"\nfps "+std::to_string(FPS_[fpsOpt])+"\nbolge "+std::to_string(RG)+" "+std::to_string(G.dc[0])+" "+std::to_string(G.dc[1])+" "+std::to_string(G.dc[2])+" "+std::to_string(G.dc[3])+" "+std::to_string(G.dc[4])+"\nodak "+std::to_string(fDay)+" "+std::to_string(fRounds)+" "+std::to_string(fMin)+" "+std::to_string(fStreak)+" "+std::to_string(fTotal)+" "+std::to_string(fSet[0])+" "+std::to_string(fSet[1])+" "+std::to_string(fBell)+"\nsus "+std::to_string(qOpt)+" "+std::to_string(qOn)+"\nmon "+u8s(monId)+"\nhaber "+std::to_string(ntOn)+" "+std::to_string(ntHow)+"\nkur "+std::to_string(instT)+" "+std::to_string(oldCount)+"\nunut "+std::to_string(markOn)+"\nac "+u8s(openBy)+"\ngunc "+std::to_string(updOn)+" "+std::to_string(updDay)+" "+u8s(updSeen)+"\nlang "+std::to_string(langOpt)+"\nai "+std::to_string(aiOn)+"\ninsa "+std::to_string(hbOld)+"\n";for(auto&q:monZ)o+="boy "+std::to_string(q.z)+" "+u8s(q.id)+"\n";for(auto&r:repos)o+="repo "+std::to_string(r.commits)+" "+std::to_string(r.last)+" "+u8s(r.path)+"\nek "+std::to_string(r.hist)+" "+std::to_string(r.man)+" "+std::to_string(r.act)+"\narsa "+std::to_string(r.plot)+" "+std::to_string(r.emek)+" "+std::to_string(r.aiN)+" "+std::to_string(r.w)+"\n";
  o+=xSave();wstring p=DIR+L"\\koy.sav",t=p+L".tmp";HANDLE h=CreateFileW(t.c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);if(h==INVALID_HANDLE_VALUE)return;DWORD n;WriteFile(h,o.data(),(DWORD)o.size(),&n,0);CloseHandle(h);MoveFileExW(t.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING);}
static wstring nameOf(const wstring&git){wstring d=git.substr(0,git.size()-5);return d.substr(d.rfind(L'\\')+1);}
static bool oldLots=false; // 2.x kaydi: repolar henuz arsalarina yerlesmemis
static void load(){std::string s;if(!readFrom(DIR+L"\\koy.sav",0,s))return;oldLots=s.find("\ninsa ")==std::string::npos;size_t i=0;while(i<s.size()){size_t e=s.find('\n',i);if(e==std::string::npos)e=s.size();std::string l=s.substr(i,e-i);i=e+1;int a=0,b=0;if(!l.empty()&&l.back()=='\r')l.pop_back();
  if(xLoad(l));else if(!l.compare(0,6,"vname "))vName=u16(l.substr(6));else if(!l.compare(0,6,"hname "))hName=u16(l.substr(6));else if(!l.compare(0,6,"pname "))pName=u16(l.substr(6));
  else if(!l.compare(0,5,"look ")){int v[7]={0};if(sscanf(l.c_str()+5,"%d %d %d %d %d %d %d",v,v+1,v+2,v+3,v+4,v+5,v+6)==7){static const int M[7]={2,HAIR_N,12,12,12,6,5};for(int q=0;q<7;q++)if(v[q]<0||v[q]>=M[q])v[q]=0;look={v[0],v[1],v[2],v[3],v[4],v[5],v[6]};}}
  else if(sscanf(l.c_str(),"desk %d",&a)==1)setDesk(a);
  else if(!l.compare(0,4,"mon "))monId=u16(l.substr(4));
  else if(sscanf(l.c_str(),"haber %d %d",&a,&b)==2){ntOn=a!=0;ntHow=b<0||b>2?0:b;}
  else if(!l.compare(0,4,"kur ")){long long t=0;if(sscanf(l.c_str()+4,"%lld %d",&t,&a)==2){instT=t;oldCount=a!=0;}}
  else if(!l.compare(0,3,"ek ")){long long t=0;if(!repos.empty()&&sscanf(l.c_str()+3,"%d %d %lld",&a,&b,&t)==3){auto&r=repos.back();r.hist=a;r.man=b;r.act=t;}}
  else if(sscanf(l.c_str(),"insa %d",&a)==1)hbOld=(std::max)(0,(std::min)(VN,a));
  else if(!l.compare(0,5,"arsa ")){long long t=0;int n=0;if(!repos.empty()&&sscanf(l.c_str()+5,"%d %d %d %lld",&a,&b,&n,&t)==4){auto&r=repos.back();r.plot=a<0||a>=PLOT_N||a==P_TOWER?-1:a;for(auto&q:repos)if(&q!=&r&&q.plot==r.plot)r.plot=-1;r.emek=(std::max)(0,b);r.aiN=(std::max)(0,n);r.w=t;}}
  else if(!l.compare(0,6,"bolge ")){int v[6];if(sscanf(l.c_str()+6,"%d %d %d %d %d %d",v,v+1,v+2,v+3,v+4,v+5)==6){rgSaved=v[0]<0||v[0]>4?0:v[0];for(int q=0;q<5;q++)G.dc[q]=(std::max)(0,v[q+1]);}}
  else if(sscanf(l.c_str(),"unut %d",&a)==1)markOn=a!=0;
  else if(!l.compare(0,3,"ac "))openBy=u16(l.substr(3));
  else if(!l.compare(0,5,"gunc ")){int n=0;if(sscanf(l.c_str()+5,"%d %d %n",&a,&b,&n)>=2){updOn=a!=0;updDay=b;if(n>0&&(size_t)n+5<l.size())updSeen=u16(l.substr(n+5));}}
  else if(!l.compare(0,4,"boy ")){int n=0;if(sscanf(l.c_str()+4,"%d %n",&a,&n)==1&&n>0&&(size_t)n+4<l.size()){if(a>=2&&a<=4)a*=50; /* 2.0 ve oncesi: kucuk, orta, buyuk */for(int q:SZ)if(q==a)monZ.push_back({u16(l.substr(n+4)),a});}}
  else if(!l.compare(0,5,"odak ")){int v[8],m=sscanf(l.c_str()+5,"%d %d %d %d %d %d %d %d",v,v+1,v+2,v+3,v+4,v+5,v+6,v+7);if(m>=7){fDay=v[0];fRounds=(std::max)(0,v[1]);fMin=(std::max)(0,v[2]);fStreak=(std::max)(0,v[3]);fTotal=(std::max)(0,v[4]);if(m==8){fSet[0]=(std::max)(5,(std::min)(180,v[5]));fSet[1]=(std::max)(1,(std::min)(60,v[6]));}fBell=v[m-1]!=0;}}
  else if(sscanf(l.c_str(),"sus %d %d",&a,&b)==2){qOpt=a!=0;qOn=b!=0;}
  else if(sscanf(l.c_str(),"fps %d",&a)==1)fpsOpt=a<=15?0:a<=30?1:2;
  else if(sscanf(l.c_str(),"lang %d",&a)==1)langOpt=a<0||a>2?0:a;
  else if(sscanf(l.c_str(),"ai %d",&a)==1)aiOn=a!=0;
  else if(sscanf(l.c_str(),"signs %d",&a)==1)signsOn=a!=0;
  else if(sscanf(l.c_str(),"season %d",&a)==1)seasonOpt=a<0||a>4?0:a;
  else if(sscanf(l.c_str(),"built %d",&a)==1)G.built=(std::max)(1,(std::min)(STAGE_N,a));else if(sscanf(l.c_str(),"pts %d",&a)==1)G.pts=a;else if(sscanf(l.c_str(),"total %d",&a)==1)G.total=a;else if(sscanf(l.c_str(),"seeded %d",&a)==1)seeded=a!=0;else if(sscanf(l.c_str(),"day %d %d",&a,&b)==2){dayKey=a;dayAI=b;}else if(sscanf(l.c_str(),"pos %d",&a)==1)pos=a<0||a>2?0:a;else{long long t;int n=0;if(sscanf(l.c_str(),"repo %d %lld %n",&a,&t,&n)>=2&&n>0&&(size_t)n<l.size()){Repo r;r.commits=a;r.last=t;r.path=u16(l.substr(n));if(r.path.size()>5){r.name=nameOf(r.path);r.hist=a;r.act=a?t:0;r.net=isNet(r.path);r.up=!r.net;repos.push_back(r);}}}}}
// arsalarin cizim tarafindaki ozeti
static void fillLots(){long long n=_time64(0);for(auto&l:lots)l=Lot();for(size_t i=0;i<repos.size();i++){auto&r=repos[i];if(r.plot>=0)lots[r.plot]={(int)i,r.emek,n-r.w<7*86400ll,r.w};}}
// bos arsa: once hic ev olmayan ya da yalnizca kamp cadiri duran yer, sonra sahipsiz evler. Tasinan proje o evi oldugu gibi alir
static void settle(Repo&r){int f=-1;for(int pass=0;pass<2&&f<0;pass++)for(int p=0;p<PLOT_N&&f<0;p++){if(p==P_TOWER)continue;bool t=false;for(auto&q:repos)t|=q.plot==p;int o=oldSt(p);if(!t&&(pass||o<0||ST[o].spr==S_tentbig))f=p;}if(f<0)return;r.plot=f;int o=oldSt(f);if(o>=0)r.emek=(std::max)(r.emek,HC[lvSpr(ST[o].spr)-1]);}
// commit'i olanlar, elle eklenenler ve son 60 gunde calisilanlar; emegi cok olan one gecer. Emek alan ya da elle eklenen proje arsasina yerlesir
static void rankRepos(){rank_.clear();long long now=_time64(0);for(size_t i=0;i<repos.size();i++){auto&r=repos[i];if(r.man<0)r.plot=-1;if(r.man>=0&&(r.commits>0||r.man>0||r.emek>0||r.plot>=0||(r.act&&now-r.act<60*86400ll)))rank_.push_back((int)i);}
  auto sort=[]{std::stable_sort(rank_.begin(),rank_.end(),[](int a,int b){auto&p=repos[a],&q=repos[b];return p.emek!=q.emek?p.emek>q.emek:p.act>q.act;});};
  if(oldLots){oldLots=false;hbOld=(std::min)(G.built,VN);for(auto&r:repos){r.emek=r.commits*25;r.w=r.commits?r.act:0;}sort();size_t i=0;for(int p=0;p<PLOT_N&&i<rank_.size();p++){int o=oldSt(p);if(p==P_TOWER||o<0)continue;auto&r=repos[rank_[i++]];r.plot=p;r.emek=(std::max)(r.emek,HC[lvSpr(ST[o].spr)-1]);}}
  sort();for(int i:rank_)if(repos[i].plot<0&&(repos[i].emek>0||repos[i].man>0))settle(repos[i]);sort();fillLots();
  signT.assign(PLOT_N,Txt());for(auto&r:repos)if(r.plot>=0){wstring n=r.name;if(n.size()>13)n=n.substr(0,12)+L"\u2026";signT[r.plot]=mkText(n,true);}marksUp();}
static void tray(DWORD op,const wchar_t*t=0,const wchar_t*m=0); static void rebuild();
// acik bolgelerden en az suslemesi olana bir yenisi
static int addDeco(){int b=0;for(int r=1;r<5;r++)if(opened(r)&&G.dc[r]<G.dc[b])b=r;G.dc[b]++;return b;}
static wstring roadMsg(int r){return wstring(rgName(r))+T_(L" yolu açıldı!",L": the road is open!");}
static wstring lotName(const Repo&r){int l=lvOf(r.emek);return !l?wstring(T_(L"Arsa",L"Plot")):r.plot<0?L"":wstring(stName(stageOf(HS[r.plot][(std::min)(l,HL)-1])));}
static wstring lotNext(const Repo&r){int l=lvOf(r.emek);return l<HL&&r.plot>=0?wstring(stName(stageOf(HS[r.plot][l]))):wstring(T_(L"süsleme",L"decoration"));}
// bir reponun kendi emegi. Basamak atlarsa lotUp isaretlenir, cagiran koyu yeniden kurar
static bool lotUp=false; static void give(Repo&r,int p){if(p<=0||r.man<0)return;int a=lvOf(r.emek);r.emek+=p;r.w=_time64(0);if(r.plot<0){lotUp=true;return;}auto&l=lots[r.plot];if(!l.on)lotUp=true;l.e=r.emek;l.w=r.w;l.on=true;int b=lvOf(r.emek);if(b<=a)return;lotUp=true;
  wstring t=b<=HL?lotName(r)+T_(L" bitti!",L" is done!"):wstring(T_(L"Yeni süsleme!",L"A new decoration!"));dayNews(r.name+L": "+t);floatMsg(r.name+L": "+t,0xffe27a);tray(NIM_MODIFY,r.name.c_str(),t.c_str());}
static void award(int pts){lotUp=false;G.pts+=pts;G.total+=pts;bool up=false;int r0=regOf(G.built),dr=-1;while(G.built<STAGE_N&&G.pts>=stageCost(G.built)){G.pts-=stageCost(G.built);G.built++;norm();up=true;}if(G.built>=STAGE_N)while(G.pts>=DCOST){G.pts-=DCOST;dr=addDeco();}int r1=regOf(G.built);
  if(up){rebuild();if(r1!=r0&&G.built<STAGE_N){floatMsg(roadMsg(r1),0xffe27a);tray(NIM_MODIFY,roadMsg(r1).c_str(),T_(L"Yeni bölgeye geçmek için tıkla, sonra Köyüm sayfasından seç.",L"Click, then pick the new region on the My hamlet page."));}
    else{dayNews(stName(G.built-1));floatMsg(wstring(T_(L"Tamamlandı: ",L"Finished: "))+stName(G.built-1)+L"!",0xffe27a);wstring t=RG==regOf(G.built-1)&&!RG?wstring(T_(L"Köy büyüdü!",L"The village grew!")):wstring(rgName(regOf(G.built-1)))+T_(L" büyüdü!",L" grew!");tray(NIM_MODIFY,t.c_str(),stName(G.built-1));}}
  else if(dr>=0){rebuild();wstring t=wstring(rgName(dr))+T_(L": yeni süsleme",L": a new decoration");floatMsg(t,0xffe27a);tray(NIM_MODIFY,t.c_str(),(T_(L"Toplam süsleme: ",L"Decorations so far: ")+std::to_wstring(decoN())).c_str());}else if(hV)rebuild();else{fillLots();buildWorld();buildLight(hourNow);}full=true;save();tray(NIM_MODIFY);}
static void codeAdd(const Repo&,long long);
static void pollRepos(bool force=false){int nc=0,nm=0;wstring who,cl;for(auto&r:repos){if(!r.up)continue;ULONGLONG s=0;for(auto&f:logsOf(r.path))s=s*31+sigOf(f);if(s==r.sig&&!force)continue;r.sig=s;int c,m;long long l;readRepo(r,r.last,c,m,l);if(c&&r.man>=0&&!r.net)codeAdd(r,r.last);if(c&&markOn&&oldRepo(r))cl=r.path;r.last=l;if(r.man<0){r.hist+=c;continue;}if(c||m){r.commits+=c;r.hist+=c;r.act=(std::max)(r.act,l);give(r,(std::min)(c,12)*25+(std::max)(0,c-12)*5+(std::min)(m,5)*15);nc+=c;nm+=m;who=r.name;}}
  if(!cl.empty()&&hV){cleanP=cl;cleanT=14;}if(nc||nm){dayCount(nc);int p=0;for(int i=0;i<nc;i++)p+=i<12?25:5;p+=(std::min)(nm,5)*15;rankRepos();if(nc){lastCommit=_time64(0);if(fState!=1)cheerT=2.6f;wchar_t b[200];swprintf(b,200,nc>1?L"%d commit · %.60ls  +%d":L"commit · %.0d%.60ls  +%d",nc>1?nc:0,who.c_str(),p);floatMsg(b,0xbff08a);}else floatMsg(L"merge · "+who,0xbff08a);award(p);}if(!cl.empty())cleanStart(cl);}
static void onScan(){EnterCriticalSection(&cs);vector<Repo> v;v.swap(found);LeaveCriticalSection(&cs);long long now=_time64(0);if(!instT){instT=now;oldCount=seeded;}
  for(auto&n:v){bool have=false;for(auto&r:repos)if(!_wcsicmp(r.path.c_str(),n.path.c_str()))have=true;if(have)continue;int c,m;long long l;readRepo(n,0,c,m,l);
    // ayni gecmisin kopyasi (tasinmis/kopyalanmis depo) iki kez sayilmasin
    bool dup=false;if(c)for(auto&r:repos)if(r.name==n.name&&r.hist==c&&!dup){dup=true;if(!r.net&&GetFileAttributesW(r.path.c_str())==INVALID_FILE_ATTRIBUTES){r.path=n.path;r.sig=r.gt=0;have=true;}}
    if(have)continue; // tasinmis depo: kaydi yeni yerinde surer
    // yalnizca kurulumdan sonraki commit'ler sayilir: kurulumdan beri olanlari hemen ardindan pollRepos ekler
    n.hist=c;n.act=dup?0:l;n.last=dup?now:seeded?instT:now;if(!dup&&n.last<now){int c2,m2;long long l2;readRepo(n,n.last,c2,m2,l2);n.hist-=c2;}repos.push_back(n);}
  if(!seeded){seeded=true;G.built=1;G.pts=0;}rankRepos();pollRepos(true);if(hV)rebuild();save();InterlockedExchange(&scanning,0);full=true;}
#include "agents.h"
#include "live.h"
// yanitlari emege cevir: 4 yanit = 1 emek, tum araclar birlikte gunde en cok 200
static void payAI(){if(!aiNew)return;if(today()!=dayKey){dayKey=today();dayAI=0;}static int acc=0,pend=0;acc+=aiNew;aiNew=0;int p=acc/4;acc%=4;p=(std::min)(p,200-dayAI);if(p<=0)return;dayAI+=p;pend+=p;for(auto&r:repos)if(r.aiN>=4){int q=r.aiN/4;r.aiN%=4;give(r,q);}if(lotUp){rankRepos();award(0);}if(pend<5)return;int q=pend;pend=0;
  if(G.pts+q>=nextCost())award(q);else{G.pts+=q;G.total+=q;if(!covered&&floats.size()<2)floatMsg(wstring(aiName)+L"  +"+std::to_wstring(q),0x9fd8ff);}}

// --- pencere: gorev cubugunun hemen ustunde, saydam, tiklama geciren serit ---
static HBITMAP hB; static HDC hM; static u32*dib; static int dW,dH; static float fade=1,fadeTo=1; static POINT wp;
static int z2=100; static int SX(int v){return v*z2/100;} // koy boyutu, yuzde
// Ctrl basiliyken bir evin ustundeysen tiklama koye gelir, diger her an arkadaki pencereye gecer
static bool grab=false; static int grabH=-1; static wstring stageLine();
#ifdef __APPLE__
#include "mac/koy_mac.h"
#else
static void setGrab(int h){bool g=h!=-1;grabH=h;if(g==grab||!hV)return;grab=g;LONG e=GetWindowLongW(hV,GWL_EXSTYLE);SetWindowLongW(hV,GWL_EXSTYLE,g?e&~WS_EX_TRANSPARENT:e|WS_EX_TRANSPARENT);}
static LRESULT CALLBACK vProc(HWND h,UINT m,WPARAM w,LPARAM l){if(m==WM_NCHITTEST)return grab?HTCLIENT:HTTRANSPARENT;if(m==WM_MOUSEACTIVATE)return MA_NOACTIVATE;if(m==WM_SETCURSOR&&grab){SetCursor(LoadCursorW(0,IDC_HAND));return TRUE;}
  if(m==WM_LBUTTONDOWN){if(grab){int q=grabH;setGrab(-1);viewClick(q);}return 0;}if(m==WM_DPICHANGED)return 0;if(m==WM_DESTROY&&h==hV)hV=0;return DefWindowProcW(h,m,w,l);}
// monitorler soldan saga siralanir; secilen monitor takili degilse koy ana ekranda bekler, takilinca geri doner
struct Mon{RECT all,work;bool prim;wstring id;}; static vector<Mon> mons; static int monNow=0; static bool monLost=false; static int vX=0,vW=330;
static BOOL CALLBACK monP(HMONITOR m,HDC,LPRECT,LPARAM){MONITORINFOEXW i;i.cbSize=sizeof i;if(!GetMonitorInfoW(m,&i))return TRUE;DISPLAY_DEVICEW d={sizeof d};bool ok=EnumDisplayDevicesW(i.szDevice,0,&d,1)&&d.DeviceID[0];mons.push_back({i.rcMonitor,i.rcWork,(i.dwFlags&MONITORINFOF_PRIMARY)!=0,ok?d.DeviceID:i.szDevice});return TRUE;}
static void place(); static void findMon(){mons.clear();EnumDisplayMonitors(0,0,monP,0);if(mons.empty()){RECT r;SystemParametersInfoW(SPI_GETWORKAREA,0,&r,0);mons.push_back({r,r,true,L""});}
#endif
  std::stable_sort(mons.begin(),mons.end(),[](const Mon&a,const Mon&b){return a.all.left!=b.all.left?a.all.left<b.all.left:a.all.top<b.all.top;});
  monNow=0;monLost=!monId.empty();for(size_t i=0;i<mons.size();i++)if(mons[i].prim)monNow=(int)i;if(monLost)for(size_t i=0;i<mons.size();i++)if(mons[i].id==monId){monNow=(int)i;monLost=false;break;}}
static int sizeOf(const Mon&m){for(auto&q:monZ)if(q.id==m.id)return q.z;return m.all.bottom-m.all.top>=2000?150:100;} // 4K ekranda orta boy ile baslar
static void setSize(int z){if(mons.empty())findMon();const wstring&id=mons[monNow].id;for(auto&q:monZ)if(q.id==id){q.z=z;place();return;}monZ.push_back({id,z});place();}
// gorev cubugunun gercek ust/alt kenarini bul (Windhawk/ozel gorev cubuklari dahil); gizliyse calisma alanina don
#ifndef __APPLE__
static int barY(const Mon&m,bool top){
  struct Ctx{RECT all;bool top;int y;bool found;} ctx={m.all,top,top?m.work.top:m.work.bottom,false};
  auto cb=[](HWND h,LPARAM l)->BOOL{
    auto*c=(Ctx*)l;wchar_t cn[40]=L"";GetClassNameW(h,cn,40);
    if(wcscmp(cn,L"Shell_TrayWnd")&&wcscmp(cn,L"Shell_SecondaryTrayWnd"))return TRUE;
    if(!IsWindowVisible(h))return TRUE;
    int cl=0;if(SUCCEEDED(DwmGetWindowAttribute(h,DWMWA_CLOAKED,&cl,sizeof cl))&&cl)return TRUE;
    RECT r;if(FAILED(DwmGetWindowAttribute(h,DWMWA_EXTENDED_FRAME_BOUNDS,&r,sizeof r))||r.right<=r.left||r.bottom<=r.top)GetWindowRect(h,&r);
    int mw=c->all.right-c->all.left,mh=c->all.bottom-c->all.top,rw=r.right-r.left,rh=r.bottom-r.top;
    POINT mid={(r.left+r.right)/2,(r.top+r.bottom)/2};if(!PtInRect(&c->all,mid))return TRUE;
    if(rw<mw/6||rh<6||rh>mh/3)return TRUE;
    if(!c->top&&r.bottom>=c->all.bottom-40&&r.top>(c->all.top+c->all.bottom)/2&&r.top<c->all.bottom-4){c->y=c->found?(std::min)(c->y,(int)r.top):(int)r.top;c->found=true;}
    else if(c->top&&r.top<=c->all.top+40&&r.bottom<(c->all.top+c->all.bottom)/2&&r.bottom>c->all.top+4){c->y=c->found?(std::max)(c->y,(int)r.bottom):(int)r.bottom;c->found=true;}
    return TRUE;};
  EnumWindows(cb,(LPARAM)&ctx);return ctx.found?ctx.y:(top?m.work.top:m.work.bottom);}
#else
static int barY(const Mon&m,bool top){return top?m.work.top:m.work.bottom;}
#endif
static int lastBarY=-99999;
static void place(){ if(!hV)return;findMon();z2=sizeOf(mons[monNow]);RECT r=mons[monNow].work;
#ifdef KOYTEST
  if(const char*q=getenv("KOYDAR"))r.right=r.left+atoi(q);
#endif
  int rw=r.right-r.left;
  // koy ekrandan genisse yan monitore tasmasin: sigan kismi gosterilir, odakta ates ortalanir
  vW=(std::min)(W,rw*100/z2&~3);vX=vW==W?0:(std::max)(0,(std::min)(W-vW,fState?hearthX-vW/2:pos==0?0:pos==2?W-vW:(W-vW)/2))&~3;edL=vX;edW=vW;
  int pw=SX(vW),bw=pw,bh=SX(HH);wp.x=pw>rw-16?r.left+(rw-pw)/2:pos==0?r.left+8:pos==2?r.right-pw-8:(r.left+r.right-pw)/2;
  int by=barY(mons[monNow],edgeOpt!=0);lastBarY=by;
  int y=(edgeOpt?by:by-bh)-vOff;
  wp.y=(std::max)((int)mons[monNow].all.top-bh+24,(std::min)((int)mons[monNow].all.bottom-24,y));
#ifndef __APPLE__
  if(!hM)hM=CreateCompatibleDC(0);if(dW!=bw||dH!=bh){if(hB){DeleteDC(hM);DeleteObject(hB);hM=CreateCompatibleDC(0);}BITMAPINFO b={};b.bmiHeader={sizeof(BITMAPINFOHEADER),bw,-bh,1,32};hB=CreateDIBSection(hM,&b,0,(void**)&dib,0,0);SelectObject(hM,hB);dW=bw;dH=bh;}
#else
  (void)bw;
#endif
  full=true;}
// bolge cizimleri ana atlasin altina acilir; koye donulunce bellek geri verilir
#ifdef __APPLE__
#include "mac/koy_mac2.h"
#else
static bool unpack(int id,u32*to,int h){HRSRC r=FindResourceW(0,MAKEINTRESOURCEW(id),RT_RCDATA);DECOMPRESSOR_HANDLE d;SIZE_T n=ATLAS_W*(SIZE_T)h*4;if(!r||!CreateDecompressor(COMPRESS_ALGORITHM_LZMS,0,&d))return false;bool ok=Decompress(d,LockResource(LoadResource(0,r)),SizeofResource(0,r),to,n,&n)!=0;CloseDecompressor(d);return ok;}
#endif
static int regIn=0; static void loadReg(int r){if(r==regIn)return;u32*b=ATL+ATLAS_W*ATLAS_H;if(regIn)VirtualFree(b,ATLAS_W*(SIZE_T)REG_H[regIn]*4,MEM_DECOMMIT);regIn=0;if(r&&VirtualAlloc(b,ATLAS_W*(SIZE_T)REG_H[r]*4,MEM_COMMIT,PAGE_READWRITE)&&unpack(10+r,b,REG_H[r]))regIn=r;}
static void setRegion(int r){if(r<0||r>4||!opened(r))r=0;loadReg(r);RG=regIn;applySelf();if(!hV)return;npc.clear();parts.clear();floats.clear();gone.clear();prints.clear();pud.clear();fade=0;rebuild();save();}
// 1.x'te koyu bitirip emek biriktirenler: en cok uc asama hemen acilir, kalani suslemeye gider
static bool rgNews=false; static void migrate(){if(oldLots)hbOld=(std::min)(G.built,VN);norm();if(rgSaved>=0)return;rgSaved=0;if(G.built<VN)return;rgNews=true;for(int i=0;i<3&&G.pts>=stageCost(G.built);i++){G.pts-=stageCost(G.built);G.built++;}while(G.pts>=DCOST){G.pts-=DCOST;addDeco();}}
static void rebuild(){fillLots();marksUp();buildWorld();buildLight(hourNow);syncNpc();flagsUp();place();}
#ifdef __APPLE__
#include "mac/koy_mac3.h"
#else
// 100: kopya. Digerlerinde her hedef piksel, ustune dusen en cok iki kaynak pikselin alan payiyla karisimidir; tam katlarda piksel oldugu gibi cogalir
static u32 mixW(u32 a,u32 b,u32 w){u32 v=256-w;return (((a&0xff00ff)*w+(b&0xff00ff)*v)>>8&0xff00ff)|(((a>>8&0xff00ff)*w+(b>>8&0xff00ff)*v)&0xff00ff00);}
static void cut(int d,int n,int&s,int&t,int&w){int a=d*100;s=a/z2;w=(std::min)((s+1)*z2-a,100)*256/100;if(s>=n)s=n-1;t=(std::min)(s+1,n-1);}
static void blow(const Rc&q){int l=(std::max)(q.l-vX,0),r=(std::min)(q.r-vX,vW),t=(std::max)(q.t,0),b=(std::min)(q.b,HH);if(l>=r||t>=b)return;
  if(z2==100){for(int y=t;y<b;y++)memcpy(dib+y*dW+l,&fb[y*W+vX+l],(r-l)*4);return;}
  static vector<int> cs;static vector<short> cw;static int cz=0;static vector<u32> tr[2];if(cz!=z2||(int)cs.size()!=dW){cz=z2;cs.resize(dW);cw.resize(dW);int a,w;for(int d=0;d<dW;d++){cut(d,vW,cs[d],a,w);cw[d]=(short)(a==cs[d]?256:w);}tr[0].resize(dW);tr[1].resize(dW);}
  int x0=SX(l),x1=(std::min)(dW,(r*z2+99)/100),y0=SX(t),y1=(std::min)(dH,(b*z2+99)/100),have[2]={-1,-1},ls=-1;
  auto row=[&](int s){int k=s&1;if(have[k]!=s){have[k]=s;const u32*f=&fb[s*W+vX];u32*o=tr[k].data();if(z2%100==0)for(int x=x0;x<x1;x++)o[x]=f[cs[x]];else for(int x=x0;x<x1;x++){int c=cs[x],w=cw[x];o[x]=w==256?f[c]:mixW(f[c],f[c+1],w);}}return tr[k].data();};
  for(int y=y0;y<y1;y++){int s,e,w;cut(y,HH,s,e,w);u32*d=dib+y*dW;if(w==256||e==s){if(ls==s)memcpy(d+x0,d-dW+x0,(x1-x0)*4);else memcpy(d+x0,row(s)+x0,(x1-x0)*4);ls=s;continue;}ls=-1;const u32*a=row(s),*c=row(e);
    int x=x0;__m128i z=_mm_setzero_si128(),p=_mm_set1_epi16((short)w),q_=_mm_set1_epi16((short)(256-w));for(;x+4<=x1;x+=4){__m128i A=_mm_loadu_si128((const __m128i*)(a+x)),C=_mm_loadu_si128((const __m128i*)(c+x));
      __m128i lo=_mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(_mm_unpacklo_epi8(A,z),p),_mm_mullo_epi16(_mm_unpacklo_epi8(C,z),q_)),8),hi=_mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(_mm_unpackhi_epi8(A,z),p),_mm_mullo_epi16(_mm_unpackhi_epi8(C,z),q_)),8);_mm_storeu_si128((__m128i*)(d+x),_mm_packus_epi16(lo,hi));}
    for(;x<x1;x++)d[x]=mixW(a[x],c[x],w);}}
static void present(){ static int la=-1;static POINT lp={-1,-1};static int lv=0;int al=(int)(fade*255);if(dirty.empty()&&al==la&&lp.x==wp.x&&lp.y==wp.y&&lv==vX)return;Rc u={W,HH,0,0};for(auto&r:dirty){blow(r);u.l=(std::min)(u.l,r.l);u.t=(std::min)(u.t,r.t);u.r=(std::max)(u.r,r.r);u.b=(std::max)(u.b,r.b);}
  u.l=(std::max)(0,u.l-vX);u.r=(std::min)(vW,u.r-vX);if(u.l>=u.r||u.t>=u.b)u={0,0,1,1};GdiFlush();SIZE s={SX(vW),SX(HH)};POINT z={0,0};BLENDFUNCTION f={AC_SRC_OVER,0,(BYTE)al,AC_SRC_ALPHA};static SIZE ls={0,0};RECT d={SX(u.l),SX(u.t),SX(u.r+1),SX(u.b+1)};d.right=(std::min)(d.right,s.cx);d.bottom=(std::min)(d.bottom,s.cy);UPDATELAYEREDWINDOWINFO i={sizeof i};i.pptDst=&wp;i.psize=&s;i.hdcSrc=hM;i.pptSrc=&z;i.pblend=&f;i.dwFlags=ULW_ALPHA;if(ls.cx==s.cx&&ls.cy==s.cy&&lv==vX&&lp.x==wp.x&&lp.y==wp.y)i.prcDirty=&d;UpdateLayeredWindowIndirect(hV,&i);la=al;lp=wp;ls=s;lv=vX;}
static void openView(){ if(hV){HWND h=hV;hV=0;DestroyWindow(h);}grab=false;grabH=-1;hV=CreateWindowExW(WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_TOPMOST|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,L"KoyView",L"Desk Hamlet",WS_POPUP,0,0,W,HH,0,0,hI,0);if(!hV)return;rebuild();frame();present();if(!paused&&!away)ShowWindow(hV,SW_SHOWNOACTIVATE);}
// koyun hemen ustundeki ekran seridinin ortalama rengi (yalnizca bellekte, 3 sayi)
static void senseEnv(){static HDC m=0;static u32*px;if(!m){m=CreateCompatibleDC(0);BITMAPINFO b={};b.bmiHeader={sizeof(BITMAPINFOHEADER),16,-2,1,32};HBITMAP h=CreateDIBSection(m,&b,0,(void**)&px,0,0);SelectObject(m,h);SetStretchBltMode(m,HALFTONE);}
  HDC s=GetDC(0);bool ok=StretchBlt(m,0,0,16,2,s,wp.x,wp.y-34,SX(vW),30,SRCCOPY);ReleaseDC(0,s);if(!ok)return;GdiFlush();float a[3]={0,0,0};for(int i=0;i<32;i++){a[0]+=(px[i]>>16)&255;a[1]+=(px[i]>>8)&255;a[2]+=px[i]&255;}float d=0;for(int c=0;c<3;c++){a[c]/=32*255.f;d+=fabsf(a[c]-env[c]);}if(d<.05f)return;for(int c=0;c<3;c++)env[c]+=(a[c]-env[c])*.5f;buildLight(hourNow);full=true;}
// tam ekran oyun/film varken gizlen
static BOOL CALLBACK topP(HWND h,LPARAM l){wchar_t c[64]=L"";GetClassNameW(h,c,64);if(!IsWindowVisible(h)||IsIconic(h))return TRUE;if(!wcscmp(c,L"Progman")||(!wcscmp(c,L"WorkerW")&&FindWindowExW(h,0,L"SHELLDLL_DefView",0)))return FALSE;
  if(!wcscmp(c,L"WorkerW")||!wcsncmp(c,L"Koy",3)||!wcscmp(c,L"Shell_TrayWnd")||!wcscmp(c,L"Shell_SecondaryTrayWnd"))return TRUE;LONG ex=GetWindowLongW(h,GWL_EXSTYLE);if(ex&(WS_EX_TOOLWINDOW|WS_EX_TRANSPARENT|WS_EX_NOACTIVATE))return TRUE;
  int cl=0;if(SUCCEEDED(DwmGetWindowAttribute(h,DWMWA_CLOAKED,&cl,sizeof cl))&&cl)return TRUE;RECT r;GetWindowRect(h,&r);POINT m={(r.left+r.right)/2,(r.top+r.bottom)/2};if(!PtInRect(&mons[monNow].all,m))return TRUE;*(HWND*)l=h;return FALSE;}
static bool isCovered(){if(mons.empty())findMon();HWND f=GetForegroundWindow();RECT q=mons[monNow].all;
  // odaktaki pencere baska ekrandaysa koyun ekraninda en ustte duran pencereye bakilir
  if(mons.size()>1){RECT a;POINT m={};if(f){GetWindowRect(f,&a);m={(a.left+a.right)/2,(a.top+a.bottom)/2};}if(!f||!PtInRect(&q,m)){f=0;EnumWindows(topP,(LPARAM)&f);}}
  if(!f)return false;if(!mons[monNow].prim&&IsZoomed(f)&&(GetWindowLongW(f,GWL_STYLE)&WS_CAPTION)==WS_CAPTION)return false;wchar_t c[32]=L"";GetClassNameW(f,c,32);if(!wcscmp(c,L"Progman")||!wcscmp(c,L"WorkerW"))return false;RECT r;GetWindowRect(f,&r);return r.left<=q.left&&r.top<=q.top&&r.right>=q.right&&r.bottom>=q.bottom;}
// "yalnizca masaustunde": koyun yerinde bir pencere varsa koy cekilir. Pencereler ustten alta gezilir; masaustune ulasinca altindakiler zaten gorunmuyordur (Win+D)
static BOOL CALLBACK overP(HWND h,LPARAM l){wchar_t c[64]=L"";GetClassNameW(h,c,64);
#ifdef KOYTEST
  {wchar_t t[16]=L"";GetWindowTextW(h,t,16);if(wcscmp(t,L"KOYDENE"))return TRUE;}
#endif
 if(!IsWindowVisible(h)||IsIconic(h))return TRUE;if(!wcscmp(c,L"Progman")||(!wcscmp(c,L"WorkerW")&&FindWindowExW(h,0,L"SHELLDLL_DefView",0)))return FALSE;
  if(!wcscmp(c,L"WorkerW")||!wcscmp(c,L"KoyView")||!wcscmp(c,L"KoyMain")||!wcscmp(c,L"KoyApp")||!wcscmp(c,L"Shell_TrayWnd")||!wcscmp(c,L"Shell_SecondaryTrayWnd"))return TRUE;LONG ex=GetWindowLongW(h,GWL_EXSTYLE);if(ex&(WS_EX_TOOLWINDOW|WS_EX_TRANSPARENT|WS_EX_NOACTIVATE))return TRUE;
  int cl=0;if(SUCCEEDED(DwmGetWindowAttribute(h,DWMWA_CLOAKED,&cl,sizeof cl))&&cl)return TRUE;RECT r;if(FAILED(DwmGetWindowAttribute(h,DWMWA_EXTENDED_FRAME_BOUNDS,&r,sizeof r)))GetWindowRect(h,&r);
  RECT v={wp.x+12,wp.y+SX(HH-150),wp.x+SX(vW)-12,wp.y+SX(HH)-4},o;if(IntersectRect(&o,&r,&v)&&(o.right-o.left)*(o.bottom-o.top)*25LL>(LONGLONG)(v.right-v.left)*(v.bottom-v.top)){*(bool*)l=true;return FALSE;}return TRUE;}
static int deskOnly_(){return deskOnly;} static void setDesk(int a){deskOnly=a!=0;}
static bool windowOver(){bool b=false;EnumWindows(overP,(LPARAM)&b);return b;}
// uclu tik veya Ctrl+Alt+H ile secilen pencereyi gecici olarak koyun ustune al / geri indir
static bool canFront(HWND r){if(!r||!IsWindow(r)||!IsWindowVisible(r))return false;wchar_t c[64]=L"";GetClassNameW(r,c,64);
  if(!wcsncmp(c,L"Koy",3)||!wcscmp(c,L"Progman")||!wcscmp(c,L"WorkerW")||!wcscmp(c,L"Shell_TrayWnd")||!wcscmp(c,L"Shell_SecondaryTrayWnd")||!wcscmp(c,L"NotifyIconOverflowWindow"))return false;
  LONG ex=GetWindowLongW(r,GWL_EXSTYLE);if(ex&(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE))return false;return true;}
static bool winAbove(HWND a,HWND b){if(!a||!b||a==b)return false;for(HWND h=GetWindow(a,GW_HWNDNEXT);h;h=GetWindow(h,GW_HWNDNEXT))if(h==b)return true;return false;}
static void syncFront(){if(!hV||paused||covered||away)return;
  if(frontWin){if(!IsWindow(frontWin)||deskOnly)frontWin=0;
    else if(IsWindowVisible(frontWin)&&!IsIconic(frontWin)){
      bool ft=(GetWindowLongW(frontWin,GWL_EXSTYLE)&WS_EX_TOPMOST)!=0,ht=(GetWindowLongW(hV,GWL_EXSTYLE)&WS_EX_TOPMOST)!=0;
      if(ft!=ht)SetWindowPos(hV,ft?HWND_TOPMOST:HWND_NOTOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
      SetWindowPos(hV,frontWin,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);return;}}
  SetWindowPos(hV,HWND_TOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);}
static void clearFront(){if(!frontWin)return;frontWin=0;syncFront();}
static void toggleFront(HWND w){if(!hV||paused||covered||deskOnly)return;HWND r=w?GetAncestor(w,GA_ROOT):0;
  if(!canFront(r)){if(frontWin){frontWin=0;syncFront();floatMsg(T_(L"Köy üstte",L"Hamlet on top"),0xffe27a);}return;}
  if(frontWin&&(r==frontWin||winAbove(r,hV))){frontWin=0;syncFront();floatMsg(T_(L"Köy üstte",L"Hamlet on top"),0xffe27a);}
  else{frontWin=r;syncFront();floatMsg(T_(L"Pencere önde",L"Window on top"),0x9fd8ff);}}
static void onLeftClick(POINT p){static ULONGLONG cool=0;static POINT lp={};static HWND lw=0;static int cnt=0;
  if(!tripleOn||deskOnly||paused||covered||!hV||grab){cnt=0;clickT=0;return;}
  ULONGLONG now=GetTickCount64();if(now-cool<450){cnt=0;clickT=0;return;}
  HWND hit=WindowFromPoint(p),r=hit?GetAncestor(hit,GA_ROOT):0;
  if(!canFront(r)){cnt=0;clickT=0;return;}
  ULONGLONG lim=(std::max)((ULONGLONG)350,(std::min)((ULONGLONG)700,(ULONGLONG)GetDoubleClickTime()));
  if(cnt>0&&r==lw&&now-clickT<=lim&&abs(p.x-lp.x)<=24&&abs(p.y-lp.y)<=24)cnt++;else cnt=1;
  lw=r;lp=p;clickT=now;if(cnt>=3){cnt=0;clickT=0;cool=now;toggleFront(r);}}
// test: fare.txt "x y ctrl" gercek fare yerine gecer
static bool ctrlOn(POINT&p){GetCursorPos(&p);bool c=GetAsyncKeyState(VK_CONTROL)<0;
#ifdef KOYTEST
  if(FILE*f=fopen("fare.txt","r")){int a,b,d;if(fscanf(f,"%d %d %d",&a,&b,&d)==3){p.x=a;p.y=b;c=d!=0;}fclose(f);}
#endif
  return c;}
#endif
static wstring lotTip(const Repo&r){int l=lvOf(r.emek);wstring t=r.name+L"\n"+lotName(r);if(l>HL)t+=T_(L" · süsleme ",L" · decorations ")+std::to_wstring(l-HL);
  t+=T_(L"\nSıradaki: ",L"\nNext: ")+lotNext(r)+(TR?L" %"+std::to_wstring((int)(lvP(r.emek)*100)):L" "+std::to_wstring((int)(lvP(r.emek)*100))+L"%");return t+L"\n"+std::to_wstring(r.commits)+L" commit · "+std::to_wstring(r.emek)+T_(L" emek",L" effort");}
static bool houseOn(int x,int y){for(auto&h:houses)if(h.repo>=0&&abs(x-h.x)<SPR[h.spr].w/2-6&&y>HH-13-SPR[h.spr].h-8)return true;return false;}
// 0: ortak insaat, p+1: evi henuz olmayan arsa, -1: yok
static int siteAt(int x,int y){for(auto&s:sites)if(x>=s.r.l&&x<s.r.r&&y>=s.r.t&&y<s.r.b&&(s.plot<0||!lvOf(lots[s.plot].e)))return s.plot+1;return -1;}
// fare koyun ustunden gecerken koy saydamlasir; bir evin ustunde durursan bilgisi cikar
static void hover(float dt){static POINT lp={-1,-1};static float still=0;static int lk=-9;POINT p;bool ct=ctrlOn(p);if(p.x!=lp.x||p.y!=lp.y)still=0;else still+=dt;lp=p;int x=p.x<wp.x?-1:(p.x-wp.x)*100/z2+vX,y=p.y<wp.y?-1:(p.y-wp.y)*100/z2;bool in=x>=vX&&x<vX+vW&&y>=0&&y<HH;ct=ct&&in;bool hit=in&&(fb[y*W+x]>>24)>60;if(!in||y<HH-200)hit=false;
  if(in&&!ct&&y>HH-70&&still==0&&!petDrag&&placing<0){petFollowX=(float)x;petFollowT=2.5f;if(Npc*q=petNpc())if(q->act==A_WALK&&q->spd>50)q->tx=(std::max)(14.f,(std::min)(W-14.f,(float)x+(q->x<x?-8.f:8.f)));}
  int key=-1,gh=-1;static wstring lt;wstring t; if(hit&&(still>.6f||tipOn||ct)){
    if(!ct)for(auto&n:npc)if(n.own>=3&&n.act!=A_HOME&&abs(x-(int)n.x)<12&&y<=n.y+1&&y>n.y-44){if(Ag*a=agOf(n.aid)){key=40000+(int)(n.aid%997)*4+a->st;t=agText(*a);break;}}
    if(key<0&&!ct)for(auto&n:npc)if(n.own&&n.own<3&&n.act!=A_HOME&&abs(x-(int)n.x)<(n.own==1?13:12)&&y<=n.y+1&&y>n.y-(n.own==1?38:20)){key=20000+n.own;t=n.own==1?hName:pName;}
    if(key>=0);else if(siteAt(x,y)>=0&&!(ct&&houseOn(x,y))){int q=siteAt(x,y);if(q>0){auto&r=repos[lots[q-1].repo];key=30000+r.emek;t=lotTip(r);}else{key=100+G.pts;t=wstring(T_(L"İnşaat: ",L"Building: "))+stName(G.built)+L"\n%"+std::to_wstring((int)(progress()*100))+L"  ("+std::to_wstring(G.pts)+L"/"+std::to_wstring(stageCost(G.built))+T_(L" emek)",L" effort)");}}
    else for(auto&o:objs)if(o.spr==S_board&&abs(x-o.x)<17&&y<o.y&&y>o.y-(waitAt(-1)?58:32)){key=10000+G.total;if(auto*q=waitAt(-1)){gh=-2;t=q->name+L"\n"+waitText(*q)+T_(OS_(L"\nCtrl+tık: git",L"\n⌘+tık: git"),OS_(L"\nCtrl+click: go there",L"\nCmd+click: go there"));break;}t=wstring(T_(L"KÖY PANOSU\n",L"VILLAGE BOARD\n"))+stageLine()+T_(L"\nToplam emek: ",L"\nTotal effort: ")+std::to_wstring(G.total)+(G.built<STAGE_N?wstring(T_(L"\nSıradaki: ",L"\nNext: "))+stName(G.built)+L" %"+std::to_wstring((int)(progress()*100)):L"")+T_(L"\nBugün yapay zekâ: ",L"\nAI today: ")+std::to_wstring(dayAI)+L"/200";if(int n=noteOpen_())t+=T_(L"\nBekleyen not: ",L"\nOpen notes: ")+std::to_wstring(n);}
    if(key<0)for(size_t i=houses.size();i-->0;){auto&h=houses[i];const Spr&s=SPR[h.spr];if(abs(x-h.x)<s.w/2-6&&y>HH-13-s.h+(waitAt((int)i)?-18:8)){key=(int)i;auto*q=waitAt(key);if(q||(openBy!=L"off"&&h.repo>=0))gh=key;t=stName(h.stage);if(h.repo>=0){auto&r=repos[h.repo];t=lotTip(r);wstring g=markOn?gitText(r):L"";if(!g.empty())t+=L"\n"+g;if(markOn&&vined(r))t+=T_(L"\nBir süredir uğramadın",L"\nYou have not been here for a while");}if(q)t+=L"\n"+waitText(*q);if(gh>=0)t+=q?wstring(T_(OS_(L"\nCtrl+tık: git",L"\n⌘+tık: git"),OS_(L"\nCtrl+click: go there",L"\nCmd+click: go there"))):T_(OS_(L"\nCtrl+tık: aç · ",L"\n⌘+tık: aç · "),OS_(L"\nCtrl+click: open · ",L"\nCmd+click: open · "))+ops[opNow()].name;break;}}}
  if(ct&&in&&!petDrag&&placing<0)for(auto&n:npc)if(n.own==2&&abs(x-(int)n.x)<13&&y<=n.y+2&&y>n.y-24){gh=-3;key=20009;t=pName+T_(L"\nTut, sürükle, bırak",L"\nGrab, drag and drop");}
  int it=-1;{wstring itT;if(!ct&&in&&!petDrag&&placing<0)it=hoverIt(x,y,itT);birdsNear(x,y,in);if(it!=-1&&key<0&&still>.45f){key=50000-it*97+itN%97;t=itT;}if(petFollowT>60&&in&&!petDrag)petFollowX=(float)x;}
  if(placing>=0){bool cancel=GetTickCount64()-placeT>60000;
#ifndef __APPLE__
    cancel=cancel||GetAsyncKeyState(VK_ESCAPE)<0||GetAsyncKeyState(VK_RBUTTON)<0;
#endif
    ghostX=in?(std::max)(20,(std::min)(W-20,x)):-1;key=-1;hit=false;if(cancel)placeStop();else setGrab(in?-4:-1);}
  else if(petDrag)setGrab(-1);else{if(ct&&gh==-1)key=-1;setGrab(ct?gh:(still>.45f?it:-1));}
  if(key>=0&&(key!=lk||t!=lt)){tip=mkText(t);lt=t;full=true;}tipOn=key>=0;lk=key;if(tipOn){tipX=(std::max)(vX+8,(std::min)(vX+vW-tip.w-10,x-tip.w/2));tipY=(std::max)(6,y-tip.h-18);}
  fadeTo=tucked?0.f:tipOn||!hit?1.f:.35f;float d=fadeTo-fade,m=dt*5;fade+=d>m?m:d<-m?-m:d;}
// "Aşama 12/17", "Çiftlik 3/12" ya da "Süsleme 4"
static wstring stageLine(){int b=G.built,r=b>=STAGE_N?4:regOf(b);if(b<VN){int n=0,m=0;for(int i=0;i<VN;i++)if(!skipS(i)){m++;n+=i<b;}return T_(L"Ortak yerler ",L"Shared places ")+std::to_wstring(n)+L"/"+std::to_wstring(m);}if(b>=STAGE_N)return T_(L"Her yer tamam · süsleme ",L"All built · decorations ")+std::to_wstring(decoN());return wstring(rgName(r))+L" "+std::to_wstring(b-regStart(r))+L"/"+std::to_wstring(RN);}
#ifdef __APPLE__
#include "mac/koy_mac4.h"
#else
static void tray(DWORD op,const wchar_t*t,const wchar_t*m){if(shotN>=0)return;NOTIFYICONDATAW n={sizeof n};n.hWnd=hMain;n.uID=1;n.uFlags=NIF_MESSAGE|NIF_ICON|NIF_TIP|NIF_SHOWTIP;n.uCallbackMessage=WM_APP+1;n.hIcon=LoadIconW(hI,MAKEINTRESOURCEW(1));swprintf(n.szTip,128,G.built<STAGE_N?T_(L"Köy · %s\nSıradaki: %s (%%%d)",L"Desk Hamlet · %s\nNext: %s (%d%%)"):L"Desk Hamlet · %s",stageLine().c_str(),G.built<STAGE_N?stName(G.built):L"",(int)(progress()*100));if(t&&fState!=1){ballId=0;ballUpd=false;n.uFlags|=NIF_INFO;wcsncpy(n.szInfoTitle,t,63);wcsncpy(n.szInfo,m,255);n.dwInfoFlags=NIIF_USER|NIIF_NOSOUND;}Shell_NotifyIconW(op,&n);}
#ifdef KOYTEST
#define RUNV L"KoyTest"
#else
#define RUNV L"Koy"
#endif
static const wchar_t*RUN=L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
static bool autoOn(){return RegGetValueW(HKEY_CURRENT_USER,RUN,RUNV,RRF_RT_REG_SZ,0,0,0)==0;}
static void autoSet(bool on){if(on){wchar_t p[MAX_PATH];GetModuleFileNameW(0,p,MAX_PATH);wstring q=L"\""+wstring(p)+L"\" --bg";RegSetKeyValueW(HKEY_CURRENT_USER,RUN,RUNV,REG_SZ,q.c_str(),(DWORD)(q.size()+1)*2);}else RegDeleteKeyValueW(HKEY_CURRENT_USER,RUN,RUNV);}
#endif
// --- kaldirma: yalnizca Desk Hamlet'in kendi dosyalari, adiyla. Yanindaki yabanci dosyalara ve klasorlere dokunulmaz -------
namespace fs=std::filesystem; static fs::path fsp(const wstring&p){return fs::path(OS_(p,w_path(p)));}
static vector<std::string> lsDir(const fs::path&d){vector<std::string> o;std::error_code e;fs::directory_iterator i(d,e),z;while(!e&&i!=z){o.push_back(i->path().filename().u8string());i.increment(e);}return o;}
static bool pre(const std::string&s,const char*p){return !s.compare(0,strlen(p),p);}
static void wipe(){wiped=true;DestroyWindow(hMain);autoSet(false);std::error_code e;fs::path d=fsp(DIR);
  for(auto&n:lsDir(d))if(pre(n,"koy.sav")||pre(n,"notlar.sav")||n=="kilit"||n=="ac.command"||n=="DeskHamlet.new.exe")fs::remove(d/fs::u8path(n),e);
  for(auto&n:lsDir(d/"resimler"))if(pre(n,"r")&&n.size()>5&&n.find_first_not_of("0123456789",1)==n.size()-4&&!n.compare(n.size()-4,4,".png"))fs::remove(d/"resimler"/fs::u8path(n),e);fs::remove(d/"resimler",e);
  bool own=d.filename()=="DeskHamlet";
#ifdef __APPLE__
  if(own)fs::remove(d,e); std::string h=w_path(envS(L"USERPROFILE"))+"/Library/",id="io.github.bugrahnd.deskhamlet",x=w_path(exePath);
  fs::remove(h+"Preferences/"+id+".plist",e);for(auto p:{h+"Caches/"+id,h+"Saved Application State/"+id+".savedState",h+"HTTPStorages/"+id})fs::remove_all(p,e);
  size_t a=x.rfind(".app/Contents/MacOS/");if(a!=std::string::npos)fs::remove_all(x.substr(0,a+4),e);
#else
  RegDeleteKeyValueW(HKEY_CURRENT_USER,L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\StartupApproved\\Run",RUNV);
  fs::path x(exePath),f=x.parent_path();fs::remove(f/"koy.sav",e);fs::remove(fs::path(exePath+L".old"),e);fs::remove(fs::path(exePath+L".new"),e);
  // klasor zip'ten ciktigi gibiyse tamami bizimdir; icinde baska bir sey varsa yalnizca exe silinir
  bool pk=fs::is_directory(f/"credits",e);for(auto&n:lsDir(f))if(f/fs::u8path(n)!=x&&n!="LICENSE"&&n!="README.md"&&n!="credits")pk=false;
  for(auto&n:lsDir(f/"credits"))if(!pre(n,"CREDITS-")&&n!="README.md")pk=false;
  if(pk){for(auto&n:lsDir(f/"credits"))fs::remove(f/"credits"/fs::u8path(n),e);fs::remove(f/"credits",e);fs::remove(f/"LICENSE",e);fs::remove(f/"README.md",e);}
  // calisan exe kendini silemez: kapaninca gorunmez bir cmd siler. rd yalnizca bos klasoru kaldirir
  auto ours=[&](const fs::path&p){return pre(p.filename().u8string(),"DeskHamlet");};wchar_t s[MAX_PATH];GetSystemDirectoryW(s,MAX_PATH);
  SetEnvironmentVariableW(L"DHX",exePath.c_str());SetEnvironmentVariableW(L"DHF",pk||ours(f)?f.c_str():0);SetEnvironmentVariableW(L"DHP",(pk||ours(f))&&ours(f.parent_path())?f.parent_path().c_str():0);SetEnvironmentVariableW(L"DHD",own?d.c_str():0);
  wstring c=wstring(s)+L"\\cmd.exe",a=L"\""+c+L"\" /d /v:on /c \"(for /l %i in (1,1,60) do @if exist \"!DHX!\" (del /f /q \"!DHX!\" & if exist \"!DHX!\" ping -n 2 127.0.0.1)) & (if defined DHD rd \"!DHD!\") & (if defined DHF rd \"!DHF!\") & (if defined DHP rd \"!DHP!\")\"";
  SetCurrentDirectoryW(s);STARTUPINFOW si={sizeof si};PROCESS_INFORMATION pi;if(CreateProcessW(c.c_str(),&a[0],0,0,FALSE,CREATE_NO_WINDOW,0,s,&si,&pi)){CloseHandle(pi.hThread);CloseHandle(pi.hProcess);}
#endif
}
// koyu baska monitore tasi: yeni yerinde yumusakca belirir
static void moveMon(int i){if(i<0||i>=(int)mons.size())return;monId=mons[i].prim?L"":mons[i].id;fade=0;place();save();}
// --- ocak basi: odak turu. Sure bitince 1 dakika = 1 emek, gunde en cok 200; yarida birakilan tur ceza getirmez ---
static double fLeft=0; static int fLen=25,fBrk=5;
static int yesterday(){time_t t=time(0)-86400;struct tm*q=localtime(&t);return (q->tm_year+1900)*10000+(q->tm_mon+1)*100+q->tm_mday;}
static int fToday(){return fDay==today()?fRounds:0;} static int fMinToday(){return fDay==today()?fMin:0;}
static int fStreakNow(){return fDay==today()||fDay==yesterday()?fStreak:0;}
static wstring fClock(){int s=(int)ceil(fLeft);wchar_t b[16];swprintf(b,16,L"%02d:%02d",s/60,s%60);return b;}
static wstring fShort(){int s=(int)ceil(fLeft);return s>60?std::to_wstring((s+59)/60)+T_(L" dk",L" min"):std::to_wstring(s)+T_(L" sn",L" sec");}
static void fLabel(){static wstring l;static int st=-1;wstring t=fState?(fHold?wstring(T_(L"duraklatıldı",L"paused")):fState==2?T_(L"mola · ",L"break · ")+fClock():T_(L"odak · ",L"focus · ")+fClock()):L"";if(t==l&&st==fState)return;l=t;st=fState;focT=t.empty()?Txt():mkText(t);focMark=true;}
// iki tonlu yumusak can; ses bellekte uretilir
static void chime(bool up,bool force){if((!fBell&&!force)||shotN>=0)return;static vector<short> w;PlaySoundW(0,0,0);const int R=22050,N=R*2;w.assign(22+N,0);BYTE*h=(BYTE*)w.data();auto p4=[&](int o,DWORD v){memcpy(h+o,&v,4);};memcpy(h,"RIFF",4);p4(4,36+N*2);memcpy(h+8,"WAVEfmt ",8);p4(16,16);p4(20,1|1<<16);p4(24,R);p4(28,R*2);p4(32,2|16<<16);memcpy(h+36,"data",4);p4(40,N*2);
  static const double P[4]={1,2.01,2.99,4.2},V[4]={1,.45,.22,.12};for(int k=0;k<2;k++){double f=(k!=0)==up?784:587.3;int s=k*R*2/5;for(int i=s;i<N;i++){double t=(i-s)/(double)R,v=0;for(int q=0;q<4;q++)v+=V[q]*exp(-t*(2.6+q*1.7))*sin(6.283185*f*P[q]*t);v*=(std::min)(1.,t*200)*(std::min)(1.,(N-i)/2000.);w[22+i]=(short)(std::max)(-32000,(std::min)(32000,w[22+i]+(int)(v*5200)));}}
  PlaySoundW((LPCWSTR)w.data(),0,SND_MEMORY|SND_ASYNC|SND_NODEFAULT);}
#include "quiet.h"
static void fScene(){quietSync();fProg=fState==1?(float)(1-fLeft/(fLen*60.)):0;fLabel();if(hV)rebuild();tray(NIM_MODIFY);}
static void focusStart(){fState=1;fHold=false;fLen=fSet[0];fLeft=fLen*60;floats.clear();cheerT=0;fScene();}
static void focusStop(){if(!fState)return;fState=0;fHold=false;fScene();}
static void focusHold(){if(fState!=1)return;fHold=!fHold;quietSync();fLabel();full=true;}
static void focusDone(){int d=today();if(fDay!=d){fStreak=fDay==yesterday()?fStreak+1:1;fDay=d;fRounds=fMin=0;}int p=(std::max)(0,(std::min)(fLen,200-fMin));fRounds++;fMin+=fLen;fTotal+=fLen;
  int b=G.built,brk=fBrk=fSet[1];fState=2;fLeft=brk*60;fScene();cheerT=3;wstring m=T_(L"Odak bitti",L"Focus done");if(p){floatMsg(m+L"  +"+std::to_wstring(p),0xffd98a);award(p);}else{floatMsg(m,0xffd98a);save();}chime(true);
  if(G.built==b)tray(NIM_MODIFY,(m+(p?T_(L", +",L", +")+std::to_wstring(p)+T_(L" emek",L" effort"):L"")).c_str(),(std::to_wstring(brk)+T_(L" dakika mola. Köy ateşin başında seni bekliyor.",L" minute break. The village is waiting by the fire.")).c_str());}
// her dongude cagrilir; bilgisayar uyursa sayac da durur
static void focusTick(double s){if(!fState||fHold)return;
#ifdef KOYTEST
  if(const char*q=getenv("KOYHIZ"))s*=atof(q);
#endif
  fLeft-=(std::min)(s,
#ifdef KOYTEST
  60.
#else
  5.
#endif
  );if(fState==1)fProg=(float)(std::max)(0.,(std::min)(1.,1-fLeft/(fLen*60.)));
  if(fLeft<=0){if(fState==1)focusDone();else{fState=0;fScene();chime(false);tray(NIM_MODIFY,T_(L"Mola bitti",L"Break is over"),T_(L"Hazırsan ocağı yeniden yakabilirsin.",L"Light the fire again when you are ready."));}}else fLabel();}
#include "app.h"
#ifndef __APPLE__
#include <richedit.h>
#include <richole.h>
#include <tom.h>
#include <wincodec.h>
#endif
#include "photo.h"
#include "notes.h"
#include "extra.h"
static void ui_dirty(){ui::dirty_();}
static void balloon(){if(ballUpd){ballUpd=false;updGet();ui::show(5);}else if(ballId){ULONGLONG i=ballId;ballId=0;waitGo(i);}else ui::show();}
static float clockHour(){if(hourForce>=0)return hourForce;SYSTEMTIME s;GetLocalTime(&s);return s.wHour+s.wMinute/60.f;}
static LRESULT CALLBACK mProc(HWND h,UINT m,WPARAM w,LPARAM l){if(WM_TBC&&m==WM_TBC){tray(NIM_ADD);place();return 0;}switch(m){
#ifndef __APPLE__
case WM_HOTKEY:if(w==1)toggleFront(GetForegroundWindow());return 0;
#endif
case WM_APP+1:if(LOWORD(l)==WM_RBUTTONUP||LOWORD(l)==WM_LBUTTONUP)ui::popup();else if(LOWORD(l)==WM_USER+5/*bildirime tiklandi*/)balloon();return 0;case WM_APP+4:onGit();return 0;case WM_APP+8:onCode();return 0;case WM_APP+5:onUpd((int)w);return 0;case WM_APP+6:{wstring*d=(wstring*)l;repoAdd(*d);delete d;return 0;}case WM_APP+7:onNet();return 0;case WM_APP+9:{wstring*f=(wstring*)l;phoFile((int)w,*f);delete f;return 0;}case WM_APP+10:{wstring*f=(wstring*)l;gifDone(w!=0,*f);delete f;return 0;}case WM_APP+11:wxGot((int)w-2);return 0;case WM_APP+3:ui::show();return 0;case WM_APP+2:onScan();return 0;case WM_DISPLAYCHANGE:case WM_SETTINGCHANGE:place();ui::dirty_();noteFix();return 0;case WM_ENDSESSION:if(w){quietOff();noteEnd();}save();return 0;case WM_DESTROY:
#ifndef __APPLE__
UnregisterHotKey(h,1);
#endif
quietOff();noteEnd();save();tray(NIM_DELETE);PostQuitMessage(0);return 0;}return DefWindowProcW(h,m,w,l);}
static void bmp(const wstring&p){BITMAPFILEHEADER f={0x4d42,(DWORD)(54+W*HH*4),0,0,54};BITMAPINFOHEADER b={40,W,-HH,1,32};HANDLE h=CreateFileW(p.c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);DWORD n;WriteFile(h,&f,14,&n,0);WriteFile(h,&b,40,&n,0);WriteFile(h,fb.data(),W*HH*4,&n,0);CloseHandle(h);}

// kayit %LOCALAPPDATA%\\DeskHamlet icinde durur: exe nereye konursa konsun (zip ici, Program Files, yeni surum klasoru) koy kaybolmaz.
// eski surumlerin exe yanindaki kaydi ilk aciliste kopyalanir, aslina dokunulmaz
static wstring dataDir(const wstring&exe){wchar_t b[MAX_PATH];DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",b,MAX_PATH);if(!n||n>=MAX_PATH)return exe;wstring d=wstring(b)+L"\\DeskHamlet",f=d+L"\\koy.sav",o=exe+L"\\koy.sav";
  if(!CreateDirectoryW(d.c_str(),0)&&GetLastError()!=ERROR_ALREADY_EXISTS)return exe;
  if(GetFileAttributesW(f.c_str())==INVALID_FILE_ATTRIBUTES&&GetFileAttributesW(o.c_str())!=INVALID_FILE_ATTRIBUTES&&!CopyFileW(o.c_str(),f.c_str(),TRUE))return exe;
  return d;}
#ifdef KOYTEST
static void fakes(){long long n=_time64(0);for(size_t i=0;i<rank_.size();i++){auto&r=repos[rank_[i]];r.act=r.last=i%3==1?n-40*86400ll:n-7200;if(i%3==0){r.ahead=3;}if(i==2){r.dirty=5;r.dnew=n-9000;}}marksUp();
  auto w=[&](int i,int k){Wait q;q.id=i+1;q.dir=i<0?L"Z:\\deneme":rdir(repos[rank_[i]]);q.name=i<0?L"deneme":repos[rank_[i]].name;q.tool=k==2?L"Claude Code":L"Codex";q.kind=k;q.t=0;q.seen=0;waits.push_back(q);};w(0,1);if(rank_.size()>2)w(2,2);w(-1,1);}
#endif
int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,LPWSTR cmd,int){hI=hi;wchar_t b[MAX_PATH];GetModuleFileNameW(0,b,MAX_PATH);DIR=exePath=b;DIR.resize(DIR.rfind(L'\\'));rs^=GetTickCount()|1;InitializeCriticalSection(&cs);setLang();
  {SIZE_T n=ATLAS_W*(SIZE_T)ATLAS_H*4;ATL=(u32*)VirtualAlloc(0,n+ATLAS_W*(SIZE_T)(*std::max_element(REG_H,REG_H+5))*4,MEM_RESERVE,PAGE_READWRITE);if(!ATL||!VirtualAlloc(ATL,n,MEM_COMMIT,PAGE_READWRITE)||!unpack(1,ATL,ATLAS_H))return 2;}
  // test: DeskHamlet.exe --shot dosya.bmp asama saat saniye ay(0=bugun) kayitli-gorunum(0/1) calisiyor
  if(wcsstr(cmd,L"--shot")){int c;LPWSTR*a=CommandLineToArgvW(GetCommandLineW(),&c);if(c<9)return 3;shotN=_wtoi(a[3]);if(_wtoi(a[7])){load();if(oldLots)G.built=shotN;rankRepos();}else hbOld=(std::min)(shotN,VN);G.built=shotN;norm();G.pts=G.built<STAGE_N?stageCost(G.built)*55/100:0;hourForce=hourNow=(float)_wtof(a[4]);working=_wtoi(a[8])!=0;applySelf(_wtoi(a[6]));if(c>9)wxForce=_wtoi(a[9]);
#ifdef KOYTEST
    if(const char*q=getenv("KOYSUS")){int n=atoi(q);while(n-->0)addDeco();}if(getenv("KOYDIL"))TR=false;if(const char*q=getenv("KOYREG")){setRegion(atoi(q));applySelf(_wtoi(a[6]));}
#endif
    fillLots();buildWorld();buildLight(hourNow);syncNpc();
#ifdef KOYTEST
    if(const char*q=getenv("KOYYENI")){std::string k=q;vX=0;vW=W;skyTick();if(const char*m=getenv("KOYAY"))moonP=(float)atof(m);
      if(k.find('e')!=std::string::npos){elfSeason=true;for(int s=0;s<20;s++){sim(.05f);}for(int s=0;s<1800;s++)sim(.05f);if(k.find('n')!=std::string::npos)fireN=true;if(k.find('y')!=std::string::npos){flyStart();fly.x=(float)(W*.2f);if(k.find('b')!=std::string::npos)nyBoom=true;}if(getenv("KOYDBG")){FILE*f=fopen("etkilesim.txt","w");for(auto&b:perches)fprintf(f,"perch %d %d %.1f\n",b.x,b.y,b.away);for(auto&p:pigs)fprintf(f,"pig %.0f %.0f %d\n",p.x,p.y,p.st);for(auto&q:npc)if(q.own==6)fprintf(f,"elf %.0f %.0f act%d\n",q.x,q.y,q.act);fprintf(f,"cat %d %d st%d\n",catX,catY,catSt);fclose(f);}}
      if(k.find('d')!=std::string::npos){udeco={{0,560},{1,600},{6,520},{14,640},{11,700},{2,470},{7,500},{17,760},{16,420}};buildWorld();buildLight(hourNow);syncNpc();}
      if(k.find('a')!=std::string::npos&&houses.size()>2){agents.push_back({101,houses[0].x,1,0,L"Claude Code",L"desk-hamlet",false,0});agents.push_back({102,houses[1].x,2,1,L"Codex",L"web-shop",false,0});if(houses.size()>4){agents.push_back({104,houses[3].x,1,0,L"Claude Code",L"api",false,0,1});agents.push_back({105,houses[4].x,1,1,L"Codex",L"cli",false,0,2});}agents.push_back({103,houses[2].x,3,0,L"Claude Code",L"notes",false,0});agents.push_back({101^0x5151,houses[0].x,1,0,L"Çırak",L"desk-hamlet",true,0});agentSync();}
      if(k.find('f')!=std::string::npos){fireN=true;bunting=true;meteorN=true;}if(k.find('r')!=std::string::npos){bunting=true;redWhite=true;}
      if(k.find('b')!=std::string::npos)for(int i=0;i<3;i++)part(14,(float)(150+i*330),(float)(HH-228+i*9),6,0,999,i==0?0xd8504a:i==1?0xe8b53a:0x4a8ad0);}
#endif
#ifdef KOYTEST
    if(getenv("KOYBAY")){fakes();buildWorld();buildLight(hourNow);syncNpc();flagsUp();}
    if(const char*q=getenv("KOYODAK")){int st=0;float p=0;sscanf(q,"%d %f",&st,&p);focusStart();if(getenv("KOYEN"))TR=false;coding=working;fBrk=fSet[1];fLeft=(st==1?fLen:fBrk)*60*(1-p)+.01;fState=st;focusTick(.01);buildWorld();buildLight(hourNow);syncNpc();fLabel();}
#endif
    int N=(int)(_wtof(a[5])*20);for(int i=0;i<N;i++){sim(.05f);frame();}
#ifdef KOYTEST
    {static const float D=1/60.f;int bad=0,worst=0;for(int k=0;k<1200;k++){sim(D);frame();if(k%100==99){std::vector<u32> o=fb;full=true;frame();int d=0;for(size_t i=0;i<o.size();i++){int m=0;for(int c=0;c<32;c+=8)m=(std::max)(m,abs((int)(o[i]>>c&255)-(int)(fb[i]>>c&255)));if(m>34){if(d<3)if(FILE*q=fopen("artik.txt","a")){fprintf(q,"  x%d y%d %08x %08x ocak%d W%d\n",(int)(i%W),HH-(int)(i/W),o[i],fb[i],hearthX,W);fclose(q);}d++;}}bad+=d>0;worst=(std::max)(worst,d);}}if(FILE*q=fopen("artik.txt","a")){fprintf(q,"artik kare %d/12, en cok %d piksel\n",bad,worst);fclose(q);}}
#endif
#ifdef KOYTEST
    if(const char*q=getenv("KOYYENI")){std::string k=q;if(k.find('g')!=std::string::npos){dDay=today();dCommits=3;dStart=G.total-145;nDay=today();nToday=2;fDay=today();fMin=75;dayKey=today();dayAI=46;dNews=T_(L"desk-hamlet: Kuleli ev bitti!",L"desk-hamlet: Gabled house is done!");showPaper();paperLeft=20;}if(k.find('m')!=std::string::npos){sayNow(0);for(auto&n:npc)if(n.own==1){n.x=(float)(hearthX+60);n.act=A_IDLE;n.t=99;}}for(int i=0;i<4;i++){sim(.05f);frame();}}
#endif
#ifdef KOYTEST
    if(const char*q=getenv("KOYYENI")){std::string k=q;if(k.find('i')!=std::string::npos){int seen[32]={0};wstring tt;for(int y=HH-260;y<HH;y+=2)for(int x=0;x<W;x+=2){int c=hoverIt(x,y,tt);if(c<=-10&&c>-32)seen[-c]++;}
        FILE*f=fopen("etkilesim.txt","w");for(int c=10;c<22;c++)fprintf(f,"%d %d\n",-c,seen[c]);fclose(f);
        if(houses.size()>2)pigeonSend(houses[2].x,L"Claude Code \u00b7 desk-hamlet\nFinished, waiting for you");for(int s=0;s<200;s++){sim(.05f);frame();}
        for(size_t i=0;i<npc.size();i++)if(npc[i].own==0&&npc[i].kind==0&&npc[i].act!=A_HOME&&npc[i].x>300&&npc[i].x<1100){itN=(int)i;interact(-10);break;}
        for(auto&o:objs)if(isTree(o.spr)&&o.x>1300&&o.x<1700){itN=o.x;interact(-20);break;}
        interact(-17);interact(-18);interact(-19);itN=1;interact(-16);itN=0;interact(-21);catSt=3;catRx=(float)(W/2+380);catRy=HH-1.f;
        for(int s=0;s<14;s++){sim(.05f);frame();}}
      if(k.find('x')!=std::string::npos){elfSeason=true;flyStart();fly.x=(float)(W*.62f);fly.y=HH-214.f;drops.push_back({(float)(W*.4f),(float)(HH-120),0x3f7fd0});nyT=mkText(T_(L"Yeni yıla 3 sa 12 dk",L"New Year in 3 h 12 min"));nyV++;if(k.find('b')!=std::string::npos)nyBoom=true;for(int s=0;s<12;s++){sim(.05f);frame();}
        for(size_t i=0;i<npc.size();i++)if(npc[i].own==7){npc[i].x=(float)(W*.47f);npc[i].act=A_IDLE;npc[i].t=30;npc[i].dir=2;itN=(int)i;interact(-24);break;}for(int s=0;s<6;s++){sim(.05f);frame();}}}
#endif
#ifdef KOYTEST
    if(const char*q=getenv("KOYGIF")){gifX0=vX+(vW-(std::min)(vW,800))/2;gifW=(std::min)(vW,800);gifH=176;gifY0=HH-gifH;gifN=0;gifT=0;ULONGLONG t=1000;while(gifN>=0){sim(1/15.f);frame();t+=67;if(gifN==59){gifN=-1;auto*j=new GifJob{std::move(gifF),gifW,gifH,u16(q)};gifThread(j);break;}gifTick(t);}}
#endif
    full=true;frame();bmp(a[2]);return 0;}
  // teshis: DeskHamlet.exe --tools rapor.txt saniye  -> hangi arac goruluyor, kac yanit/hareket sayildi
  if(wcsstr(cmd,L"--tools")){int c;LPWSTR*a=CommandLineToArgvW(GetCommandLineW(),&c);if(c<4)return 3;openWatches();ULONGLONG t=GetTickCount64()+_wtoi(a[3])*1000ull;while(GetTickCount64()<t){static int k=0;if(++k%15==0)openWatches();pollWatches();pollApps(GetTickCount64());Sleep(66);}std::string o;for(auto*w:watches)if(w->h!=INVALID_HANDLE_VALUE)o+="watching "+u8s(w->dir)+"\n";for(auto&s:seen)o+=u8s(s.name)+" "+std::to_string(s.n)+"\n";HANDLE h=CreateFileW(a[2],GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);DWORD n;WriteFile(h,o.data(),(DWORD)o.size(),&n,0);CloseHandle(h);return 0;}
  bool bgRun=wcsstr(cmd,L"--bg")!=0;
#ifdef KOYTEST
  // --ui dosya.bmp sayfa(9=menu) gen yuk dpi dil saat
  if(wcsstr(cmd,L"--ui")){int c;LPWSTR*a=CommandLineToArgvW(GetCommandLineW(),&c);if(c<9)return 3;shotN=0;load();migrate();langOpt=_wtoi(a[7]);setLang();rankRepos();hourNow=hourForce=(float)_wtof(a[8]);applySelf();if(getenv("KOYBAY")){fakes();nV=updVer=L"1.7.0";updSt=2;}if(const char*q=getenv("KOYREG"))setRegion(atoi(q));rebuild();for(int i=0;i<60;i++){sim(.05f);frame();}dayKey=today();dayAI=146;seenOf(L"Claude Code").n=142;seenOf(L"Claude Desktop").n=24;if(const char*q=getenv("KOYODAK")){int st=0;float p=0;sscanf(q,"%d %f",&st,&p);fDay=today();fRounds=3;fMin=75;fStreak=4;fTotal=1115;if(st){focusStart();fBrk=fSet[1];fLeft=(st==1?fLen:fBrk)*60*(1-p)+.01;fState=st;focusTick(.01);rebuild();fLabel();}for(int i=0;i<400;i++){sim(.05f);frame();}}if(getenv("KOYSIL"))ui::rmAsk=true;ui::shot(a[2],_wtoi(a[3]),_wtoi(a[4]),_wtoi(a[5]),_wtoi(a[6]));return 0;}
  const wchar_t*MX=L"KoyTest";
#else
  const wchar_t*MX=L"KoyTekOrnek";
#endif
#ifdef KOYTEST
  if(getenv("KOYDATA"))DIR=dataDir(DIR);
#else
  DIR=dataDir(DIR);
#endif
  // ikinci kez acilirsa calisan koyun penceresi one gelir
#ifdef __APPLE__
  bool upd=false;(void)MX;{int lk=open(w_path(DIR+L"\\kilit").c_str(),O_CREAT|O_RDWR|O_CLOEXEC,0600);if(lk>=0&&flock(lk,LOCK_EX|LOCK_NB))return 0;}
#else
  bool upd=wcsstr(cmd,L"--yeni")!=0;HANDLE mx=CreateMutexW(0,FALSE,MX);DWORD me=GetLastError();for(int k=0;upd&&me==ERROR_ALREADY_EXISTS&&k<150;k++){CloseHandle(mx);Sleep(100);mx=CreateMutexW(0,FALSE,MX);me=GetLastError();} // guncelleme: eski surumun kapanmasini bekle
  if(me==ERROR_ALREADY_EXISTS){HWND o=FindWindowW(L"KoyMain",0);if(o&&!bgRun){DWORD p=0;GetWindowThreadProcessId(o,&p);AllowSetForegroundWindow(p);PostMessageW(o,WM_APP+3,0,0);}return 0;}
#endif
#ifdef KOYTEST
  if(const char*q=getenv("KOYWX")){int se=0;sscanf(q,"%d %d %f",&wxForce,&se,&hourForce);if(wxForce==0)wxForce=-1;load();seasonOpt=se;setLang();applySelf();}else
#endif
  load();setLang();migrate();loadReg(rgSaved>0&&opened(rgSaved)?rgSaved:0);RG=regIn;applySelf();rankRepos();hourNow=clockHour();
#ifdef __APPLE__
  (void)hi;macMain=hMain=w_make(0,mProc,0,0,L"",0,0,0,0);
#else
  WNDCLASSW c={};c.hInstance=hi;c.lpfnWndProc=mProc;c.lpszClassName=L"KoyMain";RegisterClassW(&c);c.lpfnWndProc=vProc;c.lpszClassName=L"KoyView";c.hCursor=LoadCursorW(0,IDC_ARROW);c.hIcon=LoadIconW(hi,MAKEINTRESOURCEW(1));RegisterClassW(&c);ui::reg();noteReg();
  WM_TBC=RegisterWindowMessageW(L"TaskbarCreated");hMain=CreateWindowExW(WS_EX_TOOLWINDOW,L"KoyMain",L"Desk Hamlet",WS_POPUP,0,0,0,0,0,0,hi,0);
  RegisterHotKey(hMain,1,MOD_CONTROL|MOD_ALT|MOD_NOREPEAT,'H');
#endif
#ifndef KOYTEST
  if(autoOn())autoSet(true);
#endif
  quietOff();tray(NIM_ADD);openView();noteLoad();openWatches();skyTick();
#ifdef KOYTEST
  if(getenv("KOYODAK"))focusStart();
#endif
  if(!bgRun)ui::show();if(rgNews){save();tray(NIM_MODIFY,roadMsg(1).c_str(),T_(L"Köyün tamam. Çiftliği Köyüm sayfasından seçebilirsin.",L"Your village is complete. Pick the farm on the My hamlet page."));}if(upd)floatMsg(wstring(T_(L"Köy güncellendi · ",L"Hamlet updated · "))+VER,0xffe27a);
#ifdef KOYTEST
  if(getenv("KOYTARA"))
#endif
  startScan();
  ULONGLONG tS=GetTickCount64(),tD=0,tR=tS,tL=0,tT=tS,tE=0;
  // hassas zamanlayici: GetTickCount'un 15 ms'lik basamaklari kareleri duzensizlestiriyordu
#ifndef __APPLE__
  HANDLE ht=CreateWaitableTimerExW(0,0,2/*HIGH_RESOLUTION*/,TIMER_ALL_ACCESS);if(!ht)ht=CreateWaitableTimerW(0,FALSE,0);
#endif
  double lastF=qms(),next=lastF;
  for(;;){bool lv=hV&&!covered&&ui::live();double wait=!lv&&(covered||paused||!hV)?1000:!lv&&away?300:1000.0/FPS_[fpsOpt];if(!covered&&wait>100&&(noteOn||!notes.empty()||(tripleOn&&!deskOnly&&!paused)))wait=(std::min)(wait,60.);if(!covered&&clickT&&GetTickCount64()-clickT<750)wait=(std::min)(wait,25.);if(next>lastF+wait)next=lastF+wait;double left=next-qms();
#ifdef __APPLE__
    if(left>.05)mac_wait(left/1000);
#else
    if(left>.05){LARGE_INTEGER due;due.QuadPart=-(LONGLONG)(left*10000);SetWaitableTimer(ht,&due,0,0,0,FALSE);MsgWaitForMultipleObjects(1,&ht,FALSE,INFINITE,QS_ALLINPUT);}
#endif
    MSG m;while(PeekMessageW(&m,0,0,0,PM_REMOVE)){if(m.message==WM_QUIT)return 0;if(ui::key(m)||noteKey(m))continue;TranslateMessage(&m);DispatchMessageW(&m);}
    double nf=qms();if(nf<next-.3)continue;double gap=(nf-lastF)/1000;float dt=(float)(std::min)(.2,gap);lastF=nf;next=(std::max)(next+wait,nf+wait*.5);ULONGLONG now=GetTickCount64();static ULONGLONG tA=0;if((aiOn||ntOn)&&now-tA>=60){tA=now;pollWatches();if(aiOn){pollApps(now);payAI();}}
    static ULONGLONG tW=0;if(ntOn&&now-tW>700){tW=now;pollSessions();waitTick();}{static ULONGLONG tg=0;if(now-tg>700){tg=now;agentPoll();}}xTick(now);
    focusTick(gap);if(!covered)noteTick(now);
    working=_time64(0)-lastAI<75;{bool c=_time64(0)-(std::max)(lastAI,lastCommit)<240;if(c!=coding){coding=c;if(fState)for(auto&n:npc)if(!n.kind&&(n.own||n.v<3)&&n.act!=A_WALK)n.t=(std::min)(n.t,rf()*2);}}
    if(deskOnly&&!covered&&!paused&&hV&&now-tD>250){tD=now;tucked=windowOver();}
    if(away&&!tucked&&hV&&!paused&&!covered){away=false;fade=0;full=true;ShowWindow(hV,SW_SHOWNOACTIVATE);}
    if(now-tS>700){tS=now;bool c=isCovered();
#ifdef KOYTEST
      if(getenv("KOYACIK"))c=false;
#endif
      if(c!=covered&&!paused&&hV)ShowWindow(hV,c||away?SW_HIDE:SW_SHOWNOACTIVATE);if(covered&&!c)full=true;covered=c;
#ifndef __APPLE__
      if(hV&&!c&&!paused&&!away){if(!mons.empty()){int by=barY(mons[monNow],edgeOpt!=0);if(by!=lastBarY)place();}syncFront();}
#endif
    }
    if(now-tE>3000&&hV&&!covered&&!paused&&!away){tE=now;senseEnv();}
    if(now-tR>10000){tR=now;pollRepos();if(aiOn)pollRepoAgents();gitTick();codeTick();netTick();if(!hV)openView();}
    if(now-tL>60000){if(tL){if(updOn&&kk()!=updDay)updCheck(false);}else oldExe();tL=now;quietSync();if(marksUp())rebuild();openWatches();hourNow=clockHour();static float pa[3]={9};static bool pn=false;static int pl=-1;int os=season;bool ox=xmas;setSeason(curMonth(),seasonOpt);if(os!=season||ox!=xmas)rebuild();else buildLight(hourNow);if(memcmp(pa,amb,12)||pn!=night||pl!=litPct||G.built>=STAGE_N)full=true;memcpy(pa,amb,12);pn=night;pl=litPct;save();SetProcessWorkingSetSize(GetCurrentProcess(),(SIZE_T)-1,(SIZE_T)-1);}
    if(now-tT>3600000){tT=now;startScan();}
    ui::tick(now);if((covered||paused||!hV||away)&&!lv)continue;
    petTick();sim(dt);cleanTick(dt);hover(dt);frame();gifTick(now);if(!away)present();
#ifdef KOYTEST
    if(getenv("KOYDURUM")){static ULONGLONG t=0;if(now-t>100){t=now;if(FILE*q=fopen("boy.txt","r")){int z=0;if(fscanf(q,"%d",&z)==1){if(z==9)updCheck(true);else if(z==8)updGet();else if(z==7)startScan();else if(z==6){std::string p;readFrom(L"ekle.txt",0,p);repoAdd(u16(p));}else if(z==5)repoHide(rank_[0]);else if(z>=50&&z<60){if(z-50<(int)rank_.size()){give(repos[rank_[z-50]],100);rankRepos();award(0);}}else if(z>=20&&z<25)setRegion(z-20);else if(z>99)award(z);else if(z==40)focusStart();else if(z==41)focusStop();else if(z==42)focusHold();else if(z==43){qOpt=!qOpt;quietSync();}else if(z==44)DestroyWindow(hMain);else if(z==45)wipe();else if(z==46)autoSet(true);else if(z==47){std::string p;readFrom(L"not.txt",0,p);if(auto*n=noteAdd({200,200},false)){n->text=u16(p);SetWindowTextW(n->he,crlf(n->text).c_str());if(n->text.size()>6){edFormat(n->he,{{2,1},{2,2},{1,12}});noteSync(n);}ui::noteRepaint(n);}}else if((z==48||z==49)&&!notes.empty())noteDone(notes[0],z-47);else if(z==36&&!notes.empty()){notes[0]->st=0;ui::noteRepaint(notes[0]);}else if(z==37&&!notes.empty()&&!rank_.empty()){notes[0]->repo=repos[rank_[0]].path;ui::noteRepaint(notes[0]);}else if(z>=30&&z<35&&!notes.empty()){edSet(notes[0]->he,0,2);if(z==34)edList(notes[0]->he);else edToggle(notes[0]->he,1<<(z-30));noteTouch();}else if(z==35&&!notes.empty()){auto*q=notes[0];q->act=!q->act;ui::noteRepaint(q);}else if(z==29&&!notes.empty()){std::string p;readFrom(L"not.txt",0,p);phoFile(notes[0]->id,u16(p));if(!notes[0]->ph.empty()){notes[0]->ph.back().cap=T_(L"Tatil",L"Holiday");noteTouch();}}else if(z==28&&!notes.empty())bigShow(notes[0],0);else if(z==27&&hG)DestroyWindow(hG);else if(z==26&&!notes.empty())phoDrop(notes[0],0);else if(z==38)signShow({300,300});else if(z==39&&!notes.empty()){notes[0]->pick=!notes[0]->pick;ui::noteRepaint(notes[0]);}else if(z<0)setSize(-z);}fclose(q);DeleteFileW(L"boy.txt");}if(FILE*f=fopen("durum.tmp","w")){std::string v,m;for(int p=0;p<PLOT_N;p++)if(lots[p].repo>=0&&p<(int)vineH.size()){v+=vineH[p]?'1':'0';m+=markH[p]?'1':'0';}int a=rank_.empty()?0:rank_[0];fprintf(f,"gunc=%d bekleyen=%d tur=%d ev=%d sarmasik=%s isaret=%s ileri=%d temizlik=%d boy=%d ev0=%d,%d hwnd=%d pen=%dx%d",(int)updSt,(int)waits.size(),waits.empty()?0:waits[0].kind,waits.empty()?-9:houseOf(repoOf(waits[0].dir)),v.c_str(),m.c_str(),repos.empty()?0:repos[a].ahead,cleanT>0,z2,(int)wp.x+SX((houses.empty()?0:houses[0].x)-vX)+10,(int)wp.y+SX(HH-60),(int)(INT_PTR)hV,SX(vW),SX(HH));fprintf(f," odak=%d sus=%d%d%d",fState,qOpt,qOn,qErr);fprintf(f," not=%d/%d/%d",noteOpen_(),noteDoneToday(),nTotal);fprintf(f," bolge=%d sus=%d,%d,%d,%d,%d asama=%d puan=%d toplam=%d mesaj=%s",RG,G.dc[0],G.dc[1],G.dc[2],G.dc[3],G.dc[4],G.built,G.pts,G.total,u8s(addMsg).c_str());for(auto&r:repos)if(r.plot>=0)fprintf(f," {%s %d %d %d}",u8s(r.name).c_str(),r.plot,r.emek,lvOf(r.emek));for(int i:rank_)fprintf(f," [%s %d/%d m%d]",u8s(repos[i].name).c_str(),repos[i].commits,repos[i].hist,repos[i].man);fclose(f);MoveFileExW(L"durum.tmp",L"durum.txt",MOVEFILE_REPLACE_EXISTING);}}}
    {static int n=0,np=0;static double t0=qms(),mx=0,wk=0;n++;mx=(std::max)(mx,(double)dt);wk+=qms()-nf;if(qms()-t0>5000){if(FILE*f=fopen("fps.txt","a")){fprintf(f,"koy %.1f fps, en uzun ara %.0f ms, kare isi %.2f ms | pencere %.1f fps, cizim %.2f ms\n",n*1000/(qms()-t0),mx*1000,wk/n,(ui::nP-np)*1000/(qms()-t0),ui::nP>np?ui::tP/(ui::nP-np):0);fclose(f);}np=ui::nP;ui::tP=0;n=0;mx=wk=0;t0=qms();}}
#endif
    if(tucked&&fade<.02f){away=true;ShowWindow(hV,SW_HIDE);}}
}
#ifdef __APPLE__
std::deque<MSG> w_queue; vector<wstring> w_args;
// sira: kuyruk, sayaclar, sonra kirlenen pencereler (Windows'taki gibi en son cizilir)
bool w_peek(MSG*m){mac_pump();if(!w_queue.empty()){*m=w_queue.front();w_queue.pop_front();return true;}double n=mac_now();auto v=macWins;
  for(HWND h:v)if(!h->dead&&h->timer&&n>=h->tNext){h->tNext=n+.015;SendMessageW(h,WM_TIMER,1,0);}
  for(HWND h:v)if(!h->dead&&h->dirty&&h->vis&&h->proc&&((h->kind>=2&&h->kind<4)||h->kind==5||h->kind==7))SendMessageW(h,WM_PAINT,0,0);return false;}
void mac_queue(HWND h,unsigned m,unsigned long w,long l){w_queue.push_back({h,m,w,l});}
int main(int c,char**v){setlocale(LC_CTYPE,"en_US.UTF-8");wstring cmd;for(int i=0;i<c;i++){w_args.push_back(w_u16(v[i]));if(i)cmd+=L" "+w_args.back();}mac_init(cmd.find(L"--shot")==wstring::npos&&cmd.find(L"--ui")==wstring::npos&&cmd.find(L"--tools")==wstring::npos);return wWinMain(0,0,&cmd[0],0);}
#endif
