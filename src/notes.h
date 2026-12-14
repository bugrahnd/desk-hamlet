// Masaustune yapisan notlar. Masaustunde bos yere sag tiklaninca kucuk bir tabela cikar, tiklanan yere parsomen bir not yapistirir.
// Notlar masaustu simgeleri gibi pencerelerin altinda durur; tamamlanan not koye (ya da secilen projenin insaatina) emek verir.
// Notlar yalnizca bu bilgisayarda, koy.sav'in yanindaki notlar.sav dosyasinda durur
#pragma once
struct Note{int x=0,y=0,w=240,h=200,col=0,st=0/*1 tamamlandi 2 silindi (geri alinabilir) 3 gitti*/,hot=0,top=0;wstring text,repo;HWND hw=0,he=0;bool pick=false,hov=false,act=false;ULONGLONG t0=0;RECT rOk={},rTag={},rCol={},rDel={},rBody={};};
static vector<Note*> notes; static ULONGLONG nT=0; static int nDay=0,nToday=0,nTotal=0; static bool nBad=false,nUp=false;
static const int N_PTS=20,N_CAP=10; static const ULONGLONG N_UNDO=5000;
enum{N_COL=1,N_DEL,N_OK,N_TAG,N_GRIP,N_RIGHT,N_BOTTOM,N_DRAG,N_BODY,N_ROW=100};
static const u32 PAPER[]={0xf3e2b6,0xf5cd78,0xc8d898,0xb7d2da,0xedbcab}; static const int PAPER_N=5; static const u32 KEY=0xff00ff; // KEY: kesik kose
static void noteTouch(){nT=GetTickCount64();}
static int noteOpen_(){int n=0;for(auto*q:notes)n+=q->st==0;return n;}
static int noteDoneToday(){return nDay==today()?nToday:0;}
static bool blank(const wstring&s){for(wchar_t c:s)if(c>32&&c!=0xa0)return false;return true;}
static Note*noteOf(HWND h){for(auto*n:notes)if(n->hw==h)return n;return 0;}
static Repo*noteRepo(const Note*n){if(n->repo.empty())return 0;for(auto&r:repos)if(r.path==n->repo&&r.man>=0)return &r;return 0;}
static std::string esc(const wstring&s){std::string o;for(char c:u8s(s))if(c=='\\')o+="\\\\";else if(c=='\n')o+="\\n";else if(c=='\t')o+="\\t";else if(c!='\r')o+=c;return o;}
static wstring unesc(const std::string&s){std::string o;for(size_t i=0;i<s.size();i++)if(s[i]=='\\'&&i+1<s.size()){char c=s[++i];o+=c=='n'?'\n':c=='t'?'\t':c;}else o+=s[i];return u16(o);}
static void noteSave(){nT=0;if(shotN>=0||wiped||nBad)return;std::string o="notlar 1\nacik "+std::to_string(noteOn)+"\ngun "+std::to_string(nDay)+" "+std::to_string(nToday)+" "+std::to_string(nTotal)+"\n";
  for(auto*n:notes)if(n->st<3)o+="not "+std::to_string(n->x)+" "+std::to_string(n->y)+" "+std::to_string(n->w)+" "+std::to_string(n->h)+" "+std::to_string(n->col)+"\t"+esc(n->repo)+"\t"+esc(n->text)+"\n";
  wstring p=DIR+L"\\notlar.sav",t=p+L".tmp";HANDLE h=CreateFileW(t.c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);if(h==INVALID_HANDLE_VALUE)return;DWORD k=0;bool ok=WriteFile(h,o.data(),(DWORD)o.size(),&k,0)&&k==o.size();CloseHandle(h);if(ok)MoveFileExW(t.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING);}
// yazi kutusu Windows'ta \r\n ister
static wstring crlf(const wstring&s){
#ifdef __APPLE__
  return s;
#else
  wstring o;for(wchar_t c:s){if(c=='\n')o+=L'\r';o+=c;}return o;
#endif
}
static void noteSync(Note*n){if(!n->he)return;int k=GetWindowTextLengthW(n->he);vector<wchar_t> b(k+2);GetWindowTextW(n->he,b.data(),k+1);wstring s;for(wchar_t*p=b.data();*p;p++)if(*p!='\r')s+=*p;if(s!=n->text){n->text=s;noteTouch();}}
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
static void noteShape(Note*n){RECT r;GetClientRect(n->hw,&r);int o=dpi;dpi=GetDpiForWindow(n->hw);int w=r.right,h=r.bottom;
  n->rBody={P(12),P(30),w-P(10),h-P(42)};SetWindowPos(n->he,0,n->rBody.left,n->rBody.top,n->rBody.right-n->rBody.left,n->rBody.bottom-n->rBody.top,SWP_NOZORDER|SWP_NOACTIVATE);
#ifndef __APPLE__
  int u=U(),f=fold();HRGN g=CreateRectRgn(u,0,w-u,u),q;for(int y=u;y<h-u;){int k=(h-1-y)/u,c=(std::max)(0,f/u-1-k)*u,e=h-f-u;int b=y<e?e:y+1;q=CreateRectRgn(0,y,w-(y<e?0:c),b);CombineRgn(g,g,q,RGN_OR);DeleteObject(q);y=b;}q=CreateRectRgn(u,h-u,w-f+u,h);CombineRgn(g,g,q,RGN_OR);DeleteObject(q);SetWindowRgn(n->hw,g,TRUE);
#endif
  dpi=o;InvalidateRect(n->hw,0,FALSE);}
static void noteRepaint(Note*n){ShowWindow(n->he,noteEdit(n)?SW_SHOWNA:SW_HIDE);InvalidateRect(n->hw,0,FALSE);}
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
  if(on){int b=P(16)/u*u;n->rCol={P(8),P(6),P(8)+b,P(6)+b};fr(P(8),P(6),b,b,n->hot==N_COL?ink:e);fr(P(8)+u,P(6)+u,b-2*u,b-2*u,PAPER[(n->col+1)%PAPER_N]);
    int X=w-P(8)-7*u,Y=P(6);n->rDel={X-P(4),Y-P(4),X+7*u+P(4),Y+7*u+P(4)};u32 c=n->hot==N_DEL?0xb02a1cu:soft;for(int k=0;k<6;k++){fr(X+k*u,Y+k*u,2*u,u,c);fr(X+(5-k)*u,Y+k*u,2*u,u,c);}}
  RECT B=n->rBody;int bw=B.right-B.left,bh=B.bottom-B.top;
  if(n->st){Repo*r=noteRepo(n);bool d=n->st==1;int my=B.top+bh/2;if(d){int z=u*2,X=w/2-4*z,Y=my-P(40);u32 g=0x5c8a3a;for(int k=0;k<3;k++)fr(X+k*z,Y+(2+k)*z,z,2*z,g);for(int k=0;k<5;k++)fr(X+(3+k)*z,Y+(4-k)*z,z,2*z,g);}
    text(d?T_(L"Tamamlandı!",L"Done!"):T_(L"Not silindi",L"Note removed"),B.left,my-P(d?14:22),bw,P(24),17,ink,1,DT_CENTER);
    bool full_=noteDoneToday()>=N_CAP;wstring s=!d?wstring():full_?wstring(T_(L"Bugünkü not emeği doldu",L"Daily note effort is full")):L"+"+std::to_wstring(N_PTS)+T_(L" emek · ",L" effort · ")+(r?r->name:wstring(T_(L"köy",L"village")));text(s,B.left,my+P(10),bw,P(20),13,soft,0,DT_CENTER);
    float k=1-(std::min)(1.f,(GetTickCount64()-n->t0)/(float)N_UNDO);int L=w-2*P(14);fr(P(14),h-P(50),L,u,ln);fr(P(14),h-P(50),(int)(L*k),u,soft);}
  else if(n->pick){auto v=noteList();int H=P(26),m=(std::max)(0,(int)v.size()-bh/H);n->top=(std::max)(0,(std::min)(m,n->top));for(int i=n->top;i<(int)v.size()&&(i-n->top+1)*H<=bh;i++){int y=B.top+(i-n->top)*H;bool s=v[i]==n->repo,o=n->hot==N_ROW+i;if(o||s)pbox(B.left-P(2),y,bw,H-P(2),s?mix(p,0xc98a35,130):mix(p,0xffffff,90),mix(p,0x4a2c14,s?150:80));text(rname(v[i]),B.left+P(8),y-P(1),bw-P(20),H,14,ink,s);}
    if(m){int bar_=bh*(bh/H)/(int)v.size();fr(w-P(8),B.top+(bh-bar_)*n->top/m,u,bar_,soft);}}
  else if(!noteEdit(n))text(T_(L"Buraya yaz…",L"Write here…"),B.left+P(3),B.top,bw,P(22),15,soft);
  int H=P(28),Y=h-P(8)-H;
  if(n->pick){n->rOk={};n->rTag={};text(T_(L"Hangi inşaata emek gitsin?",L"Which building gets the effort?"),P(14),Y,w-P(36),H,13,soft);return;}
  const wchar_t*t=n->st?T_(L"Geri al",L"Undo"):T_(L"Tamamla",L"Done");int ic=n->st?0:8*u+P(6),W_=measure(t,13,1)+P(22)+ic;n->rOk={P(10),Y,P(10)+W_,Y+H};bool o=n->hot==N_OK;u32 c=n->st?0x7a5033:0x5f8a3e;pbox(P(10),Y,W_,H,mix(c,0xfff0c0,o?50:0),0x2c1a10);
  if(ic){int X=P(10)+P(10),y=Y+(H-6*u)/2;for(int k=0;k<3;k++)fr(X+k*u,y+(2+k)*u,u,2*u,0xfff6dd);for(int k=0;k<5;k++)fr(X+(3+k)*u,y+(4-k)*u,u,2*u,0xfff6dd);}
  text(t,P(10)+ic,Y,W_-ic,H,13,0xfff6dd,1,DT_CENTER);
  n->rTag={};if(!n->st){int X=P(10)+W_+P(8),q=w-f-P(6)-X;if(q>P(44)){int g=measure(tagOf(n),13)+P(16);g=(std::min)(g,q);n->rTag={X,Y,X+g,Y+H};bool k=n->hot==N_TAG;pbox(X,Y+P(2),g,H-P(4),k?mix(p,0xffffff,110):mix(p,0x9a6a34,44),mix(p,0x4a2c14,k?150:90),false);text(tagOf(n),X+P(6),Y,g-P(12),H,13,k?ink:soft,0,DT_CENTER);}}}
static int notePart(Note*n,int x,int y){RECT r;GetClientRect(n->hw,&r);POINT p={x,y};int o=dpi;dpi=GetDpiForWindow(n->hw);int k=N_DRAG,f=fold(),w=r.right,h=r.bottom;
  if(!n->st&&(n->hov||n->act)&&PtInRect(&n->rDel,p))k=N_DEL;else if(!n->st&&(n->hov||n->act)&&PtInRect(&n->rCol,p))k=N_COL;else if(PtInRect(&n->rOk,p))k=N_OK;else if(PtInRect(&n->rTag,p))k=N_TAG;else if(x>=w-f&&y>=h-f)k=N_GRIP;else if(x>=w-P(6))k=N_RIGHT;else if(y>=h-P(6))k=N_BOTTOM;
  else if(PtInRect(&n->rBody,p)&&!n->st){k=N_BODY;if(n->pick){int i=n->top+(y-n->rBody.top)/P(26);if(i<(int)noteList().size()&&(i-n->top+1)*P(26)<=n->rBody.bottom-n->rBody.top)k=N_ROW+i;}}dpi=o;return k;}
}
static void noteDone(Note*n,int st){noteSync(n);if(blank(n->text)){n->st=3;ShowWindow(n->hw,SW_HIDE);}else{n->st=st;n->t0=GetTickCount64();n->pick=false;n->hot=0;SetFocus(n->hw);ui::noteRepaint(n);}noteTouch();}
// emek: gunde N_CAP nota kadar; secilen projenin insaatina da islenir
static void notePay(Note*n,bool quit){if(nDay!=today()){nDay=today();nToday=0;}nTotal++;int p=nToday<N_CAP?N_PTS:0;nToday++;Repo*r=noteRepo(n);wstring s=r?r->name+T_(L" · not tamam",L" · note done"):wstring(T_(L"Not tamam",L"Note done"));if(p)s+=L"  +"+std::to_wstring(p);
  if(p&&r)give(*r,p);if(quit){G.pts+=p;G.total+=p;return;}if(fState!=1)cheerT=2.6f;floatMsg(s,0xffe27a);if(p){if(r)rankRepos();award(p);}}
static void notePlace(Note*n){int w=noteS(n,n->w),h=noteS(n,n->h),x=n->x,y=n->y;bool in;RECT a=workAt({x+w/2,y+(std::min)(h/2,60)},in);if(!in){x=(std::max)((int)a.left,(std::min)(x,(int)a.right-w));y=(std::max)((int)a.top,(std::min)(y,(int)a.bottom-h));}SetWindowPos(n->hw,0,x,y,w,h,SWP_NOZORDER|SWP_NOACTIVATE);ui::noteShape(n);}
static void noteFix(){for(auto*n:notes)if(n->hw&&n->st<3)notePlace(n);} // ekran duzeni degisti: kayitli yer korunur, gorunmeyen not yakina gelir
static void noteDead(Note*n){HWND h=n->hw;n->hw=0;n->he=0;if(h)DestroyWindow(h);delete n;}

static int nDrag=0; static POINT nP0; static RECT nR0; static Note*nDn=0;
static LRESULT CALLBACK nProc(HWND h,UINT m,WPARAM w,LPARAM l){Note*n=noteOf(h);if(!n)return DefWindowProcW(h,m,w,l);
  switch(m){
  case WM_PAINT:{PAINTSTRUCT p;HDC d=BeginPaint(h,&p);RECT r;GetClientRect(h,&r);if(r.right>0&&r.bottom>0&&n->st<3){int o=ui::dpi;ui::dpi=GetDpiForWindow(h);ui::drawNote(n,r.right,r.bottom);GdiFlush();for(int j=0;j<r.bottom;j++){if(j==ui::U()&&r.bottom>ui::P(40))j=r.bottom-ui::fold()-ui::U();for(int i=0;i<r.right;i++)if(ui::cutAt(i,j,r.right,r.bottom))ui::nc.px[j*r.right+i]=KEY;}ui::gdi=false;ui::dpi=o;BitBlt(d,0,0,r.right,r.bottom,ui::nc.dc,0,0,SRCCOPY);ui::size(ui::nc,0,0);ui::cv=&ui::app;}EndPaint(h,&p);return 0;}
  case WM_ERASEBKGND:return 1;
  case WM_ACTIVATE:{bool a=LOWORD(w)!=WA_INACTIVE;if(a==n->act)return 0;n->act=a;if(!a){noteSync(n);n->pick=false;if(nDn==n){nDn=0;nDrag=0;ReleaseCapture();}}
#ifndef __APPLE__
    if(!nUp)SetWindowPos(h,a?HWND_TOP:HWND_BOTTOM,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
#endif
    if(n->st<3)ui::noteRepaint(n);return 0;}
  case WM_MOUSEMOVE:{if(nDn==n){POINT p;GetCursorPos(&p);int dx=p.x-nP0.x,dy=p.y-nP0.y,x=nR0.left,y=nR0.top,W_=nR0.right-x,H=nR0.bottom-y;if(nDrag==N_DRAG){x+=dx;y+=dy;n->x=x;n->y=y;W_=noteS(n,n->w);H=noteS(n,n->h);}else{if(nDrag!=N_BOTTOM)W_+=dx;if(nDrag!=N_RIGHT)H+=dy;W_=(std::max)(noteS(n,170),(std::min)(noteS(n,900),W_));H=(std::max)(noteS(n,130),(std::min)(noteS(n,900),H));int k=noteS(n,960);n->w=MulDiv(W_,960,k);n->h=MulDiv(H,960,k);}
      SetWindowPos(h,0,x,y,W_,H,SWP_NOZORDER|SWP_NOACTIVATE);if(nDrag!=N_DRAG){ui::noteShape(n);}return 0;}
    int k=ui::notePart(n,(short)LOWORD(l),(short)HIWORD(l));if(k!=n->hot||!n->hov){n->hot=k;n->hov=true;InvalidateRect(h,0,FALSE);}return 0;}
  case WM_SETCURSOR:{if((HWND)w!=h||LOWORD(l)!=HTCLIENT)break;int k=n->hot;if(k==N_BODY&&ui::noteEdit(n))break;
    SetCursor(LoadCursorW(0,k==N_COL||k==N_DEL||k==N_OK||k==N_TAG||k>=N_ROW?IDC_HAND:k==N_GRIP?IDC_SIZENWSE:k==N_RIGHT?IDC_SIZEWE:k==N_BOTTOM?IDC_SIZENS:k==N_BODY?IDC_IBEAM:IDC_ARROW));return TRUE;}
  case WM_LBUTTONDOWN:{int k=ui::notePart(n,(short)LOWORD(l),(short)HIWORD(l));
    if(k==N_COL){n->col=(n->col+1)%PAPER_N;noteTouch();ui::noteRepaint(n);InvalidateRect(n->he,0,TRUE);}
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
  case WM_COMMAND:if(HIWORD(w)==EN_CHANGE&&n->he&&!n->st)noteTouch();return 0;
#ifndef __APPLE__
  case WM_CTLCOLOREDIT:{static HBRUSH b[PAPER_N]={};u32 c=PAPER[n->col];COLORREF q=RGB(c>>16&255,c>>8&255,c&255);if(!b[n->col])b[n->col]=CreateSolidBrush(q);SetTextColor((HDC)w,RGB(0x3a,0x22,0x10));SetBkColor((HDC)w,q);return (LRESULT)b[n->col];}
  case WM_DPICHANGED:{int o=ui::dpi;ui::dpi=HIWORD(w);SendMessageW(n->he,WM_SETFONT,(WPARAM)ui::font(15),TRUE);ui::dpi=o;RECT r;GetWindowRect(h,&r);if(nDn!=n){RECT*q=(RECT*)l;r=*q;}SetWindowPos(h,0,r.left,r.top,noteS(n,n->w),noteS(n,n->h),SWP_NOZORDER|SWP_NOACTIVATE);ui::noteShape(n);return 0;}
  case WM_CLOSE:return 0;
#endif
  }return DefWindowProcW(h,m,w,l);}
static void noteMake(Note*n){
#ifdef __APPLE__
  n->hw=w_make(5,nProc,0,0,L"Desk Hamlet",n->x,n->y,n->w,n->h);n->he=w_make(6,0,n->hw,600,n->text,0,0,10,10);
#else
  n->hw=CreateWindowExW(WS_EX_TOOLWINDOW,L"KoyNot",L"Desk Hamlet",WS_POPUP|WS_CLIPCHILDREN,n->x,n->y,10,10,0,0,hI,0);if(!n->hw)return;
  n->he=CreateWindowExW(0,L"EDIT",crlf(n->text).c_str(),WS_CHILD|ES_MULTILINE|ES_AUTOVSCROLL|ES_WANTRETURN,0,0,10,10,n->hw,(HMENU)(INT_PTR)600,hI,0);SendMessageW(n->he,EM_LIMITTEXT,8000,0);int o=ui::dpi;ui::dpi=GetDpiForWindow(n->hw);SendMessageW(n->he,WM_SETFONT,(WPARAM)ui::font(15),0);ui::dpi=o;
  int rc=1;DwmSetWindowAttribute(n->hw,33,&rc,sizeof rc);
#endif
  notePlace(n);ui::noteRepaint(n);
#ifndef __APPLE__
  SetWindowPos(n->hw,HWND_BOTTOM,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
#endif
  ShowWindow(n->hw,SW_SHOWNOACTIVATE);}
static Note*noteAdd(POINT p,bool front){if(notes.size()>=60)return 0;auto*n=new Note;n->x=p.x;n->y=p.y;n->col=notes.empty()?0:(notes.back()->col+1)%PAPER_N;notes.push_back(n);noteMake(n);if(!n->hw){notes.pop_back();delete n;return 0;}
  bool in;RECT a=workAt(p,in);int w=noteS(n,n->w),h=noteS(n,n->h);n->x=(std::max)((int)a.left,(std::min)(n->x,(int)a.right-w));n->y=(std::max)((int)a.top,(std::min)(n->y,(int)a.bottom-h));notePlace(n);
  if(front){SetForegroundWindow(n->hw);n->act=true;ui::noteRepaint(n);SetFocus(n->he);}noteTouch();return n;}
static void noteTray(){POINT p;GetCursorPos(&p);bool in;RECT a=workAt(p,in);int k=(int)notes.size()%6*28;noteAdd({(a.left+a.right)/2-130+k,(a.top+a.bottom)/2-180+k},true);}
static void noteLoad(){wstring f=DIR+L"\\notlar.sav";std::string s;if(!readFrom(f,0,s)){nBad=GetFileAttributesW(f.c_str())!=INVALID_FILE_ATTRIBUTES&&GetFileAttributesW((f+L".tmp").c_str())==INVALID_FILE_ATTRIBUTES;return;}
  for(size_t i=0;i<s.size();){size_t e=s.find('\n',i);if(e==std::string::npos)e=s.size();std::string l=s.substr(i,e-i);i=e+1;int a,b,c,d,k;if(sscanf(l.c_str(),"acik %d",&a)==1)noteOn=a!=0;else if(sscanf(l.c_str(),"gun %d %d %d",&a,&b,&c)==3){nDay=a;nToday=b;nTotal=c;}
    else if(sscanf(l.c_str(),"not %d %d %d %d %d",&a,&b,&c,&d,&k)==5){size_t t=l.find('\t'),q=t==std::string::npos?t:l.find('\t',t+1);if(q==std::string::npos)continue;auto*n=new Note;n->x=a;n->y=b;n->w=(std::max)(170,(std::min)(900,c));n->h=(std::max)(130,(std::min)(900,d));n->col=k<0||k>=PAPER_N?0:k;n->repo=unesc(l.substr(t+1,q-t-1));n->text=unesc(l.substr(q+1));notes.push_back(n);}}
  for(size_t i=0;i<notes.size();){noteMake(notes[i]);if(notes[i]->hw)i++;else{nBad=true;delete notes[i];notes.erase(notes.begin()+i);}}}
static void noteEnd(){for(auto*n:notes){if(!n->st)noteSync(n);else if(n->st<3){if(n->st==1)notePay(n,true);n->st=3;}}noteSave();}

// --- sag tiklayinca cikan tabela ---
static HWND hT=0; static POINT tP; static ULONGLONG tT0=0; static bool tHot=false;
static void signHide(){if(hT){HWND h=hT;hT=0;DestroyWindow(h);}}
static void signTake(){POINT p=tP;signHide();noteAdd(p,true);}
static LRESULT CALLBACK tProc(HWND h,UINT m,WPARAM w,LPARAM l){switch(m){
  case WM_PAINT:{PAINTSTRUCT p;HDC d=BeginPaint(h,&p);RECT r;GetClientRect(h,&r);if(r.right>0){using namespace ui;int o=dpi;dpi=GetDpiForWindow(h);cv=&nc;size(nc,r.right,r.bottom);setClip(0,0,r.right,r.bottom);pbox(0,0,r.right,r.bottom,tHot?0x9a6a40:0x7a5033,0x24150c);grain(U(),U(),r.right-2*U(),r.bottom-2*U(),tHot?0x9a6a40:0x7a5033,5);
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
  if(hT&&!lw&&(ld||l&1)){POINT p;GetCursorPos(&p);RECT q;GetWindowRect(hT,&q);if(!PtInRect(&q,p))signHide();}rw=rd;lw=ld;}
// Win+D masaustunu her seyin ustune cikarir; notlar da onunla yukselir, baska pencereye gecilince yine alta iner
static void noteZ(){HWND f=GetForegroundWindow();if(notes.empty()||!f)return;bool d=isDesk(f);auto all=[](HWND z){for(auto*n:notes)if(n->hw)SetWindowPos(n->hw,z,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);};
  if(!nUp&&d){HWND h=notes[0]->hw;bool below=false;for(int k=0;h&&k<400&&!below;k++){h=GetWindow(h,GW_HWNDNEXT);below=h&&isDesk(h)&&FindWindowExW(h,0,L"SHELLDLL_DefView",0);}if(!below){nUp=true;all(HWND_TOPMOST);}}
  else if(nUp&&!d&&!noteOf(f)&&f!=hT){nUp=false;all(HWND_NOTOPMOST);all(HWND_BOTTOM);}}
static void noteReg(){WNDCLASSW c={};c.hInstance=hI;c.hCursor=LoadCursorW(0,IDC_ARROW);c.hIcon=LoadIconW(hI,MAKEINTRESOURCEW(1));c.lpfnWndProc=nProc;c.lpszClassName=L"KoyNot";RegisterClassW(&c);c.lpfnWndProc=tProc;c.lpszClassName=L"KoyNotT";c.style=CS_DROPSHADOW;RegisterClassW(&c);}
#endif
static void noteTick(ULONGLONG now){signPoll();static ULONGLONG t=0;if(now-t<100)return;t=now;POINT p;GetCursorPos(&p);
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
static bool noteKey(const MSG&m){if(m.message!=WM_KEYDOWN)return false;for(auto*n:notes)if(m.hwnd==n->he){if(m.wParam==VK_ESCAPE){noteSync(n);SetFocus(n->hw);return true;}
#ifndef __APPLE__
    if(m.wParam=='A'&&GetKeyState(VK_CONTROL)<0&&GetKeyState(VK_MENU)>=0){SendMessageW(n->he,EM_SETSEL,0,-1);return true;}
#endif
    return false;}return false;}
