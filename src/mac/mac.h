// Cocoa tarafi (mac.mm) ile koy arasindaki dar kopru: yalnizca duz C++ turleri
#pragma once
#include <string>
#include <vector>
#include <utility>
struct HWND__; typedef long (*MacProc)(HWND__*,unsigned,unsigned long,long);
struct MacRect{int l,t,r,b;};
// pencere: kind 0 yalnizca mesaj, 1 koy seridi, 2 uygulama, 3 menu, 4 yazi kutusu, 5 masaustu notu, 6 notun yazisi, 7 sag tik tabelasi
struct HWND__{int kind=0;MacProc proc=0;HWND__*parent=0;int id=0;void*win=0,*view=0;bool vis=false,dirty=false,timer=false,dead=false;MacRect dr={0,0,0,0},rc={0,0,0,0};double tNext=0;};
struct MacMon{MacRect all,work;bool prim;std::string id;};
void mac_init(bool ui); double mac_now(); std::string mac_res(const char*name);
bool mac_lzma(const std::string&file,void*to,size_t n);
void mac_create(HWND__*h,const std::string&title,int x,int y,int w,int hh); void mac_destroy(HWND__*h); void mac_show(HWND__*h,int how/*0 gizle 1 goster 2 one getir*/);
void mac_move(HWND__*h,int x,int y,int w,int hh); MacRect mac_client(HWND__*h); double mac_scale(HWND__*h); bool mac_icon_(HWND__*h);
void mac_focus(HWND__*h); HWND__*mac_focused(); HWND__*mac_front(); void mac_blit(HWND__*h,const unsigned*px,int w,int hh,int top,int bottom);
void mac_setText(HWND__*h,const std::string&); std::string mac_getText(HWND__*h);
// notun bicimli yazisi; konumlar UTF-16 birimi, bitler 1 kalin 2 italik 4 alti 8 ustu cizili
std::vector<std::pair<int,int>> mac_edRuns(HWND__*h); void mac_edFormat(HWND__*h,const std::vector<std::pair<int,int>>&); int mac_edStyle(HWND__*h); void mac_edToggle(HWND__*h,int b);
std::u16string mac_edText(HWND__*h); void mac_edSel(HWND__*h,int&a,int&b); void mac_edSet(HWND__*h,int a,int b); void mac_edPut(HWND__*h,int a,int b,const std::u16string&);
// resimler: uzun kenar m'ye kucultulur, pikseller 0xRRGGBB
bool mac_picRead(const std::string&f,int m,int&w,int&h,std::vector<unsigned>&px); bool mac_picClip(int m,int&w,int&h,std::vector<unsigned>&px); bool mac_picWrite(const std::string&f,int w,int h,const unsigned*px); void mac_pickPic(void(*done)(const std::string&));
void mac_cursor(int&x,int&y); void mac_toClient(HWND__*h,int&x,int&y); bool mac_mod(int k/*0 komut 1 shift*/);
void mac_hand(bool on); bool mac_rdesk(int&x,int&y); bool mac_btn(); MacRect mac_frame(HWND__*h); // masaustune sag tik, sol dugme, pencerenin yeri
bool mac_wait(double sec); void mac_pump(); void mac_wake();
void mac_post(HWND__*,unsigned,unsigned long,long); extern HWND__*macMain; extern std::vector<HWND__*> macWins;
void mac_village(HWND__*h,const unsigned*px,int W,int H,int vx,int vw,float alpha,int x,int y,int w,int hh,int pct,const MacRect*dirty,int n); void mac_grab(HWND__*h,bool on);
std::vector<MacMon> mac_mons(); bool mac_full(const MacRect&); bool mac_over(const MacRect&,double part);
// yazi: kind 0 duz 1 kalin 2 simge 3 tabela, 10/11 piksel (kucuk/kalin, yumusatmasiz)
struct MacFont{int px,kind;}; void mac_measure(const MacFont&,const std::string&,int&w,int&h);
// bayraklar: 1 orta 2 sag 4 tek satir+dikey orta 8 uc nokta 16 sar 32 yalnizca olc
void mac_text(unsigned*px,int W,int H,const MacRect&clip,const MacFont&,const std::string&,MacRect&r,unsigned rgb,int flags);
void mac_drawIcon(unsigned*px,int W,int H,int x,int y,int w,int h);
void mac_status(const std::string&tip,bool remove); void mac_notify(const std::string&t,const std::string&m);
void mac_play(const void*wav,size_t n); bool mac_turkish();
void mac_open(const std::string&urlOrPath); void mac_openWith(const std::string&app,const std::string&dir); std::string mac_appPath(const char*bundleId); bool mac_scheme(const char*);
std::vector<int> mac_parents(int pid); bool mac_activate(const std::vector<int>&); int mac_frontPid(); std::string mac_frontApp(); double mac_idle();
void mac_pick(HWND__*owner,const std::string&title,void(*done)(const std::string&)); bool mac_http(const std::string&url,std::string&out,size_t cap);
void*mac_watch(const std::string&dir); void mac_changed(void*w,std::vector<std::string>&rel);
void mac_utility();
