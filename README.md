# The Legend of Zelda: Majora's Mask for the AGSP console

The project behind the native ARM version of *The Legend of Zelda: Majora's Mask* (N64, 2000) for the AGSP, an RK3036 retro console (two Cortex-A7 cores at 1.2 GHz, Mali-400 graphics, 32-bit ARM Linux). On the console it runs as a program of its own, not in an emulator.

**Status:** in the AGSP Game Tool, but new and not yet tuned for speed on the console.

This repository holds the project the port was made from, unchanged. The console's own source code is not here yet: the finished console program is in the
[AGSP Game Tool](https://github.com/jjjwelch/AGSPGameTool).

## You need your own ROM

The **USA 1.0 (N64)** release, `.z64`, SHA-1 `d6133ace5afaa0882cf214cf88daba39e266c078`. No game data is in this repository.

## What the console version does

* The whole game, from 2Ship2Harkinian
* 16:9, drawn at 360 lines as it comes (240 to 480 in `mm.ini`)
* Saves are kept in a save folder

## Getting it onto the console

The [AGSP Game Tool](https://github.com/jjjwelch/AGSPGameTool) (Windows) makes the finished game folder from your ROM. Copy it to `Games/Native/` on the SD card and start it from the Native Launcher.

## Controls

| Game | Standard / PlayStation pad | The console's own joystick |
| --- | --- | --- |
| A | A / Cross | A |
| B | X / Square | B |
| Z | L2 or R2 | Trigger (right bumper) |
| R | L1 or R1 | Menu (left bumper) |
| C-up, C-down | Y / Triangle, B / Circle | Select + stick |
| C-left, C-right | right stick | Select + stick |
| Move, menus | left stick or D-pad | stick |

Any button can be moved on the Game Tool's Controls tab, which writes a `buttons.txt` next to the game. Hold **Home** (the PS button) for about a second to leave.

## Settings

`mm.ini` next to the game: `renderheight` (360; 240 is the fastest, 480 the sharpest) and `aspect`.

## Where it comes from

[Majoras-X](https://github.com/Team-Resurgent/Majoras-X) by Team Resurgent, made from [2Ship2Harkinian](https://github.com/HarbourMasters/2ship2harkinian) and [libultraship](https://github.com/Kenix3/libultraship).

The original README, about the Xbox version, is kept as [README.xbox.md](README.xbox.md).
