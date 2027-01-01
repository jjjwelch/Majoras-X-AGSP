# The Legend of Zelda: Majora's Mask for the AGSP console

A native ARM version of *The Legend of Zelda: Majora's Mask* (N64, 2000) for the AGSP, an RK3036 retro console (two Cortex-A7 cores at 1.2 GHz, Mali-400 graphics, 32-bit ARM Linux). It is the game's own code compiled for the console, with its own drawing and sound. It is not an emulator.

**Status:** finished, tested on the console, and in the AGSP Game Tool.

The console port is on the [`agsp-arm-port`](https://github.com/jjjwelch/Majoras-X-AGSP/tree/agsp-arm-port) branch. The default branch is the project it was made from.

## You need your own ROM

The **USA 1.0 (N64)** release, `.z64`, SHA-1 `d6133ace5afaa0882cf214cf88daba39e266c078`. No game data is in this repository.

## What it does

* The whole game, from 2 Ship 2 Harkinian 5.1.0
* 1280x720 in 16:9, with more to see at the sides
* 60 pictures a second where the console manages it, else 30, with everything moving smoothly in between the game's own 20 steps
* The picture rate is chosen as you play, from how long the graphics chip was measured to take
* Motion blur, the Pictograph and the Deku bubble as on the N64, done by the graphics chip
* Starts in about three seconds, and saves on a thread of its own

## Getting it onto the console

The [AGSP Game Tool](https://github.com/jjjwelch/AGSPGameTool) (Windows) makes the finished game folder from your ROM. Copy it to `Games/Native/` on the SD card and start it from the Native Launcher.

## Controls

| Game | Standard / PlayStation pad | The console's own joystick |
| --- | --- | --- |
| A: action | A / Cross | A |
| B: sword | X / Square | B |
| Z: target | L2 or R2 | Trigger (right bumper) |
| R: shield | L1 or R1 | Menu (left bumper) |
| C buttons | right stick; also Y / Triangle (up), B / Circle (down) | Select + D-pad |
| Move | left stick or D-pad | stick |

Player 1 is the first pad that is plugged in or paired; the console's own joystick comes after those. Any button can be moved on the
[AGSP Game Tool](https://github.com/jjjwelch/AGSPGameTool)'s Controls tab, which writes a `buttons.txt` next to the game. Hold **Home** (the PS button) for about a second to leave.

## Settings

`mm.ini` next to the game: `renderheight` (720), `renderwidth`, `widescreen`, `fps`, `audiolatency`, `novsync`. They are explained in the [README that comes with the game](https://github.com/jjjwelch/Majoras-X-AGSP/blob/agsp-arm-port/arm/package/README.txt).

## How it is put together

The game is 2 Ship 2 Harkinian in [`2ship2harkinian`](https://github.com/jjjwelch/Majoras-X-AGSP/tree/agsp-arm-port/2ship2harkinian) with [`libultraship`](https://github.com/jjjwelch/Majoras-X-AGSP/tree/agsp-arm-port/libultraship) under it, both shared with the Xbox version; what is the console's own there is under `LUS_ARM`. libultraship's drawing, windows, input and sound output are replaced by [`arm/src`](https://github.com/jjjwelch/Majoras-X-AGSP/tree/agsp-arm-port/arm/src):

* `gfx_arm.c` turns the game's display lists into one compact description of the picture; the N64's colour combiner is multiplied out into a few small shaders, and fog and light go into the vertices
* `gpu_draw_arm.c` draws it with OpenGL ES 2 on a thread of its own, with the shaders built at the start
* `mm_host.cpp` and `window_arm.cpp` stand in for the parts of libultraship that are not needed any more
* `AlsaAudioPlayer.cpp` puts the sound out; the N64's mixer in `2s2h/mixer.c` is NEON code
* `arm_*.c` is what the console ports share: pads, settings, logs and the way back to RetroArch

[`tools/arm/test`](https://github.com/jjjwelch/Majoras-X-AGSP/tree/agsp-arm-port/tools/arm/test) runs the game on a PC under qemu, with made-up pads and pictures saved to files.

## Building

```
MM_SDL=PATH python3 tools/arm/build_arm.py     # build-arm/mm.arm
```

The compiler is `pip install ziglang`; the static SDL2 all these ports use is built by [`build_sdl.sh`](https://github.com/jjjwelch/Diddy-Kong-Racing-X-AGSP/blob/agsp-arm-port/tools/arm/build_sdl.sh). The game's data, `mm.o2r`, comes from your ROM (the Game Tool makes it): it is git-ignored, and not to be shared. `tools/arm/audit_clean.py ROM` checks that nothing of it is in the repository.

## Where it comes from

[Majoras-X](https://github.com/Team-Resurgent/Majoras-X) by Team Resurgent, made from [2 Ship 2 Harkinian](https://github.com/HarbourMasters/2ship2harkinian) and [libultraship](https://github.com/Kenix3/libultraship).

The original README, about the Xbox version, is kept as [README.xbox.md](README.xbox.md).
