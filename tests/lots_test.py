# every project builds its own house: commits, changed lines, AI replies, saving, moving in from 2.x
# python tests/lots_test.py   (needs the test build: build.cmd test, or build.sh test)
import json, os, re, shutil, subprocess, sys, tempfile, time
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); T = R + '/build/t'; os.chdir(T); mac = sys.platform == 'darwin'; bad = 0
H = os.path.join(os.path.realpath(tempfile.gettempdir()), 'insaat%d' % time.time()); now = int(time.time()); K = H + '/kod'
for d in ('/.claude/projects/p', '/.codex/sessions/2026'): os.makedirs(H + d)
win = lambda p: p.replace('/', '\\')
env = dict(os.environ, GIT_CONFIG_GLOBAL=os.devnull, GIT_AUTHOR_NAME='t', GIT_AUTHOR_EMAIL='t@x', GIT_COMMITTER_NAME='t', GIT_COMMITTER_EMAIL='t@x')
def git(r, *a): subprocess.run(('git', '-C', K + '/' + r) + a, check=True, capture_output=True, env=env)
def commit(r, n=1, lines=1, f='a.txt'):
    for _ in range(n): open(f'{K}/{r}/{f}', 'a').write('x\n' * lines); git(r, 'add', '.'); git(r, 'commit', '-qm', 'c')
def new(r, n=1): os.makedirs(K + '/' + r); git(r, 'init', '-q', '-b', 'main'); commit(r, n)
def st(): # the app replaces this file ten times a second: try again when it is caught in between
    for _ in range(40):
        try:
            s = open('durum.txt', encoding='utf8').read()
            if 'mesaj=' in s: return s
        except OSError: pass
        time.sleep(.02)
    return ''
def lot(r): m = re.search(r'\{%s (-?\d+) (\d+) (\d+)\}' % re.escape(r), st()); return tuple(map(int, m.groups())) if m else None
def ok(n, c):
    global bad
    print(('ok    ' if c else 'FAIL  ') + n + ('' if c else '  ' + st()[-420:]), flush=True); bad += not c
def until(f, t=25):
    e = time.time() + t
    while time.time() < e:
        if f(): return True
        time.sleep(.2)
    return False
def sav(b, x='', repos=()):
    now = int(time.time()) + 1
    open('koy.sav', 'w', encoding='utf8').write(f'koy 1\nbuilt {b}\npts 0\ntotal 900\nseeded 1\nkur {now - 600} 0\nbolge 0 0 0 0 0 0\nlang 2\ngunc 0 0 \nhaber 1 0\n{x}' + ''.join(f'repo {c} {now} {win(K)}\\{r}\\.git\nek {c} 0 {now}\n{y}' for r, c, y in repos))
def run():
    if os.path.exists('durum.txt'): os.remove('durum.txt')
    q = subprocess.Popen([T + ('/T' if mac else '/T.exe'), '--bg'], env=dict(os.environ, HOME=H, USERPROFILE=win(H), KOYDURUM='1', KOYACIK='1', GIT_CONFIG_GLOBAL=os.devnull, CLAUDE_CONFIG_DIR='', CODEX_HOME='')); until(lambda: 'bolge=' in st()); return q
def stop(q): q.kill(); q.wait(); time.sleep(.3)
def cmd(v): open('boy.tmp', 'w').write(str(v)); os.replace('boy.tmp', 'boy.txt'); until(lambda: not os.path.exists('boy.txt')); time.sleep(.6)

try:
    for r in ('web', 'motor', 'notlar'): new(r)
    # a new village: no plots until there is work
    sav(1, 'insa 1\n', [('web', 0, ''), ('motor', 0, ''), ('notlar', 0, '')]); p = run(); time.sleep(2)
    ok('no work, no plots', not re.search(r'\{', st()))
    time.sleep(1.2); commit('web', 1, 3); ok('first commit opens a plot and takes over the camp tent', until(lambda: lot('web') == (0, 40, 1))); ok('the others have none', not lot('motor'))
    commit('motor', 1, 3); ok('second project gets the next plot', until(lambda: lot('motor') == (1, 25, 0)))
    e = lot('motor')[1]; commit('motor', 1, 300); ok('a commit with 300 lines is 25 + 15', until(lambda: lot('motor')[1] == e + 40, 45)); ok('the first house did not move', lot('web') == (0, 40, 1))
    e = lot('web')[1]; commit('web', 1, 90000, 'package-lock.json'); ok('lock files do not count as code', until(lambda: lot('web')[1] >= e + 25, 20) and (time.sleep(14) or lot('web')[1] == e + 25))
    # AI replies go to the project the session runs in
    e = lot('motor')[1]; f = H + '/.claude/projects/p/s.jsonl'; open(f, 'w').write(''); time.sleep(.5); line = json.dumps(dict(type='assistant', cwd=win(K) + '\\motor\\src' if not mac else K + '/motor/src'), separators=(',', ':')) + '\n'
    open(f, 'a').write(line * 40); ok('40 Claude Code replies are 10 effort for that project', until(lambda: lot('motor')[1] == e + 10)); ok('not for the other one', lot('web')[1] == 65)
    e = lot('web')[1]; f = H + '/.codex/sessions/2026/r.jsonl'; open(f, 'w').write(json.dumps(dict(type='session_meta', payload=dict(cwd=win(K) + '\\web' if not mac else K + '/web')), separators=(',', ':')) + '\n'); time.sleep(.6)
    for _ in range(2): open(f, 'a').write('{"type":"response_item","payload":{"role":"assistant"}}\n' * 10); time.sleep(.6)
    ok('20 Codex replies are 5 effort', until(lambda: lot('web')[1] == e + 5))
    e = lot('web')[1]; open(H + '/.claude/projects/p/x.jsonl', 'w').write(json.dumps(dict(type='assistant', cwd='Z:\\other'), separators=(',', ':')) * 1 + '\n'); time.sleep(1.5); ok('a session elsewhere helps no project', lot('web')[1] == e)
    a = (lot('web'), lot('motor')); cmd(44); p.wait(20); time.sleep(.2); p = run(); ok('saved and loaded', (lot('web'), lot('motor')) == a or (print(a, lot('web'), lot('motor')) or False))
    for _ in range(16): cmd(50)
    ok('mansion after 1,500 effort, then decorations', max(lot('web')[2], lot('motor')[2]) >= 4); cmd(5); ok('hiding a project frees its plot', bool(lot('web')) != bool(lot('motor'))); stop(p)
    # a 2.x village: nobody's house shrinks
    sav(30, '', [('web', 40, ''), ('motor', 3, ''), ('notlar', 0, '')]); p = run(); time.sleep(1)
    ok('2.x: projects stay in their finished houses', [lot(x) for x in ('web', 'motor', 'notlar')] == [(0, 1500, 4), (1, 1500, 4), (2, 1500, 4)]); ok('2.x: village keeps its stage', 'asama=30 ' in st()); stop(p); ok('2.x: moved in once', True if 'insa' not in open('koy.sav').read() else 'insa 30' in open('koy.sav').read())
    sav(7, '', [('web', 40, ''), ('motor', 10, ''), ('notlar', 1, '')]); p = run(); time.sleep(1); ok('2.x: small village', (lot('web'), lot('motor'), lot('notlar')) == ((0, 1000, 3), (1, 250, 2), (2, 600, 3))); stop(p)
    # more projects than plots
    sav(1, 'insa 1\n', [(f'p{i}', 9, f'arsa -1 {500 - i} 0 {now}\n') for i in range(15)]); p = run(); time.sleep(1); n = [lot(f'p{i}') for i in range(15)]; ok('15 projects, 12 plots, strongest first', all(n[:12]) and not any(n[12:]) and len({x[0] for x in n[:12]}) == 12); cmd(21); ok('regions still locked', 'bolge=0' in st()); stop(p)
finally:
    try: p.kill()
    except Exception: pass
    time.sleep(.3); shutil.rmtree(H, ignore_errors=True)
sys.exit(bad > 0)
