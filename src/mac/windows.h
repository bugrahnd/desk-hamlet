// Koyun kullandigi Win32 cagrilarinin macOS karsiligi. Kod icinde yollar hep '\' ile durur, disk sinirinda '/' olur.
#pragma once
#include "mac.h"
#include <string>
#include <vector>
#include <deque>
#include <wchar.h>
#include <wctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <math.h>
#include <limits.h>
#include <locale.h>
#include <pthread.h>
#include <dirent.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/file.h>
#include <copyfile.h>
#include <malloc/malloc.h>
typedef int BOOL,LONG; typedef unsigned char BYTE; typedef unsigned char*PUCHAR; typedef unsigned short WORD; typedef unsigned int DWORD,UINT,ULONG,COLORREF; typedef unsigned long long ULONGLONG; typedef long long LONGLONG; typedef unsigned long WPARAM,SIZE_T; typedef long LPARAM,LRESULT,INT_PTR; typedef wchar_t*LPWSTR; typedef const wchar_t*LPCWSTR;
typedef HWND__*HWND; typedef void*HINSTANCE; typedef void*HICON; typedef void*HCURSOR; typedef void*HMENU; typedef void*HBRUSH; typedef void*HMONITOR;
#define WINAPI
#define CALLBACK
#define TRUE 1
#define FALSE 0
#define MAX_PATH 1024
#define LOWORD(l) ((WORD)((unsigned long)(l)&0xffff))
#define HIWORD(l) ((WORD)(((unsigned long)(l)>>16)&0xffff))
#define RGB(r,g,b) ((COLORREF)((r)|((g)<<8)|((b)<<16)))
#define GET_WHEEL_DELTA_WPARAM(w) ((short)HIWORD(w))
struct RECT{LONG left,top,right,bottom;}; struct POINT{LONG x,y;}; struct SIZE{LONG cx,cy;}; struct FILETIME{DWORD dwLowDateTime,dwHighDateTime;}; struct SYSTEMTIME{WORD wYear,wMonth,wDayOfWeek,wDay,wHour,wMinute,wSecond,wMilliseconds;};
union LARGE_INTEGER{LONGLONG QuadPart;};
static inline int MulDiv(int a,int b,int c){return (int)(((long long)a*b+c/2)/c);}
static inline BOOL PtInRect(const RECT*r,POINT p){return p.x>=r->left&&p.x<r->right&&p.y>=r->top&&p.y<r->bottom;}
static inline BOOL EqualRect(const RECT*a,const RECT*b){return !memcmp(a,b,sizeof*a);}
#define _time64(p) ((long long)time(0))
#define _atoi64 atoll
#define _wcsicmp wcscasecmp
static inline int _wtoi(const wchar_t*s){return (int)wcstol(s,0,10);} static inline double _wtof(const wchar_t*s){return wcstod(s,0);}

// --- metin ve yol ---
static inline std::wstring w_u16(const std::string&s){std::wstring o;for(size_t i=0;i<s.size();){unsigned char c=s[i];int n=c<0x80?0:c>=0xf0?3:c>=0xe0?2:c>=0xc0?1:0;unsigned v=n==0?c:c&(0x3f>>n);i++;while(n-->0&&i<s.size()&&(s[i]&0xc0)==0x80)v=v<<6|(s[i++]&0x3f);o+=(wchar_t)v;}return o;}
static inline std::string w_u8(const std::wstring&w){std::string o;for(size_t i=0;i<w.size();i++){unsigned v=(unsigned)w[i];if(v>=0xd800&&v<0xdc00&&i+1<w.size()&&(unsigned)w[i+1]>=0xdc00&&(unsigned)w[i+1]<0xe000)v=0x10000+((v-0xd800)<<10)+((unsigned)w[++i]-0xdc00);if(v<0x80)o+=(char)v;else if(v<0x800){o+=(char)(0xc0|v>>6);o+=(char)(0x80|(v&63));}else if(v<0x10000){o+=(char)(0xe0|v>>12);o+=(char)(0x80|(v>>6&63));o+=(char)(0x80|(v&63));}else{o+=(char)(0xf0|v>>18);o+=(char)(0x80|(v>>12&63));o+=(char)(0x80|(v>>6&63));o+=(char)(0x80|(v&63));}}return o;}
static inline std::string w_path(const std::wstring&w){std::string s=w_u8(w);for(auto&c:s)if(c=='\\')c='/';return s;}
static inline std::wstring w_wpath(std::string s){for(auto&c:s)if(c=='/')c='\\';return w_u16(s);}

// --- zaman ---
static inline ULONGLONG GetTickCount64(){return (ULONGLONG)(mac_now()*1000);} static inline DWORD GetTickCount(){return (DWORD)GetTickCount64()^(DWORD)time(0);}
static inline void QueryPerformanceFrequency(LARGE_INTEGER*f){f->QuadPart=1000000000;} static inline void QueryPerformanceCounter(LARGE_INTEGER*f){f->QuadPart=(LONGLONG)(mac_now()*1e9);}
static inline void GetLocalTime(SYSTEMTIME*s){struct timespec ts;clock_gettime(CLOCK_REALTIME,&ts);struct tm t;localtime_r(&ts.tv_sec,&t);*s={(WORD)(t.tm_year+1900),(WORD)(t.tm_mon+1),(WORD)t.tm_wday,(WORD)t.tm_mday,(WORD)t.tm_hour,(WORD)t.tm_min,(WORD)t.tm_sec,(WORD)(ts.tv_nsec/1000000)};}
static inline FILETIME w_ft(const struct timespec&t){ULONGLONG v=((ULONGLONG)t.tv_sec+11644473600ull)*10000000ull+t.tv_nsec/100;return {(DWORD)v,(DWORD)(v>>32)};}
static inline void GetSystemTimeAsFileTime(FILETIME*f){struct timespec ts;clock_gettime(CLOCK_REALTIME,&ts);*f=w_ft(ts);}
static inline void Sleep(DWORD ms){usleep(ms*1000);}

// --- dosya ---
struct w_Handle{int fd;}; typedef w_Handle*HANDLE;
#define INVALID_HANDLE_VALUE ((HANDLE)-1)
#define INVALID_FILE_ATTRIBUTES 0xffffffffu
enum{GENERIC_READ=1,GENERIC_WRITE=2,FILE_SHARE_READ=1,FILE_SHARE_WRITE=2,FILE_SHARE_DELETE=4,OPEN_EXISTING=3,CREATE_ALWAYS=2,FILE_BEGIN=0,FILE_ATTRIBUTE_DIRECTORY=16,FILE_ATTRIBUTE_REPARSE_POINT=1024,MOVEFILE_REPLACE_EXISTING=1,GetFileExInfoStandard=0,FindExInfoBasic=1,FindExSearchNameMatch=0,FIND_FIRST_EX_LARGE_FETCH=2,ERROR_ALREADY_EXISTS=183};
static DWORD w_err=0; static inline DWORD GetLastError(){return w_err;}
static inline HANDLE CreateFileW(const wchar_t*p,DWORD a,DWORD,void*,DWORD m,DWORD,void*){int fd=open(w_path(p).c_str(),(a&GENERIC_WRITE?O_WRONLY|(m==CREATE_ALWAYS?O_CREAT|O_TRUNC:0):O_RDONLY)|O_CLOEXEC|O_NONBLOCK,0600);if(fd<0)return INVALID_HANDLE_VALUE;struct stat s;if(fstat(fd,&s)||!S_ISREG(s.st_mode)){close(fd);return INVALID_HANDLE_VALUE;}return new w_Handle{fd};}
static inline BOOL CloseHandle(HANDLE h){if(h&&h!=INVALID_HANDLE_VALUE){if(h->fd>=0)close(h->fd);delete h;}return TRUE;}
static inline BOOL ReadFile(HANDLE h,void*b,DWORD n,DWORD*g,void*){DWORD t=0;while(t<n){ssize_t k=read(h->fd,(char*)b+t,n-t);if(k<0&&errno==EINTR)continue;if(k<=0)break;t+=(DWORD)k;}if(g)*g=t;return TRUE;}
static inline BOOL WriteFile(HANDLE h,const void*b,DWORD n,DWORD*g,void*){DWORD t=0;while(t<n){ssize_t k=write(h->fd,(const char*)b+t,n-t);if(k<0&&errno==EINTR)continue;if(k<=0)break;t+=(DWORD)k;}if(g)*g=t;return t==n;}
static inline BOOL GetFileSizeEx(HANDLE h,LARGE_INTEGER*z){struct stat s;if(fstat(h->fd,&s)){z->QuadPart=0;return FALSE;}z->QuadPart=s.st_size;return TRUE;}
static inline BOOL SetFilePointerEx(HANDLE h,LARGE_INTEGER o,void*,DWORD){return lseek(h->fd,o.QuadPart,SEEK_SET)>=0;}
static inline BOOL MoveFileExW(const wchar_t*a,const wchar_t*b,DWORD){return !rename(w_path(a).c_str(),w_path(b).c_str());}
static inline BOOL DeleteFileW(const wchar_t*a){return !unlink(w_path(a).c_str());}
static inline BOOL CopyFileW(const wchar_t*a,const wchar_t*b,BOOL excl){return !copyfile(w_path(a).c_str(),w_path(b).c_str(),0,COPYFILE_DATA|(excl?COPYFILE_EXCL:0));}
static inline BOOL CreateDirectoryW(const wchar_t*a,void*){if(!mkdir(w_path(a).c_str(),0700))return TRUE;w_err=errno==EEXIST?ERROR_ALREADY_EXISTS:5;return FALSE;}
static inline DWORD GetFileAttributesW(const wchar_t*a){struct stat s;if(stat(w_path(a).c_str(),&s))return INVALID_FILE_ATTRIBUTES;return S_ISDIR(s.st_mode)?FILE_ATTRIBUTE_DIRECTORY:128;}
struct WIN32_FILE_ATTRIBUTE_DATA{DWORD dwFileAttributes;FILETIME ftCreationTime,ftLastAccessTime,ftLastWriteTime;DWORD nFileSizeHigh,nFileSizeLow;};
static inline BOOL GetFileAttributesExW(const wchar_t*a,int,WIN32_FILE_ATTRIBUTE_DATA*d){struct stat s;if(stat(w_path(a).c_str(),&s))return FALSE;*d={S_ISDIR(s.st_mode)?(DWORD)FILE_ATTRIBUTE_DIRECTORY:128u,w_ft(s.st_birthtimespec),w_ft(s.st_atimespec),w_ft(s.st_mtimespec),(DWORD)((ULONGLONG)s.st_size>>32),(DWORD)s.st_size};return TRUE;}
struct WIN32_FIND_DATAW{DWORD dwFileAttributes;FILETIME ftLastWriteTime;DWORD nFileSizeHigh,nFileSizeLow;wchar_t cFileName[1024];};
// klasor gezme: isim suzgeci cagiranin isi; "ayrintili" ise tarih ve boyut da okunur. w_Handle'in fd'si -1, DIR ayri tutulur
struct w_Find:w_Handle{DIR*d;std::string p;bool full;}; 
static inline BOOL FindNextFileW(HANDLE h,WIN32_FIND_DATAW*f){w_Find*q=(w_Find*)h;while(struct dirent*e=readdir(q->d)){if(!strcmp(e->d_name,".")||!strcmp(e->d_name,".."))continue;std::wstring n=w_u16(e->d_name);if(n.size()>1023)continue;wcscpy(f->cFileName,n.c_str());unsigned char t=e->d_type;f->nFileSizeHigh=f->nFileSizeLow=0;f->ftLastWriteTime={0,0};if(q->full||t==DT_UNKNOWN){struct stat s;if(lstat((q->p+"/"+e->d_name).c_str(),&s))continue;t=S_ISDIR(s.st_mode)?DT_DIR:S_ISLNK(s.st_mode)?DT_LNK:DT_REG;f->ftLastWriteTime=w_ft(s.st_mtimespec);f->nFileSizeLow=(DWORD)s.st_size;}f->dwFileAttributes=t==DT_DIR?FILE_ATTRIBUTE_DIRECTORY:t==DT_LNK?FILE_ATTRIBUTE_REPARSE_POINT:128;return TRUE;}return FALSE;}
static inline BOOL FindClose(HANDLE h){w_Find*q=(w_Find*)h;closedir(q->d);delete q;return TRUE;}
static inline HANDLE w_find(const wchar_t*p,WIN32_FIND_DATAW*f,bool full){std::string s=w_path(p);s.resize(s.rfind('/'));DIR*d=opendir(s.c_str());if(!d)return INVALID_HANDLE_VALUE;w_Find*q=new w_Find;q->fd=-1;q->d=d;q->p=s;q->full=full;if(!FindNextFileW(q,f)){FindClose(q);return INVALID_HANDLE_VALUE;}return q;}
static inline HANDLE FindFirstFileW(const wchar_t*p,WIN32_FIND_DATAW*f){return w_find(p,f,true);}
static inline HANDLE FindFirstFileExW(const wchar_t*p,int,WIN32_FIND_DATAW*f,int,void*,int){return w_find(p,f,false);}
// ev ve veri klasorleri Windows adlariyla sorulur
static inline DWORD GetEnvironmentVariableW(const wchar_t*n,wchar_t*b,DWORD z){std::string k=w_u8(n),v;const char*h=getenv("HOME");if(k=="USERPROFILE")v=h?h:"";else if(k=="APPDATA"||k=="LOCALAPPDATA")v=h?std::string(h)+"/Library/Application Support":"";else if(const char*q=getenv(k.c_str()))v=q;std::wstring w=w_wpath(v);if(w.empty()||w.size()+1>z)return (DWORD)(w.empty()?0:w.size()+1);wcscpy(b,w.c_str());return (DWORD)w.size();}
static inline DWORD GetFullPathNameW(const wchar_t*p,DWORD n,wchar_t*b,void*){char r[PATH_MAX];std::string s=w_path(p);std::wstring w=realpath(s.c_str(),r)?w_wpath(r):std::wstring(p);if(w.size()+1>n)return 0;wcscpy(b,w.c_str());return (DWORD)w.size();}

// --- bellek, is parcacigi ---
enum{MEM_RESERVE=1,MEM_COMMIT=2,MEM_DECOMMIT=4,PAGE_READWRITE=4,THREAD_MODE_BACKGROUND_BEGIN=1};
static inline void*VirtualAlloc(void*a,SIZE_T n,DWORD,DWORD){if(a)return a;void*p=mmap(0,n,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);return p==MAP_FAILED?0:p;}
static inline void VirtualFree(void*a,SIZE_T n,DWORD){SIZE_T g=(SIZE_T)getpagesize(),s=((SIZE_T)a+g-1)&~(g-1),e=((SIZE_T)a+n)&~(g-1);if(e>s)mmap((void*)s,e-s,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON|MAP_FIXED,-1,0);}
typedef pthread_mutex_t CRITICAL_SECTION; static inline void InitializeCriticalSection(CRITICAL_SECTION*c){pthread_mutex_init(c,0);} static inline void EnterCriticalSection(CRITICAL_SECTION*c){pthread_mutex_lock(c);} static inline void LeaveCriticalSection(CRITICAL_SECTION*c){pthread_mutex_unlock(c);}
static inline LONG InterlockedExchange(volatile LONG*p,LONG v){return __atomic_exchange_n(p,v,__ATOMIC_SEQ_CST);}
struct w_Thr{DWORD(*f)(void*);void*a;}; static inline void*w_thr(void*q){w_Thr t=*(w_Thr*)q;delete(w_Thr*)q;t.f(t.a);return 0;}
static inline HANDLE CreateThread(void*,SIZE_T,DWORD(*f)(void*),void*a,DWORD,void*){pthread_t t;pthread_attr_t at;pthread_attr_init(&at);pthread_attr_setdetachstate(&at,PTHREAD_CREATE_DETACHED);w_Thr*q=new w_Thr{f,a};int e=pthread_create(&t,&at,w_thr,q);pthread_attr_destroy(&at);if(e){delete q;return 0;}return new w_Handle{-1};}
static inline int GetCurrentThread(){return 0;} static inline void SetThreadPriority(int,int){mac_utility();} static inline int GetCurrentProcess(){return 0;} static inline void SetProcessWorkingSetSize(int,SIZE_T,SIZE_T){malloc_zone_pressure_relief(0,0);}

// --- cizim: 32 bit tuval ve yazi ---
struct w_Obj{int kind;unsigned*px;int w,h;MacFont f;}; typedef w_Obj*HGDIOBJ; typedef w_Obj*HBITMAP; typedef w_Obj*HFONT; typedef RECT*HRGN;
struct w_DC{w_Obj*bm,*fn;COLORREF c;RECT clip;HWND win;}; typedef w_DC*HDC;
struct BITMAPINFOHEADER{DWORD biSize;LONG biWidth,biHeight;WORD biPlanes,biBitCount;DWORD a=0,b=0;LONG c=0,d=0;DWORD e=0,f=0;BITMAPINFOHEADER(){memset(this,0,sizeof*this);}BITMAPINFOHEADER(DWORD s,LONG w,LONG h,WORD p,WORD bc):biSize(s),biWidth(w),biHeight(h),biPlanes(p),biBitCount(bc){}};
struct BITMAPINFO{BITMAPINFOHEADER bmiHeader;};
#pragma pack(push,2)
struct BITMAPFILEHEADER{WORD t;DWORD s;WORD a,b;DWORD o;};
#pragma pack(pop)
enum{FW_NORMAL=400,FW_BOLD=700,DEFAULT_CHARSET=1,NONANTIALIASED_QUALITY=3,ANTIALIASED_QUALITY=4,CLEARTYPE_QUALITY=5,TRANSPARENT=1,SRCCOPY=0,DI_NORMAL=3,IMAGE_ICON=1,LR_SHARED=0x8000,
  DT_LEFT=0,DT_CENTER=1,DT_RIGHT=2,DT_VCENTER=4,DT_WORDBREAK=16,DT_SINGLELINE=32,DT_CALCRECT=1024,DT_NOPREFIX=2048,DT_END_ELLIPSIS=0x8000};
static inline HDC CreateCompatibleDC(HDC){return new w_DC{0,0,0,{0,0,99999,99999},0};} static inline void DeleteDC(HDC d){delete d;}
static inline HBITMAP CreateDIBSection(HDC,const BITMAPINFO*b,UINT,void**p,void*,DWORD){int w=b->bmiHeader.biWidth,h=abs(b->bmiHeader.biHeight);unsigned*q=(unsigned*)calloc((size_t)w*h+1,4);if(p)*p=q;return new w_Obj{1,q,w,h,{0,0}};}
static inline HFONT CreateFontW(int h,int,int,int,int wt,int,int,int,int,int,int,int q,int,const wchar_t*n){int k=q==NONANTIALIASED_QUALITY?(wt>=FW_BOLD?11:10):!wcscmp(n,L"Tahoma")?3:wcsstr(n,L"MDL2")?2:wcsstr(n,L"Semibold")?1:0;return new w_Obj{2,0,0,0,{abs(h),k}};}
static inline HGDIOBJ SelectObject(HDC d,HGDIOBJ o){if(!o)return 0;w_Obj*&s=o->kind==1?d->bm:d->fn;w_Obj*r=s;s=o;return r;}
static inline void DeleteObject(HGDIOBJ o){if(!o)return;free(o->px);delete o;} static inline void DeleteObject(HRGN r){delete r;}
static inline HRGN CreateRectRgn(int a,int b,int c,int d){return new RECT{a,b,c,d};} static inline void SelectClipRgn(HDC d,HRGN r){d->clip=*r;}
static inline void GdiFlush(){} static inline void SetBkMode(HDC,int){} static inline void SetTextColor(HDC d,COLORREF c){d->c=c;}
static inline void DrawTextW(HDC d,const wchar_t*s,int,RECT*r,UINT f){if(!d->fn)return;MacRect m={r->left,r->top,r->right,r->bottom};MacRect c={d->clip.left,d->clip.top,d->clip.right,d->clip.bottom};bool calc=f&DT_CALCRECT;if(!calc&&!d->bm)return;
  mac_text(calc?0:d->bm->px,calc?0:d->bm->w,calc?0:d->bm->h,c,d->fn->f,w_u8(s),m,(d->c&255)<<16|(d->c&0xff00)|(d->c>>16&255),(f&DT_CENTER?1:0)|(f&DT_RIGHT?2:0)|(f&DT_SINGLELINE?4:0)|(f&DT_END_ELLIPSIS?8:0)|(f&DT_WORDBREAK?16:0)|(calc?32:0));if(calc)*r={m.l,m.t,m.r,m.b};}
static inline void GetTextExtentPoint32W(HDC d,const wchar_t*s,int n,SIZE*z){int w=0,h=0;if(d->fn)mac_measure(d->fn->f,w_u8(std::wstring(s,n)),w,h);*z={w,h};}
static inline int GetDeviceCaps(HDC,int){return 96;} 
#define LOGPIXELSX 88
#define MAKEINTRESOURCEW(i) ((const wchar_t*)(size_t)(i))
static inline HICON LoadImageW(HINSTANCE,const wchar_t*,int,int,int,int){return 0;} static inline void DrawIconEx(HDC d,int x,int y,HICON,int w,int h,int,void*,int){if(d->bm)mac_drawIcon(d->bm->px,d->bm->w,d->bm->h,x,y,w,h);}

// --- pencere ve mesajlar ---
enum{WM_DESTROY=2,WM_SIZE=5,WM_ACTIVATE=6,WM_PAINT=15,WM_CLOSE=16,WM_QUIT=18,WM_ERASEBKGND=20,WM_ENDSESSION=22,WM_SETTINGCHANGE=26,WM_SETCURSOR=32,WM_MOUSEACTIVATE=33,WM_GETMINMAXINFO=36,WM_SETFONT=48,WM_DISPLAYCHANGE=126,WM_NCHITTEST=132,WM_KEYDOWN=256,WM_COMMAND=273,WM_TIMER=275,WM_MOUSEMOVE=512,WM_LBUTTONDOWN=513,WM_LBUTTONUP=514,WM_RBUTTONUP=517,WM_MOUSEWHEEL=522,WM_MOUSELEAVE=675,WM_DPICHANGED=736,WM_USER=1024,WM_APP=0x8000,
  WA_INACTIVE=0,EN_SETFOCUS=256,EN_CHANGE=768,EN_KILLFOCUS=512,EM_LIMITTEXT=197,VK_TAB=9,VK_RETURN=13,VK_SHIFT=16,VK_CONTROL=17,VK_ESCAPE=27,VK_SPACE=32,VK_UP=38,VK_DOWN=40,
  SW_HIDE=0,SW_SHOWNORMAL=1,SW_SHOWNOACTIVATE=4,SW_SHOW=5,SW_SHOWNA=8,SW_RESTORE=9,WS_CHILD=0x40000000,WS_OVERLAPPEDWINDOW=0xcf0000,WS_CLIPCHILDREN=0x2000000,ES_AUTOHSCROLL=128,WS_EX_TOPMOST=8,WS_EX_TOOLWINDOW=128,SWP_NOSIZE=1,SWP_NOMOVE=2,SWP_NOZORDER=4,SWP_NOACTIVATE=16,SWP_SHOWWINDOW=64,SPI_GETWORKAREA=48,HTCLIENT=1,NIM_ADD=0,NIM_MODIFY=1,NIM_DELETE=2,PM_REMOVE=1,SND_MEMORY=4,SND_ASYNC=1,SND_NODEFAULT=2};
#define WS_POPUP 0x80000000u
#define HWND_TOPMOST ((HWND)-1)
#define IDC_ARROW ((const wchar_t*)1)
#define IDC_HAND ((const wchar_t*)2)
#define IDC_IBEAM IDC_ARROW
#define IDC_SIZENWSE IDC_ARROW
#define IDC_SIZEWE IDC_ARROW
#define IDC_SIZENS IDC_ARROW
typedef LRESULT(*WNDPROC)(HWND,UINT,WPARAM,LPARAM); struct MSG{HWND hwnd;UINT message;WPARAM wParam;LPARAM lParam;}; struct MINMAXINFO{POINT ptMinTrackSize;}; struct PAINTSTRUCT{RECT rcPaint;HDC dc;};
static inline LRESULT DefWindowProcW(HWND,UINT,WPARAM,LPARAM){return 0;}
static inline LRESULT SendMessageW(HWND h,UINT m,WPARAM w,LPARAM l){return h&&h->proc?h->proc(h,m,w,l):0;} static inline BOOL PostMessageW(HWND h,UINT m,WPARAM w,LPARAM l){mac_post(h,m,w,l);return TRUE;}
static inline void PostQuitMessage(int){mac_post(0,WM_QUIT,0,0);}
static inline void DestroyWindow(HWND h){if(!h||h->dead)return;h->dead=true;SendMessageW(h,WM_DESTROY,0,0);mac_destroy(h);}
static inline HWND w_make(int kind,WNDPROC p,HWND parent,int id,const std::wstring&t,int x,int y,int w,int h){HWND n=new HWND__;n->kind=kind;n->proc=p;n->parent=parent;n->id=id;mac_create(n,w_u8(t),x,y,w,h);return n;}
static inline void ShowWindow(HWND h,int c){mac_show(h,c==SW_HIDE?0:c==SW_SHOW||c==SW_RESTORE?2:1);} static inline void SetForegroundWindow(HWND h){mac_show(h,2);} static inline HWND GetForegroundWindow(){return mac_front();}
static inline BOOL IsWindowVisible(HWND h){return h&&h->vis;} static inline BOOL IsIconic(HWND h){return mac_icon_(h);}
static inline void GetClientRect(HWND h,RECT*r){MacRect m=mac_client(h);*r={0,0,m.r-m.l,m.b-m.t};}
// yazi kutulari icin: konum ust pencerenin icindedir
static inline void GetWindowRect(HWND h,RECT*r){*r={h->rc.l,h->rc.t,h->rc.r,h->rc.b};} static inline void MapWindowPoints(HWND,HWND,POINT*,int){}
static inline void SetWindowPos(HWND h,HWND,int x,int y,int w,int hh,UINT f){mac_move(h,x,y,w,hh);if(f&SWP_SHOWWINDOW)mac_show(h,2);}
static inline void InvalidateRect(HWND h,const RECT*r,BOOL){if(!h)return;MacRect m=r?MacRect{r->left,r->top,r->right,r->bottom}:MacRect{0,0,99999,99999};if(h->dirty){m.l=m.l<h->dr.l?m.l:h->dr.l;m.t=m.t<h->dr.t?m.t:h->dr.t;m.r=m.r>h->dr.r?m.r:h->dr.r;m.b=m.b>h->dr.b?m.b:h->dr.b;}h->dr=m;h->dirty=true;}
static inline HDC BeginPaint(HWND h,PAINTSTRUCT*p){RECT c;GetClientRect(h,&c);MacRect d=h->dirty?h->dr:MacRect{0,0,99999,99999};h->dirty=false;p->rcPaint={d.l<0?0:d.l,d.t<0?0:d.t,d.r>c.right?c.right:d.r,d.b>c.bottom?c.bottom:d.b};p->dc=CreateCompatibleDC(0);p->dc->win=h;return p->dc;}
static inline void EndPaint(HWND,PAINTSTRUCT*p){DeleteDC(p->dc);} static inline void BitBlt(HDC d,int,int y,int,int h,HDC s,int,int,DWORD){if(d->win&&s->bm)mac_blit(d->win,s->bm->px,s->bm->w,s->bm->h,y,y+h);}
static inline void SetTimer(HWND h,int,UINT ms,void*){if(!h->timer){h->timer=true;h->tNext=mac_now()+ms/1000.;}} static inline void KillTimer(HWND h,int){h->timer=false;}
static inline void SetFocus(HWND h){mac_focus(h);} static inline HWND GetFocus(){return mac_focused();}
static inline void SetWindowTextW(HWND h,const wchar_t*s){mac_setText(h,w_u8(s));} static inline int GetWindowTextW(HWND h,wchar_t*b,int n){std::wstring s=w_u16(mac_getText(h));if((int)s.size()>n-1)s.resize(n-1);wcscpy(b,s.c_str());return (int)s.size();}
static inline int GetWindowTextLengthW(HWND h){return (int)w_u16(mac_getText(h)).size();} static inline void SetCapture(HWND){} static inline void ReleaseCapture(){}
static inline void GetCursorPos(POINT*p){int x=0,y=0;mac_cursor(x,y);p->x=x;p->y=y;} static inline void ScreenToClient(HWND h,POINT*p){int x=p->x,y=p->y;mac_toClient(h,x,y);p->x=x;p->y=y;}
static inline int GetKeyState(int k){return mac_mod(k==VK_SHIFT?1:0)?-1:0;} static inline UINT GetDpiForWindow(HWND h){return (UINT)(96*mac_scale(h)+.5);}
static inline HCURSOR LoadCursorW(HINSTANCE,const wchar_t*c){return (HCURSOR)c;} static inline void SetCursor(HCURSOR c){mac_hand(c==(HCURSOR)IDC_HAND);}
struct TRACKMOUSEEVENT{DWORD a,b;HWND h;DWORD c;}; static inline void TrackMouseEvent(TRACKMOUSEEVENT*){} 
#define TME_LEAVE 2
extern std::deque<MSG> w_queue; bool w_peek(MSG*m);
static inline BOOL PeekMessageW(MSG*m,void*,int,int,int){return w_peek(m);} static inline void TranslateMessage(const MSG*){} static inline void DispatchMessageW(const MSG*m){if(m->hwnd&&!m->hwnd->dead)SendMessageW(m->hwnd,m->message,m->wParam,m->lParam);}
static inline void ShellExecuteW(HWND,const wchar_t*,const wchar_t*f,const wchar_t*,const wchar_t*,int){std::wstring s=f;mac_open(s.find(L"://")!=std::wstring::npos?w_u8(s):w_path(s));}
static inline void PlaySoundW(const wchar_t*p,void*,int){if(!p){mac_play(0,0);return;}DWORD n;memcpy(&n,(const char*)p+4,4);mac_play(p,n+8);}
extern std::vector<std::wstring> w_args; static inline LPWSTR*CommandLineToArgvW(int,int*c){static std::vector<wchar_t*> v;v.clear();for(auto&a:w_args)v.push_back(&a[0]);*c=(int)v.size();return v.data();} static inline int GetCommandLineW(){return 0;}
#include <mach-o/dyld.h>
static inline DWORD GetModuleFileNameW(HINSTANCE,wchar_t*b,DWORD n){char p[PATH_MAX],r[PATH_MAX];uint32_t z=sizeof p;if(_NSGetExecutablePath(p,&z)||!realpath(p,r))return 0;std::wstring w=w_wpath(r);if(w.size()+1>n)return 0;wcscpy(b,w.c_str());return (DWORD)w.size();}
#define DIR koyDIR // <dirent.h> ayni adi kullaniyor
