# Desk Hamlet

**A tiny pixel village that lives on top of your Windows taskbar and grows as you commit and work with Claude Code.**

![The village growing from a tent to a town](docs/growth.gif)

It starts as a tent in the forest. Every commit and every Claude Code session earns effort, and the villagers turn that effort into houses, streets, a fountain, a market and finally a clock tower that tells the real time.

| Day | Night |
|---|---|
| ![Day](docs/day.png) | ![Night](docs/night.png) |

## Download

Get the zip from the [latest release](https://github.com/bugrahnd/desk-hamlet/releases/latest), extract it to any folder you can write to, and run `DeskHamlet.exe`. There is nothing to install. The exe is not code-signed, so Windows may show a SmartScreen warning the first time.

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

Then run `DeskHamlet.exe`. After changing the art, run `python assets\build.py` before building.

To render any stage to an image without opening the village: `DeskHamlet.exe --shot out.bmp <stage 1-30> <hour> <seconds> 0 0 1`

## License and credits

The code is under the [MIT License](LICENSE).

The art is **not** covered by MIT. It comes from the [Liberated Pixel Cup](https://lpc.opengameart.org/) community on OpenGameArt, resized, recoloured and combined for this project, and stays under its own licences, mostly CC-BY-SA. This also applies to the images in `docs/` and to the art inside the exe. Authors and licences are listed in [assets/credits](assets/credits).

Desk Hamlet is an unofficial fan project and is not affiliated with Anthropic or GitHub.
