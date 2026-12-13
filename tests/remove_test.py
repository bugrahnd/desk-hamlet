# "Uninstall" removes the app, its village and its start entry, and nothing that belongs to someone else
# python tests/remove_test.py   (needs the test build). Runs a copy in a temporary folder with its own data folder and start entry
import glob, os, shutil, subprocess, sys, tempfile, time
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); mac = sys.platform == 'darwin'; bad = 0
B = os.path.join(os.path.realpath(tempfile.gettempdir()), 'kaldir%d' % time.time()); L = B + ('/home/Library/Application Support' if mac else '/local'); D = L + '/DeskHamlet'; RUN = r'Software\Microsoft\Windows\CurrentVersion\Run'
def ok(n, c):
    global bad
    print(('ok    ' if c else 'FAIL  ') + n, flush=True); bad += not c
def until(f, t=25):
    e = time.time() + t
    while time.time() < e:
        if f(): return True
        time.sleep(.2)
    return False
def put(p, s='x'): os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w', encoding='utf8').write(s)
def auto():
    if mac: return os.path.exists(B + '/home/Library/LaunchAgents/io.github.bugrahnd.deskhamlet.plist')
    import winreg
    try:
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER, RUN) as k: return bool(winreg.QueryValueEx(k, 'KoyTest'))
    except OSError: return False
def run(exe):
    os.makedirs(B + '/cwd', exist_ok=True); env = dict(os.environ, HOME=B + '/home', USERPROFILE=B + '/home', LOCALAPPDATA=L.replace('/', '\\') if not mac else L, KOYDATA='1', KOYDURUM='1', KOYACIK='1')
    for f in ('durum.txt', 'boy.txt'):
        if os.path.exists(f'{B}/cwd/{f}'): os.remove(f'{B}/cwd/{f}')
    q = subprocess.Popen([exe, '--bg'], cwd=B + '/cwd', env=env); 
    if not until(lambda: os.path.exists(B + '/cwd/durum.txt')): print('did not start', q.poll(), os.listdir(B + '/cwd'), os.listdir(L), flush=True)
    return q
def send(v): put(B + '/cwd/boy.tmp', str(v)); os.replace(B + '/cwd/boy.tmp', B + '/cwd/boy.txt') # never half written
def cmd(v): send(v); until(lambda: not os.path.exists(B + '/cwd/boy.txt')); time.sleep(.5)
def remove(q): send(45); q.wait(20)

os.makedirs(L); os.makedirs(B + '/home', exist_ok=True)
try:
    src = R + '/build/t/' + ('T' if mac else 'T.exe')
    if mac:
        A = B + '/Apps/Desk Hamlet.app'; X = A + '/Contents/MacOS/DeskHamlet'; put(A + '/Contents/Info.plist', open(R + '/src/mac/Info.plist', encoding='utf8').read()); os.makedirs(os.path.dirname(X)); shutil.copy2(src, X); os.makedirs(A + '/Contents/Resources'); [shutil.copy(f, d) for f in glob.glob(R + '/build/t/*.xz') + [R + '/build/t/koy.png'] for d in (A + '/Contents/Resources', os.path.dirname(X))]; put(B + '/Apps/Other.app/Contents/x')
        for f in ('Preferences/io.github.bugrahnd.deskhamlet.plist', 'Preferences/other.plist', 'Caches/io.github.bugrahnd.deskhamlet/a'): put(B + '/home/Library/' + f)
        q = run(X); cmd(46); ok('set up: starts at login, village saved', until(lambda: auto() and os.path.exists(D + '/koy.sav'))); remove(q)
        ok('app is gone, the one next to it stays', not os.path.exists(A) and os.path.exists(B + '/Apps/Other.app/Contents/x')); ok('data folder is gone', not os.path.exists(D) and os.path.exists(L)); ok('start entry is gone', not auto())
        ok('only its own preferences are gone', os.listdir(B + '/home/Library/Preferences') == ['other.plist'] and not os.listdir(B + '/home/Library/Caches'))
    else:
        # unpacked the way Explorer does it, in a folder with awkward characters
        P = B + '/a & b %TEMP% !x! (ş)'; O = P + '/DeskHamlet-v9'; F = O + '/DeskHamlet-v9'
        def pack():
            put(F + '/README.md'); put(F + '/LICENSE'); put(F + '/credits/CREDITS-a.txt'); put(F + '/credits/README.md'); shutil.copy2(src, F + '/DeskHamlet.exe'); put(F + '/DeskHamlet.exe.old'); put(P + '/mine.txt')
        pack(); q = run(F + '/DeskHamlet.exe'); cmd(46); put(D + '/DeskHamlet.new.exe'); ok('set up: starts with Windows, village saved', auto() and until(lambda: os.path.exists(D + '/koy.sav'))); remove(q)
        ok('app folder is gone', until(lambda: not os.path.exists(O))); ok('the folder around it stays', os.listdir(P) == ['mine.txt']); ok('data folder is gone', until(lambda: not os.path.exists(D)) and os.path.exists(L)); ok('start entry is gone', not auto())
        # something of the user's in the same folder: only the exe goes
        pack(); put(F + '/notes.txt'); put(D + '/mine.txt'); q = run(F + '/DeskHamlet.exe'); cmd(46); remove(q)
        ok('a foreign file in the folder: only the exe goes', until(lambda: not os.path.exists(F + '/DeskHamlet.exe')) and (time.sleep(1) or sorted(os.listdir(F)) == ['LICENSE', 'README.md', 'credits', 'notes.txt'])); ok('a foreign file in the data folder stays', os.listdir(D) == ['mine.txt'])
        # the exe alone among other files, and an otherwise empty folder that is not ours
        G = B + '/Downloads'; os.makedirs(G); shutil.copy2(src, G + '/DeskHamlet.exe'); q = run(G + '/DeskHamlet.exe'); remove(q); ok('exe alone: gone, its folder stays', until(lambda: not os.path.exists(G + '/DeskHamlet.exe')) and (time.sleep(1) or os.path.isdir(G)))
finally:
    try: q.kill()
    except Exception: pass
    if not mac and auto():
        import winreg
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER, RUN, 0, winreg.KEY_SET_VALUE) as k: winreg.DeleteValue(k, 'KoyTest')
    time.sleep(.5); shutil.rmtree(B, ignore_errors=True)
sys.exit(bad > 0)
