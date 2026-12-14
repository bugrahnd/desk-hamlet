# Windows: sticky notes on the real desktop with real mouse and keyboard events. CI only, needs the test build. Pictures go to build/out
import ctypes as C, ctypes.wintypes as W, os, subprocess, sys, time
from PIL import ImageGrab
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); O = R + '/build/out'; os.makedirs(O, exist_ok=True); os.chdir(R + '/build/t'); bad = 0
if not os.environ.get('CI'): sys.exit('CI only')
u = C.windll.user32; u.SetProcessDpiAwarenessContext(C.c_void_p(-4)); u.WindowFromPoint.argtypes = [W.POINT]; u.WindowFromPoint.restype = W.HWND; u.GetAncestor.restype = W.HWND; u.FindWindowW.restype = W.HWND
def ok(n, c, x=''):
    global bad
    print(('ok    ' if c else 'FAIL  ') + n + ('' if c else '  ' + str(x)), flush=True); bad += not c
def until(f, t=10):
    e = time.time() + t
    while time.time() < e:
        if f(): return True
        time.sleep(.15)
    return False
def shot(n): ImageGrab.grab().save(f'{O}/{n}.png')
def mv(x, y): u.SetCursorPos(int(x), int(y)); u.mouse_event(1, 0, 0, 0, 0); time.sleep(.12)
def click(x, y, b=0): mv(x, y); u.mouse_event([2, 8][b], 0, 0, 0, 0); time.sleep(.09); u.mouse_event([4, 16][b], 0, 0, 0, 0); time.sleep(.5)
def drag(x, y, dx, dy):
    mv(x, y); u.mouse_event(2, 0, 0, 0, 0); time.sleep(.1)
    for k in range(1, 9): mv(x + dx * k / 8, y + dy * k / 8)
    u.mouse_event(4, 0, 0, 0, 0); time.sleep(.3)
def key(*k):
    for q in k: u.keybd_event(q, 0, 0, 0); time.sleep(.05)
    for q in reversed(k): u.keybd_event(q, 0, 2, 0); time.sleep(.05)
def typ(s):
    for c in s: v = u.VkKeyScanW(C.c_wchar(c)); key(*([16] if v >> 8 & 1 else []), v & 255)
def win(c): return u.FindWindowW(c, None)
def rect(h): r = W.RECT(); u.GetWindowRect(W.HWND(h), C.byref(r)); return r.left, r.top, r.right, r.bottom
def cls(h): b = C.create_unicode_buffer(64); u.GetClassNameW(W.HWND(h), b, 64); return b.value
def at(x, y): return cls(u.GetAncestor(W.HWND(u.WindowFromPoint(W.POINT(int(x), int(y)))), 2))
def sign(): h = win('KoyNotT'); return bool(h and u.IsWindowVisible(W.HWND(h)))
def rd(p):
    try: return open(p, encoding='utf8').read()
    except OSError: return ''
def note(): l = [q.split('\t') for q in rd('notlar.sav').split('\n') if q.startswith('not ')]; return l[0] if l else None
for f in ('koy.sav', 'notlar.sav', 'durum.txt'):
    if os.path.exists(f): os.remove(f)
open('koy.sav', 'w').write(f'koy 1\nbuilt 12\ntotal 1000\nseeded 1\nkur {int(time.time()) - 60} 0\ninsa 12\nlang 2\n')
SW, SH = u.GetSystemMetrics(0), u.GetSystemMetrics(1)
for n in ('WWAHost', 'CloudExperienceHostBroker', 'UserOOBEBroker', 'WebExperienceHostApp', 'WebViewHost'): subprocess.run(['taskkill', '/f', '/im', n + '.exe'], capture_output=True)  # the runner's first-run screen hides the desktop
time.sleep(4); shot('desk-start'); print(subprocess.run(['tasklist'], capture_output=True, text=True).stdout[-1800:] if at(SW * .5, SH * .3) not in ('Progman', 'WorkerW') else 'desktop is clear')
key(0x5B, 0x44); time.sleep(2); print('screen', SW, SH, 'desktop', at(SW * .5, SH * .3))
p = subprocess.Popen([os.getcwd() + '/T.exe', '--bg'], env=dict(os.environ, KOYDURUM='1', KOYACIK='1')); until(lambda: 'mesaj=' in rd('durum.txt'), 20); time.sleep(1)
try:
    X, Y = SW * .45, SH * .25; click(X, Y, 1); time.sleep(1); shot('desk-menu'); ok('right-click on an empty spot shows the sign', sign())
    s = rect(win('KoyNotT')); click((s[0] + s[2]) / 2, (s[1] + s[3]) / 2); time.sleep(1); h = win('KoyNot'); ok('clicking it sticks a note there', h and abs(rect(h)[0] - X) < 3 and abs(rect(h)[1] - Y) < 3, h and rect(h)); ok('the sign is gone', not sign())
    typ('call Alex'); key(13); typ('at 5'); shot('desk-note'); ok('you can type at once, two lines', until(lambda: note() and note()[2] == 'call Alex\\nat 5'), note())
    a = rect(h); drag(a[0] + 60, a[1] + 14, 120, 60); b = rect(h); ok('it moves by its top', (b[0] - a[0], b[1] - a[1]) == (120, 60) and b[2] - b[0] == a[2] - a[0], (a, b))
    drag(b[2] - 10, b[3] - 4, 70, 40); c = rect(h); ok('it resizes by its corner', abs(c[2] - b[2] - 70) < 3 and abs(c[3] - b[3] - 40) < 3 and c[:2] == b[:2], (b, c))
    click(SW * .2, SH * .6); q = note(); ok('place and size are saved', until(lambda: note()[0].split()[1:3] == [str(c[0]), str(c[1])]), (note(), c)); shot('desk-note2')
    click(SW * .75, SH * .2, 1); time.sleep(.6); k = sign(); click(SW * .2, SH * .6); ok('a click elsewhere takes the sign away', k and until(lambda: not sign(), 3), k)
    click(SW * .75, SH * .85, 1); time.sleep(.8); shot('desk-low'); key(27); click(SW * .2, SH * .6)
    time.sleep(.5); click(40, 40, 1); time.sleep(1); shot('desk-icon'); ok('no sign when an icon is right-clicked', not sign()); key(27); time.sleep(.3); click(SW * .2, SH * .6)
    x, y = (c[0] + c[2]) / 2, c[1] + 60; n = subprocess.Popen(['mspaint.exe' if os.path.exists(r'C:\Windows\System32\mspaint.exe') else 'cmd.exe']) ; time.sleep(5); f = u.GetForegroundWindow(); u.ShowWindow(W.HWND(f), 3); time.sleep(1); t = at(x, y); ok('windows cover the note', t not in ('KoyNot', 'Progman', 'WorkerW'), t)
    key(0x5B, 0x44); time.sleep(2); shot('desk-win-d'); ok('Win+D shows the note on the desktop', at(x, y) == 'KoyNot', at(x, y)); key(0x5B, 0x44); time.sleep(2); ok('and the window covers it again', at(x, y) == t, at(x, y)); key(0x5B, 0x44); time.sleep(2)
    click(x, y); click(c[0] + 50, c[3] - 22); time.sleep(.5); shot('desk-done'); ok('Done pays 20 effort', until(lambda: 'toplam=1020' in rd('durum.txt')), rd('durum.txt')[-200:]); ok('and the note leaves the desktop', not win('KoyNot') and not note(), note()); ok('still running', p.poll() is None)
finally: p.kill()
sys.exit(bad > 0)
