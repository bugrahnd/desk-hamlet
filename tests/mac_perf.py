# memory and CPU of the built app on a Retina-like screen: village only, window open, window closed again
# python tests/mac_perf.py   (after build.sh)
import os, re, subprocess, sys, time
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); A = R + '/build/Desk Hamlet.app'; H = os.path.expanduser('~'); D = H + '/Library/Application Support/DeskHamlet'; os.makedirs(D, exist_ok=True)
sh = lambda c: subprocess.run(c, shell=True, capture_output=True, text=True).stdout.strip()
open('/tmp/mode.swift', 'w').write('''import Cocoa
let d = CGMainDisplayID(); let o = [kCGDisplayShowDuplicateLowResolutionModes: true] as CFDictionary
let a = (CGDisplayCopyAllDisplayModes(d, o) as! [CGDisplayMode]).filter { $0.pixelWidth >= $0.width * 2 && $0.width >= 900 }
print("hidpi modes", a.map { "\\($0.width)x\\($0.height)" })
if let m = a.max(by: { $0.width < $1.width }) { var c: CGDisplayConfigRef?; CGBeginDisplayConfiguration(&c); CGConfigureDisplayWithDisplayMode(c, d, m, nil); print(CGCompleteDisplayConfiguration(c, .permanently).rawValue) }
sleep(2); for s in NSScreen.screens { print(s.frame, s.backingScaleFactor) }
''')
print(sh('swiftc /tmp/mode.swift -o /tmp/mode 2>/dev/null; /tmp/mode')); now = int(time.time())
def sav(x=''):
    N = ['web-shop', 'pixel-engine', 'notes-app', 'weather-bot', 'recipe-box', 'chess', 'blog', 'music-player', 'todo', 'space-game', 'api', 'budget']; E = [5700, 2700, 1800, 1600, 950, 630, 330, 220, 150, 90, 50, 25]; P = [0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 12]
    for n in N: sh(f'mkdir -p {H}/kod/{n} && cd {H}/kod/{n} && git init -q')
    open(D + '/koy.sav', 'w').write(f'koy 1\nbuilt 30\npts 20\ntotal 9000\nseeded 1\nkur {now - 60} 1\nbolge 0 0 0 0 0 0\nlang 2\ninsa 1\n{x}' + ''.join(f'repo 5 {now} \\Users\\{os.path.basename(H)}\\kod\\{n}\\.git\nek 5 1 {now}\narsa {p} {e} 0 {now}\n' for n, e, p in zip(N, E, P)))
def cpu(p, s=20):
    f = lambda: sum(float(x) * 60 ** i for i, x in enumerate(reversed(sh(f'ps -o time= -p {p}').split(':')))); a = f(); t = time.time(); time.sleep(s); return (f() - a) / (time.time() - t) * 100
mem = lambda p: (re.search(r'Footprint: ([\d.]+ \w+)', sh(f'footprint {p}')) or [0, '?'])[1]
def prof(p):
    L = sh(f'sample {p} 10 -mayDie').split('\n'); on = False
    for l in L: # only our own functions and what they call directly
        if 'Call graph' in l: on = True
        if 'Sort by top of stack' in l or 'Total number in stack' in l: on = False
        m = re.match(r'([ +!:|]*)(\d+) (.*)', l)
        if on and m and int(m[2]) >= 12 and len(m[1]) <= 34: print(m[1] + m[2], m[3][:70])
    i = next((i for i, l in enumerate(L) if 'Sort by top of stack' in l), 0); print('\n'.join(L[i:i + 30]))
for name, x in (('always visible', ''), ('desktop only', 'desk 1\n')):
    sav(x); subprocess.run(['open', A, '--args', '--bg']); time.sleep(12); p = sh('pgrep -x DeskHamlet'); print(f'== {name}: village {mem(p)}, cpu %{cpu(p):.1f}', flush=True)
    if not x:
        sh(f'screencapture -x {R}/build/out/village.png')
        print(sh(f'footprint {p} | head -30')); prof(p)
        subprocess.run(['open', A]); time.sleep(6); print(f'== window open {mem(p)}, cpu %{cpu(p, 10):.1f}'); sh(f'screencapture -x {R}/build/out/window.png'); prof(p); print(sh(f'footprint {p} | head -24'))
        M = R + '/tests/mac_mouse.swift'; sh(f'swiftc -O {M} -o /tmp/mouse; osascript -e \'tell application "System Events" to keystroke "w" using command down\''); time.sleep(4); print(f'== window closed {mem(p)}'); print(sh(f'footprint {p} | head -24')); sh(f'screencapture -x {R}/build/out/perf.png')
    sh('osascript -e \'quit app "Desk Hamlet"\'; sleep 2; pkill -x DeskHamlet')
