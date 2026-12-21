static void present(){static int la=-1,lv=0;static POINT lp={-1,-1};static SIZE ls={0,0};int al=(int)(fade*255);SIZE s={SX(vW),SX(HH)};if(dirty.empty()&&al==la&&lp.x==wp.x&&lp.y==wp.y&&lv==vX&&ls.cx==s.cx&&ls.cy==s.cy)return;
  vector<MacRect> d;for(auto&r:dirty)d.push_back({r.l,r.t,r.r,r.b});mac_village(hV,fb.data(),W,HH,vX,vW,al/255.f,wp.x,wp.y,s.cx,s.cy,z2,d.data(),(int)d.size());la=al;lp=wp;ls=s;lv=vX;}
static void openView(){if(hV){HWND h=hV;hV=0;DestroyWindow(h);}grab=false;grabH=-1;hV=w_make(1,vProc,0,0,L"Desk Hamlet",0,0,W,HH);rebuild();frame();present();if(!paused&&!away)ShowWindow(hV,SW_SHOWNOACTIVATE);}
// ekranin rengini okumak macOS'ta ekran kaydi izni ister; koy bunu istemez, kendi isigiyla kalir
static void senseEnv(){}
static bool isCovered(){if(mons.empty())findMon();RECT a=mons[monNow].all;return mac_full({a.left,a.top,a.right,a.bottom});}
static int deskOnly_(){return deskOnly;} static void setDesk(int a){deskOnly=a!=0;}
static bool windowOver(){return mac_over({wp.x+12,wp.y+SX(HH-150),wp.x+SX(vW)-12,wp.y+SX(HH)-4},.04);}
static void onLeftClick(POINT){} static void clearFront(){}
static bool ctrlOn(POINT&p){GetCursorPos(&p);bool c=mac_mod(0);
#ifdef KOYTEST
  if(FILE*f=fopen("fare.txt","r")){int a,b,d;if(fscanf(f,"%d %d %d",&a,&b,&d)==3){p.x=a;p.y=b;c=d!=0;}fclose(f);}
#endif
  return c;}
