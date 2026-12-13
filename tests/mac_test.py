# macOS: test build (./build.sh test) -> drawing, app window, counting, AI tools. Images go to build/out
import os, subprocess, time, shutil, sys, json
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); O = R + '/build/out'; os.makedirs(O, exist_ok=True); bad = 0

def ok(n, c, x=''):
    global bad
    print(('ok    ' if c else 'FAIL  ') + n + ('' if c else '  ' + str(x)), flush=True); bad += not c

def png(b):
    from PIL import Image
    i = open(b, 'rb').read(); w = int.from_bytes(i[18:22], 'little'); h = -int.from_bytes(i[22:26], 'little', signed=True)
    im = Image.frombuffer('RGBA', (w, h), i[54:], 'raw', 'BGRA', 0, 1); village = not os.path.basename(b).startswith('ui')
    if not village: im = im.convert('RGB')
    im.save(b[:-4] + '.png'); os.remove(b); return im

W = R + '/build/w'; shutil.rmtree(W, ignore_errors=True); os.makedirs(W + '/home')
E = dict(os.environ, HOME=os.path.realpath(W + '/home')); H = E['HOME']
for f in os.listdir(R + '/build/t'): shutil.copy(R + '/build/t/' + f, W)
T = W + '/T'

def run(a, **k): return subprocess.run([T] + a, cwd=W, env=dict(E, **k), timeout=240).returncode

for n, a, k in (('village', '30 14 6 7 0 0', {}), ('winter', '30 21 6 1 0 0', {}), ('farm', '78 13 6 10 0 0', dict(KOYREG='1')), ('harbour', '78 21 6 7 0 0', dict(KOYREG='2')),
                ('castle', '78 12 6 5 0 0', dict(KOYREG='3')), ('oldtown', '78 20 6 1 0 0', dict(KOYREG='4'))):
    b = f'{O}/{n}.bmp'; r = run(['--shot', b] + a.split(), **k); ok('draw ' + n, r == 0 and os.path.exists(b), r)
    if os.path.exists(b): ok('not empty ' + n, len(png(b).getcolors(1 << 20) or [0] * 999) > 200)
print(open(W + '/artik.txt').read() if os.path.exists(W + '/artik.txt') else 'no artik.txt')
open(W + '/koy.sav', 'w').write('koy 1\nbuilt 47\npts 390\ntotal 24310\nseeded 1\nkur 5 1\nbolge 0 1 1 0 0 0\n' + ''.join(
    f'repo {c} 1790000000 \\Users\\x\\{n}\\.git\nek {c} 0 1790000000\n' for n, c in (('web-shop', 212), ('pixel-engine', 140), ('notes-app', 71), ('weather-bot', 38), ('recipe-box', 22))))
for p in (0, 1, 2, 3, 4, 5, 6, 9):
    for z, l in ((2, 2), (1, 1)):
        if z == 1 and p not in (0, 5): continue
        f = f'{O}/ui{p}_{z}x.bmp'; r = run(['--ui', f, str(p), str(976 * z), str(756 * z), str(96 * z), str(l), '14'], KOYBAY='1'); ok(f'window page {p} at {z}x', r == 0 and os.path.exists(f), r)
        if os.path.exists(f): png(f)

# the running village: counting, adding by hand, AI tools, saving
os.remove(W + '/koy.sav'); G = H + '/kod/demo'; os.makedirs(G)
def git(*a, d=G): subprocess.run(['git', '-c', 'user.name=t', '-c', 'user.email=t@example.com'] + list(a), cwd=d, check=True, stdout=subprocess.DEVNULL)
git('init', '-q'); git('commit', '-q', '--allow-empty', '-m', 'old'); time.sleep(2)
os.makedirs(H + '/.claude/projects/p'); os.makedirs(H + '/.codex/sessions')

def st():
    for _ in range(50):
        try: return open(W + '/durum.txt', encoding='utf8').read()
        except OSError: time.sleep(.1)
    return ''
def w(*c, t=30):
    e = time.time() + t
    while time.time() < e:
        if all(q in st() for q in c): return True
        time.sleep(.2)
    return False
def cmd(v): open(W + '/boy.txt', 'w').write(str(v)); time.sleep(1)

p = subprocess.Popen([T, '--bg'], cwd=W, env=dict(E, KOYDURUM='1', KOYTARA=H))
try:
    ok('finds the repo, old commits not counted', w('[demo 0/1 m0]'), st())
    time.sleep(2); git('commit', '-q', '--allow-empty', '-m', 'new'); ok('new commit counts', w('[demo 1/2 m0]', 'toplam=25'), st())
    open(H + '/.claude/projects/p/a.jsonl', 'w').write('{"type":"assistant"}\n' * 60); ok('60 Claude Code replies become 15 effort', w('toplam=40', t=15), st())
    cmd(90000); ok('village and regions finish', w('asama=78'), st()); cmd(22); ok('switch to the harbour', w('bolge=2'), st()); cmd(20); ok('back to the village', w('bolge=0'), st())
    S = H + '/.claude/sessions'; os.makedirs(S, exist_ok=True)
    def ses(x): open(S + '/1.json', 'w').write(json.dumps(dict(pid=os.getpid(), sessionId='s1', cwd=G, kind='interactive', status=x)))
    ses('busy'); time.sleep(2); ses('waiting'); ok('flag when Claude waits', w('bekleyen=1 tur=2 ev=0'), st()); ses('busy'); ok('flag goes away', w('bekleyen=0'), st())
    B = H + '/baska/el'; os.makedirs(B + '/alt'); git('init', '-q', d=B); git('commit', '-q', '--allow-empty', '-m', 'x', d=B)
    open(W + '/ekle.txt', 'w').write((B + '/alt').replace('/', '\\')); cmd(6); ok('add a repo by hand from a subfolder', w('[el 0/1 m1]'), st())
    time.sleep(6); print('rss KB, cpu, time:', subprocess.run(['ps', '-o', 'rss=,%cpu=,time=', '-p', str(p.pid)], capture_output=True, text=True).stdout.strip())
    print('\n'.join(subprocess.run(['footprint', str(p.pid)], capture_output=True, text=True).stdout.split('\n')[:8]))
    print(open(W + '/fps.txt').read()[-500:] if os.path.exists(W + '/fps.txt') else 'no fps.txt')
    print('OLCUM', open(W + '/olcum.txt').read()[-900:]); print('YUK', subprocess.run('uptime; sysctl -n hw.ncpu; ps -Ao %cpu,comm -r | head -8', shell=True, capture_output=True, text=True).stdout)
    ok('still running', p.poll() is None, p.poll())
finally: p.kill()
print(open(W + '/koy.sav', encoding='utf8').read()[:1200] if os.path.exists(W + '/koy.sav') else 'no save')
sys.exit(bad > 0)
