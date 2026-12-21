# Desk Hamlet

**A tiny pixel village that lives on top of your Windows taskbar, or your Mac's Dock, and grows as you commit and work with your AI coding tools.**

![The village growing from a tent to a town](docs/growth.gif)

It starts as a tent in the forest. Every commit and every session with Claude Code, Codex, Cursor, Antigravity or [another supported tool](#supported-ai-tools) earns effort. **Each of your projects builds its own house** with the work you put into it, and together they pay for the streets, a fountain, a market and finally a clock tower that tells the real time.

**Every project is its own construction site**
![Three villages: two tents going up, four projects at different stages, and a town where every house is a project](docs/projects-grow.png)

**Spring**, with blossoms and tulips
![The village on a spring day, with pink trees and tulips](docs/spring.png)

**Summer night**, with fireflies and sunflowers
![The village on a summer night, with pennants and lit windows](docs/summer-night.png)

**Autumn**, with pumpkins, leaf piles and migrating birds
![The village in autumn, with red and orange trees](docs/autumn.png)

**Winter**, with snow and a decorated tree
![The village under snow](docs/winter.png)

**And some weather:** rain with umbrellas, the odd rainbow, northern lights on winter nights
![Villagers with umbrellas in the rain](docs/rain.png)
![A rainbow over the village](docs/rainbow.png)
![Northern lights over the snowy village](docs/aurora.png)

**Beyond the village:** a farm, a harbour, a castle and an old town open one after another
![The farm in autumn, the harbour at night, the castle in spring and the old town under snow](docs/regions.png)

## Download

Get the zip from the [latest release](https://github.com/bugrahnd/desk-hamlet/releases/latest), extract it to any folder, and run `DeskHamlet.exe`. There is nothing to install. The exe is not code-signed, so Windows may show a SmartScreen warning the first time.

### macOS (beta)

Get `DeskHamlet-mac.zip` from the [latest release](https://github.com/bugrahnd/desk-hamlet/releases/latest). It runs on macOS 11 or later, on Apple silicon and Intel.

1. Unzip it and move **Desk Hamlet** to your Applications folder.
2. Open it. The app is not notarized by Apple, so macOS blocks it the first time. Go to **System Settings > Privacy & Security**, scroll down and choose **Open Anyway**.
3. macOS may ask to let it see your Desktop, Documents and Downloads folders. It looks there for git projects. If you say no, add projects by hand with **Add repo**.

![The village above the Dock, with its menu open in the menu bar](docs/mac.png)

The Mac version does the same things, with a few differences: hold <kbd>⌘</kbd> instead of <kbd>Ctrl</kbd> to open a project, the village is not tinted by the screen behind it (that would need the screen recording permission), and updates open the download page instead of installing themselves. It has only been tested on GitHub's Mac machines so far, so [bug reports](https://github.com/bugrahnd/desk-hamlet/issues/new) are very welcome.

## What it does

- **Builds a house for every project.** A project's first commit opens its plot. From there it grows from a tent to a cottage, a house and a mansion (at 40, 200, 600 and 1,500 effort), then gets a decoration for every further 1,000. Only that project's work counts: 25 effort per commit, up to 25 more for the lines it changes, and 1 for every 4 replies from an AI tool working in that folder. The builders gather where you worked last. There are 12 plots; further projects keep their effort and wait for a free one.
- **Shares the rest.** All your effort together builds the well, roads, lamps, pool, market and clock tower, and four more regions follow with 12 stages each: a farm with animals and seasonal crops, a harbour with ships and a lighthouse, a castle, and an old town. After that, every 1,000 effort adds a decoration. Everyone starts with a tent: effort and commit counts begin the day you install it.
- **Feels alive.** Villagers chop wood, carry logs, hammer, chat, sit on benches and go home at night. While an AI tool is working, more builders show up and work faster.
- **Follows the seasons.** Trees, grass, flowers, string lights and clothes change with the calendar, or you can pick a season yourself. Spring brings blossoms and butterflies, summer fireflies and apples, autumn falling leaves and pumpkins that glow at night, winter snow, colored lights and a snowman. From 15 December to 6 January the holidays come to town: Santa walks the village, elves bring presents from a sleigh to every door and help the builders, a reindeer sleigh led by Rudolph flies across the sky and drops presents by parachute, candy canes line the road, and on New Year's Eve a countdown hangs in the sky until the midnight fireworks. Click Santa, the elves, the flying sleigh or a present.
- **Has weather.** If you enter your city, it follows the real weather: rain, snow, fog and storms. Otherwise, now and then it rains, puddles form and the villagers open umbrellas. A rainbow may follow in spring and summer, and northern lights can show up on winter nights.
- **Keeps the time.** Windows light up in the evening and go dark as the night goes on. Behind the village the sky follows the hour: pink at dawn, blue at noon, orange at dusk and full of stars at night, with the sun, the moon and its phases, and slow pixel clouds. You can turn the painted sky off.
- **Has a horizon.** Hills rise behind the houses, with a castle on the far one and a windmill on the near one. A vendor pushes a cart through now and then, and a cat naps on a roof.
- **Answers your clicks.** Rest the mouse on something and click: villagers say hello, the pet gets a cuddle (and food once a day, then it follows you for a while), the cat on the roof wakes up and jumps down, the fire roars when you add a log, trees shake down leaves, snow or apples, birds take off from the roofs, a cloud rains, the moon sets off fireworks at night, the mill speeds up and the castle waves its flag and blows its horn.
- **Lets AI agents live there.** While Claude Code or Codex works, a villager with its badge appears at the project's house. It reads with a book while the agent reads files, hammers at an anvil while it runs commands and builds at the house otherwise. Sub-agents come along as apprentices. When the agent needs you, an exclamation mark and a bell show over its head; when it is done, a pigeon lands on the roof with a letter. Click the agent to open its project.
- **Can be decorated.** Effort earns decoration tokens. Spend them in the shop on benches, lamps, flags, fountains, a gazebo and more, then place each one along the road. The travelling vendor sells one item a day for a token less.
- **Writes you a newspaper.** At the end of the day a small gazette sums up your commits, AI work and focus time. You can also save a short GIF of the village from the tray menu.
- **Is yours.** Name your village, design your own villager (body, skin, hair, clothes) and pick a cat or dog that follows them around. Your villager helps with the building while you work with an AI tool.
- **Keeps you company while you focus.** Set your own focus and break times, then light the big fire in the middle of the village. Idle villagers sit around it on logs, and you join them with a book. While you commit or your AI tools are busy, you and the builders go to work instead. The fire grows as time passes and the village stops sending you messages. On Windows it can also silence notifications during the round, so only the apps you allow get through. When the bell rings you earn effort and the break starts. Giving up costs nothing.
- **Celebrates with you.** Villagers jump for joy when you commit.
- **Sits in your desktop.** Sun-driven shadows, rim light and outlines, a misty forest behind the town, glowing lamps at night, and a subtle tint picked up from whatever is on screen behind it.
- **Tells you who is waiting.** When Claude Code or Codex finishes a task, a green flag goes up on that project's house. When Claude Code needs your approval, the flag is orange. Notifications and a bell are optional.
- **Opens your projects.** Hold Ctrl and click a house to open the project in the Claude or Codex app, VS Code, Cursor, Windsurf, Antigravity, a terminal tool such as Claude Code, Codex CLI, Gemini CLI or OpenCode, a plain terminal or its folder. Only what you have installed is offered. If a flag is up, it takes you to the window that is waiting.
- **Reminds you of forgotten work.** A small mark on the sign means commits you have not pushed, or changes left uncommitted for a couple of hours. After 30 quiet days ivy grows on the house and its lights go out. Commit again and the villagers clean it up.
- **Lives on any monitor.** Move it to another screen from the tray menu or the Display page. If that screen is unplugged, the village waits on the main one and goes back when it returns. Set its size from 75% to 300%; each screen remembers its own.
- **Updates in one click.** It tells you when a new version is out and installs it when you say so.
- **Stays out of the way.** Clicks pass through unless you hold Ctrl over a house or rest the mouse on something you can click, the village fades when the mouse crosses it, and it hides when another app is full screen. On Windows, triple-click a window (or press `Ctrl+Alt+H`) to bring that window over the hamlet temporarily, and do it again to put the hamlet back on top.
- **Tiny.** Plain C++ and Win32, one exe of about 2 MB, roughly 10-20 MB of RAM. Only the region on screen is loaded.

Each house has a small sign with the repository it stands for; rest the mouse on it for details. Click the tray icon for the menu, or start `DeskHamlet.exe` again to open the app window:

![A green flag for finished work, an orange one for an approval, marks on signs and ivy on a quiet house](docs/flags.png)

### Focus by the fire

![Villagers sitting around a big campfire at night, with a sign showing the minutes left](docs/focus.png)

Click the tray icon and choose **Focus**, or open the Focus page to set your own times and see today's rounds.

![The Focus page, with the timer, focus and break times and today's rounds](docs/focus-page.png)

### Notes on the desktop

Right-click an empty spot on the desktop and a small **Stick a note** sign appears next to the usual menu. Click it and a paper note is pinned right there. Type on it, drag it by its top, resize it by its folded corner, and change its color with the small square. Notes stay on the desktop, under your windows, and come back after a restart.

While you write, a small bar gives you **bold**, *italic*, underline, strikethrough and bullets. Paste a picture, or pick one with the last button, and it is taped to the note as a polaroid. Click a polaroid to see it large and write a line under it.

Choose **Done** when you finish one: the village gets 20 effort. Click the label next to the button to send that effort to one of your projects, so its building grows too. You have 5 seconds to undo. You can also add a note from the tray menu, and turn the sign off in Settings. Notes and their pictures are saved only on your computer.

### The app

![The app window, showing the village, progress to the next building and totals](docs/app.png)

- **My hamlet:** live view, progress to the next building, totals
- **Personalize:** names, your villager, your pet
- **Focus:** light the fire, set focus (5 to 180 minutes) and break (1 to 60 minutes) times, see today's rounds and your streak, and silence other apps' notifications during a round (Windows)
- **Display:** season, position, edge (bottom or top), vertical offset, monitor, size, smoothness (15, 30 or 60 frames per second), project signs, triple-click window to front (Windows), and whether the hamlet is always visible or only on the desktop (it hides when a window covers its spot)
- **Projects:** every repository found, with its house, what it builds next, its effort, commits since you installed the app and unsent work; add a repository from anywhere, or take one off the list; choose what Ctrl + click opens
- **AI tools:** what is waiting for you, how to be told, what is tracked today, and a switch to turn tracking off
- **Settings:** hide the hamlet, start with Windows, update checks, language (English or Turkish)

## How effort is earned

| Activity | Effort |
|---|---|
| Commit | 25 (5 each after the first 12 picked up at once) |
| Merge | 15 |
| Focus round | 1 per minute when you finish it, up to 200 a day |
| Finished note | 20, for up to 10 notes a day |
| AI tools | 1 per 4 responses, up to 200 a day for all tools together |

## Supported AI tools

There is nothing to set up. Desk Hamlet looks for the folders where these tools keep their sessions, and picks up tools you install later.

**Responses are counted:** Claude Code (terminal, IDE and the Code tab of Claude Desktop), Claude Cowork, Codex, Antigravity.

**Activity is counted.** While one of these is writing to its session files, every 5 seconds of activity counts as one response:

| | |
|---|---|
| Editors | Cursor, Windsurf, Kiro, Zed, Qoder, CodeBuddy |
| VS Code extensions | GitHub Copilot Chat, Cline, Roo Code, Kilo Code |
| Terminal | Antigravity CLI, Gemini CLI, Copilot CLI, OpenCode, Qwen Code, Kimi, Factory Droid, Amp, Goose, Grok, Aider, Crush, Augment, Junie, OpenHands, Mistral Vibe, TRAE CLI, iFlow, Pi, OpenClaw |

The extensions are also found in VS Code Insiders, VSCodium, Cursor, Windsurf and Antigravity.

**Chat apps are counted by time:** Claude Desktop, ChatGPT, Perplexity, LM Studio, Ollama, Jan, Cherry Studio, AnythingLLM, Msty. They keep no readable local log, so about 15 seconds of active use in the foreground counts as one response. Only the program's file name is checked, never its window title, contents or your keystrokes.

Not supported: web chats in a browser, and tools running inside WSL or on a remote machine.

Claude Code, Codex and Antigravity were checked against real session files. The other paths come from open-source trackers ([agentsview](https://github.com/kenn-io/agentsview), [tokscale](https://github.com/junhoyeo/tokscale), [splitrail](https://github.com/Piebald-AI/splitrail)) and were tested with simulated files, so if your tool is not picked up, please open an issue. If you moved a tool's folder with `CLAUDE_CONFIG_DIR`, `CODEX_HOME` or `XDG_DATA_HOME`, that folder is watched too, as long as the variable is set for your Windows account and not only inside one terminal. Most tools record the folder they work in, so their replies go to that project's house. Those that do not (chat apps, and some extensions) still help the shared village. To see what is detected, run `DeskHamlet.exe --tools report.txt 60` and use your tool during those 60 seconds.

To add a tool, add a line to the table in [src/agents.h](src/agents.h).

## Uninstall

Open **Settings** and choose **Uninstall Desk Hamlet**. After you confirm, it deletes your village, its settings, the entry that starts it with Windows (or at login on a Mac) and the app itself. It cannot be undone. Your projects are not touched, and if you keep other files in the app's folder, those stay too. The zip you downloaded is yours to delete.

## Privacy

Everything stays on your computer. If you turn on real weather, the city name you type is sent to [Open-Meteo](https://open-meteo.com) to look up its weather every 30 minutes; nothing else is sent. The only other network connection is to GitHub: once a day the app asks for the latest version number, and it downloads an update only when you click. Nothing about you or your projects is sent, and you can turn the check off in Settings.

- Commits are read from local git reflogs (`.git/logs`).
- AI activity is read from each tool's local session files. Responses and file changes are only counted; the text is never stored. For the flags it also reads each session's status and project folder.
- For unsent work it runs `git status` and `git rev-list` on the projects that have a house, at low priority and without changing anything. To count changed lines, it runs `git show --numstat` once for each new commit you make. These need Git to be installed.
- To match the lighting, it averages the colour of the strip of screen just above the village. Only that one colour is kept, in memory.
- Progress, the names you choose and repository paths are saved in `%LOCALAPPDATA%\DeskHamlet\koy.sav` (on a Mac, `~/Library/Application Support/DeskHamlet/koy.sav`), so your village stays when you move or update the exe. To start over, quit the app and delete that file (and any older `koy.sav` next to the exe). To remove everything, see [Uninstall](#uninstall).

## Build

You need Windows 10 or 11, Visual Studio 2022 (or its Build Tools) with C++, and Python 3 with Pillow.

```
pip install pillow
build.cmd
```

On a Mac, with the Xcode command line tools, run `zsh build.sh`. The app lands in `build/`. The same sources build both versions: `src/mac/` holds the macOS side.

Then run `DeskHamlet.exe`. After changing the art, run `python assets\build.py` before building.

To test tool detection against a simulated user profile: `python tests\agents_test.py <temp folder> DeskHamlet.exe`

To render any stage to an image without opening the village: `DeskHamlet.exe --shot out.bmp <stage 1-30> <hour> <seconds> <month 1-12> 0 1`

## License and credits

The code is under the [MIT License](LICENSE).

The art is **not** covered by MIT. It comes from the [Liberated Pixel Cup](https://lpc.opengameart.org/) community on OpenGameArt, resized, recoloured and combined for this project, and stays under its own licences, mostly CC-BY-SA. This also applies to the images in `docs/` and to the art inside the exe. Authors and licences are listed in [assets/credits](assets/credits).

Desk Hamlet is an unofficial fan project and is not affiliated with Anthropic, OpenAI, Google, GitHub or the makers of the other tools named here. Product names belong to their owners.
