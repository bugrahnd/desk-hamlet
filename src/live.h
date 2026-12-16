#pragma once
// Koyun ise yarayan kismi: kim seni bekliyor, projeyi acma, unutulan isler, guncelleme.
#ifdef __APPLE__
#include <spawn.h>
#include <poll.h>
#include <signal.h>
#include <sys/wait.h>
extern char**environ;
#else
#include <tlhelp32.h>
#include <winhttp.h>
#include <bcrypt.h>
#include <shobjidl.h>
#endif
static void ui_dirty();

// --- kucuk json okuyucu: "anahtar":"deger" ------------------------------------------------
static bool jstr(const std::string&s,const char*k,wstring&o,size_t from=0){std::string q=std::string("\"")+k+"\":";size_t i=s.find(q,from);if(i==std::string::npos)return false;i+=q.size();while(i<s.size()&&s[i]==' ')i++;if(i>=s.size()||s[i]!='"')return false;std::string r;wstring w;auto flush=[&]{w+=u16(r);r.clear();};
  for(i++;i<s.size()&&s[i]!='"';i++){if(s[i]!='\\'){r+=s[i];continue;}if(++i>=s.size())return false;char c=s[i];if(c=='u'){if(i+4>=s.size())return false;flush();w+=(wchar_t)strtoul(s.substr(i+1,4).c_str(),0,16);i+=4;}else r+=c=='n'?'\n':c=='t'?'\t':c=='r'?'\r':c=='b'?'\b':c=='f'?'\f':c;}
  if(i>=s.size())return false;flush();o.swap(w);return true;}
static long long jnum(const std::string&s,const char*k){std::string q=std::string("\"")+k+"\":";size_t i=s.find(q);return i==std::string::npos?0:_atoi64(s.c_str()+i+q.size());}
static wstring low(wstring s){for(auto&c:s)c=c=='/'?L'\\':towlower(c);while(s.size()>3&&s.back()=='\\')s.pop_back();return s;}
static wstring rdir(const Repo&r){return r.path.substr(0,r.path.size()-5);}
static int repoOf(const wstring&dir){wstring d=low(dir);int b=-1;size_t bl=0;for(size_t i=0;i<repos.size();i++){wstring q=low(rdir(repos[i]));if(d.size()>=q.size()&&!d.compare(0,q.size(),q)&&(d.size()==q.size()||d[q.size()]=='\\')&&q.size()>bl){bl=q.size();b=(int)i;}}return b;}
static int houseOf(int repo){if(RG)return -1;if(repo>=0)for(size_t i=0;i<houses.size();i++)if(houses[i].repo==repo)return (int)i;return -1;}

// --- seni bekleyenler ----------------------------------------------------------------------
struct Wait{ULONGLONG id;wstring dir,name;const wchar_t*tool;vector<DWORD> host;int kind;ULONGLONG t;int seen;}; static vector<Wait> waits; static ULONGLONG ballId=0; static bool ballUpd=false;
static void flagsUp(){flagV.clear();if(ntOn)for(auto&w:waits){int h=houseOf(repoOf(w.dir));const Obj*b=0;if(h<0)for(auto&o:objs)if(o.spr==S_board)b=&o;if(h<0&&!b)continue;int x=h<0?b->x:houses[h].x,k=w.kind;bool dup=false;for(auto&f:flagV)if(f.x==x){f.k=(std::max)(f.k,k);dup=true;}if(!dup)roofFlag(h<0?(int)S_board:houses[h].spr,x,h<0?b->y:HH-13,k);}full=true;}
struct Ses{ULONGLONG f,ft,id;int st;ULONGLONG since;wstring dir;bool on;}; static vector<Ses> sess;
// oturumun icinde calistigi pencereyi bulmak icin ata surecler, en yakindan uzaga
#ifdef __APPLE__
#include "mac/live_mac.h"
#else
static vector<DWORD> parents(DWORD pid){vector<DWORD> v;if(!pid)return v;HANDLE s=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);if(s==INVALID_HANDLE_VALUE)return v;struct P{DWORD id,up;bool stop;};vector<P> a;PROCESSENTRY32W e={sizeof e};if(Process32FirstW(s,&e))do a.push_back({e.th32ProcessID,e.th32ParentProcessID,!_wcsicmp(e.szExeFile,L"explorer.exe")||!_wcsicmp(e.szExeFile,L"services.exe")||!_wcsicmp(e.szExeFile,L"svchost.exe")});while(Process32NextW(s,&e));CloseHandle(s);
  for(int k=0;k<10&&pid;k++){const P*f=0;for(auto&p:a)if(p.id==pid)f=&p;if(!f||f->stop||std::find(v.begin(),v.end(),pid)!=v.end())break;v.push_back(pid);pid=f->up;}return v;}
struct FindW_{DWORD pid;HWND h;};
static BOOL CALLBACK winP(HWND h,LPARAM l){auto*f=(FindW_*)l;DWORD p=0;GetWindowThreadProcessId(h,&p);if(p!=f->pid||!IsWindowVisible(h)||GetWindow(h,GW_OWNER)||GetWindowTextLengthW(h)==0||GetWindowLongW(h,GWL_EXSTYLE)&WS_EX_TOOLWINDOW)return TRUE;f->h=h;return FALSE;}
static HWND hostWin(const vector<DWORD>&v){for(DWORD p:v){FindW_ f={p,0};EnumWindows(winP,(LPARAM)&f);if(f.h)return f.h;}return 0;}
static bool hostFront(const vector<DWORD>&v){DWORD p=0;HWND h=GetForegroundWindow();if(h)GetWindowThreadProcessId(h,&p);return p&&std::find(v.begin(),v.end(),p)!=v.end();}
#endif
static void waitDrop(ULONGLONG id){size_t n=waits.size();waits.erase(std::remove_if(waits.begin(),waits.end(),[&](const Wait&w){return w.id==id;}),waits.end());if(n!=waits.size()){flagsUp();if(ballId==id)ballId=0;tray(NIM_MODIFY);ui_dirty();}}
static wstring waitText(const Wait&w){return wstring(w.tool)+(w.kind==2?T_(L" onayını bekliyor",L" needs your approval"):T_(L" işini bitirdi",L" has finished"));}
static void waitUp(ULONGLONG id,const wstring&dir,const wchar_t*tool,DWORD pid,int kind,ULONGLONG ms){if(dir.empty())return;Wait w;w.id=id;w.dir=dir;w.tool=tool;w.kind=kind;w.t=GetTickCount64();w.seen=0;w.host=parents(pid);int r=repoOf(dir);wstring d=low(dir);w.name=r>=0?repos[r].name:dir.substr(dir.find_last_of(L"\\/")+1);
  waits.erase(std::remove_if(waits.begin(),waits.end(),[&](const Wait&q){return q.id==id;}),waits.end());waits.push_back(w);flagsUp();ui_dirty();tray(NIM_MODIFY);
  // kisa islerde ve zaten o pencereye bakarken rahatsiz etme; odakta yalnizca bayrak
  if(!ntOn||!ntHow||(kind==1&&ms<20000)||fState==1||(hostFront(w.host)&&sess.size()<2))return;tray(NIM_MODIFY,w.name.c_str(),(waitText(w)+T_(L". Gitmek için tıkla.",L". Click to go there.")).c_str());ballId=id;if(ntHow==2)chime(kind==1,true);}
// Claude Code her acik oturumun durumunu yazar: busy, idle, waiting. Yalnizca durum, klasor ve surec numarasi okunur
static void pollSessions(){for(auto&s:sess)s.on=false;for(auto*w:watches){bool cc=false;for(int t:w->tools)if(!wcscmp(TOOLS[t].name,L"Claude Code"))cc=true;size_t k=w->dir.rfind(L'\\');if(!cc||k==wstring::npos)continue;wstring d=w->dir.substr(0,k)+L"\\sessions\\";
    WIN32_FIND_DATAW f;HANDLE h=FindFirstFileW((d+L"*.json").c_str(),&f);if(h==INVALID_HANDLE_VALUE)continue;do{wstring n=f.cFileName;if(n.size()<6||n.compare(n.size()-5,5,L".json"))continue;ULONGLONG id=hs(d+n),ft=((ULONGLONG)f.ftLastWriteTime.dwHighDateTime<<32)|f.ftLastWriteTime.dwLowDateTime;Ses*s=0;for(auto&q:sess)if(q.f==id)s=&q;bool nw=!s;if(nw){sess.push_back({id,0,0,0,GetTickCount64(),L"",true});s=&sess.back();}s->on=true;if(s->ft==ft)continue;
        std::string t;wstring st,sid,cwd,kd;if(f.nFileSizeLow>65536||!readFrom(d+n,0,t)||t.find('}')==std::string::npos||!jstr(t,"sessionId",sid)){s->ft=0;continue;}s->ft=ft;s->id=hs(sid);jstr(t,"cwd",cwd);s->dir=cwd;if(!jstr(t,"status",st))continue;if(jstr(t,"kind",kd)&&kd!=L"interactive"&&kd!=L"bg")continue;
        int v=st==L"busy"?1:st==L"idle"||st==L"shell"?2:st==L"waiting"?3:0,o=s->st;if(!v||v==o)continue;ULONGLONG now=GetTickCount64(),ms=now-s->since;s->st=v;if(v==1){s->since=o==3?s->since:now;waitDrop(s->id);}else if(v==3)waitUp(s->id,cwd,L"Claude Code",(DWORD)jnum(t,"pid"),2,ms);else if(!nw&&o)waitUp(s->id,cwd,L"Claude Code",(DWORD)jnum(t,"pid"),1,ms);
      }while(FindNextFileW(h,&f));FindClose(h);}
  for(size_t i=sess.size();i-->0;)if(!sess[i].on){ULONGLONG id=sess[i].id;sess.erase(sess.begin()+i);if(id)waitDrop(id);}}
// Codex ve durum yazmayan eski Claude Code surumleri: is sonu, oturum kaydinin yeni satirlarindan anlasilir
static void onTurn(const wchar_t*tool,const wstring&p,const std::string&s){static vector<CF> st;bool cx=!wcscmp(tool,L"Codex");if(!cx&&wcscmp(tool,L"Claude Code"))return;auto last=[&](const char*k){size_t i=s.rfind(k);return i==std::string::npos?-1ll:(long long)i;};
  size_t a=p.rfind(L'\\')+1,b=p.rfind(L'.');ULONGLONG id=cx?hs(p):hs(p.substr(a,b-a));ULONGLONG now=GetTickCount64();CF*c=0;for(auto&q:st)if(q.h==id)c=&q;if(!c){st.push_back({id,now});c=&st.back();}
  if(!cx){sideCheck(p,s,id);for(auto&q:sess)if(q.id==id&&q.st)return;long long e=last("\"stop_reason\":\"end_turn\""),u=last("\"type\":\"user\"");if(e<0&&u<0)return;if(u>e){c->off=now;waitDrop(id);return;}size_t i=s.rfind('\n',(size_t)e);wstring d;std::string l=s.substr(i==std::string::npos?0:i+1,s.find('\n',(size_t)e)-(i==std::string::npos?0:i+1));if(l.find("\"isSidechain\":true")==std::string::npos&&jstr(l,"cwd",d))waitUp(id,d,tool,0,1,now-c->off);return;}
  long long e=last("\"type\":\"task_complete\""),u=(std::max)(last("\"type\":\"task_started\""),last("\"type\":\"turn_aborted\""));if(e<0&&u<0)return;if(u>e){c->off=now;waitDrop(id);return;}
  HANDLE h=CreateFileW(p.c_str(),GENERIC_READ,7,0,OPEN_EXISTING,0,0);if(h==INVALID_HANDLE_VALUE)return;std::string t(65536,0);DWORD g=0;ReadFile(h,&t[0],65536,&g,0);CloseHandle(h);t.resize(g);wstring d;if(t.find("\"source\":{\"subagent\"")!=std::string::npos||!jstr(t,"cwd",d))return;waitUp(id,d,tool,0,1,now-c->off);}
// pencereye bakinca is gorulmus sayilir; birden cok oturum varsa hangisine bakildigi bilinmez, bayrak daha uzun kalir
static void waitTick(){for(size_t i=waits.size();i-->0;){auto&w=waits[i];ULONGLONG id=w.id;if(GetTickCount64()-w.t>3*3600000ull){waitDrop(id);continue;}if(w.kind!=1||w.host.empty()||!hostFront(w.host)){continue;}if(++w.seen>=(sess.size()<2?6:130))waitDrop(id);}}

// --- projeyi acma --------------------------------------------------------------------------
// kurulu olanlar listelenir: editorler, klasorle acilabilen uygulamalar, terminal araclari
#ifdef __APPLE__
#include "mac/live_mac2.h"
#else
struct Op{wstring id,name,exe;int kind;}; static vector<Op> ops; // 0 editor 1 uygulama baglantisi 2 terminal araci 3 ic secenek
static bool onDisk(const wstring&p){WIN32_FIND_DATAW f;HANDLE h=FindFirstFileW(p.c_str(),&f);if(h==INVALID_HANDLE_VALUE)return false;FindClose(h);return !(f.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY);}
static wstring envS(const wchar_t*n){vector<wchar_t> b(32767);DWORD k=GetEnvironmentVariableW(n,b.data(),32767);return k&&k<32767?wstring(b.data(),k):L"";}
static wstring findCli(const wstring&n){vector<wstring> d;wstring p=envS(L"PATH"),h=envS(L"USERPROFILE"),r=envS(L"APPDATA"),l=envS(L"LOCALAPPDATA");for(size_t i=0;i<p.size();){size_t e=p.find(L';',i);if(e==wstring::npos)e=p.size();d.push_back(p.substr(i,e-i));i=e+1;}
  if(!h.empty())for(auto*q:{L"\\.local\\bin",L"\\.bun\\bin",L"\\.opencode\\bin",L"\\scoop\\shims",L"\\.cargo\\bin"})d.push_back(h+q);if(!r.empty())d.push_back(r+L"\\npm");if(!l.empty()){d.push_back(l+L"\\Microsoft\\WinGet\\Links");d.push_back(l+L"\\cursor-agent");d.push_back(l+L"\\pnpm");}
  for(auto&q:d){while(q.size()>3&&q.back()=='\\')q.pop_back();if(q.size()<4||q[1]!=':'||q[2]!='\\'||low(q).find(L"shim")!=wstring::npos&&low(q).find(L"scoop")==wstring::npos)continue;for(auto*e:{L".exe",L".cmd",L".bat"})if(onDisk(q+L"\\"+n+e))return q+L"\\"+n+e;}return L"";}
static void findOps(){ops.clear();static const struct{const wchar_t*id,*reg,*n;} E[]={{L"code",L"vscode",L"VS Code"},{L"insiders",L"vscode-insiders",L"VS Code Insiders"},{L"cursor",L"cursor",L"Cursor"},{L"windsurf",L"windsurf",L"Windsurf"},{L"antigravity",L"antigravity",L"Antigravity"},{L"kiro",L"kiro",L"Kiro"},{L"vscodium",L"vscodium",L"VSCodium"}};
  for(auto&e:E){wchar_t b[1024];DWORD n=sizeof b;if(RegGetValueW(HKEY_CLASSES_ROOT,(wstring(e.reg)+L"\\shell\\open\\command").c_str(),0,RRF_RT_REG_SZ,0,b,&n)||b[0]!='"')continue;wstring x=b+1;size_t k=x.find('"');if(k==wstring::npos)continue;x.resize(k);if(GetFileAttributesW(x.c_str())!=INVALID_FILE_ATTRIBUTES)ops.push_back({e.id,e.n,x,0});}
  static const struct{const wchar_t*id,*reg,*n,*url;} U[]={{L"claude-app",L"claude",L"Claude",L"claude://code/new?folder="},{L"codex-app",L"codex",L"Codex",L"codex://new?path="}};
  for(auto&e:U)if(!RegGetValueW(HKEY_CLASSES_ROOT,e.reg,L"URL Protocol",RRF_RT_REG_SZ,0,0,0))ops.push_back({e.id,e.n,e.url,1});
  static const wchar_t*C[][2]={{L"claude",L"Claude (terminal)"},{L"codex",L"Codex (terminal)"},{L"gemini",L"Gemini CLI"},{L"opencode",L"OpenCode"},{L"copilot",L"Copilot CLI"},{L"cursor-agent",L"Cursor CLI"},{L"qwen",L"Qwen Code"},{L"aider",L"Aider"},{L"amp",L"Amp"},{L"crush",L"Crush"},{L"droid",L"Factory Droid"},{L"kimi",L"Kimi"}};
  for(auto&e:C){wstring x=findCli(e[0]);if(!x.empty())ops.push_back({wstring(e[0])+L"-cli",e[1],x,2});}
  ops.push_back({L"term",T_(L"Terminal",L"Terminal"),L"",3});ops.push_back({L"dir",T_(L"Klasör",L"Folder"),L"",3});ops.push_back({L"off",T_(L"Kapalı",L"Off"),L"",3});}
static void openTerm(const wstring&d,const wstring&exe){wstring sys;{wchar_t b[MAX_PATH];GetSystemDirectoryW(b,MAX_PATH);sys=b;}wstring w=envS(L"LOCALAPPDATA"),c=sys+L"\\cmd.exe",k=L"/k \"\""+exe+L"\"\"";if(!w.empty())w+=L"\\Microsoft\\WindowsApps\\wt.exe";
  if(!w.empty()&&onDisk(w)&&(INT_PTR)ShellExecuteW(0,L"open",w.c_str(),(L"-d ."+(exe.empty()?L"":L" \""+c+L"\" /k \""+exe+L"\"")).c_str(),d.c_str(),SW_SHOWNORMAL)>32)return;
  if(exe.empty())ShellExecuteW(0,L"open",(sys+L"\\WindowsPowerShell\\v1.0\\powershell.exe").c_str(),0,d.c_str(),SW_SHOWNORMAL);else ShellExecuteW(0,L"open",c.c_str(),k.c_str(),d.c_str(),SW_SHOWNORMAL);}
#endif
static wstring urlEnc(const wstring&s){wstring o;for(unsigned char c:u8s(s)){if(isalnum(c)||c=='-'||c=='_'||c=='.'||c=='~')o+=(wchar_t)c;else{wchar_t b[4];swprintf(b,4,L"%%%02X",c);o+=b;}}return o;}
static int opNow(){if(ops.empty())findOps();for(size_t i=0;i<ops.size();i++)if(openBy==ops[i].id)return (int)i;return 0;}
static void openDir(const wstring&d){
#ifdef KOYTEST
  if(getenv("KOYAC")){if(FILE*f=fopen("ac.txt","a")){if(ops.empty())findOps();fprintf(f,"%s | %s\n",u8s(ops[opNow()].id).c_str(),u8s(d).c_str());fclose(f);}return;}
#endif
  DWORD a=GetFileAttributesW(d.c_str());if(a==INVALID_FILE_ATTRIBUTES||!(a&FILE_ATTRIBUTE_DIRECTORY))return;const Op o=ops[opNow()];wstring id=o.id;
#ifdef __APPLE__
  if(o.kind==0){mac_openWith(w_path(o.exe),w_path(d));return;}
#else
  if(o.kind==0){ShellExecuteW(0,L"open",o.exe.c_str(),(L"\""+d+L"\"").c_str(),0,SW_SHOWNORMAL);return;}
#endif
  if(o.kind==1){ShellExecuteW(0,L"open",(o.exe+urlEnc(OS_(d,w_u16(w_path(d))))).c_str(),0,0,SW_SHOWNORMAL);return;}
  if(o.kind==2){openTerm(d,o.exe);return;}
  if(id==L"term"){openTerm(d,L"");return;}
  ShellExecuteW(0,L"explore",d.c_str(),0,0,SW_SHOWNORMAL);}
static void waitGo(ULONGLONG id){for(auto&w:waits)if(w.id==id){Wait q=w;waitDrop(id);
#ifdef __APPLE__
    if(!mac_activate(w_ids(q.host))){
#else
    HWND h=hostWin(q.host);if(h){if(IsIconic(h))ShowWindow(h,SW_RESTORE);SetForegroundWindow(h);}else{
#endif
      if(openBy==L"off")ShellExecuteW(0,L"explore",q.dir.c_str(),0,0,SW_SHOWNORMAL);else openDir(q.dir);}return;}}
static const Wait* waitAt(int house){const Wait*b=0;for(auto&w:waits)if(houseOf(repoOf(w.dir))==house&&(!b||w.kind>b->kind||(w.kind==b->kind&&w.t>b->t)))b=&w;return b;}
// ev: once bekleyen is, yoksa proje. -2: pano (evi olmayan projelerin bekleyenleri)
static void houseGo(int i){const Wait*w=waitAt(i==-2?-1:i);if(w){waitGo(w->id);return;}if(i>=0&&i<(int)houses.size()&&houses[i].repo>=0&&openBy!=L"off")openDir(rdir(repos[houses[i].repo]));}

// --- unutulan isler: commit edilmemis dosya, gonderilmemis commit ----------------------------
static const long long DAY=86400; static wstring gitExe; static volatile LONG gitBusy=0; struct GRes{wstring path;int ahead,dirty;long long dnew;}; static vector<GRes> gres;
static bool forgot(const Repo&r){long long n=_time64(0);return (r.ahead>0&&n-r.act>1800)||(r.dirty>0&&r.dnew&&n-r.dnew>7200&&n-r.dnew<30*DAY);}
static bool vined(const Repo&r){return (cleanT>0&&r.path==cleanP)||oldRepo(r);}
static bool marksUp(){vector<u8> v(PLOT_N),m(PLOT_N);for(auto&r:repos)if(r.plot>=0){v[r.plot]=markOn&&vined(r);m[r.plot]=markOn&&forgot(r);}if(v==vineH&&m==markH)return false;vineH=v;markH=m;return true;}
static wstring gitText(const Repo&r){wstring s;if(r.ahead>0)s=std::to_wstring(r.ahead)+T_(L" commit gönderilmedi",r.ahead==1?L" commit not pushed":L" commits not pushed");if(r.dirty>0)s+=(s.empty()?L"":L" · ")+std::to_wstring(r.dirty)+T_(L" dosya commit bekliyor",r.dirty==1?L" file not committed":L" files not committed");return s;}
#ifdef __APPLE__
#include "mac/live_mac3.h"
#else
static wstring findGit(){wchar_t b[32767];DWORD n=GetEnvironmentVariableW(L"PATH",b,32767);wstring p=n&&n<32767?b:L"";size_t i=0;while(i<p.size()){size_t e=p.find(L';',i);if(e==wstring::npos)e=p.size();wstring d=p.substr(i,e-i);i=e+1;if(d.size()>3&&d[1]==':'&&d[2]=='\\'){wstring f=d+(d.back()=='\\'?L"git.exe":L"\\git.exe");if(GetFileAttributesW(f.c_str())!=INVALID_FILE_ATTRIBUTES)return f;}}
  n=GetEnvironmentVariableW(L"ProgramFiles",b,32767);if(n&&n<32767){wstring f=wstring(b)+L"\\Git\\cmd\\git.exe";if(GetFileAttributesW(f.c_str())!=INVALID_FILE_ATTRIBUTES)return f;}return L"";}
static bool runGit(const wstring&dir,const wchar_t*args,std::string&out){out.clear();SECURITY_ATTRIBUTES sa={sizeof sa,0,TRUE};HANDLE r,w;if(!CreatePipe(&r,&w,&sa,0))return false;SetHandleInformation(r,HANDLE_FLAG_INHERIT,0);HANDLE nul=CreateFileW(L"NUL",GENERIC_READ|GENERIC_WRITE,3,&sa,OPEN_EXISTING,0,0);
  STARTUPINFOW si={sizeof si};si.dwFlags=STARTF_USESTDHANDLES;si.hStdInput=nul;si.hStdOutput=w;si.hStdError=nul;PROCESS_INFORMATION pi;wstring c=L"\""+gitExe+L"\" --no-optional-locks -c core.fsmonitor=false -C \""+dir+L"\" "+args;vector<wchar_t> cl(c.begin(),c.end());cl.push_back(0);
  bool ok=CreateProcessW(gitExe.c_str(),cl.data(),0,0,TRUE,CREATE_NO_WINDOW|IDLE_PRIORITY_CLASS,0,0,&si,&pi)!=0;CloseHandle(w);CloseHandle(nul);if(!ok){CloseHandle(r);return false;}ULONGLONG t=GetTickCount64();bool end=false;
  while(!end){DWORD a=0;if(!PeekNamedPipe(r,0,0,0,&a,0))break;if(a){char b[4096];DWORD g=0;if(!ReadFile(r,b,sizeof b,&g,0))break;out.append(b,g);}else{if(WaitForSingleObject(pi.hProcess,40)==WAIT_OBJECT_0&&(!PeekNamedPipe(r,0,0,0,&a,0)||!a))end=true;}if(GetTickCount64()-t>30000||out.size()>(1<<20)){TerminateProcess(pi.hProcess,1);ok=false;break;}}
  WaitForSingleObject(pi.hProcess,2000);DWORD code=1;GetExitCodeProcess(pi.hProcess,&code);CloseHandle(pi.hProcess);CloseHandle(pi.hThread);CloseHandle(r);return ok&&code==0;}
#endif
static DWORD WINAPI gitT(void*q){auto*v=(vector<wstring>*)q;SetThreadPriority(GetCurrentThread(),THREAD_MODE_BACKGROUND_BEGIN);if(gitExe.empty())gitExe=findGit();vector<GRes> o;if(!gitExe.empty())for(auto&p:*v){GRes g={p,0,0,0};wstring d=p.substr(0,p.size()-5);std::string cfg,s;readFrom(p+L"\\config",0,cfg);
    // depo kendi filtre programini tanimliyorsa status calistirilmaz: taramada rastlanan bir depo program baslatamasin
    std::string cw;readFrom(p+L"\\config.worktree",0,cw);cfg+=cw;for(auto&c:cfg)c=(char)tolower(c);bool safe=cfg.find("[filter")==std::string::npos&&cfg.find("[include")==std::string::npos&&cfg.find("promisor")==std::string::npos;
    if(safe&&runGit(d,L"status --porcelain -z -unormal --ignore-submodules=all",s))for(size_t i=0;i<s.size();){size_t e=s.find('\0',i);if(e==std::string::npos)e=s.size();if(e-i>3){g.dirty++;if(g.dirty<=400){WIN32_FILE_ATTRIBUTE_DATA a;wstring f=d+L"\\"+u16(s.substr(i+3,e-i-3));if(GetFileAttributesExW(f.c_str(),GetFileExInfoStandard,&a)){long long m=(long long)((((ULONGLONG)a.ftLastWriteTime.dwHighDateTime<<32)|a.ftLastWriteTime.dwLowDateTime)/10000000)-11644473600ll;g.dnew=(std::max)(g.dnew,m);}}if(s[i]=='R'||s[i]=='C'){e=s.find('\0',e+1);if(e==std::string::npos)e=s.size();}}i=e+1;}
    if(safe&&cfg.find("[remote")!=std::string::npos&&runGit(d,L"rev-list --count HEAD --not --remotes",s))g.ahead=atoi(s.c_str());o.push_back(g);}
  delete v;EnterCriticalSection(&cs);gres.swap(o);LeaveCriticalSection(&cs);PostMessageW(hMain,WM_APP+4,0,0);InterlockedExchange(&gitBusy,0);return 0;}
// yalnizca evi olan projeler; bir sey degistiyse ya da 10 dakikada bir
static void gitTick(){if(!markOn||gitBusy)return;ULONGLONG now=GetTickCount64();auto*v=new vector<wstring>;for(auto&r:repos){if(!r.up||r.plot<0)continue;ULONGLONG s=sigOf(r.path+L"\\index")*3+sigOf(r.path+L"\\refs\\remotes\\origin")*5+r.sig;bool mk=r.ahead>0||r.dirty>0;if(!r.gt||now-r.gt>600000||(s!=r.gs&&now-r.gt>(mk?10000u:120000u))){r.gs=s;r.gt=now;v->push_back(r.path);}}
  if(v->empty()||InterlockedExchange(&gitBusy,1)){delete v;return;}HANDLE h=CreateThread(0,0,gitT,v,0,0);if(h)CloseHandle(h);else{delete v;gitBusy=0;}}
static void onGit(){EnterCriticalSection(&cs);vector<GRes> v;v.swap(gres);LeaveCriticalSection(&cs);for(auto&g:v)for(auto&r:repos)if(r.path==g.path){r.ahead=g.ahead;r.dirty=g.dirty;r.dnew=g.dnew;}if(marksUp()&&hV)rebuild();ui_dirty();}
// --- yazilan kod: yeni commit'lerde degisen satirlar. 20 satir 1 emek, commit basina en cok 25 ------------
struct CJob{wstring path;std::string sha;int pts,lines;}; static vector<CJob> codeQ,codeR; static volatile LONG codeBusy=0;
static void codeAdd(const Repo&r,long long since){CJob j={r.path,"",0,0};std::string s;int n=0;for(auto&f:logsOf(r.path)){if(!readFrom(f,0,s))continue;for(size_t i=0;i<s.size();){size_t e=s.find('\n',i);if(e==std::string::npos)e=s.size();size_t a=s.find(' ',i),b=a==std::string::npos?a:s.find(' ',a+1),t=s.find('\t',i);
      if(b<e&&t<e&&b-a>39&&b-a<70&&n<20){std::string h=s.substr(a+1,b-a-1);size_t z=s.rfind(' ',t),q=z==std::string::npos?z:s.rfind(' ',z-1);const char*m=s.c_str()+t+1;if(h.find_first_not_of("0123456789abcdef")==std::string::npos&&q!=std::string::npos&&q>=i&&_atoi64(s.c_str()+q+1)>since&&!strncmp(m,"commit",6)&&strncmp(m,"commit (amend)",14)&&strncmp(m,"commit (merge)",14)){j.sha+=" "+h;n++;}}i=e+1;}}
  if(n)codeQ.push_back(j);}
static DWORD WINAPI codeT(void*q){auto*v=(vector<CJob>*)q;SetThreadPriority(GetCurrentThread(),THREAD_MODE_BACKGROUND_BEGIN);if(gitExe.empty())gitExe=findGit();for(auto&j:*v){std::string cfg,s;readFrom(j.path+L"\\config",0,cfg);for(auto&c:cfg)c=(char)tolower(c);
    if(gitExe.empty()||cfg.find("[include")!=std::string::npos||cfg.find("promisor")!=std::string::npos||!runGit(j.path.substr(0,j.path.size()-5),(L"show --no-ext-diff --no-textconv --numstat --format=tformat:@"+u16(j.sha)).c_str(),s))continue;
    int c=0;auto end=[&]{j.pts+=(std::min)(25,c/20);j.lines+=c;c=0;};for(size_t i=0;i<s.size();){size_t e=s.find('\n',i);if(e==std::string::npos)e=s.size();std::string l=s.substr(i,e-i);i=e+1;if(l=="@"){end();continue;}int a,b;
      if(sscanf(l.c_str(),"%d\t%d\t",&a,&b)==2&&l.find(".lock")==std::string::npos&&l.find("-lock.")==std::string::npos&&l.find("node_modules/")==std::string::npos)c=(std::min)(1000000,c+(std::min)(a+b,100000));}end();}
  EnterCriticalSection(&cs);for(auto&j:*v)codeR.push_back(j);LeaveCriticalSection(&cs);delete v;InterlockedExchange(&codeBusy,0);PostMessageW(hMain,WM_APP+8,0,0);return 0;}
static void codeTick(){if(codeQ.empty()||gitBusy||InterlockedExchange(&codeBusy,1))return;auto*v=new vector<CJob>;v->swap(codeQ);HANDLE h=CreateThread(0,0,codeT,v,0,0);if(h)CloseHandle(h);else{delete v;codeBusy=0;}}
static void onCode(){EnterCriticalSection(&cs);vector<CJob> v;v.swap(codeR);LeaveCriticalSection(&cs);int sum=0;for(auto&j:v)for(auto&r:repos)if(r.path==j.path&&j.pts>0&&r.man>=0){give(r,j.pts);sum+=j.pts;floatMsg(r.name+L" · "+std::to_wstring(j.lines)+T_(L" satır  +",L" lines  +")+std::to_wstring(j.pts),0xbff08a);}if(sum){rankRepos();award(sum);}}
// --- elle repo ekleme ----------------------------------------------------------------------
static wstring addMsg; static bool addBad=false; static ULONGLONG addT=0; static volatile LONG picking=0;
static bool isDir(const wstring&p){DWORD a=GetFileAttributesW(p.c_str());return a!=INVALID_FILE_ATTRIBUTES&&(a&FILE_ATTRIBUTE_DIRECTORY);}
// secilen klasorun ya da ustundekilerin .git'i; ek calisma agaclari (worktree) ana depoya baglanir
static wstring gitOf(wstring d){while(d.size()>3&&d.back()=='\\')d.pop_back();if(d.size()>5&&!_wcsicmp(d.c_str()+d.size()-5,L"\\.git"))d.resize(d.size()-5);
  for(int k=0;k<40;k++){wstring g=d.back()=='\\'?d+L".git":d+L"\\.git";if(isDir(g))return GetFileAttributesW((g+L"\\HEAD").c_str())!=INVALID_FILE_ATTRIBUTES?g:L"";std::string s;if(readFrom(g,0,s)&&!s.compare(0,8,"gitdir: ")){wstring t=low(u16(s.substr(8,s.find_first_of("\r\n")-8))),o=u16(s.substr(8,s.find_first_of("\r\n")-8));size_t i=t.find(L"\\.git\\worktrees\\");if(i!=wstring::npos){o.resize(i+5);for(auto&c:o)if(c=='/')c='\\';return isDir(o)?o:L"";}return L"";}
    size_t i=d.find_last_of('\\');if(i==wstring::npos||i+1>=d.size()||d.size()<=3)break;wstring u=d.substr(0,i);if(u.size()==2)u+=L"\\";if(u.size()<3||u==d)break;d=u;}return L"";}
static void say(const wstring&s,bool bad){addMsg=s;addBad=bad;addT=GetTickCount64();ui_dirty();}
static void repoAdd(const wstring&dir){wstring g=gitOf(dir);if(g.empty()){say(T_(L"Bu klasörde git projesi bulamadım. İçinde .git olan klasörü seçmelisin.",L"No git project in that folder. Pick the folder that contains .git."),true);return;}if(scanning||!instT){say(T_(L"Tarama sürüyor, birazdan yeniden dene.",L"Still scanning, try again in a moment."),true);return;}
  long long now=_time64(0);Repo*r=0;for(auto&q:repos)if(!_wcsicmp(q.path.c_str(),g.c_str()))r=&q;
  if(r&&std::find(rank_.begin(),rank_.end(),(int)(r-&repos[0]))!=rank_.end()&&r->man>0){say(r->name+T_(L" zaten listede.",L" is already on the list."),false);return;}
  if(r){bool in=std::find(rank_.begin(),rank_.end(),(int)(r-&repos[0]))!=rank_.end();if(r->man<0)r->last=now;r->man=1;if(in){say(r->name+T_(L" zaten listede.",L" is already on the list."),false);save();return;}}
  else{Repo n;n.path=g;n.name=nameOf(g);if(n.name.empty()||n.name.back()==':')n.name=g.substr(0,2);n.man=1;n.net=isNet(g);n.up=true;int c,m;long long l;readRepo(n,0,c,m,l);n.hist=c;n.act=l;n.last=now;repos.push_back(n);r=&repos.back();}
  wstring nm=r->name;rankRepos();if(hV)rebuild();save();say(nm+T_(L" eklendi. Bundan sonraki commit'leri sayılacak.",L" added. Commits count from now on."),false);}
static void repoHide(int i){if(i<0||i>=(int)repos.size())return;auto&r=repos[i];r.man=-1;wstring nm=r.name;rankRepos();if(hV)rebuild();save();say(nm+T_(L" listeden çıktı. \"Repo ekle\" ile geri getirebilirsin.",L" was taken off the list. Use Add repo to bring it back."),false);}
#ifdef __APPLE__
static void repoPick(HWND o){if(InterlockedExchange(&picking,1))return;mac_pick(o,u8s(T_(L"Git projenin klasörünü seç",L"Choose your git project folder")),[](const std::string&p){picking=0;if(!p.empty())PostMessageW(hMain,WM_APP+6,0,(LPARAM)new wstring(w_wpath(p)));});}
#else
static DWORD WINAPI pickT(void*o){CoInitializeEx(0,COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);IFileOpenDialog*d=0;if(SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog,0,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&d)))){DWORD f=0;d->GetOptions(&f);d->SetOptions(f|FOS_PICKFOLDERS|FOS_FORCEFILESYSTEM|FOS_PATHMUSTEXIST);d->SetTitle(T_(L"Git projenin klasörünü seç",L"Choose your git project folder"));IShellItem*i=0;if(SUCCEEDED(d->Show((HWND)o))&&SUCCEEDED(d->GetResult(&i))){LPWSTR p=0;if(SUCCEEDED(i->GetDisplayName(SIGDN_FILESYSPATH,&p))){PostMessageW(hMain,WM_APP+6,0,(LPARAM)new wstring(p));CoTaskMemFree(p);}i->Release();}d->Release();}CoUninitialize();InterlockedExchange(&picking,0);return 0;}
static void repoPick(HWND o){if(InterlockedExchange(&picking,1))return;HANDLE h=CreateThread(0,0,pickT,o,0,0);if(h)CloseHandle(h);else picking=0;}
#endif
// ag surucusundeki depolar: ulasilabilir mi, arka planda bakilir ki kopuk bir surucu koyu dondurmasin
static vector<std::pair<wstring,bool>> netR; static volatile LONG netBusy=0;
static DWORD WINAPI netT(void*q){auto*v=(vector<std::pair<wstring,bool>>*)q;for(auto&p:*v)p.second=isDir(p.first);EnterCriticalSection(&cs);netR.swap(*v);LeaveCriticalSection(&cs);delete v;PostMessageW(hMain,WM_APP+7,0,0);InterlockedExchange(&netBusy,0);return 0;}
static void netTick(){static ULONGLONG t=0;ULONGLONG n=GetTickCount64();if((t&&n-t<30000)||netBusy)return;t=n;auto*v=new vector<std::pair<wstring,bool>>;for(auto&r:repos)if(r.net)v->push_back({r.path,false});if(v->empty()){delete v;return;}netBusy=1;HANDLE h=CreateThread(0,0,netT,v,0,0);if(h)CloseHandle(h);else{delete v;netBusy=0;}}
static void onNet(){EnterCriticalSection(&cs);vector<std::pair<wstring,bool>> v;v.swap(netR);LeaveCriticalSection(&cs);for(auto&p:v)for(auto&r:repos)if(r.path==p.first)r.up=p.second;}
// sarmasikli eve yeni commit gelince iki koylu gidip temizler
static void cleanStart(const wstring&p){cleanP=p;cleanT=14;int h=-1;for(size_t i=0;i<houses.size();i++)if(houses[i].repo>=0&&repos[houses[i].repo].path==p)h=(int)i;if(h<0)return;int X=houses[h].x,k=0;while(k<2){Npc*b=0;for(auto&n:npc)if(!n.kind&&(n.own==1||(!n.own&&n.v<3))&&!n.busy&&n.act!=A_HOME&&(!b||fabsf(n.x-X)<fabsf(b->x-X)))b=&n;if(!b)break;b->busy=true;b->carry=false;if(b->seat>=0){seats[b->seat]=0;b->seat=-1;}b->fs=-1;go(*b,(float)(X+(k?22:-22)),HH-9.f,A_HAMMER,0);k++;}}
static void cleanTick(float dt){if(cleanT<=0)return;cleanT-=dt;for(size_t i=0;i<houses.size();i++)if(houses[i].repo>=0&&repos[houses[i].repo].path==cleanP){static float a=0;a+=dt;const Spr&s=SPR[houses[i].spr];while(a>.12f){a-=.12f;part(1,(float)(houses[i].x+ri(-s.w/3,s.w/3)),(float)(HH-20-ri(0,s.h*2/3)),rf()*16-8,14+rf()*10,2.2f,rnd()%2?0x5a9a42:0x86b83a);}}
  if(cleanT<=0){cleanT=0;if(marksUp())rebuild();if(fState!=1)cheerT=2.6f;}}

// --- guncelleme: gunde bir kez GitHub'daki son surume bakar; indirilen dosyanin ozeti dogrulanir --------
static LONG updSt=0; // 0 yok 1 bakiyor 2 hazir 3 indiriyor 4 hata 5 indirildi
static wstring updVer; static bool updMan=false;
#ifdef __APPLE__
static bool http(const wstring&url,std::string&o,size_t cap){return mac_http(u8s(url),o,cap);}
#else
static bool http(const wstring&url,std::string&o,size_t cap){URL_COMPONENTS u={sizeof u};wchar_t host[256],path[2048];u.lpszHostName=host;u.dwHostNameLength=256;u.lpszUrlPath=path;u.dwUrlPathLength=2048;if(!WinHttpCrackUrl(url.c_str(),0,0,&u))return false;bool tls=u.nScheme==INTERNET_SCHEME_HTTPS;
#ifndef KOYTEST
  if(!tls)return false;
#endif
  HINTERNET s=WinHttpOpen(L"DeskHamlet",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,0,0,0);if(!s)return false;WinHttpSetTimeouts(s,15000,15000,20000,30000);HINTERNET c=WinHttpConnect(s,host,u.nPort,0),r=c?WinHttpOpenRequest(c,L"GET",path,0,0,0,tls?WINHTTP_FLAG_SECURE:0):0;bool ok=false;
  if(r&&WinHttpSendRequest(r,L"Accept: */*\r\n",(DWORD)-1,0,0,0,0)&&WinHttpReceiveResponse(r,0)){DWORD st=0,n=4;WinHttpQueryHeaders(r,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,0,&st,&n,0);if(st==200){ok=true;o.clear();for(;;){DWORD a=0,g=0;if(!WinHttpQueryDataAvailable(r,&a)){ok=false;break;}if(!a)break;size_t z=o.size();if(z+a>cap){ok=false;break;}o.resize(z+a);if(!WinHttpReadData(r,&o[z],a,&g)){ok=false;break;}o.resize(z+g);}}}
  if(r)WinHttpCloseHandle(r);if(c)WinHttpCloseHandle(c);WinHttpCloseHandle(s);return ok;}
static wstring sha256(const std::string&d){BCRYPT_ALG_HANDLE a;BYTE h[32];if(BCryptOpenAlgorithmProvider(&a,BCRYPT_SHA256_ALGORITHM,0,0))return L"";bool ok=!BCryptHash(a,0,0,(PUCHAR)d.data(),(ULONG)d.size(),h,32);BCryptCloseAlgorithmProvider(a,0);wstring o;if(ok)for(BYTE b:h){wchar_t t[3];swprintf(t,3,L"%02x",b);o+=t;}return o;}
#endif
static bool newer(const wstring&a,const wchar_t*b){int x[3]={},y[3]={};if(swscanf(a.c_str(),L"%d.%d.%d",x,x+1,x+2)<2)return false;swscanf(b,L"%d.%d.%d",y,y+1,y+2);for(int i=0;i<3;i++)if(x[i]!=y[i])return x[i]>y[i];return false;}
static wstring updFile(){return DIR+L"\\DeskHamlet.new.exe";}
static wstring nV,nU,nS;
static DWORD WINAPI updT(void*get){std::string s;LONG r=4;
  if(!get){wstring base=L"https://api.github.com/repos/bugrahnd/desk-hamlet/releases/latest",pre=L"https://github.com/bugrahnd/desk-hamlet/releases/download/";
#ifdef KOYTEST
    {wchar_t b[256];if(GetEnvironmentVariableW(L"KOYGUNC",b,256)){base=b;pre=L"http://127.0.0.1:";}}
#endif
    if(http(base,s,4<<20)){wstring t,u,g;r=0;size_t a=s.find("\"name\":\"DeskHamlet.exe\"");if(jstr(s,"tag_name",t)&&t.size()>1&&t[0]=='v'&&newer(t.substr(1),VER)){nV=t.substr(1);nU=nS=L"";if(OS_(true,false)&&a!=std::string::npos&&jstr(s,"digest",g,a)&&jstr(s,"browser_download_url",u,a)&&!u.compare(0,pre.size(),pre)&&!g.compare(0,7,L"sha256:")&&g.size()==71){nU=u;nS=g.substr(7);}r=2;}}}
#ifndef __APPLE__
  else if(http(nU,s,64<<20)&&s.size()>100000&&s[0]=='M'&&s[1]=='Z'&&sha256(s)==nS){HANDLE h=CreateFileW(updFile().c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);DWORD n=0;if(h!=INVALID_HANDLE_VALUE){bool ok=WriteFile(h,s.data(),(DWORD)s.size(),&n,0)&&n==s.size();CloseHandle(h);if(ok)r=5;}}
#endif
  PostMessageW(hMain,WM_APP+5,r,0);return 0;}
static void updCheck(bool man){if(updSt==1||updSt==3||updSt==5)return;updMan=man;updDay=kk();updSt=1;HANDLE h=CreateThread(0,0,updT,0,0,0);if(h)CloseHandle(h);else updSt=4;ui_dirty();}
static void updGet(){if(updSt!=2&&!(updSt==4&&!nV.empty()))return;if(nU.empty()){ShellExecuteW(0,L"open",L"https://github.com/bugrahnd/desk-hamlet/releases/latest",0,0,SW_SHOWNORMAL);return;}updSt=3;HANDLE h=CreateThread(0,0,updT,(void*)1,0,0);if(h)CloseHandle(h);else updSt=4;ui_dirty();}
// calisan exe yeniden adlandirilir, yenisi yerine konur; bir adim olmazsa eskisi geri gelir
#ifdef __APPLE__
static bool updSwap(){return false;} // macOS surumu simdilik yalnizca haber verir
#else
static bool updSwap(){wchar_t b[MAX_PATH];GetModuleFileNameW(0,b,MAX_PATH);wstring me=b,old=me+L".old",t=me+L".new";DeleteFileW(old.c_str());if(!CopyFileW(updFile().c_str(),t.c_str(),FALSE))return false;if(!MoveFileExW(me.c_str(),old.c_str(),MOVEFILE_REPLACE_EXISTING)){DeleteFileW(t.c_str());return false;}if(!MoveFileExW(t.c_str(),me.c_str(),0)){MoveFileExW(old.c_str(),me.c_str(),0);DeleteFileW(t.c_str());return false;}
  DeleteFileW(updFile().c_str());save();STARTUPINFOW si={sizeof si};PROCESS_INFORMATION pi;wstring c=L"\""+me+L"\" --bg --yeni";vector<wchar_t> cl(c.begin(),c.end());cl.push_back(0);if(!CreateProcessW(me.c_str(),cl.data(),0,0,FALSE,0,0,0,&si,&pi)){DeleteFileW(me.c_str());MoveFileExW(old.c_str(),me.c_str(),0);return false;}CloseHandle(pi.hProcess);CloseHandle(pi.hThread);return true;}
#endif
static void onUpd(int r){updSt=r;if(r==2){updVer=nV;if(!updMan&&updSeen!=nV&&fState!=1){updSeen=nV;save();tray(NIM_MODIFY,(L"Desk Hamlet "+nV+T_(L" hazır",L" is ready")).c_str(),T_(L"Güncellemek için tıkla.",L"Click to update."));ballUpd=true;}}
  else if(r==5){if(updSwap()){DestroyWindow(hMain);return;}DeleteFileW(updFile().c_str());updSt=4;ShellExecuteW(0,L"open",L"https://github.com/bugrahnd/desk-hamlet/releases/latest",0,0,SW_SHOWNORMAL);}
  ui_dirty();}
// onceki guncellemeden kalan eski exe
#ifdef __APPLE__
static void oldExe(){}
#else
static void oldExe(){wchar_t b[MAX_PATH];GetModuleFileNameW(0,b,MAX_PATH);DeleteFileW((wstring(b)+L".old").c_str());}
#endif
