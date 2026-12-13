# Windows: "silence notifications" during focus rounds. Needs the test build (build.cmd test).
# python tests\quiet_test.py        -> pretend mode kept in a file, touches no Windows setting
# python tests\quiet_test.py real   -> the real Windows mode; CI only
import os, subprocess, sys, time
W = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'build', 't'); os.chdir(W); real = 'real' in sys.argv; bad = 0
if real and not os.environ.get('CI'): sys.exit('CI only')
PS = r'''Add-Type @'
using System;using System.Runtime.InteropServices;
[ComImport,Guid("6bff4732-81ec-4ffb-ae67-b6c1bc29631f"),InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
public interface IQ{[PreserveSig]int Get([MarshalAs(UnmanagedType.LPWStr)]out string p);[PreserveSig]int Put([MarshalAs(UnmanagedType.LPWStr)]string p);}
public class Q{public static string R(string n){var o=(IQ)Activator.CreateInstance(Type.GetTypeFromCLSID(new Guid("f53321fa-34f8-4b7f-b9a3-361877cb94cf")));if(n!="")o.Put(n);string s;int h=o.Get(out s);return s??("error "+h.ToString("x"));}}
'@
[Q]::R("%s")'''
def ps(n=''): return subprocess.run(['powershell', '-NoProfile', '-Command', PS % n], capture_output=True, text=True, creationflags=0x08000000).stdout.strip()  # no console window: on a small screen it would cover the village and put it to sleep
def mode(): return {'Unrestricted': '0', 'PriorityOnly': '1'}.get(ps().split('.')[-1], '?' + ps()) if real else open('mod.txt').read().strip()
def setmode(m):
    if real: ps('Microsoft.QuietHoursProfile.' + ('PriorityOnly' if m == '1' else 'Unrestricted'))
    else: open('mod.txt', 'w').write(m)
def st():
    try: return open('durum.txt').read()
    except OSError: return ''
def ok(n, c):
    global bad
    print(('ok    ' if c else 'FAIL  ') + n + ('' if c else f'  mode={mode()} {st()[-260:]}'), flush=True); bad += not c
def until(f, t=12):
    e = time.time() + t
    while time.time() < e:
        if f(): return True
        time.sleep(.15)
    return False
def cmd(v): open('boy.tmp', 'w').write(str(v)); os.replace('boy.tmp', 'boy.txt'); print('command not read', v, flush=True) if not until(lambda: not os.path.exists('boy.txt')) else 0; time.sleep(.5)
def sav(extra): open('koy.sav', 'w').write(f'koy 1\nbuilt 12\ntotal 99\nseeded 1\nkur {int(time.time())} 0\nbolge 0 0 0 0 0 0\nlang 2\ngunc 0 0 \n{extra}')
def run(**k):
    if os.path.exists('durum.txt'): os.remove('durum.txt')
    q = subprocess.Popen([W + r'\T.exe', '--bg'], env=dict(os.environ, KOYDURUM='1', KOYACIK='1', **({} if real else {'KOYSAHTE': '1'}), **k)); until(lambda: 'sus=' in st(), 20); return q
saved = lambda: next((l.strip() for l in open('koy.sav', encoding='utf8') if l.startswith('sus ')), '')

if real: print('start:', ps())
setmode('0'); sav(''); p = run()
cmd(40); ok('off by default, focus changes nothing', mode() == '0' and 'odak=1 sus=000' in st()); cmd(41)
cmd(43); ok('switching it on outside a round changes nothing', mode() == '0')
cmd(40); ok('round turns it on', until(lambda: mode() == '1') and 'sus=110' in st()); ok('and remembers that', saved() == 'sus 1 1')
cmd(42); ok('pause turns it off', until(lambda: mode() == '0')); cmd(42); ok('resume turns it on', until(lambda: mode() == '1'))
cmd(41); ok('giving up turns it off', until(lambda: mode() == '0') and 'odak=0 sus=100' in st() and saved() == 'sus 1 0')
setmode('1'); cmd(40); ok('already on by the user', 'sus=100' in st()); cmd(41); ok('stays on afterwards', mode() == '1'); setmode('0')
cmd(40); setmode('0'); cmd(41); ok('turned off by the user mid round', until(lambda: 'sus=100' in st()) and mode() == '0')
cmd(40); cmd(43); ok('switching the option off mid round', until(lambda: mode() == '0')); cmd(43); ok('and on again', until(lambda: mode() == '1'))
p.kill(); p.wait(); ok('a crash leaves it on', mode() == '1' and saved() == 'sus 1 1')
p = run(); ok('next start puts it back', until(lambda: mode() == '0') and saved() == 'sus 1 0')
cmd(40); ok('on again', until(lambda: mode() == '1')); cmd(44); p.wait(20); ok('quitting puts it back', mode() == '0' and saved() == 'sus 1 0')
p = run(KOYHIZ='400'); cmd(40); ok('break turns it off', until(lambda: 'odak=2' in st() or 'odak=0' in st(), 20) and until(lambda: mode() == '0')); p.kill(); p.wait()
if not real:
    setmode('x'); p = run(); cmd(40); ok('Windows refuses: focus still runs', 'odak=1' in st() and 'sus=1' in st() and st().split('sus=')[1][2] == '1'); time.sleep(1.2); ok('timer runs', 'odak=1' in st()); p.kill(); p.wait(); os.remove('mod.txt')
else: setmode('0'); print('end:', ps())
sys.exit(bad > 0)
