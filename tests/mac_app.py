# macOS: the real app bundle, driven with real mouse and keyboard events. Run after ./build.sh.
# It replaces the saved village and touches the home folder, so it only runs on CI
import os, subprocess, time, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); A = R + '/build/Desk Hamlet.app'; O = R + '/build/out'; os.makedirs(O, exist_ok=True); bad = 0
if not os.environ.get('CI'): sys.exit('CI only')

def ok(n, c, x=''):
    global bad
    print(('ok    ' if c else 'FAIL  ') + n + ('' if c else '  ' + str(x)), flush=True); bad += not c
def sh(c): return subprocess.run(c, shell=True, capture_output=True, text=True).stdout.strip()
def shot(n): sh(f'screencapture -x "{O}/{n}.png"')
def save(): return open(D + '/koy.sav', encoding='utf8').read()
def until(f, t=12):
    e = time.time() + t
    while time.time() < e:
        if f(): return True
        time.sleep(.3)
    return False

print(sh(f'lipo -archs "{A}/Contents/MacOS/DeskHamlet"; du -sh "{A}"; codesign --verify --deep --strict -v "{A}" 2>&1; sw_vers -productVersion'))
H = os.path.expanduser('~'); D = H + '/Library/Application Support/DeskHamlet'; os.makedirs(D, exist_ok=True)
G = H + '/kod/web-shop'; os.makedirs(G, exist_ok=True); sh(f'cd {G} && git init -q && git -c user.name=t -c user.email=t@example.com commit -q --allow-empty -m a')
os.makedirs(H + '/.local/bin', exist_ok=True); open(H + '/.local/bin/claude', 'w').write(f'#!/bin/sh\npwd > {H}/claude-ran.txt\n'); os.chmod(H + '/.local/bin/claude', 0o755)
def base(o='claude-cli'):
    open(D + '/koy.sav', 'w').write(f'koy 1\nbuilt 30\npts 20\ntotal 9000\nseeded 1\nkur {int(time.time()) - 60} 0\nbolge 0 0 0 0 0 0\nlang 2\nvname Hamlet\npos 0\nac {o}\nrepo 5 {int(time.time())} \\Users\\{os.path.basename(H)}\\kod\\web-shop\\.git\nek 5 0 {int(time.time())}\n')
X86 = f'arch -x86_64 "{A}/Contents/MacOS/DeskHamlet"'
if sh('arch -x86_64 /usr/bin/true && echo yes'): sh(f'{X86} --shot {O}/intel.bmp 30 14 3 7 0 0 0'); ok('Intel build draws too', os.path.exists(O + '/intel.bmp') and os.path.getsize(O + '/intel.bmp') > 1e6); sh(f'rm -f {O}/intel.bmp')
else: print('no Rosetta, Intel build not run')
base(); sh(f'swiftc -O {R}/tests/mac_mouse.swift -o /tmp/mouse'); M = lambda *a: print(sh('/tmp/mouse ' + ' '.join(map(str, a))))
open('/tmp/w.swift', 'w').write('''import Cocoa
for w in CGWindowListCopyWindowInfo([.optionOnScreenOnly],kCGNullWindowID) as! [[String:Any]] { let b = w[kCGWindowBounds as String] as! [String:Any]; print(w[kCGWindowOwnerName as String] ?? "", w[kCGWindowLayer as String] ?? "", b["X"]!, b["Y"]!, b["Width"]!, b["Height"]!, separator: "|") }
let s = NSScreen.screens[0]; print("screen", s.frame, s.visibleFrame, s.backingScaleFactor)
''')
sh('swiftc /tmp/w.swift -o /tmp/wins')
def wins(layer): return [list(map(float, l.split('|')[2:])) for l in sh('/tmp/wins').split('\n') if l.startswith(f'Desk Hamlet|{layer}|')]

subprocess.run(['open', A, '--args', '--bg']); time.sleep(8); pid = sh('pgrep -x DeskHamlet'); ok('app opens', pid, pid); shot('screen1')
v = wins(3); print(sh('/tmp/wins')); ok('village is on screen', v, v)
if not v: sys.exit(1)
X, Y, VW, VH = v[0]; hx, hy = X + 112, Y + VH - 50
M('cmdhover', hx, hy, 'wait', 1.5); shot('hover'); M('cmdup'); M('cmdclick', hx, hy, 'wait', 1)
ok('cmd+click opens the project in a terminal tool', until(lambda: os.path.exists(H + '/claude-ran.txt')) and open(H + '/claude-ran.txt').read().strip() == G, sh(f'cat {H}/claude-ran.txt'))
time.sleep(1); shot('terminal'); sh('osascript -e \'quit app "Terminal"\'; pkill -x Terminal'); time.sleep(1)
I = sorted((w for w in ([list(map(float, l.split('|')[2:])) for l in sh('/tmp/wins').split('\n') if '|25|' in l]) if w[2] < 60), key=lambda w: w[0]); print('menu bar items', I)
sx = next((w for w in wins(25)), I[0] if I else [774, 0, 24, 24]); M('click', sx[0] + sx[2] / 2, 12, 'wait', 1); shot('menu'); ok('menu opens from the menu bar', wins(101), sh('/tmp/wins')[:900])
M('key', 53, 'wait', 1); ok('Esc closes the menu', not wins(101))
subprocess.run(['open', A]); time.sleep(3); shot('window'); win = lambda: wins(0) + wins(4); w = win(); ok('second open shows the window, one copy', w and sh('pgrep -x DeskHamlet') == pid, w)
if w:
    x, y = w[0][0], w[0][1]; t = 28
    M('click', x + 100, y + t + 39 + 100, 'wait', 1); M('click', x + 620, y + t + 88, 'wait', .5, 'selectall', 'type', 'Pamukkale', 'wait', .5); shot('typing'); M('key', 36, 'wait', 1)
    ok('typing a village name', until(lambda: 'vname Pamukkale' in save(), 5), save()[:160])
    M('click', x + 100, y + t + 39 + 300, 'wait', 1); P = H + '/Library/LaunchAgents/io.github.bugrahnd.deskhamlet.plist'; M('click', x + w[0][2] - 72, y + t + 231, 'wait', 1); shot('settings')
    ok('open at login writes a valid plist', os.path.exists(P) and 'OK' in sh(f'plutil -lint "{P}"') and A in open(P).read(), sh('ls ~/Library/LaunchAgents'))
    M('click', x + w[0][2] - 72, y + t + 231, 'wait', 1); ok('and turning it off removes it', not os.path.exists(P))
    M('click', x + 20, y + 14, 'wait', 1); ok('red button closes the window, village stays', not win() and wins(3), sh('/tmp/wins')[:600])
# only on the desktop: a window in front hides the village, closing it brings the village back
M('click', sx[0] + sx[2] / 2, 12, 'wait', 1); m = wins(101)
if m: M('click', m[0][0] + 100, m[0][1] + 247, 'wait', 1)
ok('desktop only: still there on an empty desktop', wins(3)); sh(f'open -a TextEdit {R}/README.md'); time.sleep(3); tw = [list(map(float, l.split('|')[2:])) for l in sh('/tmp/wins').split('\n') if l.startswith('TextEdit|0|')][0]; M('drag', tw[0] + tw[2] / 2 + 90, tw[1] + 14, tw[0] + tw[2] / 2 + 90, Y + 60, 'wait', 1); ok('desktop only: hides behind a window', until(lambda: not wins(3)), sh('/tmp/wins')[:700]); shot('desktop-only')
sh('pkill -x TextEdit'); ok('desktop only: comes back', until(lambda: wins(3)))
# sticky notes: right-click the desktop, click the sign, type, finish
nr = lambda: [l.split('\t') for l in open(D + '/notlar.sav', encoding='utf8').read().split('\n') if l.startswith('not ')] if os.path.exists(D + '/notlar.sav') else []
n = 0
for k in range(6): M('rclick', 300 + 40 * k, 120 + 20 * k, 'wait', 1); n += bool(wins(102)); M('key', 53, 'wait', .3, 'click', 200, 400, 'wait', .5)
ok('the sign shows every time', n == 6, n)
M('rclick', 420, 150, 'wait', 1); s = wins(102); shot('note-sign'); ok('right-click on the desktop shows the sign', s, sh('/tmp/wins')[:1500])
if s:
    M('click', s[0][0] + 60, s[0][1] + 20, 'wait', 1.5, 'type', 'callAlex', 'wait', 1.5); shot('note'); ok('the note opens there and takes text', nr() and nr()[0][2] == 'callAlex' and nr()[0][0].split()[1:3] == ['420', '150'], nr())
    M('drag', 460, 162, 560, 222, 'wait', 1.5); ok('it moves by its top', nr() and nr()[0][0].split()[1:3] == ['520', '210'], nr())
    M('drag', 520 + 236, 210 + 196, 520 + 296, 210 + 236, 'wait', 1.5); ok('it resizes by its corner', nr() and nr()[0][0].split()[3:5] == ['300', '240'], nr())
    M('click', 200, 500, 'wait', 1); shot('note-idle'); N = [l for l in sh('/tmp/wins').split('\n') if l.startswith('Desk Hamlet|-')]; ok('it rests on the desktop, below windows', N, sh('/tmp/wins')[:1500])
    sh('screencapture -c -x'); M('click', 620, 330, 'wait', .7, 'paste', 'wait', 2); shot('note-pic'); nt = lambda: open(D + '/notlar.sav', encoding='utf8').read(); ok('a picture is pasted from the clipboard', until(lambda: 'resim 1 ' in nt(), 5) and os.path.exists(D + '/resimler/r1.png'), nt())
    M('click', 670, 290, 'wait', 1.5); shot('note-big'); M('key', 53, 'wait', 1); M('click', 200, 500, 'wait', 1)
    nh = int(nr()[0][0].split()[4]); ny = int(nr()[0][0].split()[2]); T0 = int(save().split('total ')[1].split()[0]); M('click', 520 + 50, ny + nh - 22, 'wait', 1); shot('note-done'); ok('finishing it pays 20 effort', until(lambda: int(save().split('total ')[1].split()[0]) == T0 + 20, 12) and not nr(), (T0, save()[:80], nr()))
sh(f'cd {G} && git -c user.name=t -c user.email=t@example.com commit -q --allow-empty -m b'); ok('commit counts in the app', until(lambda: 'repo 6' in save(), 25), save()[-200:])
print('rss, cpu', sh(f'ps -o rss=,%cpu= -p {pid}')); print(sh(f'footprint {pid} | head -3'))
sh('osascript -e \'quit app "Desk Hamlet"\''); ok('quits when asked', until(lambda: not sh('pgrep -x DeskHamlet')), sh('pgrep -x DeskHamlet')); ok('village saved', 'built 30' in save())
print(sh('cat ~/Library/Logs/DiagnosticReports/*DeskHamlet* 2>/dev/null | head -c 6000')); sys.exit(bad > 0)
