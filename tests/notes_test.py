# sticky notes: saved, finished notes pay the village and the chosen project, undo, daily limit, kept across restarts
# python tests/notes_test.py   (needs the test build). Uses its own temporary folder
import datetime, os, shutil, subprocess, sys, tempfile, time
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); mac = sys.platform == 'darwin'; bad = 0
B = os.path.join(os.path.realpath(tempfile.gettempdir()), 'not%d' % time.time()); shutil.copytree(R + '/build/t', B, ignore=shutil.ignore_patterns('*.sav*', '*.txt', 'T0*')); os.chdir(B)
if not mac: os.environ['PATH'] += ';' + B
def ok(n, c, x=''):
    global bad
    print(('ok    ' if c else 'FAIL  ') + n + ('' if c else '  ' + str(x)), flush=True); bad += not c
def until(f, t=15):
    e = time.time() + t
    while time.time() < e:
        if f(): return True
        time.sleep(.1)
    return False
def rd(p):
    for _ in range(40):
        try: return open(p, encoding='utf8', newline='').read()
        except OSError: time.sleep(.02)
    return ''
def st():
    for _ in range(40):
        s = rd('durum.txt')
        if 'mesaj=' in s: return s
        time.sleep(.02)
    return ''
def cmd(v): open('boy.tmp', 'w').write(str(v)); os.replace('boy.tmp', 'boy.txt'); until(lambda: not os.path.exists('boy.txt')); time.sleep(.3)
def val(k): return int(st().split(' ' + k + '=')[1].split()[0])
def note(t): open('not.txt', 'w', encoding='utf8', newline='').write(t); cmd(47)
def notes(): return [l.split('\t') for l in rd('notlar.sav').split('\n') if l.startswith('not ')]
def run():
    if os.path.exists('durum.txt'): os.remove('durum.txt')
    q = subprocess.Popen([B + ('/T' if mac else '/T.exe'), '--bg'], env=dict(os.environ, KOYDURUM='1', KOYACIK='1', HOME=B)); until(lambda: os.path.exists('durum.txt') and 'mesaj=' in st()); return q
now = int(time.time()); G = B.replace('/', '\\')
open('koy.sav', 'w').write(f'koy 1\nbuilt 12\npts 0\ntotal 1000\nseeded 1\nkur {now - 60} 0\nbolge 0 0 0 0 0 0\ninsa 12\nrepo 5 {now} {G}\\web-shop\\.git\nek 5 0 {now}\narsa 0 10 0 {now}\n')
q = run()
try:
    T = 'Süt al, "ekmek"\\n \\ tab\tson\nikinci satır ✓'; note(T); ok('a note is added', ' not=1/0/0' in st(), st())
    ok('and saved as written', until(lambda: len(notes()) == 1 and notes()[0][2] == T.replace('\\', '\\\\').replace('\n', '\\n').replace('\t', '\\t')), rd('notlar.sav'))
    a = val('toplam'); cmd(48); ok('finishing waits for undo', val('toplam') == a and ' not=0/0/0' in st(), st()); cmd(36); time.sleep(6); ok('undo: the note stays, no effort', val('toplam') == a and ' not=1/0/0' in st(), st())
    cmd(37); cmd(48); ok('a finished note gives 20 effort', until(lambda: val('toplam') == a + 20 and ' not=0/1/1' in st()), st()); ok("and the chosen project's building gets it", '{web-shop 0 30 ' in st(), st()); ok('the note is gone', until(lambda: not notes()), notes())
    note('kalin yazi\nalt'); F = lambda: ([x for x in (notes() or [['']])[0][0].split() if x.startswith('b=')] or [''])[0]; ok('bold, italic, underline and strikethrough are saved', until(lambda: F().startswith('b=2:1,2:2,1:12,')), notes())
    cmd(30); cmd(33); ok('a style is taken off and another put on', until(lambda: F().startswith('b=2:8,2:2,1:12,')), notes()); cmd(34); ok('a bullet is added', until(lambda: notes() and notes()[0][2] == '• kalin yazi\\nalt'), notes())
    f = F(); q.kill(); q.wait(); q = run(); time.sleep(1); ok('styles come back after a restart', F() == f, (f, notes())); cmd(34); ok('and the bullet comes off', until(lambda: notes() and notes()[0][2] == 'kalin yazi\\nalt'), notes()); cmd(49); time.sleep(6)
    # pictures: kept as small PNG files, removed with the note
    import struct, zlib
    ch = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d)); open('foto.png', 'wb').write(b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', 2400, 1200, 8, 2, 0, 0, 0)) + ch(b'IDAT', zlib.compress((b'\0' + b'\x30\x90\xd0' * 2400) * 1200)) + ch(b'IEND', b''))
    pics = lambda: sorted(os.listdir('resimler')) if os.path.isdir('resimler') else []; rs = lambda: [l for l in rd('notlar.sav').split('\n') if l.startswith('resim ')]
    def pic(): open('not.txt', 'w', encoding='utf8', newline='').write(B.replace('/', '\\') + '\\foto.png'); cmd(29)
    note('resimli'); pic(); ok('a picture is added and made smaller', until(lambda: len(rs()) == 1 and ' 1600 800\t' in rs()[0]) and len(pics()) == 1, (rs(), pics())); pic(); ok('a second one too', until(lambda: len(rs()) == 2) and len(pics()) == 2, rs()); cmd(26); ok('one can be taken off', until(lambda: len(rs()) == 1) and len(pics()) == 1, (rs(), pics()))
    open('resimler/r99.png', 'w').write('x'); open('resimler/mine.txt', 'w').write('x'); cmd(28); time.sleep(.5); a0 = rs(); q.kill(); q.wait(); q = run(); time.sleep(.5); ok('it comes back, leftovers are cleaned, other files stay', rs() == a0 and len(pics()) == 2 and 'mine.txt' in pics() and 'r99.png' not in pics(), (rs(), pics())); cmd(49); ok('removing the note removes its picture', until(lambda: pics() == ['mine.txt'], 10), pics())
    note('   '); cmd(48); time.sleep(6); ok('an empty note gives nothing', val('toplam') == a + 20 and ' not=0/1/1' in st(), st())
    note('sil'); cmd(49); time.sleep(6); ok('a removed note gives nothing', val('toplam') == a + 20 and not notes(), st())
    note('kal'); time.sleep(1.5); q.kill(); q.wait(); q = run(); ok('notes come back after a crash', until(lambda: ' not=1/1/1' in st()) and notes()[0][2] == 'kal', st())
    note('kapanis'); cmd(48); cmd(44); q.wait(15); s = rd('koy.sav'); ok('quitting while undo is open still pays, the other note stays', f'total {a + 40}\n' in s and len(notes()) == 1 and notes()[0][2] in ('kal', 'kapanis'), s[:200] + str(notes()))
    open('notlar.sav', 'w').write(f'notlar 1\nacik 1\ngun {datetime.date.today():%Y%m%d} 10 12\nnot 99999 -99999 5 99999 77\t\\\\yok\\\\.git\tx\nnot bozuk\nnot 1 2 3\n'); q = run(); ok('broken values are repaired', ' not=1/10/12' in st(), st())
    cmd(48); ok('over 10 notes a day give no effort', until(lambda: ' not=0/11/13' in st()) and val('toplam') == a + 40, st())
finally:
    q.kill(); q.wait(); os.chdir(R); time.sleep(.5); shutil.rmtree(B, ignore_errors=True)
sys.exit(bad > 0)
