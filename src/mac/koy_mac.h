// koy.cpp'nin pencere bolumunun macOS hali: serit Dock'un hemen ustunde durur
static void setGrab(int h){bool g=h!=-1;grabH=h;if(g==grab||!hV)return;grab=g;mac_grab(hV,g);}
static LRESULT CALLBACK vProc(HWND h,UINT m,WPARAM,LPARAM){if(m==WM_LBUTTONDOWN&&grab){int q=grabH;setGrab(-1);viewClick(q);}if(m==WM_DESTROY&&h==hV)hV=0;return 0;}
struct Mon{RECT all,work;bool prim;wstring id;}; static vector<Mon> mons; static int monNow=0; static bool monLost=false; static int vX=0,vW=330;
static void place(); static void findMon(){mons.clear();for(auto&m:mac_mons())mons.push_back({{m.all.l,m.all.t,m.all.r,m.all.b},{m.work.l,m.work.t,m.work.r,m.work.b},m.prim,u16(m.id)});if(mons.empty())mons.push_back({{0,0,1440,900},{0,25,1440,900},true,L""});
