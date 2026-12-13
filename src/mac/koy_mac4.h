static void tray(DWORD op,const wchar_t*t,const wchar_t*m){if(shotN>=0)return;if(op==NIM_DELETE){mac_status("",true);return;}wstring s=L"Desk Hamlet · "+stageLine();if(G.built<STAGE_N)s+=wstring(T_(L"\nSıradaki: ",L"\nNext: "))+stName(G.built)+L" ("+std::to_wstring((int)(progress()*100))+L"%)";mac_status(u8s(s),false);
  if(t&&fState!=1){ballId=0;ballUpd=false;mac_notify(u8s(t),u8s(m));}}
// oturum acilinca baslama: ~/Library/LaunchAgents icinde kucuk bir plist
static wstring agentFile(){return envS(L"USERPROFILE")+L"\\Library\\LaunchAgents\\io.github.bugrahnd.deskhamlet.plist";}
static bool autoOn(){return GetFileAttributesW(agentFile().c_str())!=INVALID_FILE_ATTRIBUTES;}
static void autoSet(bool on){if(!on){DeleteFileW(agentFile().c_str());return;}std::string x=w_path(exePath);
  // indirilenler klasorunden acilan uygulamayi macOS gecici bir yerden calistirir; o yol kalici degildir
  if(x.find("/AppTranslocation/")!=std::string::npos){mac_notify(u8s(T_(L"Önce Uygulamalar'a taşı",L"Move it to Applications first")),u8s(T_(L"Desk Hamlet'i Uygulamalar klasörüne taşıyıp yeniden aç, sonra bu ayarı aç.",L"Move Desk Hamlet to the Applications folder, reopen it, then turn this on.")));return;}
  std::string e;for(char c:x)e+=c=='&'?"&amp;":c=='<'?"&lt;":std::string(1,c);std::string o="<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" \"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">\n<plist version=\"1.0\"><dict><key>Label</key><string>io.github.bugrahnd.deskhamlet</string><key>ProgramArguments</key><array><string>"+e+"</string><string>--bg</string></array><key>RunAtLoad</key><true/><key>ProcessType</key><string>Interactive</string></dict></plist>\n";
  CreateDirectoryW((envS(L"USERPROFILE")+L"\\Library\\LaunchAgents").c_str(),0);HANDLE h=CreateFileW(agentFile().c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);if(h==INVALID_HANDLE_VALUE)return;DWORD n;WriteFile(h,o.data(),(DWORD)o.size(),&n,0);CloseHandle(h);}
