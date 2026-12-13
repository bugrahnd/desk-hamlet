// Yapay zeka kodlama araclari: oturum kayitlarinin tutuldugu klasorler izlenir.
// - need doluysa: eklenen satirlardan model yanitlari sayilir (satir basina en cok 1)
// - need bossa: dosya hareketi sayilir (arac basina 5 saniyede en cok 1), bicim bilmek gerekmez
// Icerik saklanmaz, yalnizca sayilir.
#pragma once
enum Root{HOME,ROAM,LOCAL};
struct Tool{const wchar_t*name;Root root;const wchar_t*dir;const wchar_t*has;const wchar_t*ext;const char*need[3];};
#define VSC(D) {L"GitHub Copilot",ROAM,L"" D L"\\User",L"chatsessions\\",L".json|.jsonl|"},{L"Cline",ROAM,L"" D L"\\User",L"saoudrizwan.claude-dev\\tasks\\",L".json|"},{L"Roo Code",ROAM,L"" D L"\\User",L"rooveterinaryinc.roo-cline\\tasks\\",L".json|"},{L"Kilo Code",ROAM,L"" D L"\\User",L"kilocode.kilo-code\\tasks\\",L".json|"}
#define COWORK {"\"type\":\"assistant\""}
static const Tool TOOLS[]={
  // yanit sayilanlar
  {L"Claude Code",HOME,L".claude\\projects",L"",L".jsonl|",{"\"type\":\"assistant\""}},
  {L"Claude Cowork",ROAM,L"Claude\\local-agent-mode-sessions",L"\\projects\\",L".jsonl|",COWORK},
  {L"Claude Cowork",LOCAL,L"Packages\\Claude_pzs8sxrjxfjjc\\LocalCache\\Roaming\\Claude\\local-agent-mode-sessions",L"\\projects\\",L".jsonl|",COWORK},
  {L"Claude Cowork",LOCAL,L"Claude-Data\\claude_pzs8sxrjxfjjc\\local-agent-mode-sessions",L"\\projects\\",L".jsonl|",COWORK},
  {L"Codex",HOME,L".codex\\sessions",L"",L".jsonl|",{"\"role\":\"assistant\"","\"type\":\"function_call\"","\"type\":\"custom_tool_call\""}},
  {L"Antigravity",HOME,L".gemini\\antigravity\\brain",L"\\logs\\transcript.jsonl",L".jsonl|",{"\"source\":\"MODEL\""}},
  {L"Antigravity",HOME,L".gemini\\antigravity-ide\\brain",L"\\logs\\transcript.jsonl",L".jsonl|",{"\"source\":\"MODEL\""}},
  // hareketi izlenenler
  {L"Antigravity CLI",HOME,L".gemini\\antigravity-cli\\conversations",L"",L".db|.pb|"},
  {L"Gemini CLI",HOME,L".gemini\\tmp",L"\\chats\\",L".json|.jsonl|"},
  {L"Cursor",HOME,L".cursor\\projects",L"agent-transcripts\\",L".jsonl|.json|.txt|"},
  {L"Copilot CLI",HOME,L".copilot\\session-state",L"",L".jsonl|"},
  {L"Windsurf",HOME,L".codeium\\windsurf\\cascade",L"",L".pb|"},
  {L"OpenCode",HOME,L".local\\share\\opencode",L"",L".db|.json|"},
  {L"Qwen Code",HOME,L".qwen\\projects",L"",L".jsonl|.json|"},
  {L"Kimi",HOME,L".kimi\\sessions",L"",L".jsonl|"},
  {L"Factory Droid",HOME,L".factory\\sessions",L"",L".jsonl|"},
  {L"Amp",HOME,L".local\\share\\amp\\threads",L"",L".json|"},
  {L"Goose",ROAM,L"Block\\goose\\data\\sessions",L"",L".db|.jsonl|"},
#ifdef __APPLE__
  {L"Goose",HOME,L".local\\share\\goose\\sessions",L"",L".db|.jsonl|"},
#endif
  {L"Grok",HOME,L".grok\\sessions",L"",L".jsonl|"},
  {L"Kiro",HOME,L".kiro\\sessions",L"",L".json|.jsonl|"},
  {L"Kiro",ROAM,L"Kiro\\User\\globalStorage\\kiro.kiroagent",L"",L".json|.jsonl|.chat|"},
  {L"Cline",HOME,L".cline\\data\\sessions",L"",L".json|.jsonl|"},
  {L"Kilo Code",HOME,L".local\\share\\kilo",L"",L".db|.json|"},
  {L"Augment",HOME,L".augment\\sessions",L"",L".json|"},
  {L"Junie",HOME,L".junie\\sessions",L"",L".jsonl|"},
  {L"Zed",LOCAL,L"Zed\\threads",L"",L".db|"},
  {L"OpenHands",HOME,L".openhands\\conversations",L"",L".json|"},
  {L"Mistral Vibe",HOME,L".vibe\\logs\\session",L"",L".json|.jsonl|"},
  {L"Qoder",HOME,L".qoder\\projects",L"",L".jsonl|"},
  {L"CodeBuddy",HOME,L".codebuddy\\projects",L"",L".jsonl|"},
  {L"TRAE CLI",HOME,L".trae\\cli\\sessions",L"",L".json|.jsonl|"},
  {L"iFlow",HOME,L".iflow\\projects",L"",L".jsonl|"},
  {L"Pi",HOME,L".pi\\agent\\sessions",L"",L".jsonl|"},
  {L"OpenClaw",HOME,L".openclaw\\agents",L"",L".jsonl|"},
  VSC(L"Code"),VSC(L"Code - Insiders"),VSC(L"VSCodium"),VSC(L"Cursor"),VSC(L"Windsurf"),VSC(L"Antigravity"),
};
static const int TOOL_N=sizeof TOOLS/sizeof*TOOLS;
// kayit klasoru ortam degiskeniyle tasinmis olabilir: degisken, tablodaki on ek, arac
static const struct{const wchar_t*env,*pre,*name;} MOVED[]={{L"CLAUDE_CONFIG_DIR",L".claude\\",L"Claude Code"},{L"CODEX_HOME",L".codex\\",L"Codex"},{L"XDG_DATA_HOME",L".local\\share\\",0}};
// klasor basina tek izleyici; ayni klasoru paylasan araclar ayni izleyiciyi kullanir
struct Watch{wstring dir;vector<int> tools;HANDLE h=INVALID_HANDLE_VALUE;
#ifndef __APPLE__
  OVERLAPPED o={};alignas(8) BYTE buf[8192];
#endif
};
static vector<Watch*> watches; static ULONGLONG bootFt=0; struct CF{ULONGLONG h,off;int rp=-1;}; static vector<CF> cfs;
struct Seen{const wchar_t*name;int n;ULONGLONG last;}; static vector<Seen> seen; static int aiNew=0; static const wchar_t*aiName=L"";
static ULONGLONG hs(const wstring&s){ULONGLONG h=1469598103934665603ull;for(wchar_t c:s)h=(h^towlower(c))*1099511628211ull;return h;}
static Seen& seenOf(const wchar_t*n){for(auto&s:seen)if(!wcscmp(s.name,n))return s;seen.push_back({n,0,0});return seen.back();}
static void onTurn(const wchar_t*,const wstring&,const std::string&);
static bool jstr(const std::string&,const char*,wstring&,size_t); static int repoOf(const wstring&);
// oturumlarini proje klasorunun adiyla saklayan araclar: "d-githubgames" -> D:\\githubgames
static wstring enc(const wstring&s){wstring o;for(wchar_t c:s)o+=iswalnum(c)&&c<128?(wchar_t)towlower(c):L'-';size_t i=o.find_first_not_of(L'-');return i==wstring::npos?L"":o.substr(i);}
static int repoSeg(const wstring&rel){for(size_t i=0;i<rel.size();){size_t e=rel.find(L'\\',i);if(e==wstring::npos)break;wstring s=enc(rel.substr(i,e-i));i=e+1;if(s.size()>4)for(size_t k=0;k<repos.size();k++)if(enc(repos[k].path.substr(0,repos[k].path.size()-5))==s)return (int)k;}return -1;}
// oturumun calistigi repo: yeni satirlardaki klasor, yoksa dosyanin basi, yoksa klasor adi
static int repoFile(CF&c,const wstring&p,const wstring&rel,const std::string&s){wstring d;size_t i=s.rfind("\"cwd\":\"");if(i!=std::string::npos&&jstr(s,"cwd",d,i))return c.rp=repoOf(d);if(c.rp>=0)return c.rp;
  HANDLE h=CreateFileW(p.c_str(),GENERIC_READ,7,0,OPEN_EXISTING,0,0);if(h!=INVALID_HANDLE_VALUE){std::string t(65536,0);DWORD g=0;ReadFile(h,&t[0],65536,&g,0);CloseHandle(h);t.resize(g);if(jstr(t,"cwd",d,0))return c.rp=repoOf(d);}return c.rp=repoSeg(rel);}
static void aiTick(const wchar_t*name,int n,int rp=-1){if(!aiOn)return;if(rp>=0&&rp<(int)repos.size()&&repos[rp].man>=0)repos[rp].aiN+=n;Seen&s=seenOf(name);s.n+=n;s.last=GetTickCount64();aiNew+=n;aiName=s.name;lastAI=_time64(0);}
static void aiPulse(const wchar_t*name,int rp=-1){Seen&s=seenOf(name);ULONGLONG t=GetTickCount64();if(s.last&&t-s.last<5000)return;s.last=t;aiTick(name,1,rp);}
static int countLines(const std::string&s,size_t end,const Tool&t){int n=0;for(size_t i=0;i<end;){size_t e=s.find('\n',i);if(e==std::string::npos||e>end)e=end;for(auto*k:t.need)if(k){auto b=s.begin()+i,f=s.begin()+e;if(std::search(b,f,k,k+strlen(k))!=f){n++;break;}}i=e+1;}return n;}
#ifdef __APPLE__

#else
static bool arm(Watch&w){memset(&w.o,0,sizeof w.o);return ReadDirectoryChangesW(w.h,w.buf,sizeof w.buf,TRUE,FILE_NOTIFY_CHANGE_SIZE|FILE_NOTIFY_CHANGE_FILE_NAME|FILE_NOTIFY_CHANGE_LAST_WRITE,0,&w.o,0)!=0;}
#endif
// klasoru olan araclari izlemeye al; sonradan kurulanlar icin dakikada bir yeniden denenir
static void openWatches(){if(watches.empty()){FILETIME f;GetSystemTimeAsFileTime(&f);bootFt=((ULONGLONG)f.dwHighDateTime<<32)|f.dwLowDateTime;const wchar_t*ev[]={L"USERPROFILE",L"APPDATA",L"LOCALAPPDATA"};wstring base[3];for(int i=0;i<3;i++){wchar_t b[MAX_PATH];DWORD n=GetEnvironmentVariableW(ev[i],b,MAX_PATH);if(n&&n<MAX_PATH)base[i]=b;}
    auto add=[](wstring d,int i){wchar_t fp[MAX_PATH*2];DWORD z=GetFullPathNameW(d.c_str(),MAX_PATH*2,fp,0);if(z&&z<MAX_PATH*2)d=fp;Watch*w=0;for(auto*q:watches)if(!_wcsicmp(q->dir.c_str(),d.c_str()))w=q;if(!w){w=new Watch;w->dir=d;watches.push_back(w);}if(std::find(w->tools.begin(),w->tools.end(),i)==w->tools.end())w->tools.push_back(i);};
    for(int i=0;i<TOOL_N;i++){const Tool&t=TOOLS[i];if(!base[t.root].empty())add(base[t.root]+L"\\"+t.dir,i);
      if(t.root==HOME)for(auto&m:MOVED){size_t k=wcslen(m.pre);if(wcsncmp(t.dir,m.pre,k)||(m.name&&wcscmp(m.name,t.name)))continue;wchar_t b[MAX_PATH];DWORD n=GetEnvironmentVariableW(m.env,b,MAX_PATH);if(!n||n>=MAX_PATH)continue;wstring d=b;for(auto&c:d)if(c=='/')c='\\';while(d.size()>3&&d.back()=='\\')d.pop_back();if(d.size()>2&&(d[1]==':'||d[0]=='\\'))add(d+L"\\"+(t.dir+k),i);}}}
#ifdef __APPLE__
  for(auto*w:watches)if(w->h==INVALID_HANDLE_VALUE)if(void*q=mac_watch(w_path(w->dir)))w->h=(HANDLE)q;}
#else
  for(auto*w:watches)if(w->h==INVALID_HANDLE_VALUE){w->h=CreateFileW(w->dir.c_str(),FILE_LIST_DIRECTORY,7,0,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OVERLAPPED,0);if(w->h!=INVALID_HANDLE_VALUE&&!arm(*w)){CloseHandle(w->h);w->h=INVALID_HANDLE_VALUE;}}}
#endif
static void onFile(const Watch&w,const wstring&rel){wstring l=L"\\"+rel;for(auto&c:l)c=towlower(c);if(l.size()>4&&!l.compare(l.size()-4,4,L"-wal"))l.resize(l.size()-4);size_t dot=l.rfind(L'.');if(dot==wstring::npos||l.find(L'\\',dot)!=wstring::npos)return;wstring ext=l.substr(dot)+L"|";
  for(int i:w.tools){const Tool&t=TOOLS[i];if(*t.has&&l.find(t.has)==wstring::npos)continue;bool ok=false;for(const wchar_t*p=t.ext;(p=wcsstr(p,ext.c_str()))!=0;p++)ok=true;if(!ok)continue;
    if(!t.need[0]){aiPulse(t.name,repoSeg(rel));continue;}
    wstring p=w.dir+L"\\"+rel;WIN32_FILE_ATTRIBUTE_DATA a;if(!GetFileAttributesExW(p.c_str(),GetFileExInfoStandard,&a)||a.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)continue;ULONGLONG h=hs(p),sz=((ULONGLONG)a.nFileSizeHigh<<32)|a.nFileSizeLow;CF*c=0;for(auto&q:cfs)if(q.h==h)c=&q;
    // ilk kez gorulen dosya: yeni acilmis kucuk oturum bastan, eski ya da kopyalanmis buyuk gecmis sondan sayilir
    if(!c){bool fresh=(((ULONGLONG)a.ftCreationTime.dwHighDateTime<<32)|a.ftCreationTime.dwLowDateTime)>bootFt&&sz<=256*1024;cfs.push_back({h,fresh?0:sz});c=&cfs.back();}
    std::string s;if(!readFrom(p,c->off,s,&sz))continue;if(sz<c->off){c->off=sz;continue;}size_t e=s.rfind('\n');if(e==std::string::npos)continue;c->off+=e+1;int n=countLines(s,e,t);if(n)aiTick(t.name,n,repoFile(*c,p,rel,s));if(ntOn)onTurn(t.name,p,s.substr(0,e));}}
#ifdef __APPLE__
static void pollWatches(){for(auto*w:watches)if(w->h!=INVALID_HANDLE_VALUE){vector<std::string> ch;mac_changed(w->h,ch);for(auto&r:ch)onFile(*w,w_wpath(r));}}
#else
static void pollWatches(){for(auto*w:watches){if(w->h==INVALID_HANDLE_VALUE||!HasOverlappedIoCompleted(&w->o))continue;DWORD n=0;vector<wstring> ch;bool ok=GetOverlappedResult(w->h,&w->o,&n,FALSE)!=0;
    if(ok&&n)for(BYTE*p=w->buf;;){auto*f=(FILE_NOTIFY_INFORMATION*)p;wstring r(f->FileName,f->FileNameLength/2);if(f->Action!=FILE_ACTION_REMOVED&&f->Action!=FILE_ACTION_RENAMED_OLD_NAME&&std::find(ch.begin(),ch.end(),r)==ch.end())ch.push_back(r);if(!f->NextEntryOffset)break;p+=f->NextEntryOffset;}
    if(!ok||!arm(*w)){CloseHandle(w->h);w->h=INVALID_HANDLE_VALUE;}
    for(auto&r:ch)onFile(*w,r);}}
#endif
// oturumunu deponun icinde tutan araclar
static void pollRepoAgents(){static vector<CF> sig;static const struct{const wchar_t*name,*f;} L[]={{L"Aider",L".aider.chat.history.md"},{L"Crush",L".crush\\crush.db"},{L"Crush",L".crush\\crush.db-wal"}};
  for(auto&r:repos)if(r.up&&r.man>=0)for(auto&q:L){wstring p=r.path.substr(0,r.path.size()-4)+q.f;ULONGLONG s=sigOf(p);if(!s)continue;ULONGLONG h=hs(p);CF*c=0;for(auto&x:sig)if(x.h==h)c=&x;if(!c){sig.push_back({h,s});continue;}if(c->off!=s){c->off=s;aiPulse(q.name,(int)(&r-&repos[0]));}}}

// sohbet uygulamalari: yerel kayit birakmazlar. Penceresi ondeyken ve klavye/fare kullanilirken 15 saniye = 1 yanit.
// Yalnizca one gelen programin adina bakilir; pencerenin icerigi, basligi ve tuslar okunmaz.
static const struct{const wchar_t*exe,*name,*skip;} APPS[]={{L"claude.exe",L"Claude Desktop",L"Claude"},{L"chatgpt.exe",L"ChatGPT",L"Codex"},{L"codex.exe",L"ChatGPT",L"Codex"},{L"perplexity.exe",L"Perplexity",0},{L"lm studio.exe",L"LM Studio",0},{L"ollama app.exe",L"Ollama",0},{L"ollama.exe",L"Ollama",0},{L"jan.exe",L"Jan",0},{L"cherry studio.exe",L"Cherry Studio",0},{L"anythingllm.exe",L"AnythingLLM",0},{L"msty.exe",L"Msty",0}};
static int appOf(const wchar_t*path){const wchar_t*b=wcsrchr(path,L'\\');b=b?b+1:path;for(int i=0;i<(int)(sizeof APPS/sizeof*APPS);i++)if(!_wcsicmp(b,APPS[i].exe))return i;return -1;}
static void pollApps(ULONGLONG now){static ULONGLONG next=0;static int acc=0;if(now<next)return;next=now+3000;
#ifdef __APPLE__
  if(mac_idle()>20)return;std::string fa=mac_frontApp();if(fa.empty())return;int i=appOf(w_u16(fa+".exe").c_str());if(i<0)return;
#else
  LASTINPUTINFO li={sizeof li};GetLastInputInfo(&li);if(GetTickCount()-li.dwTime>20000)return;
  HWND f=GetForegroundWindow();DWORD pid=0;if(!f||!GetWindowThreadProcessId(f,&pid))return;HANDLE p=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);if(!p)return;wchar_t b[MAX_PATH*2];DWORD n=MAX_PATH*2;bool ok=QueryFullProcessImageNameW(p,0,b,&n)!=0;CloseHandle(p);if(!ok)return;int i=appOf(b);if(i<0)return;
#endif
  // ayni uygulamanin oturum kaydi zaten sayiliyorsa (or. Claude Desktop icinde Claude Code) ikinci kez sayma
  if(APPS[i].skip)for(auto&s:seen)if(wcscmp(s.name,APPS[i].name)&&!wcsncmp(s.name,APPS[i].skip,wcslen(APPS[i].skip))&&s.last&&now-s.last<120000)return;
  if(++acc>=5){acc=0;aiTick(APPS[i].name,1);}}
