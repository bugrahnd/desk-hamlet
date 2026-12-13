struct Op{wstring id,name,exe;int kind;}; static vector<Op> ops; // 0 editor 1 uygulama baglantisi 2 terminal araci 3 ic secenek
static wstring envS(const wchar_t*n){vector<wchar_t> b(32767);DWORD k=GetEnvironmentVariableW(n,b.data(),32767);return k&&k<32767?wstring(b.data(),k):L"";}
static bool runs(const wstring&p){std::string s=w_path(p);struct stat q;return !stat(s.c_str(),&q)&&S_ISREG(q.st_mode)&&!access(s.c_str(),X_OK);}
// simgeden acilan uygulamalarin PATH'i kisadir: bilinen kurulum yerlerine de bakilir
static wstring findCli(const wstring&n){vector<wstring> d;wstring h=envS(L"USERPROFILE"),p=envS(L"PATH");for(size_t i=0;i<p.size();){size_t e=p.find(L':',i);if(e==wstring::npos)e=p.size();d.push_back(p.substr(i,e-i));i=e+1;}
  for(auto*q:{L"\\opt\\homebrew\\bin",L"\\usr\\local\\bin"})d.push_back(q);if(!h.empty()){for(auto*q:{L"\\.local\\bin",L"\\.claude\\local",L"\\.bun\\bin",L"\\.opencode\\bin",L"\\.cargo\\bin",L"\\.volta\\bin",L"\\.npm-global\\bin",L"\\Library\\pnpm",L"\\bin"})d.push_back(h+q);
    WIN32_FIND_DATAW f;HANDLE q=FindFirstFileW((h+L"\\.nvm\\versions\\node\\*").c_str(),&f);if(q!=INVALID_HANDLE_VALUE){do d.push_back(h+L"\\.nvm\\versions\\node\\"+f.cFileName+L"\\bin");while(FindNextFileW(q,&f));FindClose(q);}}
  for(auto&q:d)if(q.size()>1&&q[0]=='\\'&&runs(q+L"\\"+n))return q+L"\\"+n;return L"";}
static void findOps(){ops.clear();static const struct{const wchar_t*id;const char*b;const wchar_t*n;} E[]={{L"code","com.microsoft.VSCode",L"VS Code"},{L"insiders","com.microsoft.VSCodeInsiders",L"VS Code Insiders"},{L"cursor","com.todesktop.230313mzl4w4u92",L"Cursor"},{L"windsurf","com.exafunction.windsurf",L"Windsurf"},{L"antigravity","com.google.antigravity",L"Antigravity"},{L"kiro","dev.kiro.desktop",L"Kiro"},{L"vscodium","com.vscodium",L"VSCodium"},{L"zed","dev.zed.Zed",L"Zed"}};
  for(auto&e:E){std::string a=mac_appPath(e.b);if(!a.empty())ops.push_back({e.id,e.n,w_wpath(a),0});}
  static const struct{const wchar_t*id;const char*s;const wchar_t*n,*url;} U[]={{L"claude-app","claude",L"Claude",L"claude://code/new?folder="},{L"codex-app","codex",L"Codex",L"codex://new?path="}};for(auto&e:U)if(mac_scheme(e.s))ops.push_back({e.id,e.n,e.url,1});
  static const wchar_t*C[][2]={{L"claude",L"Claude (terminal)"},{L"codex",L"Codex (terminal)"},{L"gemini",L"Gemini CLI"},{L"opencode",L"OpenCode"},{L"copilot",L"Copilot CLI"},{L"cursor-agent",L"Cursor CLI"},{L"qwen",L"Qwen Code"},{L"aider",L"Aider"},{L"amp",L"Amp"},{L"crush",L"Crush"},{L"droid",L"Factory Droid"},{L"kimi",L"Kimi"}};
  for(auto&e:C){wstring x=findCli(e[0]);if(!x.empty())ops.push_back({wstring(e[0])+L"-cli",e[1],x,2});}
  {std::string a=mac_appPath("com.apple.dt.Xcode");if(!a.empty())ops.push_back({L"xcode",L"Xcode",w_wpath(a),0});}
  ops.push_back({L"term",L"Terminal",L"",3});ops.push_back({L"dir",T_(L"Klasör",L"Folder"),L"",3});ops.push_back({L"off",T_(L"Kapalı",L"Off"),L"",3});}
static std::string shq(const std::string&s){std::string o="'";for(char c:s)if(c=='\'')o+="'\\''";else o+=c;return o+"'";}
// Terminal'e komut vermek izin istemesin diye kucuk bir .command dosyasi acilir
static void openTerm(const wstring&d,const wstring&exe){if(exe.empty()){mac_openWith(mac_appPath("com.apple.Terminal"),w_path(d));return;}
  std::string x=w_path(exe),o="#!/bin/zsh -l\ncd "+shq(w_path(d))+" || exit 1\nexport PATH="+shq(x.substr(0,x.rfind('/')))+":$PATH\nclear\n"+shq(x)+"\nexec $SHELL -l\n";wstring f=DIR+L"\\ac.command";HANDLE h=CreateFileW(f.c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);if(h==INVALID_HANDLE_VALUE)return;DWORD n;WriteFile(h,o.data(),(DWORD)o.size(),&n,0);CloseHandle(h);chmod(w_path(f).c_str(),0700);mac_openWith(mac_appPath("com.apple.Terminal"),w_path(f));}
