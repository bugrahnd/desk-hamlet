# Commitville

**A tiny pixel village that lives on top of your Windows taskbar and grows as you commit and work with Claude Code.**

![The village growing from a tent to a town](docs/growth.gif)

It starts as a tent in the forest. Every commit and every Claude Code session earns effort, and the villagers turn that effort into houses, streets, a fountain, a market and finally a clock tower that tells the real time.

| Day | Night |
|---|---|
| ![Day](docs/day.png) | ![Night](docs/night.png) |

## What it does

- **Grows with your work.** 30 building stages. On first run, your existing local commits give the village a head start.
- **Feels alive.** Villagers chop wood, carry logs, hammer, chat, sit on benches and go home at night. While Claude Code is working, more builders show up and work faster.
- **Sits in your desktop.** Sun-driven shadows, rim light and outlines, a misty forest behind the town, glowing lamps at night, and a subtle tint picked up from whatever is on screen behind it.
- **Stays out of the way.** Clicks pass through, the village fades when the mouse crosses it, and it hides when another app is full screen.
- **Tiny.** Plain C++ and Win32, one exe under 1 MB, roughly 10-20 MB of RAM.

Rest the mouse on a house to see which of your repositories it stands for. The tray icon has the menu: position, pause, start with Windows, rescan, exit. The interface is in English, or Turkish on a Turkish Windows.

## How effort is earned

| Activity | Effort |
|---|---|
| Commit | 25 (5 each after the first 12 picked up at once) |
| Merge | 15 |
| Claude Code | 1 per 4 responses, up to 200 a day |

## Privacy

Everything stays on your computer. The app makes no network connections.

- Commits are read from local git reflogs (`.git/logs`).
- Claude Code activity is read from the session files in `~/.claude/projects`. Responses are only counted; their text is never stored.
- To match the lighting, it averages the colour of the strip of screen just above the village. Only that one colour is kept, in memory.
- Progress and repository paths are saved in `koy.sav`, next to the exe. Delete it to start over.

## Build

You need Windows 10 or 11, Visual Studio 2022 (or its Build Tools) with C++, and Python 3 with Pillow.

```
pip install pillow
build.cmd
```

Then run `Commitville.exe`. After changing the art, run `python assets\build.py` before building.

To render any stage to an image without opening the village: `Commitville.exe --shot out.bmp <stage 1-30> <hour> <seconds> 0 0 1`

## Credits

The art comes from the [Liberated Pixel Cup](https://lpc.opengameart.org/) community on OpenGameArt, resized, recoloured and combined for this project. It is licensed separately, mostly under CC-BY-SA. Authors and licences are listed in [assets/credits](assets/credits).

Commitville is an unofficial fan project and is not affiliated with Anthropic or GitHub.
