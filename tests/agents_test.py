# her arac icin sahte kullanici klasorunde gercek yol bicimiyle dosya yazar, programin raporunu karsilastirir
import os,sys,re,subprocess,time,shutil,json
S,exe=sys.argv[1],sys.argv[2]; R=os.path.join(S,'fakehome'); shutil.rmtree(R,ignore_errors=True)
H,A,L=R,os.path.join(R,'AppData','Roaming'),os.path.join(R,'AppData','Local')
G='11111111-2222'
T=[ # ad, dosya, ek satirlar, beklenen
('Claude Code',H,'.claude/projects/p/s.jsonl',['{"type":"assistant","x":1}','{"type":"user"}','{"type":"assistant"}'],2),
('Claude Cowork',L,'Packages/Claude_pzs8sxrjxfjjc/LocalCache/Roaming/Claude/local-agent-mode-sessions/a/b/.claude/projects/p/s.jsonl',['{"type":"assistant"}'],1),
('Claude Cowork',L,'Claude-Data/claude_pzs8sxrjxfjjc/local-agent-mode-sessions/a/b/.claude/projects/q/s.jsonl',['{"type":"assistant"}'],1),
('Codex',H,'.codex/sessions/2026/12/12/rollout-x.jsonl',['{"type":"response_item","payload":{"type":"message","role":"assistant"}}','{"type":"response_item","payload":{"type":"function_call","name":"sh"}}','{"type":"response_item","payload":{"type":"function_call_output"}}','{"type":"compacted","h":[{"role":"assistant"},{"role":"assistant"}]}'],3),
('Antigravity',H,f'.gemini/antigravity/brain/{G}/.system_generated/logs/transcript.jsonl',['{"source":"MODEL"}','{"source":"SYSTEM"}'],1),
('Antigravity CLI',H,'.gemini/antigravity-cli/conversations/a.db-wal',0,1),
('Gemini CLI',H,'.gemini/tmp/abc/chats/session-1.json',0,1),
('Cursor',H,'.cursor/projects/p/agent-transcripts/a/a.jsonl',0,1),
('Copilot CLI',H,'.copilot/session-state/a/events.jsonl',0,1),
('Windsurf',H,'.codeium/windsurf/cascade/a.pb',0,1),
('OpenCode',H,'.local/share/opencode/opencode.db-wal',0,1),
('Qwen Code',H,'.qwen/projects/p/chats/a.jsonl',0,1),('Kimi',H,'.kimi/sessions/a/b/wire.jsonl',0,1),
('Factory Droid',H,'.factory/sessions/p/a.jsonl',0,1),('Amp',H,'.local/share/amp/threads/T-1.json',0,1),
('Goose',A,'Block/goose/data/sessions/sessions.db',0,1),('Grok',H,'.grok/sessions/a/updates.jsonl',0,1),
('Kiro',H,'.kiro/sessions/cli/a.json',0,1),('Cline',A,'Code/User/globalStorage/saoudrizwan.claude-dev/tasks/1/ui_messages.json',0,1),
('Roo Code',A,'Code/User/globalStorage/rooveterinaryinc.roo-cline/tasks/1/ui_messages.json',0,1),
('Kilo Code',A,'Cursor/User/globalStorage/kilocode.kilo-code/tasks/1/ui_messages.json',0,1),
('GitHub Copilot',A,'Code/User/workspaceStorage/9/chatSessions/a.json',0,1),
('Augment',H,'.augment/sessions/a.json',0,1),('Junie',H,'.junie/sessions/a/events.jsonl',0,1),('Zed',L,'Zed/threads/threads.db',0,1),
('OpenHands',H,'.openhands/conversations/a/events/1.json',0,1),('Mistral Vibe',H,'.vibe/logs/session/a.json',0,1),
('Qoder',H,'.qoder/projects/p/a.jsonl',0,1),('CodeBuddy',H,'.codebuddy/projects/p/a.jsonl',0,1),('TRAE CLI',H,'.trae/cli/sessions/a.jsonl',0,1),
('iFlow',H,'.iflow/projects/p/a.jsonl',0,1),('Pi',H,'.pi/agent/sessions/p/a.jsonl',0,1),('OpenClaw',H,'.openclaw/agents/a/sessions/a.jsonl',0,1)]
NOISE=[(A,'Code/User/globalStorage/state.vscdb'),(H,'.gemini/tmp/abc/logs.json'),(H,f'.gemini/antigravity/brain/{G}/.system_generated/logs/chunks/transcript/1.jsonl'),(L,'Packages/Claude_pzs8sxrjxfjjc/LocalCache/Roaming/Claude/local-agent-mode-sessions/a/b/audit.jsonl'),(H,'.codex/sessions/2026/12/12/old.jsonl')]
for n,r,f,*_ in T: os.makedirs(os.path.dirname(os.path.join(r,f)),exist_ok=True)
out=os.path.join(S,'tools.txt'); env=dict(os.environ,USERPROFILE=H,APPDATA=A,LOCALAPPDATA=L)
p=subprocess.Popen([exe,'--tools',out,'9'],env=env); time.sleep(2)
for n,r,f,l,e in T: open(os.path.join(r,f),'a',newline='\n').write('\n'.join(l)+'\n' if l else 'x'*50)
for r,f in NOISE:
    q=os.path.join(r,f);os.makedirs(os.path.dirname(q),exist_ok=True);open(q,'a').write('{"type":"assistant","role":"assistant","source":"MODEL"}\n'*(9000 if 'old' in f else 1))
p.wait(); got={}; want={}
for n,_,_,_,e in T: want[n]=want.get(n,0)+e

for l in open(out,encoding='utf8'):
    if not l.startswith('watching'): n,c=l.rstrip().rsplit(' ',1);got[n]=int(c)
bad=[(n,e,got.get(n)) for n,e in want.items() if got.get(n)!=e]
print('arac',len(T),'sorun',bad,'fazla',set(got)-set(want)-{'Claude Desktop','ChatGPT'})
