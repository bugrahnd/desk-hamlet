// Desk Hamlet'in macOS yuzu: serit penceresi, uygulama penceresi, menu cubugu simgesi, yazi, bildirim, dosya izleme.
#import <Cocoa/Cocoa.h>
#import <QuartzCore/QuartzCore.h>
#import <CoreText/CoreText.h>
#import <CoreServices/CoreServices.h>
#import <UserNotifications/UserNotifications.h>
#import <IOSurface/IOSurfaceObjC.h>
#import <ImageIO/ImageIO.h>
#include <compression.h>
#include <sys/sysctl.h>
#include <mach/mach_time.h>
#include <mutex>
#include <map>
#include <algorithm>
#include "mac.h"
enum{M_DESTROY=2,M_ACTIVATE=6,M_PAINT=15,M_CLOSE=16,M_ENDSESSION=22,M_DISPLAY=126,M_KEYDOWN=256,M_COMMAND=273,M_MOUSEMOVE=512,M_LDOWN=513,M_LUP=514,M_RUP=517,M_WHEEL=522,M_LEAVE=675,M_USER=1024,M_APP=0x8000};
HWND__*macMain=0; std::vector<HWND__*> macWins; void mac_queue(HWND__*,unsigned,unsigned long,long);
static NSString*S(const std::string&s){return [[NSString alloc] initWithBytes:s.data() length:s.size() encoding:NSUTF8StringEncoding]?:@"";}
static std::string U(NSString*s){const char*c=s.UTF8String;return c?c:"";}
static long LP(int x,int y){return (long)(((unsigned long)(unsigned short)y<<16)|(unsigned short)x);}
static CGFloat primH(){NSArray*a=NSScreen.screens;return a.count?((NSScreen*)a[0]).frame.size.height:0;}
static NSRect flip(int x,int y,int w,int h){return NSMakeRect(x,primH()-y-h,w,h);}
static NSWindow*WIN(HWND__*h){return (__bridge NSWindow*)h->win;}
static NSView*VIEW(HWND__*h){return (__bridge NSView*)h->view;}
double mac_now(){return clock_gettime_nsec_np(CLOCK_UPTIME_RAW)/1e9;}
void mac_utility(){pthread_set_qos_class_self_np(QOS_CLASS_UTILITY,0);}
std::string mac_res(const char*n){@autoreleasepool{return U(NSBundle.mainBundle.resourcePath)+"/"+n;}}
bool mac_lzma(const std::string&f,void*to,size_t n){@autoreleasepool{NSData*d=[NSData dataWithContentsOfFile:S(f)];return d&&compression_decode_buffer((uint8_t*)to,n,(const uint8_t*)d.bytes,d.length,0,COMPRESSION_LZMA)==n;}}
bool mac_turkish(){@autoreleasepool{return [NSLocale.preferredLanguages.firstObject hasPrefix:@"tr"];}}

// --- mesaj kuyrugu ---
static std::mutex mq; struct PM{HWND__*h;unsigned m;unsigned long w;long l;}; static std::vector<PM> posted;
void mac_wake(){if(NSApp)@autoreleasepool{[NSApp postEvent:[NSEvent otherEventWithType:NSEventTypeApplicationDefined location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil subtype:0 data1:0 data2:0] atStart:NO];}}
void mac_post(HWND__*h,unsigned m,unsigned long w,long l){{std::lock_guard<std::mutex> g(mq);posted.push_back({h,m,w,l});}mac_wake();}
static void drain(){std::vector<PM> v;{std::lock_guard<std::mutex> g(mq);v.swap(posted);}for(auto&p:v)mac_queue(p.h,p.m,p.w,p.l);}
void mac_pump(){@autoreleasepool{while(NSEvent*e=[NSApp nextEventMatchingMask:NSEventMaskAny untilDate:NSDate.distantPast inMode:NSDefaultRunLoopMode dequeue:YES])[NSApp sendEvent:e];}drain();}
// kisa beklemeler hassas uyur: olay dongusunun kendi zamanlayicisi arka planda 50 ms'ye kadar gecikebiliyor
static bool peek(NSDate*d){return [NSApp nextEventMatchingMask:NSEventMaskAny untilDate:d inMode:NSDefaultRunLoopMode dequeue:NO]!=nil;}
bool mac_wait(double s){double n=mac_now();for(auto*h:macWins)if(h->timer&&!h->dead)s=std::min(s,std::max(0.001,h->tNext-n));bool ui=false;for(auto*h:macWins)ui|=h->vis&&!h->dead&&(h->kind==2||h->kind==3);@autoreleasepool{if(s>.08)return peek([NSDate dateWithTimeIntervalSinceNow:s]);
  static double tb=0;if(!tb){mach_timebase_info_data_t t;mach_timebase_info(&t);tb=(double)t.denom/t.numer*1e9;}uint64_t end=mach_absolute_time()+(uint64_t)(s*tb);if(!ui){for(uint64_t now;(now=mach_absolute_time())<end;)mach_wait_until(std::min(end,now+(uint64_t)(.012*tb)));return false;} // yalnizca koy varken olaylara kare basinda bakmak yeter; tek uzun uyku gecikiyor
  for(;;){if(peek(NSDate.distantPast))return true;uint64_t now=mach_absolute_time();if(now>=end)return false;mach_wait_until(std::min(end,now+(uint64_t)(.012*tb)));}}}

// --- pencereler ---
@interface KoyWin:NSPanel
@property HWND__*h;
@end
@implementation KoyWin
-(BOOL)canBecomeKeyWindow{return self.h&&self.h->kind!=1&&self.h->kind!=7;}
-(BOOL)canBecomeMainWindow{return self.h&&self.h->kind==2;}
-(NSRect)constrainFrameRect:(NSRect)r toScreen:(NSScreen*)s{return self.h&&self.h->kind==2?[super constrainFrameRect:r toScreen:s]:r;}
@end
// baska yerden yapistirilan yazi duz gelir
@interface KoyText:NSTextView
@end
@implementation KoyText
-(void)paste:(id)s{NSPasteboard*p=NSPasteboard.generalPasteboard;bool url=[p canReadObjectForClasses:@[NSURL.class] options:@{NSPasteboardURLReadingFileURLsOnlyKey:@YES,NSPasteboardURLReadingContentsConformToTypesKey:@[@"public.image"]}];
  if((url||![p availableTypeFromArray:@[NSPasteboardTypeString]])&&[p canReadObjectForClasses:@[NSURL.class,NSImage.class] options:nil]){KoyWin*w=(KoyWin*)self.window;if([w isKindOfClass:KoyWin.class]&&w.h&&!w.h->dead&&w.h->proc)w.h->proc(w.h,M_COMMAND,((unsigned long)773<<16)|600,0);return;}[self pasteAsPlainText:s];}
-(BOOL)validateUserInterfaceItem:(id<NSValidatedUserInterfaceItem>)i{return i.action==@selector(paste:)?YES:[super validateUserInterfaceItem:i];}
-(void)mouseDown:(NSEvent*)e{NSPoint p=[self convertPoint:e.locationInWindow fromView:nil];NSInteger i=(NSInteger)[self characterIndexForInsertionAtPoint:p];NSString*s=self.string;
  for(NSInteger k=i;k>=i-1;k--)if(k>=0&&k+1<(NSInteger)s.length&&(k==0||[s characterAtIndex:k-1]=='\n')){unichar c=[s characterAtIndex:k];if((c==0x2610||c==0x2611)&&[s characterAtIndex:k+1]==' '){unichar u=c==0x2610?0x2611:0x2610;NSString*r=[NSString stringWithCharacters:&u length:1];if([self shouldChangeTextInRange:NSMakeRange(k,1) replacementString:r]){[self.textStorage replaceCharactersInRange:NSMakeRange(k,1) withString:r];[self didChangeText];}return;}}
  [super mouseDown:e];}
-(NSArray<NSPasteboardType>*)readablePasteboardTypes{return @[NSPasteboardTypeString];}
@end
@interface KoyView:NSView<NSTextFieldDelegate,NSTextViewDelegate>
@property HWND__*h;
@property(strong) NSMutableArray<CALayer*>*bands;
@property(strong) NSMutableArray<IOSurface*>*pool;
@property int bw,bh,peak;
@property double bs,tTrim;
@end
static HWND__*editOf(id f){for(auto*w:macWins)if(w->kind==4&&w->view==(__bridge void*)f)return w;return 0;}
@implementation KoyView
-(BOOL)isFlipped{return YES;}
-(BOOL)acceptsFirstResponder{return YES;}
-(BOOL)acceptsFirstMouse:(NSEvent*)e{return YES;}
-(BOOL)mouseDownCanMoveWindow{return NO;}
-(void)snd:(unsigned)m w:(unsigned long)w l:(long)l{if(self.h&&!self.h->dead&&self.h->proc)self.h->proc(self.h,m,w,l);}
-(long)pt:(NSEvent*)e{NSPoint p=[self convertPoint:e.locationInWindow fromView:nil];CGFloat s=mac_scale(self.h);return LP((int)(p.x*s),(int)(p.y*s));}
-(void)mouseDown:(NSEvent*)e{[self snd:M_LDOWN w:0 l:[self pt:e]];}
-(void)mouseUp:(NSEvent*)e{[self snd:M_LUP w:0 l:[self pt:e]];}
-(void)rightMouseUp:(NSEvent*)e{[self snd:M_RUP w:0 l:[self pt:e]];}
-(void)mouseMoved:(NSEvent*)e{[self snd:M_MOUSEMOVE w:0 l:[self pt:e]];if(self.h&&(self.h->kind==2||self.h->kind==5))[self snd:32 w:(unsigned long)self.h l:1];}
-(void)mouseDragged:(NSEvent*)e{[self mouseMoved:e];}
-(void)mouseExited:(NSEvent*)e{[self snd:M_LEAVE w:0 l:0];if(self.h&&(self.h->kind==2||self.h->kind==5||self.h->kind==7))[NSCursor.arrowCursor set];}
-(void)scrollWheel:(NSEvent*)e{static double acc=0;acc+=e.hasPreciseScrollingDeltas?e.scrollingDeltaY*2:e.scrollingDeltaY*40;int k=(int)acc;if(abs(k)<8)return;acc-=k;k=std::max(-600,std::min(600,k));NSPoint q=NSEvent.mouseLocation;[self snd:M_WHEEL w:(unsigned long)(unsigned short)(short)k<<16 l:LP((int)q.x,(int)(primH()-q.y))];}
-(void)keyDown:(NSEvent*)e{int k=0;switch(e.keyCode){case 53:k=27;break;case 48:k=9;break;case 36:case 76:k=13;break;case 49:k=32;break;case 126:k=38;break;case 125:k=40;break;}if(k)[self snd:M_KEYDOWN w:k l:0];}
-(BOOL)performKeyEquivalent:(NSEvent*)e{if((e.modifierFlags&NSEventModifierFlagCommand)&&self.h&&self.h->kind==5&&!self.h->dead&&e.charactersIgnoringModifiers.length==1){NSUInteger k=[@"biu" rangeOfString:e.charactersIgnoringModifiers].location;if(k!=NSNotFound){[self snd:M_COMMAND w:((unsigned long)772<<16)|k l:0];return YES;}}if((e.modifierFlags&NSEventModifierFlagCommand)&&[e.charactersIgnoringModifiers isEqualToString:@"w"]&&self.h&&self.h->kind==2){[self snd:M_CLOSE w:0 l:0];return YES;}return [super performKeyEquivalent:e];}
-(void)updateTrackingAreas{[super updateTrackingAreas];for(NSTrackingArea*a in self.trackingAreas.copy)[self removeTrackingArea:a];[self addTrackingArea:[[NSTrackingArea alloc] initWithRect:NSZeroRect options:NSTrackingMouseMoved|NSTrackingMouseEnteredAndExited|NSTrackingActiveAlways|NSTrackingInVisibleRect owner:self userInfo:nil]];}
// pencere boyutlanirken ana dongu bekler; icerik burada hemen cizilir
-(void)setFrameSize:(NSSize)s{[super setFrameSize:s];HWND__*h=self.h;if(h&&h->kind==2&&!h->dead&&h->vis){h->dirty=false;[self snd:M_PAINT w:0 l:0];}}
-(void)viewDidChangeBackingProperties{[super viewDidChangeBackingProperties];if(self.h&&!self.h->dead){self.h->dr={0,0,99999,99999};self.h->dirty=true;}}
-(BOOL)control:(NSControl*)c textView:(NSTextView*)t doCommandBySelector:(SEL)s{HWND__*w=editOf(c);int k=s==@selector(insertNewline:)?13:s==@selector(cancelOperation:)?27:s==@selector(insertTab:)||s==@selector(insertBacktab:)?9:0;if(!w||!k)return NO;mac_queue(w,M_KEYDOWN,k,0);mac_wake();return YES;}
-(void)controlTextDidChange:(NSNotification*)n{NSTextField*f=n.object;if(f.stringValue.length>24)f.stringValue=[f.stringValue substringToIndex:[f.stringValue rangeOfComposedCharacterSequenceAtIndex:24].location];}
-(void)controlTextDidBeginEditing:(NSNotification*)n{[self note:n.object k:256];}
-(void)controlTextDidEndEditing:(NSNotification*)n{[self note:n.object k:512];}
// notun yazisi: uzunluk sinirli, Esc yazmayi bitirir
-(HWND__*)body{for(auto*w:macWins)if(w->kind==6&&w->parent==self.h)return w;return 0;}
-(void)textDidChange:(NSNotification*)n{if(self.h&&!self.h->dead)[self snd:M_COMMAND w:((unsigned long)768<<16)|600 l:0];}
-(BOOL)textView:(NSTextView*)t shouldChangeTextInRange:(NSRange)r replacementString:(NSString*)s{return !s||t.string.length-r.length+s.length<=8000;}
-(void)textViewDidChangeSelection:(NSNotification*)n{if(self.h&&!self.h->dead&&self.h->kind==5)[self snd:M_COMMAND w:((unsigned long)770<<16)|600 l:0];}
-(BOOL)textView:(NSTextView*)t doCommandBySelector:(SEL)s{if(s==@selector(insertNewline:)&&self.h&&!self.h->dead)return self.h->proc(self.h,M_COMMAND,((unsigned long)771<<16)|600,0)!=0;HWND__*w=[self body];if(s!=@selector(cancelOperation:)||!w)return NO;mac_queue(w,M_KEYDOWN,27,0);mac_wake();return YES;}
-(void)note:(id)f k:(int)k{HWND__*w=editOf(f);if(w&&w->parent&&!w->parent->dead)w->parent->proc(w->parent,M_COMMAND,((unsigned long)k<<16)|w->id,0);}
@end
static const NSInteger DESK=CGWindowLevelForKey(kCGDesktopIconWindowLevelKey);
@interface KoyApp:NSObject<NSApplicationDelegate,NSWindowDelegate,UNUserNotificationCenterDelegate>
@property(strong) NSStatusItem*st;
@property(strong) NSSound*snd;
@end
static KoyApp*app;
@implementation KoyApp
-(void)hit:(id)s{if(macMain)mac_post(macMain,M_APP+1,0,M_LUP);}
-(BOOL)windowShouldClose:(NSWindow*)w{HWND__*h=((KoyWin*)w).h;if(h&&!h->dead)mac_post(h,M_CLOSE,0,0);return NO;}
// uygulama penceresi ondeyken koy onun altinda kalir
-(void)windowDidBecomeKey:(NSNotification*)n{KoyWin*w=n.object;if(w.h&&w.h->kind==2)w.level=NSFloatingWindowLevel+1;if(w.h&&w.h->kind==5&&!w.h->dead){w.level=NSFloatingWindowLevel+1;mac_post(w.h,M_ACTIVATE,1,0);}}
-(void)windowDidResignKey:(NSNotification*)n{KoyWin*w=n.object;HWND__*h=w.h;if(h&&h->kind==2&&!w.attachedSheet)w.level=NSNormalWindowLevel;if(h&&h->kind==3&&!h->dead)mac_post(h,M_ACTIVATE,0,0);if(h&&h->kind==5&&!h->dead){w.level=DESK+1;mac_post(h,M_ACTIVATE,0,0);}}
-(BOOL)applicationShouldHandleReopen:(NSApplication*)a hasVisibleWindows:(BOOL)v{if(macMain)mac_post(macMain,M_APP+3,0,0);return NO;}
-(void)applicationDidChangeScreenParameters:(NSNotification*)n{if(macMain)mac_post(macMain,M_DISPLAY,0,0);}
-(NSApplicationTerminateReply)applicationShouldTerminate:(NSApplication*)a{if(macMain)macMain->proc(macMain,M_ENDSESSION,0,0);return NSTerminateNow;}
-(void)userNotificationCenter:(UNUserNotificationCenter*)c didReceiveNotificationResponse:(UNNotificationResponse*)r withCompletionHandler:(void(^)(void))f{if(macMain)mac_post(macMain,M_APP+1,0,M_USER+5);f();}
-(void)userNotificationCenter:(UNUserNotificationCenter*)c willPresentNotification:(UNNotification*)n withCompletionHandler:(void(^)(UNNotificationPresentationOptions))f{f(UNNotificationPresentationOptionBanner);}
@end
static bool bundled(){return NSBundle.mainBundle.bundleIdentifier!=nil;}
void mac_init(bool ui){@autoreleasepool{[NSApplication sharedApplication];[NSApp setActivationPolicy:ui?NSApplicationActivationPolicyAccessory:NSApplicationActivationPolicyProhibited];if(!ui)return;app=[KoyApp new];NSApp.delegate=app;
  // arka plandaki uygulamalar yavaslatilir (App Nap); koy akici kalsin, bilgisayarin uykusu engellenmesin
  static id act;act=[NSProcessInfo.processInfo beginActivityWithOptions:NSActivityUserInitiatedAllowingIdleSystemSleep|NSActivityLatencyCritical reason:@"village animation"];
  // ad kutularinda kes/kopyala/yapistir calissin diye gorunmeyen Duzen menusu
  NSMenu*m=[NSMenu new],*q=[NSMenu new],*e=[[NSMenu alloc] initWithTitle:@"Edit"];NSMenuItem*i=[m addItemWithTitle:@"" action:nil keyEquivalent:@""];[q addItemWithTitle:@"Quit Desk Hamlet" action:@selector(terminate:) keyEquivalent:@"q"];i.submenu=q;i=[m addItemWithTitle:@"Edit" action:nil keyEquivalent:@""];i.submenu=e;
  [e addItemWithTitle:@"Undo" action:@selector(undo:) keyEquivalent:@"z"];[e addItemWithTitle:@"Cut" action:@selector(cut:) keyEquivalent:@"x"];[e addItemWithTitle:@"Copy" action:@selector(copy:) keyEquivalent:@"c"];[e addItemWithTitle:@"Paste" action:@selector(paste:) keyEquivalent:@"v"];[e addItemWithTitle:@"Select All" action:@selector(selectAll:) keyEquivalent:@"a"];NSApp.mainMenu=m;
  if(bundled())UNUserNotificationCenter.currentNotificationCenter.delegate=app;[NSApp finishLaunching];}}
static NSColor*col(unsigned c){return [NSColor colorWithSRGBRed:(c>>16&255)/255. green:(c>>8&255)/255. blue:(c&255)/255. alpha:1];}
static NSDictionary*edAttr(int b){NSFont*f=[NSFont systemFontOfSize:14];if(b&3){NSFontDescriptor*d=[f.fontDescriptor fontDescriptorWithSymbolicTraits:(b&1?NSFontDescriptorTraitBold:0)|(b&2?NSFontDescriptorTraitItalic:0)];f=[NSFont fontWithDescriptor:d size:14]?:f;}
  return @{NSFontAttributeName:f,NSForegroundColorAttributeName:col(0x3a2210),NSUnderlineStyleAttributeName:@(b&4?NSUnderlineStyleSingle:0),NSStrikethroughStyleAttributeName:@(b&8?NSUnderlineStyleSingle:0)};}
static int edBits(NSDictionary*a){NSFontDescriptorSymbolicTraits t=((NSFont*)a[NSFontAttributeName]).fontDescriptor.symbolicTraits;return (t&NSFontDescriptorTraitBold?1:0)|(t&NSFontDescriptorTraitItalic?2:0)|([a[NSUnderlineStyleAttributeName] intValue]?4:0)|([a[NSStrikethroughStyleAttributeName] intValue]?8:0);}
static NSTextView*ED(HWND__*h){return h&&h->kind==6&&h->view?(NSTextView*)((NSScrollView*)VIEW(h)).documentView:nil;}
std::vector<std::pair<int,int>> mac_edRuns(HWND__*h){std::vector<std::pair<int,int>> v;@autoreleasepool{NSTextStorage*s=ED(h).textStorage;for(NSUInteger p=0;s&&p<s.length;){NSRange r;int b=edBits([s attributesAtIndex:p effectiveRange:&r]);int n=(int)(NSMaxRange(r)-p);if(!v.empty()&&v.back().second==b)v.back().first+=n;else v.push_back({n,b});p=NSMaxRange(r);}}return v;}
void mac_edFormat(HWND__*h,const std::vector<std::pair<int,int>>&v){@autoreleasepool{NSTextStorage*s=ED(h).textStorage;NSUInteger p=0;for(auto&r:v){if(!s||p>=s.length)return;NSUInteger n=std::min((NSUInteger)r.first,s.length-p);[s setAttributes:edAttr(r.second) range:NSMakeRange(p,n)];p+=n;}}}
int mac_edStyle(HWND__*h){@autoreleasepool{NSTextView*t=ED(h);if(!t)return 0;NSRange r=t.selectedRange;if(!r.length)return edBits(t.typingAttributes);int b=15;for(NSUInteger p=r.location;p<NSMaxRange(r);){NSRange q;b&=edBits([t.textStorage attributesAtIndex:p effectiveRange:&q]);p=NSMaxRange(q);}return b;}}
void mac_edToggle(HWND__*h,int k){@autoreleasepool{NSTextView*t=ED(h);if(!t)return;bool on=mac_edStyle(h)&k;NSRange r=t.selectedRange;if(!r.length){int b=edBits(t.typingAttributes);t.typingAttributes=edAttr(on?b&~k:b|k);return;}if(![t shouldChangeTextInRange:r replacementString:nil])return;
  for(NSUInteger p=r.location;p<NSMaxRange(r);){NSRange q;int b=edBits([t.textStorage attributesAtIndex:p effectiveRange:&q]);NSUInteger e=std::min(NSMaxRange(q),NSMaxRange(r));[t.textStorage setAttributes:edAttr(on?b&~k:b|k) range:NSMakeRange(p,e-p)];p=e;}[t didChangeText];}}
static CGColorSpaceRef rgb();
static bool picOut(CGImageSourceRef s,int m,int&w,int&h,std::vector<unsigned>&px){if(!s)return false;CGImageRef i=CGImageSourceCreateThumbnailAtIndex(s,0,(__bridge CFDictionaryRef)@{(id)kCGImageSourceCreateThumbnailFromImageAlways:@YES,(id)kCGImageSourceCreateThumbnailWithTransform:@YES,(id)kCGImageSourceThumbnailMaxPixelSize:@(m)});CFRelease(s);if(!i)return false;
  w=(int)CGImageGetWidth(i);h=(int)CGImageGetHeight(i);px.assign((size_t)w*h,0xffffffff);CGContextRef g=CGBitmapContextCreate(px.data(),w,h,8,w*4,rgb(),(CGBitmapInfo)kCGImageAlphaNoneSkipFirst|kCGBitmapByteOrder32Little);if(g){CGContextDrawImage(g,CGRectMake(0,0,w,h),i);CGContextRelease(g);}CGImageRelease(i);for(auto&p:px)p&=0xffffff;return g!=0;}
bool mac_picRead(const std::string&f,int m,int&w,int&h,std::vector<unsigned>&px){@autoreleasepool{return picOut(CGImageSourceCreateWithURL((__bridge CFURLRef)[NSURL fileURLWithPath:S(f)],0),m,w,h,px);}}
bool mac_picClip(int m,int&w,int&h,std::vector<unsigned>&px){@autoreleasepool{NSPasteboard*p=NSPasteboard.generalPasteboard;NSArray*u=[p readObjectsForClasses:@[NSURL.class] options:@{NSPasteboardURLReadingFileURLsOnlyKey:@YES,NSPasteboardURLReadingContentsConformToTypesKey:@[@"public.image"]}];if(u.count)return picOut(CGImageSourceCreateWithURL((__bridge CFURLRef)u[0],0),m,w,h,px);
  NSString*t=[p availableTypeFromArray:@[NSPasteboardTypePNG,NSPasteboardTypeTIFF,@"public.jpeg"]];NSData*d=t?[p dataForType:t]:nil;return d&&picOut(CGImageSourceCreateWithData((__bridge CFDataRef)d,0),m,w,h,px);}}
bool mac_picWrite(const std::string&f,int w,int h,const unsigned*px){@autoreleasepool{CGContextRef g=CGBitmapContextCreate((void*)px,w,h,8,w*4,rgb(),(CGBitmapInfo)kCGImageAlphaNoneSkipFirst|kCGBitmapByteOrder32Little);if(!g)return false;CGImageRef i=CGBitmapContextCreateImage(g);CGContextRelease(g);CGImageDestinationRef d=CGImageDestinationCreateWithURL((__bridge CFURLRef)[NSURL fileURLWithPath:S(f)],CFSTR("public.png"),1,0);bool ok=false;if(d&&i){CGImageDestinationAddImage(d,i,0);ok=CGImageDestinationFinalize(d);}if(d)CFRelease(d);if(i)CGImageRelease(i);return ok;}}
void mac_pickPic(void(*done)(const std::string&)){@autoreleasepool{NSOpenPanel*p=[NSOpenPanel openPanel];p.canChooseDirectories=NO;p.canChooseFiles=YES;
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
  p.allowedFileTypes=@[@"public.image"];
#pragma clang diagnostic pop
  [NSApp activateIgnoringOtherApps:YES];p.level=NSFloatingWindowLevel+2;[p beginWithCompletionHandler:^(NSModalResponse r){done(r==NSModalResponseOK?U(p.URL.path):"");[NSApp deactivate];}];}}
std::u16string mac_edText(HWND__*h){@autoreleasepool{NSString*s=ED(h).string;std::u16string o(s.length,0);if(s.length)[s getCharacters:(unichar*)&o[0] range:NSMakeRange(0,s.length)];return o;}}
void mac_edSel(HWND__*h,int&a,int&b){NSTextView*t=ED(h);NSRange r=t?t.selectedRange:NSMakeRange(0,0);a=(int)r.location;b=(int)NSMaxRange(r);}
void mac_edSet(HWND__*h,int a,int b){NSTextView*t=ED(h);int L=(int)t.string.length;a=std::max(0,std::min(a,L));b=std::max(a,std::min(b,L));if(t)t.selectedRange=NSMakeRange(a,b-a);}
void mac_edPut(HWND__*h,int a,int b,const std::u16string&s){@autoreleasepool{if(NSTextView*t=ED(h))[t insertText:[NSString stringWithCharacters:(const unichar*)s.data() length:s.size()] replacementRange:NSMakeRange(a,b-a)];}}
void mac_create(HWND__*h,const std::string&tx,int x,int y,int w,int hh){if(!h->kind)return;@autoreleasepool{
  if(h->kind==6){NSScrollView*c=[[NSScrollView alloc] initWithFrame:NSMakeRect(0,0,10,10)];c.drawsBackground=NO;c.hasVerticalScroller=YES;c.autohidesScrollers=YES;c.scrollerStyle=NSScrollerStyleOverlay;c.borderType=NSNoBorder;c.hidden=YES;
    NSTextView*t=[[KoyText alloc] initWithFrame:NSMakeRect(0,0,10,10)];t.minSize=NSMakeSize(0,0);t.maxSize=NSMakeSize(1e6,1e6);t.verticallyResizable=YES;t.horizontallyResizable=NO;t.autoresizingMask=NSViewWidthSizable;t.textContainer.widthTracksTextView=YES;t.textContainer.lineFragmentPadding=2;t.textContainerInset=NSMakeSize(0,1);
    t.richText=YES;t.importsGraphics=NO;t.usesFontPanel=NO;t.usesRuler=NO;t.allowsUndo=YES;t.drawsBackground=NO;t.automaticQuoteSubstitutionEnabled=NO;t.automaticDashSubstitutionEnabled=NO;t.font=[NSFont systemFontOfSize:14];t.textColor=col(0x3a2210);t.insertionPointColor=col(0x3a2210);t.appearance=[NSAppearance appearanceNamed:NSAppearanceNameAqua];t.string=S(tx);t.typingAttributes=edAttr(0);if(t.string.length)[t.textStorage setAttributes:edAttr(0) range:NSMakeRange(0,t.string.length)];t.delegate=(KoyView*)VIEW(h->parent);c.documentView=t;[VIEW(h->parent) addSubview:c];h->view=(void*)CFBridgingRetain(c);macWins.push_back(h);return;}
  if(h->kind==4){NSTextField*f=[[NSTextField alloc] initWithFrame:NSMakeRect(0,0,10,10)];f.bordered=NO;f.bezeled=NO;f.focusRingType=NSFocusRingTypeNone;f.drawsBackground=YES;f.backgroundColor=col(0x1f140e);f.textColor=col(0xfbeed3);f.font=[NSFont systemFontOfSize:13];f.stringValue=S(tx);f.cell.usesSingleLineMode=YES;f.cell.scrollable=YES;f.hidden=YES;f.delegate=(KoyView*)VIEW(h->parent);[VIEW(h->parent) addSubview:f];h->view=(void*)CFBridgingRetain(f);macWins.push_back(h);return;}
  NSUInteger st=h->kind==2?NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable|NSWindowStyleMaskResizable:NSWindowStyleMaskBorderless|NSWindowStyleMaskNonactivatingPanel;
  if(h->kind==2){NSRect v=NSScreen.mainScreen.visibleFrame;w=std::min(w,(int)v.size.width-20);hh=std::min(hh,(int)v.size.height-40);}
  KoyWin*n=[[KoyWin alloc] initWithContentRect:flip(x,y,w,hh) styleMask:st backing:NSBackingStoreBuffered defer:NO];n.h=h;n.releasedWhenClosed=NO;n.title=S(tx);n.delegate=app;n.hidesOnDeactivate=NO;n.animationBehavior=NSWindowAnimationBehaviorNone;
  KoyView*v=[[KoyView alloc] initWithFrame:NSMakeRect(0,0,w,hh)];v.h=h;v.wantsLayer=YES;v.layerContentsRedrawPolicy=NSViewLayerContentsRedrawNever;
  if(h->kind==1){n.opaque=NO;n.backgroundColor=NSColor.clearColor;n.hasShadow=NO;n.ignoresMouseEvents=YES;n.level=NSFloatingWindowLevel;n.collectionBehavior=NSWindowCollectionBehaviorCanJoinAllSpaces|NSWindowCollectionBehaviorStationary|NSWindowCollectionBehaviorIgnoresCycle|NSWindowCollectionBehaviorFullScreenNone;}
  else if(h->kind==2){n.floatingPanel=NO;n.level=NSNormalWindowLevel;n.contentMinSize=NSMakeSize(std::min(940,w),std::min(520,hh));n.titlebarAppearsTransparent=YES;n.backgroundColor=col(0x22160f);n.appearance=[NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];[n center];}
  else if(h->kind==5){n.level=DESK+1;n.opaque=NO;n.backgroundColor=NSColor.clearColor;n.hasShadow=YES;n.collectionBehavior=NSWindowCollectionBehaviorCanJoinAllSpaces|NSWindowCollectionBehaviorStationary|NSWindowCollectionBehaviorIgnoresCycle|NSWindowCollectionBehaviorFullScreenNone;}
  else{n.level=NSPopUpMenuWindowLevel+(h->kind==7);n.hasShadow=YES;n.collectionBehavior=NSWindowCollectionBehaviorCanJoinAllSpaces|NSWindowCollectionBehaviorFullScreenAuxiliary|(h->kind==7?NSWindowCollectionBehaviorStationary|NSWindowCollectionBehaviorIgnoresCycle:0);}
  n.contentView=v;v.layer.contentsGravity=h->kind==1?kCAGravityResize:kCAGravityTopLeft;v.layer.contentsScale=n.backingScaleFactor;h->win=(void*)CFBridgingRetain(n);h->view=(void*)CFBridgingRetain(v);h->dr={0,0,99999,99999};h->dirty=true;macWins.push_back(h);}}
static void drop(HWND__*h){h->dead=true;h->vis=false;h->timer=false;macWins.erase(std::remove(macWins.begin(),macWins.end(),h),macWins.end());if(h->kind==6&&h->view){NSScrollView*c=CFBridgingRelease(h->view);((NSTextView*)c.documentView).delegate=nil;[c removeFromSuperview];h->view=0;}if(h->kind==4&&h->view){NSTextField*f=CFBridgingRelease(h->view);f.delegate=nil;[f removeFromSuperview];h->view=0;}}
void mac_destroy(HWND__*h){@autoreleasepool{auto v=macWins;for(auto*c:v)if(c->parent==h)drop(c);drop(h);if(!h->win)return;KoyWin*w=CFBridgingRelease(h->win);KoyView*q=CFBridgingRelease(h->view);h->win=h->view=0;w.delegate=nil;w.h=0;q.h=0;for(CALayer*c in q.bands){c.contents=nil;[c removeFromSuperlayer];}q.bands=nil;q.pool=nil;q.layer.contents=nil;
  // gizlenen pencerenin goruntusunu ekran sunucusu birakmiyor: once bosaltilmis hali islensin, pencere sonra kapansin
  void(^end)(void)=^{[w orderOut:nil];[w close];(void)q;};if(h->kind<2)end();else{w.alphaValue=0;w.ignoresMouseEvents=YES;[CATransaction flush];dispatch_after(dispatch_time(DISPATCH_TIME_NOW,NSEC_PER_SEC/10),dispatch_get_main_queue(),end);}
  if(h->kind==2)[NSApp deactivate];}} // klavye onceki uygulamaya doner
void mac_show(HWND__*h,int how){if(!h)return;@autoreleasepool{if(h->kind==4||h->kind==6){VIEW(h).hidden=!how;h->vis=how!=0;return;}if(!h->win)return;NSWindow*w=WIN(h);h->vis=how!=0;if(!how){[w orderOut:nil];return;}if(how==1){[w orderFrontRegardless];return;}
  if(h->kind==2){if(w.miniaturized)[w deminiaturize:nil];[NSApp activateIgnoringOtherApps:YES];}[w makeKeyAndOrderFront:nil];[w orderFrontRegardless];[w makeFirstResponder:w.contentView];}}
void mac_move(HWND__*h,int x,int y,int w,int hh){if(!h)return;@autoreleasepool{if(h->kind==4||h->kind==6){h->rc={x,y,x+w,y+hh};CGFloat s=mac_scale(h->parent);VIEW(h).frame=NSMakeRect(x/s,y/s,w/s,hh/s);}else if(h->win)[WIN(h) setFrame:flip(x,y,w,hh) display:NO];}}
MacRect mac_client(HWND__*h){if(!h||!h->view)return{0,0,0,0};NSSize z=VIEW(h).bounds.size;CGFloat s=mac_scale(h);return{0,0,(int)(z.width*s+.5),(int)(z.height*s+.5)};}
double mac_scale(HWND__*h){return h&&h->win?WIN(h).backingScaleFactor:1;}
bool mac_icon_(HWND__*h){return h&&h->win&&h->kind==2&&WIN(h).miniaturized;}
void mac_focus(HWND__*h){if(!h)return;@autoreleasepool{if(h->kind==4||h->kind==6){if(h->parent->win&&h->view)[WIN(h->parent) makeFirstResponder:h->kind==6?(NSResponder*)((NSScrollView*)VIEW(h)).documentView:VIEW(h)];}else if(h->win)[WIN(h) makeFirstResponder:VIEW(h)];}}
HWND__*mac_focused(){@autoreleasepool{for(auto*h:macWins)if(h->kind==4&&h->parent->win&&h->view){NSResponder*r=WIN(h->parent).firstResponder;if([r isKindOfClass:NSTextView.class]&&(__bridge void*)((NSTextView*)r).delegate==h->view)return h;}NSWindow*k=NSApp.keyWindow;return [k isKindOfClass:KoyWin.class]?((KoyWin*)k).h:0;}}
HWND__*mac_front(){@autoreleasepool{NSWindow*k=NSApp.active?NSApp.keyWindow:nil;return [k isKindOfClass:KoyWin.class]?((KoyWin*)k).h:0;}}
static CGColorSpaceRef rgb(){static CGColorSpaceRef c=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);return c;}
static IOSurface*surf(int w,int h){static CFTypeRef cs=CGColorSpaceCopyPropertyList(rgb());IOSurface*s=[[IOSurface alloc] initWithProperties:@{IOSurfacePropertyKeyWidth:@(w),IOSurfacePropertyKeyHeight:@(h),IOSurfacePropertyKeyBytesPerElement:@4,IOSurfacePropertyKeyPixelFormat:@((unsigned)'BGRA')}];if(s&&cs)IOSurfaceSetValue((__bridge IOSurfaceRef)s,kIOSurfaceColorSpace,cs);return s;}
// pencere yatay seritlere bolunur, her seridin kendi yuzeyi vardir: degismeyen serit ne kopyalanir ne de yeniden gonderilir
void mac_blit(HWND__*h,const unsigned*px,int w,int hh,int t,int b){const int Z=128;if(!h->view||w<1||hh<1)return;@autoreleasepool{KoyView*v=VIEW(h);double s=mac_scale(h);[CATransaction begin];[CATransaction setDisableActions:YES];
  if(!v.bands||v.bw!=w||v.bh!=hh||v.bs!=s){for(CALayer*c in v.bands)[c removeFromSuperlayer];v.bands=[NSMutableArray new];v.pool=[NSMutableArray new];v.bw=w;v.bh=hh;v.bs=s;v.peak=0;t=0;b=hh;bool up=!v.layer.contentsAreFlipped;double H=v.bounds.size.height;
    for(int y=0;y<hh;y+=Z){int n=std::min(Z,hh-y);CALayer*c=[CALayer layer];c.opaque=h->kind!=5;c.zPosition=-1;c.contentsGravity=kCAGravityResize;c.magnificationFilter=c.minificationFilter=kCAFilterNearest;c.contentsRect=CGRectMake(0,0,1,n/(double)Z);c.frame=CGRectMake(0,up?H-(y+n)/s:y/s,w/s,n/s);[v.layer addSublayer:c];[v.bands addObject:c];}}
  int swaps=0;for(int k=std::max(0,t)/Z;k<(int)v.bands.count&&k*Z<b;k++){CALayer*c=v.bands[k];IOSurface*o=(IOSurface*)c.contents,*i=nil;int n=std::min(Z,hh-k*Z);const unsigned*from=px+(size_t)k*Z*w;
    if(o){unsigned df=0;[o lockWithOptions:kIOSurfaceLockReadOnly seed:0];for(int y=0;y<n&&!df;y++){const unsigned*a=(const unsigned*)((char*)o.baseAddress+y*o.bytesPerRow),*q=from+(size_t)y*w;for(int x=0;x<w;x++)df|=(a[x]^q[x])&0xffffff;}[o unlockWithOptions:kIOSurfaceLockReadOnly seed:0];if(!df)continue;}
    for(IOSurface*q in v.pool)if(!q.inUse){i=q;break;}if(i)[v.pool removeObjectIdenticalTo:i];else i=surf(w,Z);if(!i)continue;
    [i lockWithOptions:0 seed:0];for(int y=0;y<n;y++){unsigned*a=(unsigned*)((char*)i.baseAddress+y*i.bytesPerRow);const unsigned*q=from+(size_t)y*w;for(int x=0;x<w;x++)a[x]=h->kind==5&&(q[x]&0xffffff)==0xff00ff?0:q[x]|0xff000000;}[i unlockWithOptions:0 seed:0];c.contents=i;if(o)[v.pool addObject:o];swaps++;}
  [CATransaction commit];if(h->kind==5&&swaps)[WIN(h) invalidateShadow];v.peak=std::max(v.peak,swaps);double q=mac_now();if(q-v.tTrim>1){while((int)v.pool.count>v.peak)[v.pool removeObjectAtIndex:0];v.tTrim=q;v.peak=0;}}}
void mac_village(HWND__*h,const unsigned*px,int W,int H,int vx,int vw,float al,int x,int y,int w,int hh,int pct,const MacRect*d,int n_){if(!h||!h->win)return;@autoreleasepool{NSWindow*n=WIN(h);NSRect r=flip(x,y,w,hh);if(!NSEqualRects(r,n.frame))[n setFrame:r display:NO];CALayer*l=VIEW(h).layer;
  // yuzeyler sirayla kullanilir, ekrandakine dokunulmaz. Her yuzey yalnizca kendi kacirdigi bolgeleri kopyalar; ucuncusu ancak ikisi de mesgulse acilir
  struct Sf{IOSurface*s;std::vector<MacRect> d;};static std::vector<Sf> sf;static int sw=0,sx=-1,k=0;if(sw!=vw){sf.clear();sw=vw;k=0;}const MacRect all={vx,0,vx+vw,H};
  bool first=sf.empty(),moved=sx!=vx;sx=vx;if(first||moved||n_){for(auto&f:sf){if(moved||f.d.size()+n_>96)f.d={all};else f.d.insert(f.d.end(),d,d+n_);}
    int c=-1;for(int q=1;q<=(int)sf.size()&&c<0;q++)if(!sf[(k+q)%sf.size()].s.inUse)c=(k+q)%(int)sf.size();
    if(c<0||sf.size()<2){if(sf.size()<3){IOSurface*s=surf(vw,H);if(s){sf.push_back({s,{all}});c=(int)sf.size()-1;}}if(c<0){if(sf.empty())return;c=(k+1)%(int)sf.size();}}
    k=c;IOSurface*i=sf[k].s;[i lockWithOptions:0 seed:0];char*to=(char*)i.baseAddress;size_t bpr=i.bytesPerRow;for(auto&r:sf[k].d){int l=std::max(r.l,vx),e=std::min(r.r,vx+vw);if(l<e)for(int j=std::max(0,r.t);j<std::min(H,r.b);j++)memcpy(to+j*bpr+(l-vx)*4,px+j*W+l,(e-l)*4);}sf[k].d.clear();[i unlockWithOptions:0 seed:0];}
  [CATransaction begin];[CATransaction setDisableActions:YES];l.magnificationFilter=(int)(pct*n.backingScaleFactor)%100?kCAFilterLinear:kCAFilterNearest;l.contents=sf[k].s;l.opacity=al;[CATransaction commit];}}
void mac_hand(bool on){if(on)[NSCursor.pointingHandCursor set];else [NSCursor.arrowCursor set];}
void mac_grab(HWND__*h,bool on){if(h&&h->win)WIN(h).ignoresMouseEvents=!on;mac_hand(on);}
void mac_setText(HWND__*h,const std::string&s){if(h&&h->kind==6&&h->view)@autoreleasepool{((NSTextView*)((NSScrollView*)VIEW(h)).documentView).string=S(s);}if(h&&h->kind==4&&h->view)@autoreleasepool{((NSTextField*)VIEW(h)).stringValue=S(s);}}
std::string mac_getText(HWND__*h){if(h&&h->kind==6&&h->view)@autoreleasepool{return U(((NSTextView*)((NSScrollView*)VIEW(h)).documentView).string);}if(!h||h->kind!=4||!h->view)return "";@autoreleasepool{return U(((NSTextField*)VIEW(h)).stringValue);}}
void mac_cursor(int&x,int&y){NSPoint p=NSEvent.mouseLocation;x=(int)floor(p.x);y=(int)floor(primH()-p.y);}
void mac_toClient(HWND__*h,int&x,int&y){if(!h||!h->win)return;NSRect r=[WIN(h) contentRectForFrameRect:WIN(h).frame];CGFloat s=mac_scale(h);x=(int)((x-r.origin.x)*s);y=(int)((y-(primH()-NSMaxY(r)))*s);}
bool mac_mod(int k){return (NSEvent.modifierFlags&(k?NSEventModifierFlagShift:NSEventModifierFlagCommand))!=0;}

// --- ekranlar ve diger pencereler ---
bool mac_btn(){return NSEvent.pressedMouseButtons&1;}
MacRect mac_frame(HWND__*h){if(!h||!h->win)return{0,0,0,0};NSRect r=WIN(h).frame;CGFloat H=primH();return{(int)r.origin.x,(int)(H-NSMaxY(r)),(int)NSMaxX(r),(int)(H-r.origin.y)};}
// baska uygulamalara giden sag tiklar (izin istemez); noktada pencere yoksa tiklanan yer masaustudur. Dock ve menu cubugu 20. katman ve ustunde
bool mac_rdesk(int&x,int&y){static bool on=false,hit=false;static NSPoint p;if(!on){on=true;[NSEvent addGlobalMonitorForEventsMatchingMask:NSEventMaskRightMouseDown|NSEventMaskLeftMouseDown handler:^(NSEvent*e){if(e.type==NSEventTypeRightMouseDown||(e.modifierFlags&NSEventModifierFlagControl)){hit=true;p=NSEvent.mouseLocation;}}];}
  // haber gelmezse dugmenin durumu yakalar; ayni tiklama iki kez sayilmaz
  static bool was=false;static double tl=0;bool dn=(NSEvent.pressedMouseButtons&2)!=0;if(dn&&!was&&!hit){hit=true;p=NSEvent.mouseLocation;}was=dn;if(!hit)return false;hit=false;if(mac_now()-tl<.4)return false;tl=mac_now();@autoreleasepool{bool in=false;for(NSScreen*s in NSScreen.screens)in|=NSPointInRect(p,s.visibleFrame);if(!in)return false;CGPoint c=CGPointMake(p.x,primH()-p.y);NSArray*a=CFBridgingRelease(CGWindowListCopyWindowInfo(kCGWindowListOptionOnScreenOnly|kCGWindowListExcludeDesktopElements,kCGNullWindowID));
    for(NSDictionary*d in a){int l=[d[(id)kCGWindowLayer] intValue];if(l>=20||[d[(id)kCGWindowAlpha] doubleValue]<.05||[d[(id)kCGWindowOwnerName] isEqual:@"Dock"]||[d[(id)kCGWindowOwnerName] hasPrefix:@"WindowManager"])continue; // masaustunu goster kipinde Dock gorunmez, tam ekran bir pencere acar
     if([d[(id)kCGWindowOwnerPID] intValue]==getpid()){bool v=false;for(auto*w:macWins)v|=w->kind==1&&w->win&&WIN(w).windowNumber==[d[(id)kCGWindowNumber] integerValue];if(v)continue;}
      CGRect r;if(CGRectMakeWithDictionaryRepresentation((__bridge CFDictionaryRef)d[(id)kCGWindowBounds],&r)&&CGRectContainsPoint(r,c))return false;}}
  x=(int)p.x;y=(int)(primH()-p.y);return true;}

std::vector<MacMon> mac_mons(){std::vector<MacMon> v;@autoreleasepool{CGFloat H=primH();bool first=true;auto R=[&](NSRect r){return MacRect{(int)r.origin.x,(int)(H-NSMaxY(r)),(int)NSMaxX(r),(int)(H-r.origin.y)};};
  for(NSScreen*s in NSScreen.screens){CGDirectDisplayID d=[s.deviceDescription[@"NSScreenNumber"] unsignedIntValue];std::string id=std::to_string(d);if(CFUUIDRef u=CGDisplayCreateUUIDFromDisplayID(d)){NSString*q=CFBridgingRelease(CFUUIDCreateString(0,u));id=U(q);CFRelease(u);}v.push_back({R(s.frame),R(s.visibleFrame),first,id});first=false;}}return v;}
// onden arkaya normal pencereler; baslik ve icerik okunmaz, bu yuzden izin gerekmez
template<class F>static void windows(F f){@autoreleasepool{NSArray*a=CFBridgingRelease(CGWindowListCopyWindowInfo(kCGWindowListOptionOnScreenOnly|kCGWindowListExcludeDesktopElements,kCGNullWindowID));pid_t me=getpid();
  for(NSDictionary*d in a){if([d[(id)kCGWindowLayer] intValue]||[d[(id)kCGWindowOwnerPID] intValue]==me||[d[(id)kCGWindowAlpha] doubleValue]<.05)continue;CGRect r;if(!CGRectMakeWithDictionaryRepresentation((__bridge CFDictionaryRef)d[(id)kCGWindowBounds],&r))continue;if(!f(r))return;}}}
bool mac_full(const MacRect&m){bool b=false;windows([&](CGRect r){if(r.origin.x<=m.l&&r.origin.y<=m.t&&CGRectGetMaxX(r)>=m.r&&CGRectGetMaxY(r)>=m.b){b=true;return false;}return true;});return b;}
bool mac_over(const MacRect&m,double part){bool b=false;CGRect q=CGRectMake(m.l,m.t,m.r-m.l,m.b-m.t);windows([&](CGRect r){CGRect o=CGRectIntersection(r,q);if(!CGRectIsNull(o)&&o.size.width*o.size.height>part*q.size.width*q.size.height){b=true;return false;}return true;});return b;}

// --- yazi ---
static CTFontRef fontOf(const MacFont&f){static std::map<std::pair<int,int>,CTFontRef> m;CTFontRef&c=m[{f.px,f.kind}];if(!c){NSFont*n=nil;switch(f.kind){case 10:n=[NSFont fontWithName:@"Tahoma" size:f.px];break;case 11:n=[NSFont fontWithName:@"Tahoma-Bold" size:f.px];break;case 3:n=[NSFont fontWithName:@"Tahoma" size:f.px*.96];break;case 1:n=[NSFont systemFontOfSize:f.px*.94 weight:NSFontWeightSemibold];break;default:n=[NSFont systemFontOfSize:f.px*.94];}
  if(!n)n=f.kind==11?[NSFont boldSystemFontOfSize:f.px]:[NSFont systemFontOfSize:f.px];c=(CTFontRef)CFBridgingRetain(n);}return c;}
static CFAttributedStringRef attr(const std::string&s,CTFontRef f,unsigned c){CGFloat k[4]={(c>>16&255)/255.,(c>>8&255)/255.,(c&255)/255.,1};CGColorRef q=CGColorCreate(rgb(),k);CFAttributedStringRef a=(CFAttributedStringRef)CFBridgingRetain([[NSAttributedString alloc] initWithString:S(s) attributes:@{(id)kCTFontAttributeName:(__bridge id)f,(id)kCTForegroundColorAttributeName:(__bridge id)q}]);CGColorRelease(q);return a;}
static int ascOf(CTFontRef f,const MacFont&o){return o.kind>=10?o.px:(int)ceil(CTFontGetAscent(f));}
static int lineH(CTFontRef f,const MacFont&o){if(o.kind>=10)return o.px+2;return (int)ceil(CTFontGetAscent(f))+(int)ceil(CTFontGetDescent(f));}
void mac_measure(const MacFont&f,const std::string&s,int&w,int&h){@autoreleasepool{CTFontRef q=fontOf(f);CFAttributedStringRef a=attr(s,q,0);CTLineRef l=CTLineCreateWithAttributedString(a);w=(int)ceil(CTLineGetTypographicBounds(l,0,0,0));h=lineH(q,f);CFRelease(l);CFRelease(a);}}
void mac_text(unsigned*px,int W,int H,const MacRect&clip,const MacFont&fo,const std::string&s,MacRect&r,unsigned c,int fl){@autoreleasepool{CTFontRef f=fontOf(fo);int lh=lineH(f,fo),as=ascOf(f,fo),w=r.r-r.l;CGContextRef g=0;
  if(px){g=CGBitmapContextCreate(px,W,H,8,W*4,rgb(),(CGBitmapInfo)kCGImageAlphaNoneSkipFirst|kCGBitmapByteOrder32Little);if(!g)return;CGContextClipToRect(g,CGRectMake(clip.l,H-clip.b,std::max(0,clip.r-clip.l),std::max(0,clip.b-clip.t)));CGContextSetShouldSmoothFonts(g,false);if(fo.kind>=10){CGContextSetShouldAntialias(g,false);CGContextSetShouldSubpixelPositionFonts(g,false);}}
  // piksel yazi: her harf tam piksele oturur, araliklar yuvarlanir
  if(fo.kind>=10){NSString*q=S(s);NSUInteger n=q.length;std::vector<UniChar> u(n+1);std::vector<CGGlyph> gl(n+1);std::vector<CGSize> ad(n+1);[q getCharacters:u.data() range:NSMakeRange(0,n)];CTFontRef e=f;CTFontGetGlyphsForCharacters(e,u.data(),gl.data(),n);CTFontGetAdvancesForGlyphs(e,kCTFontOrientationHorizontal,gl.data(),ad.data(),n);int x=r.l,y=r.t,mx=0;
    if(g){CGFloat k[4]={(c>>16&255)/255.,(c>>8&255)/255.,(c&255)/255.,1};CGContextSetFillColorSpace(g,rgb());CGContextSetFillColor(g,k);}
    for(NSUInteger i=0;i<n;i++){if(u[i]=='\n'){x=r.l;y+=lh;continue;}if(!gl[i])continue;if(g){CGPoint p={(CGFloat)x,(CGFloat)(H-y-as)};CTFontDrawGlyphs(e,&gl[i],&p,1,g);}x+=(int)floor(ad[i].width+.5);mx=std::max(mx,x-r.l);}
    if(g)CGContextRelease(g);if(fl&32){r.r=r.l+mx;r.b=y+lh;}return;}
  int y=r.t,mw=0;auto put=[&](CTLineRef l){double lw=CTLineGetTypographicBounds(l,0,0,0);mw=std::max(mw,(int)ceil(lw));if(g){double x=r.l+(fl&1?floor((w-lw)/2):fl&2?w-ceil(lw):0);int base=fl&4?r.t+(r.b-r.t-lh)/2+as:y+as;CGContextSetTextPosition(g,x,H-base);CTLineDraw(l,g);}y+=lh;};
  if(fl&4){CFAttributedStringRef a=attr(s,f,c);CTLineRef l=CTLineCreateWithAttributedString(a);
    if(fl&8&&!(fl&32)&&CTLineGetTypographicBounds(l,0,0,0)>w+1){CFAttributedStringRef e=attr("\u2026",f,c);CTLineRef k=CTLineCreateWithAttributedString(e),t=CTLineCreateTruncatedLine(l,std::max(1,w),kCTLineTruncationEnd,k);if(t){CFRelease(l);l=t;}CFRelease(k);CFRelease(e);}
    put(l);CFRelease(l);CFRelease(a);}
  else for(size_t i=0;i<=s.size();){size_t e=s.find('\n',i);if(e==std::string::npos)e=s.size();std::string q=s.substr(i,e-i);CFAttributedStringRef a=attr(q.empty()?" ":q,f,c);
    if(fl&16){CTTypesetterRef t=CTTypesetterCreateWithAttributedString(a);CFIndex n=CFAttributedStringGetLength(a),b=0;while(b<n){CFIndex k=std::max<CFIndex>(1,CTTypesetterSuggestLineBreak(t,b,w));CTLineRef l=CTTypesetterCreateLine(t,CFRangeMake(b,k));put(l);CFRelease(l);b+=k;}CFRelease(t);}
    else{CTLineRef l=CTLineCreateWithAttributedString(a);put(l);CFRelease(l);}CFRelease(a);i=e+1;}
  if(g)CGContextRelease(g);if(fl&32){r.r=r.l+mw;r.b=y;}}}
static NSImage*icon(){static NSImage*i=nil;if(!i)i=[[NSImage alloc] initWithContentsOfFile:S(mac_res("koy.png"))];return i;}
void mac_drawIcon(unsigned*px,int W,int H,int x,int y,int w,int h){@autoreleasepool{CGImageRef i=[icon() CGImageForProposedRect:0 context:nil hints:nil];if(!i)return;CGContextRef g=CGBitmapContextCreate(px,W,H,8,W*4,rgb(),(CGBitmapInfo)kCGImageAlphaNoneSkipFirst|kCGBitmapByteOrder32Little);if(!g)return;CGContextSetInterpolationQuality(g,kCGInterpolationHigh);CGContextDrawImage(g,CGRectMake(x,H-y-h,w,h),i);CGContextRelease(g);}}

// --- menu cubugu, bildirim, ses ---
void mac_status(const std::string&t,bool rm){if(!app)return;@autoreleasepool{if(rm){if(app.st)[NSStatusBar.systemStatusBar removeStatusItem:app.st];app.st=nil;return;}
  if(!app.st){app.st=[NSStatusBar.systemStatusBar statusItemWithLength:NSSquareStatusItemLength];NSImage*i=[icon() copy];i.size=NSMakeSize(18,18);NSStatusBarButton*b=app.st.button;if(i)b.image=i;else b.title=@"DH";b.target=app;b.action=@selector(hit:);[b sendActionOn:NSEventMaskLeftMouseUp|NSEventMaskRightMouseUp];}app.st.button.toolTip=S(t);}}
void mac_notify(const std::string&t,const std::string&m){if(!bundled())return;@autoreleasepool{UNUserNotificationCenter*c=UNUserNotificationCenter.currentNotificationCenter;NSString*a=S(t),*b=S(m);[c requestAuthorizationWithOptions:UNAuthorizationOptionAlert completionHandler:^(BOOL ok,NSError*e){if(!ok)return;UNMutableNotificationContent*n=[UNMutableNotificationContent new];n.title=a;n.body=b;[c addNotificationRequest:[UNNotificationRequest requestWithIdentifier:@"koy" content:n trigger:nil] withCompletionHandler:nil];}];}}
void mac_play(const void*p,size_t n){if(!app)return;@autoreleasepool{[app.snd stop];app.snd=nil;if(p){app.snd=[[NSSound alloc] initWithData:[NSData dataWithBytes:p length:n]];[app.snd play];}}}

// --- diger uygulamalar ---
void mac_open(const std::string&s){@autoreleasepool{NSURL*u=s.find("://")!=std::string::npos?[NSURL URLWithString:S(s)]:[NSURL fileURLWithPath:S(s)];if(u)[NSWorkspace.sharedWorkspace openURL:u];}}
void mac_openWith(const std::string&a,const std::string&d){@autoreleasepool{if(a.empty()){mac_open(d);return;}[NSWorkspace.sharedWorkspace openURLs:@[[NSURL fileURLWithPath:S(d)]] withApplicationAtURL:[NSURL fileURLWithPath:S(a)] configuration:NSWorkspaceOpenConfiguration.configuration completionHandler:nil];}}
std::string mac_appPath(const char*b){@autoreleasepool{return U([NSWorkspace.sharedWorkspace URLForApplicationWithBundleIdentifier:@(b)].path);}}
bool mac_scheme(const char*s){@autoreleasepool{return [NSWorkspace.sharedWorkspace URLForApplicationToOpenURL:[NSURL URLWithString:[NSString stringWithFormat:@"%s://x",s]]]!=nil;}}
std::vector<int> mac_parents(int pid){std::vector<int> v;for(int k=0;k<12&&pid>1;k++){v.push_back(pid);int q[4]={CTL_KERN,KERN_PROC,KERN_PROC_PID,pid};struct kinfo_proc p={};size_t n=sizeof p;if(sysctl(q,4,&p,&n,0,0)||!n)break;pid=p.kp_eproc.e_ppid;}return v;}
bool mac_activate(const std::vector<int>&v){@autoreleasepool{for(int p:v){NSRunningApplication*a=[NSRunningApplication runningApplicationWithProcessIdentifier:p];if(a&&a.activationPolicy==NSApplicationActivationPolicyRegular)return [a activateWithOptions:NSApplicationActivateIgnoringOtherApps];}return false;}}
int mac_frontPid(){@autoreleasepool{return NSWorkspace.sharedWorkspace.frontmostApplication.processIdentifier;}}
std::string mac_frontApp(){@autoreleasepool{return U(NSWorkspace.sharedWorkspace.frontmostApplication.bundleURL.lastPathComponent.stringByDeletingPathExtension);}}
double mac_idle(){return CGEventSourceSecondsSinceLastEventType(kCGEventSourceStateCombinedSessionState,kCGAnyInputEventType);}
void mac_pick(HWND__*o,const std::string&t,void(*done)(const std::string&)){@autoreleasepool{NSOpenPanel*p=[NSOpenPanel openPanel];p.canChooseDirectories=YES;p.canChooseFiles=NO;p.message=S(t);void(^f)(NSModalResponse)=^(NSModalResponse r){done(r==NSModalResponseOK?U(p.URL.path):"");};if(o&&o->win)[p beginSheetModalForWindow:WIN(o) completionHandler:f];else [p beginWithCompletionHandler:f];}}
bool mac_http(const std::string&u,std::string&o,size_t cap){@autoreleasepool{NSMutableURLRequest*r=[NSMutableURLRequest requestWithURL:[NSURL URLWithString:S(u)] cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:30];[r setValue:@"DeskHamlet" forHTTPHeaderField:@"User-Agent"];__block NSData*d=nil;dispatch_semaphore_t s=dispatch_semaphore_create(0);
  [[NSURLSession.sharedSession dataTaskWithRequest:r completionHandler:^(NSData*a,NSURLResponse*q,NSError*e){if(!e&&((NSHTTPURLResponse*)q).statusCode==200)d=a;dispatch_semaphore_signal(s);}] resume];dispatch_semaphore_wait(s,DISPATCH_TIME_FOREVER);if(!d||d.length>cap)return false;o.assign((const char*)d.bytes,d.length);return true;}}

// --- klasor izleme (FSEvents) ---
struct Watched{std::string dir;std::mutex m;std::vector<std::string> v;FSEventStreamRef s;};
static void fsCb(ConstFSEventStreamRef,void*c,size_t n,void*paths,const FSEventStreamEventFlags*fl,const FSEventStreamEventId*){Watched*w=(Watched*)c;char**p=(char**)paths;std::lock_guard<std::mutex> g(w->m);
  for(size_t i=0;i<n;i++){std::string s=p[i];if(!(fl[i]&kFSEventStreamEventFlagItemIsFile)||s.size()<=w->dir.size()+1||strncasecmp(s.c_str(),w->dir.c_str(),w->dir.size()))continue;s=s.substr(w->dir.size()+1);if(w->v.size()<4096&&std::find(w->v.begin(),w->v.end(),s)==w->v.end())w->v.push_back(s);}}
void*mac_watch(const std::string&d){char r[PATH_MAX];if(!realpath(d.c_str(),r))return 0;@autoreleasepool{Watched*w=new Watched;w->dir=r;FSEventStreamContext c={0,w,0,0,0};w->s=FSEventStreamCreate(0,fsCb,&c,(__bridge CFArrayRef)@[S(r)],kFSEventStreamEventIdSinceNow,.3,kFSEventStreamCreateFlagFileEvents|kFSEventStreamCreateFlagNoDefer);if(!w->s){delete w;return 0;}
  static dispatch_queue_t q=dispatch_queue_create("koy.izle",DISPATCH_QUEUE_SERIAL);FSEventStreamSetDispatchQueue(w->s,q);if(!FSEventStreamStart(w->s)){FSEventStreamInvalidate(w->s);FSEventStreamRelease(w->s);delete w;return 0;}return w;}}
void mac_changed(void*p,std::vector<std::string>&o){Watched*w=(Watched*)p;std::lock_guard<std::mutex> g(w->m);o.swap(w->v);}
