// odakta bildirim susturma: Windows'un "rahatsiz etmeyin" modu tur surerken acilir, molada, duraklatinca ve cikista geri alinir.
// Arayuz belgelenmemis; once okunur, beklenen yanit gelmezse hicbir sey degistirilmez ve odak normal surer.
#ifdef __APPLE__
static void quietSync(){} static void quietOff(){}
#else
struct IQuiet:IUnknown{virtual HRESULT __stdcall get(LPWSTR*)=0;virtual HRESULT __stdcall put(LPCWSTR)=0;};
static const wchar_t*Q_OFF=L"Microsoft.QuietHoursProfile.Unrestricted",*Q_PRI=L"Microsoft.QuietHoursProfile.PriorityOnly";
struct QJob{bool on;int r;volatile LONG ref;}; // r: 0 olmadi, 1 degisti, 2 gerek yoktu
static int qRun(bool on){
#ifdef KOYTEST
  if(getenv("KOYSAHTE")){char b[8]={};if(FILE*f=fopen("mod.txt","r")){fgets(b,8,f);fclose(f);}if(b[0]!='0'&&b[0]!='1')return 0;if((b[0]=='1')==on)return 2;if(FILE*f=fopen("mod.txt","w")){fputs(on?"1":"0",f);fclose(f);}return 1;}
#endif
  static const GUID C={0xf53321fa,0x34f8,0x4b7f,{0xb9,0xa3,0x36,0x18,0x77,0xcb,0x94,0xcf}},I={0x6bff4732,0x81ec,0x4ffb,{0xae,0x67,0xb6,0xc1,0xbc,0x29,0x63,0x1f}};
  IQuiet*q=0;if(FAILED(CoCreateInstance(C,0,CLSCTX_ALL,I,(void**)&q))||!q)return 0;
  auto is=[&](const wchar_t*w){LPWSTR s=0;bool b=SUCCEEDED(q->get(&s))&&s&&!wcscmp(s,w);CoTaskMemFree(s);return b;};const wchar_t*a=on?Q_OFF:Q_PRI,*b=on?Q_PRI:Q_OFF;int r=0;
  if(is(a)){if(SUCCEEDED(q->put(b))){for(int k=0;k<10&&!(r=is(b));k++)Sleep(50);}}
  else{LPWSTR s=0;if(SUCCEEDED(q->get(&s))&&s&&!wcsncmp(s,Q_OFF,28))r=2;CoTaskMemFree(s);}
  q->Release();return r;}
static DWORD WINAPI qT(void*p){QJob*j=(QJob*)p;if(SUCCEEDED(CoInitializeEx(0,COINIT_MULTITHREADED))){j->r=qRun(j->on);CoUninitialize();}if(!InterlockedDecrement(&j->ref))delete j;return 0;}
// ayri is parcacigi: Windows yanit vermezse koy en cok 2 saniye bekler
static int quiet_(bool on){QJob*j=new QJob{on,0,2};HANDLE h=CreateThread(0,0,qT,j,0,0);if(!h){delete j;return 0;}int r=WaitForSingleObject(h,2000)==WAIT_OBJECT_0?j->r:0;CloseHandle(h);if(!InterlockedDecrement(&j->ref))delete j;return r;}
static void quietOff(){if(!qOn||shotN>=0)return;if(quiet_(false)){qOn=false;save();}}
static void quietSync(){if(shotN>=0)return;static bool was=false;bool want=qOpt&&fState==1&&!fHold;if(want==was){if(!want)quietOff();return;}was=want;if(!want){quietOff();return;}if(qOn)return;
  // kayit once yazilir: hemen ardindan elektrik kesilse bile acilista geri alinir. Kullanici modu kendi actiysa dokunulmaz
  qOn=true;save();int r=quiet_(true);qErr=!r;if(r==2){qOn=false;save();}else if(!r)quietOff();}
#endif
