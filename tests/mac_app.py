# macOS: the real app bundle -> opens, stays single, screenshots, quits. Run after ./build.sh; it writes a sample village, so use it only on a throwaway machine
import os, subprocess, time, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); A = R + '/build/Desk Hamlet.app'; O = R + '/build/out'; os.makedirs(O, exist_ok=True); bad = 0
if not os.environ.get('CI'): sys.exit('CI only')

def ok(n, c, x=''):
    global bad
    print(('ok    ' if c else 'FAIL  ') + n + ('' if c else '  ' + str(x)), flush=True); bad += not c
def sh(c): return subprocess.run(c, shell=True, capture_output=True, text=True).stdout.strip()

print(sh(f'lipo -archs "{A}/Contents/MacOS/DeskHamlet"; du -sh "{A}"; codesign -dv "{A}" 2>&1; sw_vers -productVersion'))
D = os.path.expanduser('~/Library/Application Support/DeskHamlet'); os.makedirs(D, exist_ok=True)
open(D + '/koy.sav', 'w').write('koy 1\nbuilt 30\npts 20\ntotal 9000\nseeded 1\nkur 5 1\nbolge 0 0 0 0 0 0\nlang 2\nvname Hamlet\npos 1\n')
subprocess.run(['open', A, '--args', '--bg']); time.sleep(8); pid = sh('pgrep -x DeskHamlet'); ok('app opens', pid, pid)
sh(f'screencapture -x "{O}/screen1.png"')
subprocess.run(['open', A]); time.sleep(4); sh(f'screencapture -x "{O}/screen2.png"'); ok('second open keeps one copy', sh('pgrep -x DeskHamlet') == pid)
print(sh(f'ps -o rss=,%cpu= -p {pid}'))
open('/tmp/w.swift', 'w').write('''import Cocoa
for w in CGWindowListCopyWindowInfo([.optionOnScreenOnly],kCGNullWindowID) as! [[String:Any]] { print(w[kCGWindowOwnerName as String] ?? "", w[kCGWindowLayer as String] ?? "", w[kCGWindowBounds as String] ?? "") }
for s in NSScreen.screens { print("screen", s.frame, s.visibleFrame, s.backingScaleFactor) }
''')
l = sh('swift /tmp/w.swift'); print(l); ok('village and app window are on screen', l.count('DeskHamlet') >= 2 or l.count('Desk Hamlet') >= 2)
if pid: sh('kill ' + pid); time.sleep(2)
print(sh('cat ~/Library/Logs/DiagnosticReports/*DeskHamlet* 2>/dev/null | head -c 6000')); sys.exit(bad > 0)
