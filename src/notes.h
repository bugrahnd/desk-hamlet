// Masaustune yapisan notlar. Masaustunde bos yere sag tiklaninca kucuk bir tabela cikar, tiklanan yere parsomen bir not yapistirir.
// Notlar masaustu simgeleri gibi pencerelerin altinda durur; tamamlanan not koye (ya da secilen projenin insaatina) emek verir.
// Notlar yalnizca bu bilgisayarda, koy.sav'in yanindaki notlar.sav dosyasinda durur
#pragma once
struct Pho{int id,w,h;wstring cap;Pic th;bool bad=false;RECT r={},im={};};
struct Note{int id=0;vector<Pho> ph;int x=0,y=0,w=240,h=200,col=0,st=0/*1 tamamlandi 2 silindi (geri alinabilir) 3 gitti*/,hot=0,top=0;wstring text,repo;std::string fmt/*bicim: uzunluk:bit,...*/;HWND hw=0,he=0;bool pick=false,hov=false,act=false;int alarm=0;ULONGLONG ring=0;ULONGLONG t0=0;RECT rOk={},rTag={},rCol={},rDel={},rBody={},rBar={},rPh={};};
static vector<Note*> notes; static ULONGLONG nT=0; static int nDay=0,nToday=0,nTotal=0; static bool nBad=false,nUp=false;
static const int PHO_N=6,PHO_MAX=1600; static int nId=0,pId=0; static HWND hG=0,hGe=0;
static const int N_PTS=20,N_CAP=10; static const ULONGLONG N_UNDO=5000;
enum{N_COL=1,N_DEL,N_OK,N_TAG,N_GRIP,N_RIGHT,N_BOTTOM,N_DRAG,N_BODY,N_FMT=20/*6 dugme*/,N_PHO=40,N_ROW=100};
static const u32 PAPER[]={0xf3e2b6,0xf5cd78,0xc8d898,0xb7d2da,0xedbcab}; static const int PAPER_N=5; static const u32 KEY=0xff00ff; // KEY: kesik kose
static void notePlace(Note*n); static void noteTouch(){nT=GetTickCount64();}
static int noteOpen_(){int n=0;for(auto*q:notes)n+=q->st==0;return n;}
static int noteDoneToday(){return nDay==today()?nToday:0;}
static bool blank(const wstring&s){for(wchar_t c:s)if(c>32&&c!=0xa0)return false;return true;}
static Note*noteOf(HWND h){for(auto*n:notes)if(n->hw==h)return n;return 0;}
static Repo*noteRepo(const Note*n){if(n->repo.empty())return 0;for(auto&r:repos)if(r.path==n->repo&&r.man>=0)return &r;return 0;}
static wstring phoPath(int id){return DIR+L"\\resimler\\r"+std::to_wstring(id)+L".png";}
static bool noteEmpty(const Note*n){return blank(n->text)&&n->ph.empty();}
static std::string esc(const wstring&s){std::string o;for(char c:u8s(s))if(c=='\\')o+="\\\\";else if(c=='\n')o+="\\n";else if(c=='\t')o+="\\t";else if(c!='\r')o+=c;return o;}
static wstring unesc(const std::string&s){std::string o;for(size_t i=0;i<s.size();i++)if(s[i]=='\\'&&i+1<s.size()){char c=s[++i];o+=c=='n'?'\n':c=='t'?'\t':c;}else o+=s[i];return u16(o);}
static void noteSave(){nT=0;if(shotN>=0||wiped||nBad)return;std::string o="notlar 1\nacik "+std::to_string(noteOn)+"\ngun "+std::to_string(nDay)+" "+std::to_string(nToday)+" "+std::to_string(nTotal)+"\n";
  for(auto*n:notes){if(n->st<3)o+="not "+std::to_string(n->x)+" "+std::to_string(n->y)+" "+std::to_string(n->w)+" "+std::to_string(n->h)+" "+std::to_string(n->col)+(n->fmt.empty()?"":" b="+n->fmt)+"\t"+esc(n->repo)+"\t"+esc(n->text)+"\n";if(n->st<3)for(auto&p:n->ph)o+="resim "+std::to_string(p.id)+" "+std::to_string(p.w)+" "+std::to_string(p.h)+"\t"+esc(p.cap)+"\n";}
  wstring p=DIR+L"\\notlar.sav",t=p+L".tmp";HANDLE h=CreateFileW(t.c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);if(h==INVALID_HANDLE_VALUE)return;DWORD k=0;bool ok=WriteFile(h,o.data(),(DWORD)o.size(),&k,0)&&k==o.size();CloseHandle(h);if(ok)MoveFileExW(t.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING);}
// yazi kutusu Windows'ta \r\n ister
static wstring crlf(const wstring&s){
#ifdef __APPLE__
  return s;
#else
  wstring o;for(wchar_t c:s){if(c=='\n')o+=L'\r';o+=c;}return o;
#endif
}
// --- bicimli yazi kutusu: konumlar iki sistemde de UTF-16 birimi. bitler: 1 kalin 2 italik 4 alti cizili 8 ustu cizili
struct Run{int n,b;};
static std::string runStr(const vector<Run>&v){std::string o;bool any=false;for(auto&r:v){any|=r.b!=0;o+=(o.empty()?"":",")+std::to_string(r.n)+":"+std::to_string(r.b);}return any?o:"";}
static vector<Run> runVec(const std::string&s){vector<Run> v;const char*p=s.c_str();int n,b,k;while(v.size()<8000&&sscanf(p,"%d:%d%n",&n,&b,&k)==2){if(n<1||n>8000)break;v.push_back({n,b&15});p+=k;if(*p++!=',')break;}return v;}
#ifdef __APPLE__
static vector<Run> edRuns(HWND h){vector<Run> v;for(auto&p:mac_edRuns(h))v.push_back({p.first,p.second});return v;}
static void edFormat(HWND h,const vector<Run>&v){vector<std::pair<int,int>> q;for(auto&r:v)q.push_back({r.n,r.b});mac_edFormat(h,q);}
static int edStyle(HWND h){return mac_edStyle(h);} static void edToggle(HWND h,int b){mac_edToggle(h,b);}
static std::u16string edText(HWND h){return mac_edText(h);} static void edSel(HWND h,int&a,int&b){mac_edSel(h,a,b);} static void edSet(HWND h,int a,int b){mac_edSet(h,a,b);} static void edPut(HWND h,int a,int b,const std::u16string&s){mac_edPut(h,a,b,s);}
#else
static const DWORD FX[4]={CFE_BOLD,CFE_ITALIC,CFE_UNDERLINE,CFE_STRIKEOUT};
static std::u16string edText(HWND h){GETTEXTLENGTHEX q={GTL_NUMCHARS,1200};int k=(int)SendMessageW(h,EM_GETTEXTLENGTHEX,(WPARAM)&q,0);std::u16string s(k+1,0);GETTEXTEX g={(DWORD)(k+1)*2,GT_DEFAULT,1200,0,0};k=(int)SendMessageW(h,EM_GETTEXTEX,(WPARAM)&g,(LPARAM)&s[0]);s.resize(k);for(auto&c:s)if(c=='\r'||c==11)c='\n';return s;}
static void edSel(HWND h,int&a,int&b){CHARRANGE c={};SendMessageW(h,EM_EXGETSEL,0,(LPARAM)&c);a=c.cpMin;b=c.cpMax;} static void edSet(HWND h,int a,int b){CHARRANGE c={a,b};SendMessageW(h,EM_EXSETSEL,0,(LPARAM)&c);}
static void edPut(HWND h,int a,int b,const std::u16string&s){edSet(h,a,b);SendMessageW(h,EM_REPLACESEL,TRUE,(LPARAM)s.c_str());}
static vector<Run> edRuns(HWND h){vector<Run> v;int L=(int)edText(h).size();IRichEditOle*o=0;ITextDocument*d=0;ITextRange*r=0;if(!L||!SendMessageW(h,EM_GETOLEINTERFACE,0,(LPARAM)&o)||!o)return v;
  if(SUCCEEDED(o->QueryInterface(__uuidof(ITextDocument),(void**)&d))&&d&&SUCCEEDED(d->Range(0,0,&r))&&r)for(long p=0;p<L;){long e=0,k=0;r->SetRange(p,p+1);r->Expand(tomCharFormat,&k);r->GetEnd(&e);e=(std::max)(p+1,(std::min)(e,(long)L));int b=0;ITextFont*f=0;r->SetRange(p,p+1);if(SUCCEEDED(r->GetFont(&f))&&f){long q=0;f->GetBold(&q);if(q==tomTrue)b|=1;q=0;f->GetItalic(&q);if(q==tomTrue)b|=2;q=0;f->GetUnderline(&q);if(q!=tomNone&&q!=tomUndefined)b|=4;q=0;f->GetStrikeThrough(&q);if(q==tomTrue)b|=8;f->Release();}
    if(!v.empty()&&v.back().b==b)v.back().n+=e-p;else v.push_back({(int)(e-p),b});p=e;}
  if(r)r->Release();if(d)d->Release();o->Release();return v;}
static void edFx(HWND h,DWORD mask,DWORD fx){CHARFORMAT2W c={};c.cbSize=sizeof c;c.dwMask=mask;c.dwEffects=fx;SendMessageW(h,EM_SETCHARFORMAT,SCF_SELECTION,(LPARAM)&c);}
static void edFormat(HWND h,const vector<Run>&v){int a,b,p=0;edSel(h,a,b);SendMessageW(h,WM_SETREDRAW,FALSE,0);for(auto&r:v){DWORD m=0,x=0;for(int k=0;k<4;k++){m|=FX[k];if(r.b>>k&1)x|=FX[k];}edSet(h,p,p+r.n);edFx(h,m,x);p+=r.n;}edSet(h,a,b);SendMessageW(h,WM_SETREDRAW,TRUE,0);SendMessageW(h,EM_EMPTYUNDOBUFFER,0,0);InvalidateRect(h,0,TRUE);}
static int edStyle(HWND h){CHARFORMAT2W c={};c.cbSize=sizeof c;DWORD m=(DWORD)SendMessageW(h,EM_GETCHARFORMAT,SCF_SELECTION,(LPARAM)&c);int b=0;for(int k=0;k<4;k++)if(m&c.dwEffects&FX[k])b|=1<<k;return b;}
static void edToggle(HWND h,int b){for(int k=0;k<4;k++)if(b>>k&1)edFx(h,FX[k],edStyle(h)&b?0:FX[k]);}
// yazi tipi ve renkler: pencerenin DPI'ina gore; WM_SETFONT bicimi sildigi icin ardindan yeniden uygulanir
static void edInit(Note*n){DWORD m=(DWORD)SendMessageW(n->he,EM_SETEVENTMASK,0,0);auto v=edRuns(n->he);if(v.empty())v=runVec(n->fmt);int o=ui::dpi;ui::dpi=GetDpiForWindow(n->hw);SendMessageW(n->he,WM_SETFONT,(WPARAM)ui::font(15),0);ui::dpi=o;
  CHARFORMAT2W c={};c.cbSize=sizeof c;c.dwMask=CFM_COLOR;c.crTextColor=RGB(0x3a,0x22,0x10);SendMessageW(n->he,EM_SETCHARFORMAT,SCF_DEFAULT,(LPARAM)&c);SendMessageW(n->he,EM_SETCHARFORMAT,SCF_ALL,(LPARAM)&c);u32 p=PAPER[n->col];SendMessageW(n->he,EM_SETBKGNDCOLOR,0,RGB(p>>16&255,p>>8&255,p&255));edFormat(n->he,v);SendMessageW(n->he,EM_SETEVENTMASK,0,m|ENM_CHANGE|ENM_SELCHANGE);}
#endif
// madde isareti duz yazidir; secili satirlarin hepsinde varsa kaldirir, yoksa ekler
static const std::u16string DOT={0x2022,' '};
static void edList(HWND h){auto s=edText(h);int a,b;edSel(h,a,b);b=(std::min)(b,(int)s.size());a=(std::min)(a,b);int i=a;while(i>0&&s[i-1]!='\n')i--;vector<int> L={i};for(int k=i;k<b-(b>a);k++)if(s[k]=='\n')L.push_back(k+1);
  bool all=true;for(int k:L)all&=!s.compare(k,2,DOT);int e=b;for(int q=(int)L.size()-1;q>=0;q--){int k=L[q];bool has=!s.compare(k,2,DOT);if(all){edPut(h,k,k+2,u"");e-=2;if(!q)a=(std::max)(k,a-2);}else if(!has){edPut(h,k,k,DOT);e+=2;if(!q)a+=2;}}edSet(h,(std::max)(0,a),(std::max)((std::max)(0,a),e));}
// Enter maddeyi surdurur, bos maddede listeyi bitirir
// tik kutusu da duz yazidir: tiklayinca isaretlenir
static const std::u16string BOX={0x2610,' '};
static bool isBox(const std::u16string&s,int k){return k>=0&&k+1<(int)s.size()&&(s[k]==0x2610||s[k]==0x2611)&&s[k+1]==' ';}
static void edBox(HWND h){auto s=edText(h);int a,b;edSel(h,a,b);b=(std::min)(b,(int)s.size());a=(std::min)(a,b);int i=a;while(i>0&&s[i-1]!='\n')i--;vector<int> L={i};for(int k=i;k<b-(b>a);k++)if(s[k]=='\n')L.push_back(k+1);
  bool all=true;for(int k:L)all&=isBox(s,k);int e=b;for(int q=(int)L.size()-1;q>=0;q--){int k=L[q];if(all){edPut(h,k,k+2,u"");e-=2;if(!q)a=(std::max)(k,a-2);}else if(!isBox(s,k)){int d=!s.compare(k,2,DOT)?2:0;edPut(h,k,k+d,BOX);e+=2-d;if(!q)a+=2-d;}}edSet(h,(std::max)(0,a),(std::max)((std::max)(0,a),e));}
static bool edEnter(HWND h){auto s=edText(h);int a,b;edSel(h,a,b);if(a!=b||a>(int)s.size())return false;int i=a;while(i>0&&s[i-1]!='\n')i--;bool dot=!s.compare(i,2,DOT),box=isBox(s,i);if((!dot&&!box)||a<i+2)return false;int e=i;while(e<(int)s.size()&&s[e]!='\n')e++;if(e==i+2)edPut(h,i,e,u"");else edPut(h,a,a,u"\n"+(dot?DOT:BOX));return true;}
static void phoPick(Note*n);
static void noteFmt(Note*n,int k){if(k==6&&!n->st){if((int)n->ph.size()<PHO_N)phoPick(n);return;}if(!n->he||n->st||n->pick)return;SetFocus(n->he);if(k==4)edList(n->he);else if(k==5)edBox(n->he);else edToggle(n->he,1<<k);noteTouch();InvalidateRect(n->hw,0,FALSE);}
static void noteSync(Note*n){if(!n->he)return;int k=GetWindowTextLengthW(n->he);vector<wchar_t> b(k+2);GetWindowTextW(n->he,b.data(),k+1);wstring s;for(wchar_t*p=b.data();*p;p++)if(*p!='\r')s+=*p;std::string f=runStr(edRuns(n->he));if(s!=n->text||f!=n->fmt){n->text=s;n->fmt=f;noteTouch();}}
// ekran birimi: Windows'ta piksel, macOS'ta nokta
static int noteS(const Note*n,int v){
#ifdef __APPLE__
  (void)n;return v;
#else
  UINT d=n->hw?GetDpiForWindow(n->hw):96;return MulDiv(v,d?d:96,96);
#endif
}
static RECT workAt(POINT p,bool&in){
#ifdef __APPLE__
  findMon();for(auto&m:mons)if(PtInRect(&m.all,p)){in=true;return m.work;}in=false;return mons[0].work;
#else
  in=MonitorFromPoint(p,MONITOR_DEFAULTTONULL)!=0;MONITORINFO i={sizeof i};GetMonitorInfoW(MonitorFromPoint(p,MONITOR_DEFAULTTONEAREST),&i);return i.rcWork;
#endif
}
namespace ui{
static Cv nc;
static bool noteEdit(const Note*n){return !n->st&&!n->pick&&(n->act||!n->text.empty());}
static int fold(){return P(16)/U()*U();}
static bool cutAt(int x,int y,int w,int h){int u=U(),f=fold();if((x<u||x>=w-u)&&(y<u||y>=h-u))return true;return (w-1-x)/u+(h-1-y)/u<f/u-1;}
// polaroidler yan yana; her biri kendi oraninda, beyaz cerceveli
static void phoLay(Note*n){RECT q=n->rPh;int N=(int)n->ph.size(),g=P(6),b=P(5),cap=P(19),cw_=(q.right-q.left-g*(N-1))/N,H=q.bottom-q.top-P(10),tot=0;vector<POINT> s;for(auto&p:n->ph){double k=(std::min)((cw_-2*b)/(double)p.w,(H-b-cap)/(double)p.h);k=(std::min)(k,(double)P(2));int w=(std::max)(P(14),(int)(p.w*k)),h=(std::max)(P(8),(int)(p.h*k));s.push_back({w,h});tot+=w+2*b;}
  int x=q.left+(std::max)(0,(int)(q.right-q.left-tot-g*(N-1))/2);for(int i=0;i<N;i++){auto&p=n->ph[i];int w=s[i].x+2*b,h=s[i].y+b+cap,y=q.top+P(5)+(H-h)/2+(N>1?i%2?P(2):-P(2):0);p.r={x,y,x+w,y+h};p.im={x+b,y+b,x+b+(int)s[i].x,y+b+(int)s[i].y};x+=w+g;}}
static bool phoLoad(Pho&p,int m){if(p.bad)return false;int c=(std::max)(p.th.w,p.th.h),full=(std::max)(p.w,p.h);m=m<=400?400:1000;if(!p.th.px.empty()&&(c>=m||c>=full))return true;Pic t;if(!picRead(phoPath(p.id),m,t)){p.bad=p.th.px.empty();return !p.bad;}p.th=std::move(t);return true;}
static void shade(int x,int y,int w,int h,int k){fl();for(int j=(std::max)((int)cl.top,y);j<(std::min)((int)cl.bottom,y+h);j++)for(int i=(std::max)((int)cl.left,x);i<(std::min)((int)cl.right,x+w);i++){u32&p=cv->px[j*cv->w+i];p=mix(p,0x2c1a10,k);}}
static void picDraw(const Pic&s,RECT r){fl();static vector<u32> o;int w=r.right-r.left,h=r.bottom-r.top;picScale(s,w,h,o);for(int j=0;j<h;j++)for(int i=0;i<w;i++){int X=r.left+i,Y=r.top+j;if(X>=cl.left&&X<cl.right&&Y>=cl.top&&Y<cl.bottom)cv->px[Y*cv->w+X]=o[j*w+i];}vector<u32>().swap(o);}
static void phoDraw(Note*n,int i,u32 paper){auto&p=n->ph[i];int u=U(),w=p.r.right-p.r.left,h=p.r.bottom-p.r.top,x=p.r.left,y=p.r.top;bool o=n->hot==N_PHO+i;if(o)y-=0;shade(x+u,y+u,w,h,60);fr(x,y,w,h,mix(paper,0x4a2c14,o?200:120));fr(x+u/2,y+u/2,w-u/2*2,h-u/2*2,o?0xffffff:0xfaf6ea);
  if(phoLoad(p,(std::max)(p.im.right-p.im.left,p.im.bottom-p.im.top)))picDraw(p.th,p.im);else fr(p.im.left,p.im.top,p.im.right-p.im.left,p.im.bottom-p.im.top,0xd8cfba);
  if(!blank(p.cap))text(p.cap,x+P(3),p.im.bottom,w-P(6),y+h-p.im.bottom,12,0x3a2210,0,DT_CENTER);int T=P(26),t=P(9);fl();for(int b=y-t/2;b<y+t/2;b++)for(int a=x+(w-T)/2;a<x+(w+T)/2;a++)if(a>=cl.left&&a<cl.right&&b>=cl.top&&b<cl.bottom){u32&q=cv->px[b*cv->w+a];q=mix(q,0xf0d27c,(a-x-(w-T)/2)/u%5==0?120:170);}} // bant
static void noteShape(Note*n){RECT r;GetClientRect(n->hw,&r);int o=dpi;dpi=GetDpiForWindow(n->hw);int w=r.right,h=r.bottom;
  bool bar_=n->act&&!n->st&&!n->pick;n->rBar={P(10),h-P(70),P(10)+7*P(22),h-P(44)};n->rBody={P(12),P(30),w-P(10),h-(bar_?P(74):P(42))};
  n->rPh={};if(!n->ph.empty()&&!n->st&&!n->pick){RECT&b=n->rBody;int H=b.bottom-b.top,q=blank(n->text)&&!n->act?H:(std::min)(H,(std::max)(P(60),(std::min)(P(220),H*58/100)));n->rPh={b.left-P(4),b.top,b.right,b.top+q};b.top+=q;phoLay(n);}SetWindowPos(n->he,0,n->rBody.left,n->rBody.top,n->rBody.right-n->rBody.left,n->rBody.bottom-n->rBody.top,SWP_NOZORDER|SWP_NOACTIVATE);
#ifndef __APPLE__
  int u=U(),f=fold();HRGN g=CreateRectRgn(u,0,w-u,u),q;for(int y=u;y<h-u;){int k=(h-1-y)/u,c=(std::max)(0,f/u-1-k)*u,e=h-f-u;int b=y<e?e:y+1;q=CreateRectRgn(0,y,w-(y<e?0:c),b);CombineRgn(g,g,q,RGN_OR);DeleteObject(q);y=b;}q=CreateRectRgn(u,h-u,w-f+u,h);CombineRgn(g,g,q,RGN_OR);DeleteObject(q);SetWindowRgn(n->hw,g,TRUE);
#endif
  dpi=o;InvalidateRect(n->hw,0,FALSE);}
static void noteRepaint(Note*n){noteShape(n);ShowWindow(n->he,noteEdit(n)?SW_SHOWNA:SW_HIDE);InvalidateRect(n->hw,0,FALSE);}
// secim listesi: koyun geneli ve arsasi olan projeler
static vector<wstring> noteList(){vector<wstring> v={L""};for(int i:rank_)if(repos[i].plot>=0&&repos[i].man>=0)v.push_back(repos[i].path);return v;}
static wstring rname(const wstring&p){for(auto&r:repos)if(r.path==p)return r.name;return p.empty()?wstring(T_(L"Köyün geneli",L"Whole village")):nameOf(p);}
static wstring tagOf(const Note*n){return n->repo.empty()?wstring(T_(L"Köy",L"Village")):rname(n->repo);}
static void pin(int cx,u32 c){int u=U(),x=cx-3*u;fr(x+u,u,5*u,u,0x2c1a10);fr(x,2*u,7*u,4*u,0x2c1a10);fr(x+u,6*u,5*u,u,0x2c1a10);fr(x+u,2*u,5*u,4*u,c);fr(x+2*u,2*u,2*u,u,mix(c,0xffffff,150));fr(x+u,5*u,5*u,u,mix(c,0,70));}
static void drawNote(Note*n,int w,int h){
  cv=&nc;size(nc,w,h);setClip(0,0,w,h);int u=U(),f=fold();u32 p=PAPER[n->col],e=mix(p,0x4a2c14,170),ln=mix(p,0x8a5a2c,60);const u32 ink=0x3a2210,soft=mix(p,ink,165);
  fr(0,0,w,h,e);fr(u,u,w-2*u,h-2*u,p);fr(u,u,w-2*u,P(24)/u*u,mix(p,0x9a6a34,44));fr(u,u,w-2*u,u,mix(p,0xffffff,120));for(int x=P(10);x+3*u<w-P(8);x+=5*u)fr(x,P(24)/u*u+u,3*u,u,ln);fr(u,h-2*u,w-2*u,u,mix(p,0x8a5a2c,70));
  // kivrik kose: tutup boyutlandirilir
  for(int j=0;j<f/u;j++)for(int i=0;i<f/u;i++){int x=w-f+i*u,y=h-f+j*u,d=i+j,k=f/u;if(d<k-1)fr(x,y,u,u,d==k-2||!i||!j?e:mix(p,n->hot==N_GRIP?0xffffff:0x8a5a2c,n->hot==N_GRIP?110:80));else fr(x,y,u,u,d==k-1?e:p);}
  bool on=(n->hov||n->act)&&!n->st;pin(w/2,n->act?0xd8573f:0xb8452f);
  {int tm[2];if(!n->st&&::noteTimes(n->text,tm,1)){int X=w/2+P(12),Y=P(6);u32 c=n->ring?0xe0a020:soft;fr(X+u,Y,3*u,u,c);fr(X,Y+u,5*u,3*u,c);fr(X-u,Y+4*u,7*u,u,c);fr(X+2*u,Y+5*u,u,u,c);}} // saatli not: kucuk can
  if(on){int b=P(16)/u*u;n->rCol={P(8),P(6),P(8)+b,P(6)+b};fr(P(8),P(6),b,b,n->hot==N_COL?ink:e);fr(P(8)+u,P(6)+u,b-2*u,b-2*u,PAPER[(n->col+1)%PAPER_N]);
    int X=w-P(8)-7*u,Y=P(6);n->rDel={X-P(4),Y-P(4),X+7*u+P(4),Y+7*u+P(4)};u32 c=n->hot==N_DEL?0xb02a1cu:soft;for(int k=0;k<6;k++){fr(X+k*u,Y+k*u,2*u,u,c);fr(X+(5-k)*u,Y+k*u,2*u,u,c);}}
  RECT B=n->rBody;int bw=B.right-B.left,bh=B.bottom-B.top;
  if(n->st){Repo*r=noteRepo(n);bool d=n->st==1;int my=B.top+bh/2;if(d){int z=u*2,X=w/2-4*z,Y=my-P(40);u32 g=0x5c8a3a;for(int k=0;k<3;k++)fr(X+k*z,Y+(2+k)*z,z,2*z,g);for(int k=0;k<5;k++)fr(X+(3+k)*z,Y+(4-k)*z,z,2*z,g);}
    text(d?T_(L"Tamamlandı!",L"Done!"):T_(L"Not silindi",L"Note removed"),B.left,my-P(d?14:22),bw,P(24),17,ink,1,DT_CENTER);
    bool full_=noteDoneToday()>=N_CAP;wstring s=!d?wstring():full_?wstring(T_(L"Bugünkü not emeği doldu",L"Daily note effort is full")):L"+"+std::to_wstring(N_PTS)+T_(L" emek · ",L" effort · ")+(r?r->name:wstring(T_(L"köy",L"village")));text(s,B.left,my+P(10),bw,P(20),13,soft,0,DT_CENTER);
    float k=1-(std::min)(1.f,(GetTickCount64()-n->t0)/(float)N_UNDO);int L=w-2*P(14);fr(P(14),h-P(50),L,u,ln);fr(P(14),h-P(50),(int)(L*k),u,soft);}
  else if(n->pick){auto v=noteList();int H=P(26),m=(std::max)(0,(int)v.size()-bh/H);n->top=(std::max)(0,(std::min)(m,n->top));for(int i=n->top;i<(int)v.size()&&(i-n->top+1)*H<=bh;i++){int y=B.top+(i-n->top)*H;bool s=v[i]==n->repo,o=n->hot==N_ROW+i;if(o||s)pbox(B.left-P(2),y,bw,H-P(2),s?mix(p,0xc98a35,130):mix(p,0xffffff,90),mix(p,0x4a2c14,s?150:80));text(rname(v[i]),B.left+P(8),y-P(1),bw-P(20),H,14,ink,s);}
    if(m){int bar_=bh*(bh/H)/(int)v.size();fr(w-P(8),B.top+(bh-bar_)*n->top/m,u,bar_,soft);}}
  else if(!noteEdit(n)&&bh>=P(20))text(T_(L"Buraya yaz…",L"Write here…"),B.left+P(3),B.top,bw,P(22),15,soft);
  // bicim cubugu: yazarken gorunur
  if(!n->st&&!n->pick)for(size_t i=0;i<n->ph.size();i++)phoDraw(n,(int)i,p);
  if(n->act&&!n->st&&!n->pick){static const char*const G[7]={"#####..##..##.##..##.#####..##..##.##..##.#####..","..####....##.....##....##.....##....##....####...","##..##.##..##.##..##.##..##..####.........######.",".#####.##......###...#######...###......##.#####..",".......##.####.......##.####.......##.####.......","########.....##....###...#.###.#..##.#...########","########.....##.#...##...#.##.#.####.##############"};int s=edStyle(n->he);
    for(int k=0;k<7;k++){int x=n->rBar.left+k*P(22),y=n->rBar.top,W_=P(20),H_=n->rBar.bottom-y;bool on_=k<4&&(s>>k&1),o=n->hot==N_FMT+k;pbox(x,y,W_,H_,on_?0x7a5033:mix(p,o?0xffffff:0x9a6a34,o?120:44),on_?0x2c1a10:mix(p,0x4a2c14,o?150:90),on_);int X=x+(W_-7*u)/2,Y_=y+(H_-7*u)/2;for(int j=0;j<49;j++)if(G[k][j]=='#')fr(X+j%7*u,Y_+j/7*u,u,u,on_?0xfff6dd:ink);}}
  int H=P(28),Y=h-P(8)-H;
  if(n->pick){n->rOk={};n->rTag={};text(T_(L"Hangi inşaata emek gitsin?",L"Which building gets the effort?"),P(14),Y,w-P(36),H,13,soft);return;}
  const wchar_t*t=n->st?T_(L"Geri al",L"Undo"):T_(L"Tamamla",L"Done");int ic=n->st?0:8*u+P(6),W_=measure(t,13,1)+P(22)+ic;n->rOk={P(10),Y,P(10)+W_,Y+H};bool o=n->hot==N_OK;u32 c=n->st?0x7a5033:0x5f8a3e;pbox(P(10),Y,W_,H,mix(c,0xfff0c0,o?50:0),0x2c1a10);
  if(ic){int X=P(10)+P(10),y=Y+(H-6*u)/2;for(int k=0;k<3;k++)fr(X+k*u,y+(2+k)*u,u,2*u,0xfff6dd);for(int k=0;k<5;k++)fr(X+(3+k)*u,y+(4-k)*u,u,2*u,0xfff6dd);}
  text(t,P(10)+ic,Y,W_-ic,H,13,0xfff6dd,1,DT_CENTER);
  n->rTag={};if(!n->st){int X=P(10)+W_+P(8),q=w-f-P(6)-X;if(q>P(44)){int g=measure(tagOf(n),13)+P(16);g=(std::min)(g,q);n->rTag={X,Y,X+g,Y+H};bool k=n->hot==N_TAG;pbox(X,Y+P(2),g,H-P(4),k?mix(p,0xffffff,110):mix(p,0x9a6a34,44),mix(p,0x4a2c14,k?150:90),false);text(tagOf(n),X+P(6),Y,g-P(12),H,13,k?ink:soft,0,DT_CENTER);}}}
static int notePart(Note*n,int x,int y){RECT r;GetClientRect(n->hw,&r);POINT p={x,y};int o=dpi;dpi=GetDpiForWindow(n->hw);int k=N_DRAG,f=fold(),w=r.right,h=r.bottom;
  if(!n->st&&(n->hov||n->act)&&PtInRect(&n->rDel,p))k=N_DEL;else if(!n->st&&(n->hov||n->act)&&PtInRect(&n->rCol,p))k=N_COL;else if(n->act&&!n->st&&!n->pick&&PtInRect(&n->rBar,p))k=N_FMT+(std::min)(6,(x-(int)n->rBar.left)/P(22));else if(PtInRect(&n->rOk,p))k=N_OK;else if(PtInRect(&n->rTag,p))k=N_TAG;else if(x>=w-f&&y>=h-f)k=N_GRIP;else if(x>=w-P(6))k=N_RIGHT;else if(y>=h-P(6))k=N_BOTTOM;
  else if(PtInRect(&n->rBody,p)&&!n->st){k=N_BODY;if(n->pick){int i=n->top+(y-n->rBody.top)/P(26);if(i<(int)noteList().size()&&(i-n->top+1)*P(26)<=n->rBody.bottom-n->rBody.top)k=N_ROW+i;}}if(k==N_DRAG&&!n->st&&!n->pick&&PtInRect(&n->rPh,p)){k=N_BODY;for(size_t i=0;i<n->ph.size();i++)if(PtInRect(&n->ph[i].r,p))k=N_PHO+(int)i;}dpi=o;return k;}
}
static void phoWipe(Note*n){for(auto&p:n->ph)DeleteFileW(phoPath(p.id).c_str());n->ph.clear();}
// resim nota polaroid olarak eklenir; not gerekirse uzar ki yazi ezilmesin
static bool phoAdd(Note*n,const Pic&p){if(n->st||n->pick||(int)n->ph.size()>=PHO_N||p.w<1)return false;CreateDirectoryW((DIR+L"\\resimler").c_str(),0);int id=++pId;if(!picWrite(phoPath(id),p)){DeleteFileW(phoPath(id).c_str());return false;}
  noteSync(n);if(n->ph.empty()){n->h=(std::min)(900,n->h+130);bool in;RECT a=workAt({n->x,n->y},in);int d=n->y+noteS(n,n->h)-a.bottom;if(in&&d>0)n->y=(std::max)((int)a.top,n->y-d);}Pho q={id,p.w,p.h};n->ph.push_back(q);notePlace(n);ui::noteRepaint(n);noteTouch();return true;}
static void phoDrop(Note*n,int i){if(i<0||i>=(int)n->ph.size())return;DeleteFileW(phoPath(n->ph[i].id).c_str());n->ph.erase(n->ph.begin()+i);if(n->ph.empty())n->h=(std::max)(160,n->h-130);notePlace(n);ui::noteRepaint(n);noteTouch();}
static bool phoPaste(Note*n){Pic p;wstring f;return picClip(PHO_MAX,p,f)&&phoAdd(n,p);}
static void phoFile(int id,const wstring&f){for(auto*n:notes)if(n->id==id){Pic p;if(picRead(f,PHO_MAX,p))phoAdd(n,p);return;}}
static volatile LONG phoBusy=0; static int phoFor=0;
#ifdef __APPLE__
static void phoPick(Note*n){if(InterlockedExchange(&phoBusy,1))return;phoFor=n->id;mac_pickPic([](const std::string&p){phoBusy=0;if(!p.empty())PostMessageW(hMain,WM_APP+9,phoFor,(LPARAM)new wstring(w_wpath(p)));});}
#else
static DWORD WINAPI phoT(void*o){CoInitializeEx(0,COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);IFileOpenDialog*d=0;if(SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog,0,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&d)))){DWORD f=0;d->GetOptions(&f);d->SetOptions(f|FOS_FORCEFILESYSTEM|FOS_FILEMUSTEXIST);COMDLG_FILTERSPEC s={T_(L"Resimler",L"Pictures"),L"*.png;*.jpg;*.jpeg;*.jfif;*.gif;*.bmp;*.webp;*.tif;*.tiff;*.heic"};d->SetFileTypes(1,&s);d->SetTitle(T_(L"Nota resim ekle",L"Add a picture to the note"));IShellItem*i=0;
  if(SUCCEEDED(d->Show((HWND)o))&&SUCCEEDED(d->GetResult(&i))){LPWSTR p=0;if(SUCCEEDED(i->GetDisplayName(SIGDN_FILESYSPATH,&p))){PostMessageW(hMain,WM_APP+9,phoFor,(LPARAM)new wstring(p));CoTaskMemFree(p);}i->Release();}d->Release();}CoUninitialize();InterlockedExchange(&phoBusy,0);return 0;}
static void phoPick(Note*n){if(InterlockedExchange(&phoBusy,1))return;phoFor=n->id;HANDLE h=CreateThread(0,0,phoT,n->hw,0,0);if(h)CloseHandle(h);else InterlockedExchange(&phoBusy,0);}
#endif
static void bigShow(Note*n,int i);
static void noteDone(Note*n,int st){noteSync(n);if(noteEmpty(n)){n->st=3;ShowWindow(n->hw,SW_HIDE);}else{n->st=st;n->t0=GetTickCount64();n->pick=false;n->hot=0;SetFocus(n->hw);ui::noteRepaint(n);}noteTouch();}
// emek: gunde N_CAP nota kadar; secilen projenin insaatina da islenir
static void notePay(Note*n,bool quit){if(nDay!=today()){nDay=today();nToday=0;}nTotal++;int p=nToday<N_CAP?N_PTS:0;nToday++;Repo*r=noteRepo(n);wstring s=r?r->name+T_(L" · not tamam",L" · note done"):wstring(T_(L"Not tamam",L"Note done"));if(p)s+=L"  +"+std::to_wstring(p);
  if(p&&r)give(*r,p);if(quit){G.pts+=p;G.total+=p;return;}petJump();if(fState!=1)cheerT=2.6f;floatMsg(s,0xffe27a);if(p){if(r)rankRepos();award(p);}}
static void notePlace(Note*n){int w=noteS(n,n->w),h=noteS(n,n->h),x=n->x,y=n->y;bool in;RECT a=workAt({x+w/2,y+(std::min)(h/2,60)},in);if(!in){x=(std::max)((int)a.left,(std::min)(x,(int)a.right-w));y=(std::max)((int)a.top,(std::min)(y,(int)a.bottom-h));}SetWindowPos(n->hw,0,x,y,w,h,SWP_NOZORDER|SWP_NOACTIVATE);ui::noteShape(n);}
static void noteFix(){for(auto*n:notes)if(n->hw&&n->st<3)notePlace(n);} // ekran duzeni degisti: kayitli yer korunur, gorunmeyen not yakina gelir
static void noteDead(Note*n){phoWipe(n);HWND h=n->hw;n->hw=0;n->he=0;if(h)DestroyWindow(h);delete n;}

static int nDrag=0; static POINT nP0; static RECT nR0; static Note*nDn=0;
static void edPaper(Note*n){
#ifdef __APPLE__
  (void)n;
#else
  u32 p=PAPER[n->col];SendMessageW(n->he,EM_SETBKGNDCOLOR,0,RGB(p>>16&255,p>>8&255,p&255));
#endif
}
static LRESULT CALLBACK nProc(HWND h,UINT m,WPARAM w,LPARAM l){Note*n=noteOf(h);if(!n)return DefWindowProcW(h,m,w,l);
  switch(m){
  case WM_PAINT:{PAINTSTRUCT p;HDC d=BeginPaint(h,&p);RECT r;GetClientRect(h,&r);if(r.right>0&&r.bottom>0&&n->st<3){int o=ui::dpi;ui::dpi=GetDpiForWindow(h);ui::drawNote(n,r.right,r.bottom);GdiFlush();for(int j=0;j<r.bottom;j++){if(j==ui::U()&&r.bottom>ui::P(40))j=r.bottom-ui::fold()-ui::U();for(int i=0;i<r.right;i++)if(ui::cutAt(i,j,r.right,r.bottom))ui::nc.px[j*r.right+i]=KEY;}ui::gdi=false;ui::dpi=o;BitBlt(d,0,0,r.right,r.bottom,ui::nc.dc,0,0,SRCCOPY);ui::size(ui::nc,0,0);ui::cv=&ui::app;}EndPaint(h,&p);return 0;}
  case WM_ERASEBKGND:return 1;
  case WM_ACTIVATE:{bool a=LOWORD(w)!=WA_INACTIVE;if(a==n->act)return 0;n->act=a;if(!a){noteSync(n);n->pick=false;if(nDn==n){nDn=0;nDrag=0;ReleaseCapture();}}
#ifndef __APPLE__
    if(!nUp)SetWindowPos(h,a?HWND_TOP:HWND_BOTTOM,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
#endif
    if(n->st<3)ui::noteRepaint(n);return 0;}
  case WM_MOUSEMOVE:{if(nDn==n){POINT p;GetCursorPos(&p);int dx=p.x-nP0.x,dy=p.y-nP0.y,x=nR0.left,y=nR0.top,W_=nR0.right-x,H=nR0.bottom-y;if(nDrag==N_DRAG){x+=dx;y+=dy;n->x=x;n->y=y;W_=noteS(n,n->w);H=noteS(n,n->h);}else{if(nDrag!=N_BOTTOM)W_+=dx;if(nDrag!=N_RIGHT)H+=dy;W_=(std::max)(noteS(n,170),(std::min)(noteS(n,900),W_));H=(std::max)(noteS(n,160),(std::min)(noteS(n,900),H));int k=noteS(n,960);n->w=MulDiv(W_,960,k);n->h=MulDiv(H,960,k);}
      SetWindowPos(h,0,x,y,W_,H,SWP_NOZORDER|SWP_NOACTIVATE);if(nDrag!=N_DRAG){ui::noteShape(n);}return 0;}
    int k=ui::notePart(n,(short)LOWORD(l),(short)HIWORD(l));if(k!=n->hot||!n->hov){n->hot=k;n->hov=true;InvalidateRect(h,0,FALSE);}return 0;}
  case WM_SETCURSOR:{if((HWND)w!=h||LOWORD(l)!=HTCLIENT)break;int k=n->hot;if(k==N_BODY&&ui::noteEdit(n))break;
    SetCursor(LoadCursorW(0,k==N_COL||k==N_DEL||k==N_OK||k==N_TAG||k>=N_FMT?IDC_HAND:k==N_GRIP?IDC_SIZENWSE:k==N_RIGHT?IDC_SIZEWE:k==N_BOTTOM?IDC_SIZENS:k==N_BODY?IDC_IBEAM:IDC_ARROW));return TRUE;}
  case WM_LBUTTONDOWN:{int k=ui::notePart(n,(short)LOWORD(l),(short)HIWORD(l));
    if(k==N_COL){n->col=(n->col+1)%PAPER_N;noteTouch();edPaper(n);ui::noteRepaint(n);}
    else if(k>=N_FMT&&k<N_FMT+7)noteFmt(n,k-N_FMT);else if(k>=N_PHO&&k<N_PHO+PHO_N)bigShow(n,k-N_PHO);
    else if(k==N_DEL)noteDone(n,2);else if(k==N_OK){if(n->st){n->st=0;noteTouch();ui::noteRepaint(n);SetFocus(n->he);}else noteDone(n,1);}
    else if(k==N_TAG){noteSync(n);n->pick=true;n->top=0;SetFocus(h);ui::noteRepaint(n);}
    else if(k>=N_ROW){auto v=ui::noteList();if(k-N_ROW<(int)v.size())n->repo=v[k-N_ROW];n->pick=false;noteTouch();ui::noteRepaint(n);}
    else if(k==N_BODY){if(n->pick)n->pick=false;n->act=true;ui::noteRepaint(n);SetFocus(n->he);}
    else{nDn=n;nDrag=k;GetCursorPos(&nP0);nR0={n->x,n->y,n->x+noteS(n,n->w),n->y+noteS(n,n->h)};
#ifndef __APPLE__
      GetWindowRect(h,&nR0);
#endif
      SetCapture(h);}return 0;}
  case WM_LBUTTONUP:if(nDn==n){nDn=0;nDrag=0;ReleaseCapture();noteTouch();if(ui::noteEdit(n)&&n->act)SetFocus(n->he);}return 0;
  case WM_MOUSEWHEEL:{int d=GET_WHEEL_DELTA_WPARAM(w)>0?-1:1;if(n->pick){n->top+=d;InvalidateRect(h,0,FALSE);}
#ifndef __APPLE__
    else if(n->he)SendMessageW(n->he,EM_LINESCROLL,0,d*3);
#endif
    return 0;}
  case WM_COMMAND:if(!n->he||n->st)return 0;if(HIWORD(w)==EN_CHANGE)noteTouch();
#ifdef __APPLE__
    if(HIWORD(w)==770)InvalidateRect(h,0,FALSE);if(HIWORD(w)==771)return edEnter(n->he);if(HIWORD(w)==772)noteFmt(n,LOWORD(w));if(HIWORD(w)==773)phoPaste(n);
#endif
    return 0;
#ifndef __APPLE__
  case WM_NOTIFY:if(((NMHDR*)l)->code==EN_SELCHANGE&&n->act)InvalidateRect(h,&n->rBar,FALSE);return 0;
  case WM_DPICHANGED:{edInit(n);RECT r;GetWindowRect(h,&r);if(nDn!=n){RECT*q=(RECT*)l;r=*q;}SetWindowPos(h,0,r.left,r.top,noteS(n,n->w),noteS(n,n->h),SWP_NOZORDER|SWP_NOACTIVATE);ui::noteShape(n);return 0;}
  case WM_CLOSE:return 0;
#endif
  }return DefWindowProcW(h,m,w,l);}
static void noteMake(Note*n){
#ifndef __APPLE__
  static HMODULE rl=LoadLibraryExW(L"msftedit.dll",0,LOAD_LIBRARY_SEARCH_SYSTEM32);if(!rl)return;
#endif
#ifdef __APPLE__
  n->hw=w_make(5,nProc,0,0,L"Desk Hamlet",n->x,n->y,n->w,n->h);n->he=w_make(6,0,n->hw,600,n->text,0,0,10,10);edFormat(n->he,runVec(n->fmt));
#else
  n->hw=CreateWindowExW(WS_EX_TOOLWINDOW,L"KoyNot",L"Desk Hamlet",WS_POPUP|WS_CLIPCHILDREN,n->x,n->y,10,10,0,0,hI,0);if(!n->hw)return;
  n->he=CreateWindowExW(0,L"RICHEDIT50W",crlf(n->text).c_str(),WS_CHILD|ES_MULTILINE|ES_AUTOVSCROLL|ES_WANTRETURN,0,0,10,10,n->hw,(HMENU)(INT_PTR)600,hI,0);SendMessageW(n->he,EM_EXLIMITTEXT,0,8000);SendMessageW(n->he,EM_SETTEXTMODE,TM_RICHTEXT|TM_MULTILEVELUNDO,0);RevokeDragDrop(n->he);edInit(n);
  int rc=1;DwmSetWindowAttribute(n->hw,33,&rc,sizeof rc);
#endif
  notePlace(n);ui::noteRepaint(n);
#ifndef __APPLE__
  SetWindowPos(n->hw,HWND_BOTTOM,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
#endif
  ShowWindow(n->hw,SW_SHOWNOACTIVATE);}
static Note*noteAdd(POINT p,bool front){if(notes.size()>=60)return 0;auto*n=new Note;n->id=++nId;n->x=p.x;n->y=p.y;n->col=notes.empty()?0:(notes.back()->col+1)%PAPER_N;notes.push_back(n);noteMake(n);if(!n->hw){notes.pop_back();delete n;return 0;}
  bool in;RECT a=workAt(p,in);int w=noteS(n,n->w),h=noteS(n,n->h);n->x=(std::max)((int)a.left,(std::min)(n->x,(int)a.right-w));n->y=(std::max)((int)a.top,(std::min)(n->y,(int)a.bottom-h));notePlace(n);
  if(front){SetForegroundWindow(n->hw);n->act=true;ui::noteRepaint(n);SetFocus(n->he);}noteTouch();return n;}
static void noteTray(){POINT p;GetCursorPos(&p);bool in;RECT a=workAt(p,in);int k=(int)notes.size()%6*28;noteAdd({(a.left+a.right)/2-130+k,(a.top+a.bottom)/2-180+k},true);}
static void noteLoad(){wstring f=DIR+L"\\notlar.sav";std::string s;if(!readFrom(f,0,s)){nBad=GetFileAttributesW(f.c_str())!=INVALID_FILE_ATTRIBUTES&&GetFileAttributesW((f+L".tmp").c_str())==INVALID_FILE_ATTRIBUTES;return;}
  for(size_t i=0;i<s.size();){size_t e=s.find('\n',i);if(e==std::string::npos)e=s.size();std::string l=s.substr(i,e-i);i=e+1;int a,b,c,d,k;if(sscanf(l.c_str(),"acik %d",&a)==1)noteOn=a!=0;else if(sscanf(l.c_str(),"gun %d %d %d",&a,&b,&c)==3){nDay=a;nToday=b;nTotal=c;}
    else if(sscanf(l.c_str(),"not %d %d %d %d %d",&a,&b,&c,&d,&k)==5){size_t t=l.find('\t'),q=t==std::string::npos?t:l.find('\t',t+1);if(q==std::string::npos)continue;auto*n=new Note;n->id=++nId;n->x=a;n->y=b;n->w=(std::max)(170,(std::min)(900,c));n->h=(std::max)(130,(std::min)(900,d));n->col=k<0||k>=PAPER_N?0:k;n->repo=unesc(l.substr(t+1,q-t-1));n->text=unesc(l.substr(q+1));{size_t z=l.find(" b=");if(z!=std::string::npos&&z<t)n->fmt=l.substr(z+3,t-z-3);}notes.push_back(n);}
    else if(sscanf(l.c_str(),"resim %d %d %d",&a,&b,&c)==3&&a>0&&!notes.empty()){size_t t=l.find('\t');if((int)notes.back()->ph.size()<PHO_N){Pho p={a,(std::max)(1,b),(std::max)(1,c),t==std::string::npos?wstring():unesc(l.substr(t+1))};notes.back()->ph.push_back(p);}pId=(std::max)(pId,a);}}
  for(size_t i=0;i<notes.size();){noteMake(notes[i]);if(notes[i]->hw)i++;else{nBad=true;delete notes[i];notes.erase(notes.begin()+i);}}
  // cokmeden kalan sahipsiz resimler
  if(!nBad)for(auto&f:lsDir(fsp(DIR)/"resimler")){int id=0,k=0;if(sscanf(f.c_str(),"r%d.png%n",&id,&k)!=1||k!=(int)f.size())continue;pId=(std::max)(pId,id);bool u=false;for(auto*n:notes)for(auto&p:n->ph)u|=p.id==id;if(!u)DeleteFileW(phoPath(id).c_str());}}
static void noteEnd(){for(auto*n:notes){if(!n->st)noteSync(n);else if(n->st<3){if(n->st==1)notePay(n,true);phoWipe(n);n->st=3;}}noteSave();}

// --- sag tiklayinca cikan tabela ---
static HWND hT=0; static POINT tP; static ULONGLONG tT0=0; static bool tHot=false;
static void signHide(){if(hT){HWND h=hT;hT=0;DestroyWindow(h);}}
static void signTake(){POINT p=tP;signHide();noteAdd(p,true);}
static LRESULT CALLBACK tProc(HWND h,UINT m,WPARAM w,LPARAM l){switch(m){
  case WM_PAINT:{PAINTSTRUCT p;HDC d=BeginPaint(h,&p);RECT r;GetClientRect(h,&r);if(r.right>0){using namespace ui;int o=dpi;dpi=GetDpiForWindow(h);cv=&nc;size(nc,r.right,r.bottom);setClip(0,0,r.right,r.bottom);pbox(0,0,r.right,r.bottom,tHot?0x9a6a40:0x7a5033,0x24150c);
      icon(I_NOTE,P(11),(r.bottom-IW())/2,0x3a2210,0xf6dc9a);text(T_(L"Not yapıştır",L"Stick a note"),P(11)+IW()+P(9),0,r.right-IW()-P(24),r.bottom,14,0xfff3d6,1);fl();dpi=o;BitBlt(d,0,0,r.right,r.bottom,nc.dc,0,0,SRCCOPY);size(nc,0,0);cv=&app;}EndPaint(h,&p);return 0;}
  case WM_ERASEBKGND:return 1;
  case WM_MOUSEACTIVATE:return 3; // MA_NOACTIVATE: acik menu kapanmasin
  case WM_MOUSEMOVE:if(!tHot){tHot=true;InvalidateRect(h,0,FALSE);}return 0;
  case WM_SETCURSOR:SetCursor(LoadCursorW(0,IDC_HAND));return TRUE;
  case WM_LBUTTONDOWN:if(hT==h)signTake();return 0;}
  return DefWindowProcW(h,m,w,l);}
// menu genelde imlecin sag altina acilir: tabela ustte durur. Altta yer yoksa menu yukari kayar, tabela sola gecer
static void signShow(POINT p){signHide();tHot=false;tP=p;tT0=GetTickCount64();bool in;RECT a=workAt(p,in);
#ifdef __APPLE__
  HWND h=w_make(7,tProc,0,0,L"Desk Hamlet",p.x,p.y,10,10);auto S=[&](int v){return v;};
#else
  HWND h=CreateWindowExW(WS_EX_TOPMOST|WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,L"KoyNotT",L"Desk Hamlet",WS_POPUP,p.x,p.y,10,10,0,0,hI,0);if(!h)return;int D=GetDpiForWindow(h);auto S=[&](int v){return MulDiv(v,D,96);};int rc=1;DwmSetWindowAttribute(h,33,&rc,sizeof rc);
#endif
  int w=S(TR?146:148),q=S(40),x=p.x-S(16),y=p.y-q-S(10);if(p.y+S(430)>a.bottom||y<a.top){x=p.x-w-S(10);y=p.y-q/2;if(p.x+S(330)>a.right)x=a.right-S(330)-w;}
  x=(std::max)((int)a.left,(std::min)(x,(int)a.right-w));y=(std::max)((int)a.top,(std::min)(y,(int)a.bottom-q));hT=h;SetWindowPos(h,HWND_TOPMOST,x,y,w,q,SWP_NOACTIVATE);InvalidateRect(h,0,FALSE);ShowWindow(h,SW_SHOWNOACTIVATE);}
#ifdef __APPLE__
static void signPoll(){int x,y;if(noteOn&&mac_rdesk(x,y))signShow({x,y});
  // acik menu ilk tiklamayi yutar, bu yuzden dugmenin durumuna da bakilir
  static bool was=false;bool dn=mac_btn();if(hT&&dn&&!was){POINT p;GetCursorPos(&p);MacRect r=mac_frame(hT);if(p.x>=r.l&&p.x<r.r&&p.y>=r.t&&p.y<r.b)signTake();else signHide();}was=dn;}
static void noteZ(){}
#else
static bool isDesk(HWND h){wchar_t c[32]=L"";GetClassNameW(h,c,32);return !wcscmp(c,L"Progman")||!wcscmp(c,L"WorkerW");}
// tiklanan yer masaustunun bos bir yeri mi? Simgeye sag tiklaninca simge secilir, o zaman tabela cikmaz
static HWND deskAt(POINT p){HWND h=WindowFromPoint(p);if(!h)return 0;HWND r=GetAncestor(h,GA_ROOT);return r&&isDesk(r)?r:0;}
static bool deskPicked(HWND r){HWND d=FindWindowExW(r,0,L"SHELLDLL_DefView",0),v=d?FindWindowExW(d,0,L"SysListView32",0):0;if(!v||!IsWindowVisible(v))return false;DWORD_PTR n=0;return SendMessageTimeoutW(v,0x1000+50/*LVM_GETSELECTEDCOUNT*/,0,0,SMTO_ABORTIFHUNG,150,&n)&&n>0;}
static void signPoll(){static bool rw=false,lw=false;static int arm=0;static POINT dp;static HWND dr;static ULONGLONG up=0;bool sw=GetSystemMetrics(SM_SWAPBUTTON)!=0;SHORT r=GetAsyncKeyState(sw?VK_LBUTTON:VK_RBUTTON),l=GetAsyncKeyState(sw?VK_RBUTTON:VK_LBUTTON);bool rd=r<0,ld=l<0;
  if(!rw&&(rd||r&1)){POINT p;GetCursorPos(&p);if(hT)signHide();arm=0;if(noteOn&&(dr=deskAt(p))){arm=1;dp=p;up=0;}}
  if(arm&&!rd){ULONGLONG n=GetTickCount64();if(!up){up=n;POINT p;GetCursorPos(&p);if(abs(p.x-dp.x)+abs(p.y-dp.y)>24)arm=0;}else if(n-up>=40){arm=0;if(!deskPicked(dr))signShow(dp);}}
  if(!lw&&(ld||l&1)){POINT p;GetCursorPos(&p);if(hT){RECT q;GetWindowRect(hT,&q);if(!PtInRect(&q,p))signHide();}onLeftClick(p);}rw=rd;lw=ld;}
// Win+D masaustunu her seyin ustune cikarir; notlar da onunla yukselir, baska pencereye gecilince yine alta iner
static void noteZ(){HWND f=GetForegroundWindow();if(notes.empty()||!f)return;bool d=isDesk(f);auto all=[](HWND z){for(auto*n:notes)if(n->hw)SetWindowPos(n->hw,z,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);};
  if(!nUp&&d){HWND h=notes[0]->hw;bool below=false;for(int k=0;h&&k<400&&!below;k++){h=GetWindow(h,GW_HWNDNEXT);below=h&&isDesk(h)&&FindWindowExW(h,0,L"SHELLDLL_DefView",0);}if(!below){nUp=true;all(HWND_TOPMOST);}}
  else if(nUp&&!d&&!noteOf(f)&&f!=hT&&f!=hG){nUp=false;all(HWND_NOTOPMOST);all(HWND_BOTTOM);}}
static LRESULT CALLBACK gProc(HWND,UINT,WPARAM,LPARAM);
static void noteReg(){WNDCLASSW c={};c.hInstance=hI;c.hCursor=LoadCursorW(0,IDC_ARROW);c.hIcon=LoadIconW(hI,MAKEINTRESOURCEW(1));c.lpfnWndProc=nProc;c.lpszClassName=L"KoyNot";RegisterClassW(&c);c.lpfnWndProc=gProc;c.lpszClassName=L"KoyPol";RegisterClassW(&c);c.lpfnWndProc=tProc;c.lpszClassName=L"KoyNotT";c.style=CS_DROPSHADOW;RegisterClassW(&c);}
#endif
// --- buyuyen polaroid: altina not yazilir; resme, Esc'e ya da disariya tiklayinca kapanir
static Pic gP; static int gNote=0,gId=0,gHot=0; static bool gAct=false,gSure=false; static RECT gIm={},gCap={},gDel={};
static Pho*gPho(Note**o=0){for(auto*n:notes)if(n->id==gNote)for(auto&p:n->ph)if(p.id==gId){if(o)*o=n;return &p;}return 0;}
static wstring gText(){if(!hGe)return L"";int k=GetWindowTextLengthW(hGe);vector<wchar_t> b(k+2);GetWindowTextW(hGe,b.data(),k+1);wstring s;for(wchar_t*p=b.data();*p;p++)s+=*p=='\n'||*p=='\r'?L' ':*p;return s.substr(0,200);}
static void gSave(){Note*n=0;Pho*p=gPho(&n);if(!p||!hGe)return;wstring s=gText();if(s!=p->cap){p->cap=s;noteTouch();if(n->st<3)InvalidateRect(n->hw,0,FALSE);}}
static bool gEdit(){return gAct||!blank(gText());}
static void gAt(int w,int h){using namespace ui;int b=P(16),c=P(58);gIm={b,b,w-b,h-c};gDel={w-b-P(30),h-c+P(13),w-b,h-c+P(43)};gCap={b+P(30),h-c+P(11),w-b-P(34),h-P(11)};}
static LRESULT CALLBACK gProc(HWND h,UINT m,WPARAM w,LPARAM l){switch(m){
  case WM_PAINT:{PAINTSTRUCT p;HDC d=BeginPaint(h,&p);RECT r;GetClientRect(h,&r);if(r.right>0&&h==hG){using namespace ui;int o=dpi;dpi=GetDpiForWindow(h);int W_=r.right,H=r.bottom,u=U();cv=&nc;ui::size(nc,W_,H);setClip(0,0,W_,H);fr(0,0,W_,H,0x8a7a62);fr(u,u,W_-2*u,H-2*u,0xfbf7ec);fr(u,u,W_-2*u,u,0xffffff);fr(u,H-3*u,W_-2*u,2*u,0xe6dcc6);fr(gIm.left-u,gIm.top-u,gIm.right-gIm.left+2*u,gIm.bottom-gIm.top+2*u,0xcdbfa4);picDraw(gP,gIm);
      if(!gEdit())text(T_(L"Altına not yaz…",L"Write a note below…"),gCap.left,gCap.top,gCap.right-gCap.left,P(26),16,0x9c8a70,0,DT_CENTER);
      int X=gDel.left,Y=gDel.top,q=P(30);if(gHot==2||gSure)pbox(X,Y,q,q,gSure?0xc2452f:0xefe4cd,gSure?0x2c1a10:0xb09a78,false);u32 c=gSure?0xfff3e6:gHot==2?0xb02a1cu:0xa8957a;X+=(q-7*u)/2;Y+=(q-8*u)/2;fr(X+2*u,Y,3*u,u,c);fr(X,Y+u,7*u,u,c);fr(X+u,Y+3*u,u,5*u,c);fr(X+5*u,Y+3*u,u,5*u,c);fr(X+3*u,Y+3*u,u,4*u,c);fr(X+u,Y+7*u,5*u,u,c); // cop kutusu
      if(gSure)text(T_(L"Silinsin mi?",L"Remove?"),gDel.left-P(92),gDel.top,P(86),q,13,0xc2452f,1,DT_RIGHT);
      fl();dpi=o;BitBlt(d,0,0,W_,H,nc.dc,0,0,SRCCOPY);ui::size(nc,0,0);cv=&app;}EndPaint(h,&p);return 0;}
  case WM_ERASEBKGND:return 1;
  case WM_ACTIVATE:if(LOWORD(w)==WA_INACTIVE&&h==hG)DestroyWindow(h);return 0;
  case WM_MOUSEMOVE:{POINT p={(short)LOWORD(l),(short)HIWORD(l)};int k=PtInRect(&gDel,p)?2:PtInRect(&gIm,p)?1:p.y>=gIm.bottom?3:0;if(k!=gHot){gHot=k;InvalidateRect(h,0,FALSE);}return 0;}
  case WM_SETCURSOR:if((HWND)w!=h||LOWORD(l)!=HTCLIENT||(gHot==3&&gEdit()))break;SetCursor(LoadCursorW(0,gHot==3?IDC_IBEAM:gHot?IDC_HAND:IDC_ARROW));return TRUE;
  case WM_LBUTTONDOWN:{POINT p={(short)LOWORD(l),(short)HIWORD(l)};if(PtInRect(&gDel,p)){if(!gSure){gSure=true;ShowWindow(hGe,SW_HIDE);InvalidateRect(h,0,FALSE);return 0;}Note*n=0;Pho*q=gPho(&n);int i=q?(int)(q-n->ph.data()):-1;DestroyWindow(h);if(q)phoDrop(n,i);return 0;}
    if(gSure){gSure=false;ShowWindow(hGe,gEdit()?SW_SHOWNA:SW_HIDE);InvalidateRect(h,0,FALSE);return 0;}if(p.y>=gIm.bottom){gAct=true;ShowWindow(hGe,SW_SHOWNA);SetFocus(hGe);InvalidateRect(h,0,FALSE);}else DestroyWindow(h);return 0;}
#ifndef __APPLE__
  case WM_CTLCOLOREDIT:{static HBRUSH b=CreateSolidBrush(RGB(0xfb,0xf7,0xec));SetTextColor((HDC)w,RGB(0x3a,0x22,0x10));SetBkColor((HDC)w,RGB(0xfb,0xf7,0xec));return (LRESULT)b;}
#else
  case WM_COMMAND:if(HIWORD(w)==771){mac_post(h,WM_CLOSE,0,0);return 1;}return 0;
#endif
  case WM_CLOSE:DestroyWindow(h);return 0;
  case WM_DESTROY:if(h==hG){gSave();hG=0;hGe=0;gP=Pic();gAct=gSure=false;SetProcessWorkingSetSize(GetCurrentProcess(),(SIZE_T)-1,(SIZE_T)-1);}return 0;}
  return DefWindowProcW(h,m,w,l);}
static void bigShow(Note*n,int i){if(hG)DestroyWindow(hG);if(i<0||i>=(int)n->ph.size())return;auto&p=n->ph[i];if(!picRead(phoPath(p.id),PHO_MAX,gP))return;gNote=n->id;gId=p.id;gHot=0;gAct=gSure=false;bool in;POINT c={n->x+noteS(n,n->w)/2,n->y+noteS(n,n->h)/2};RECT a=workAt(c,in);
  int aw=a.right-a.left,ah=a.bottom-a.top;
#ifdef __APPLE__
  HWND h=w_make(5,gProc,0,0,L"Desk Hamlet",c.x,c.y,10,10);double s=1;
#else
  HWND h=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_TOPMOST,L"KoyPol",L"Desk Hamlet",WS_POPUP|WS_CLIPCHILDREN,c.x,c.y,10,10,0,0,hI,0);if(!h)return;int D=GetDpiForWindow(h);double s=D/96.;int rc=1;DwmSetWindowAttribute(h,33,&rc,sizeof rc);
#endif
  double bx=32*s,by=74*s,k=(std::min)((std::min)(aw*.75,900*s)-bx,1e9)/gP.w;k=(std::min)(k,((std::min)(ah*.82,900*s)-by)/gP.h);k=(std::min)(k,2*s);int w=(std::max)((int)(gP.w*k+bx),(int)(300*s)),q=(int)(gP.h*k+by);
  int x=(std::max)((int)a.left+8,(std::min)((int)c.x-w/2,(int)a.right-w-8)),y=(std::max)((int)a.top+8,(std::min)((int)c.y-q/2,(int)a.bottom-q-8));
#ifdef __APPLE__
  hGe=w_make(6,0,h,601,p.cap,0,0,10,10);
#else
  hGe=CreateWindowExW(0,L"EDIT",p.cap.c_str(),WS_CHILD|ES_MULTILINE|ES_AUTOVSCROLL|ES_CENTER,0,0,10,10,h,(HMENU)(INT_PTR)601,hI,0);SendMessageW(hGe,EM_LIMITTEXT,200,0);int o2=ui::dpi;ui::dpi=D;SendMessageW(hGe,WM_SETFONT,(WPARAM)ui::font(15),0);ui::dpi=o2;
#endif
  hG=h;SetWindowPos(h,0,x,y,w,q,SWP_NOZORDER|SWP_NOACTIVATE);RECT r;GetClientRect(h,&r);int o=ui::dpi;ui::dpi=GetDpiForWindow(h);gAt(r.right,r.bottom);ui::dpi=o;
  // dar resimde cerceve genis kalir, resim ortalanir
  {int W_=(int)(gIm.bottom-gIm.top)*gP.w/gP.h,d=((int)(gIm.right-gIm.left)-W_)/2;if(d>1){gIm.left+=d;gIm.right-=d;}}
  SetWindowPos(hGe,0,gCap.left,gCap.top,gCap.right-gCap.left,gCap.bottom-gCap.top,SWP_NOZORDER|SWP_NOACTIVATE);ShowWindow(hGe,gEdit()?SW_SHOWNA:SW_HIDE);ShowWindow(h,SW_SHOW);SetForegroundWindow(h);InvalidateRect(h,0,FALSE);}

static void noteTick(ULONGLONG now){signPoll();now=GetTickCount64(); // tabela simdi acilmis olabilir: eski saatle fark eksiye duser, tabela hemen kapanirdi
  static ULONGLONG t=0;if(now-t<100)return;t=now;POINT p;GetCursorPos(&p);
  if(hT){if(now-tT0>8000&&!tHot)signHide();else if(tHot){RECT q;
#ifdef __APPLE__
    MacRect r=mac_frame(hT);q={r.l,r.t,r.r,r.b};
#else
    GetWindowRect(hT,&q);
#endif
    if(!PtInRect(&q,p)){tHot=false;InvalidateRect(hT,0,FALSE);}}}
  for(size_t i=0;i<notes.size();i++){auto*n=notes[i];if(n->st==3){notes.erase(notes.begin()+i--);noteDead(n);continue;}
    if(n->hov&&nDn!=n){RECT q={n->x,n->y,n->x+noteS(n,n->w),n->y+noteS(n,n->h)};
#ifndef __APPLE__
      GetWindowRect(n->hw,&q);HWND o=WindowFromPoint(p);bool in=o==n->hw||o==n->he;
#else
      bool in=PtInRect(&q,p);
#endif
      if(!in){n->hov=false;n->hot=0;InvalidateRect(n->hw,0,FALSE);}}
    if(n->st){if(now-n->t0>=N_UNDO){int s=n->st;n->st=3;ShowWindow(n->hw,SW_HIDE);if(s==1)notePay(n,false);noteSave();}else InvalidateRect(n->hw,0,FALSE);}}
  if(nT&&now-nT>700){for(auto*n:notes)if(!n->st)noteSync(n);noteSave();}
  static ULONGLONG z=0;if(now-z>200){z=now;noteZ();}}
// yazi kutusunda Esc yazmayi bitirir, Ctrl+A hepsini secer
#ifndef __APPLE__
static void edPaste(Note*n){if(!phoPaste(n))SendMessageW(n->he,EM_PASTESPECIAL,CF_UNICODETEXT,0);} // baska yerin yazi tipi ve rengi gelmesin
static void edMenu(Note*n){HMENU m=CreatePopupMenu();int a,b;edSel(n->he,a,b);UINT g=a==b?MF_GRAYED:0;AppendMenuW(m,g,1,T_(L"Kes",L"Cut"));AppendMenuW(m,g,2,T_(L"Kopyala",L"Copy"));AppendMenuW(m,IsClipboardFormatAvailable(CF_UNICODETEXT)||IsClipboardFormatAvailable(CF_BITMAP)||IsClipboardFormatAvailable(CF_HDROP)?0:MF_GRAYED,3,T_(L"Yapıştır",L"Paste"));AppendMenuW(m,MF_SEPARATOR,0,0);AppendMenuW(m,0,4,T_(L"Tümünü seç",L"Select all"));
  POINT p;GetCursorPos(&p);HWND e=n->he;int k=TrackPopupMenu(m,TPM_RETURNCMD|TPM_RIGHTBUTTON,p.x,p.y,0,n->hw,0);DestroyMenu(m);if(k==1)SendMessageW(e,WM_CUT,0,0);if(k==2)SendMessageW(e,WM_COPY,0,0);if(k==3)edPaste(n);if(k==4)edSet(e,0,-1);}
#endif
static bool noteKey(const MSG&m){
#ifndef __APPLE__
  if(m.message==WM_LBUTTONDOWN)for(auto*n:notes)if(m.hwnd==n->he&&!n->st){POINTL p={(short)LOWORD(m.lParam),(short)HIWORD(m.lParam)};int i=(int)SendMessageW(n->he,EM_CHARFROMPOS,0,(LPARAM)&p);auto s=edText(n->he);for(int k:{i,i-1})if(k>=0&&(k==0||s[k-1]=='\n')&&isBox(s,k)){edPut(n->he,k,k+1,std::u16string(1,s[k]==0x2610?0x2611:0x2610));noteTouch();return true;}}
  if(m.message==WM_RBUTTONUP)for(auto*n:notes)if(m.hwnd==n->he){edMenu(n);return true;}
#endif
  if(m.message!=WM_KEYDOWN)return false;if(hG&&(m.hwnd==hG||m.hwnd==hGe)&&(m.wParam==VK_ESCAPE||m.wParam==VK_RETURN)){DestroyWindow(hG);return true;}for(auto*n:notes)if(m.hwnd==n->he){if(m.wParam==VK_ESCAPE){noteSync(n);SetFocus(n->hw);return true;}
#ifndef __APPLE__
    bool c=GetKeyState(VK_CONTROL)<0&&GetKeyState(VK_MENU)>=0,s=GetKeyState(VK_SHIFT)<0;if((c&&m.wParam=='V')||(s&&!c&&m.wParam==VK_INSERT)){edPaste(n);return true;}
    if(c){const char*q="BIU",*f=m.wParam<128&&m.wParam?strchr(q,(int)m.wParam):0;if(f){noteFmt(n,(int)(f-q));return true;}if(m.wParam<256&&m.wParam&&strchr("EJLRT125\xbb",(int)m.wParam))return true;} // zengin kutunun gizli hizalama kisayollari kapali
    if(m.wParam==VK_RETURN&&!c&&edEnter(n->he)){noteTouch();return true;}
#endif
    return false;}return false;}
