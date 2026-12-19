<p align="center">
  <img src="assets/raw-mouse-camera-256.png?v=1" width="112" alt="Raw Mouse Camera icon">
</p>

<h1 align="center">Raw Mouse Camera</h1>

<p align="center">
  A mouse camera patch for Spider-Man: Web of Shadows on PC. It replaces the
  game's joystick-style mouse handling with raw mouse input, so each mouse count
  turns the camera by a fixed angle with no turn-rate emulation, deadzones or
  smoothing.
</p>

<p align="center">
  <img alt="C" src="https://emblem.xdan.cc/badge.svg?label=c&amp;message=MinGW-w64&amp;look=connected&amp;labelColor=%233D3D3D&amp;color=%23B22113&amp;icon=c">
  <img alt="Python 3.6+" src="https://emblem.xdan.cc/badge.svg?label=python&amp;message=3.6%2B&amp;look=connected&amp;labelColor=%233D3D3D&amp;color=%23B22113&amp;icon=python">
  <img alt="Platform: Windows / Linux" src="https://emblem.xdan.cc/badge.svg?label=platform&amp;message=Windows%20%2F%20Linux&amp;look=connected&amp;labelColor=%233D3D3D&amp;color=%23B22113&amp;icon=material-symbols:desktop-windows">
  <img alt="License: all rights reserved" src="https://emblem.xdan.cc/badge.svg?label=license&amp;message=all%20rights%20reserved&amp;look=connected&amp;labelColor=%233D3D3D&amp;color=%23B22113&amp;icon=material-symbols:license">
</p>

<p align="center">
  <img src="images/1.jpg?v=1" alt="Spider-Man swinging down an avenue between lit skyscrapers">
</p>

---

## About this mod

Replaces the PC version's joystick-style mouse camera with raw mouse input. Every mouse movement turns the camera by a fixed angle on the next frame: no turn-rate emulation, deadzones, response curve, speed cap or smoothing. The camera also stays where you point it. Patcher for exe 1.1.77076, no game files included.

## Description

The PC port of Web of Shadows feeds the mouse through a fake joystick: mouse
movement is converted to a stick position, clamped, then passed through the
gamepad deadzone, response curve and turn speed. Quick mouse movements hit the
stick limit, so the camera feels like a thumbstick and turns less than you moved.

This mod sends the mouse straight to the camera:
- each mouse count turns the camera by a fixed angle, on the next frame
- no turn-rate emulation, deadzones, response curve, speed cap, acceleration or smoothing
- a fast flick and a slow drag of the same distance end at the same heading
- the camera stays where you point it instead of swinging back behind Spider-Man
- gamepad camera control is unchanged

Requirements: game exe version 1.1.77076 (exe Properties > Details > File version).
The patcher checks every byte before writing and changes nothing on a different build.

Install: close the game, put RawMouseCameraPatcher.exe in the game folder, run it.
A backup of the exe is made first. Run it again to uninstall.
Linux/Steam Deck: run the .exe through Wine/Proton, or use raw_mouse_camera_patcher.py.

Sensitivity: use the game's mouse sensitivity setting. Invert X/Y still work.

Source for the patcher and the injected code is included in the download.

## Download

This repository mirrors the
[Nexus Mods page](https://www.nexusmods.com/spidermanwebofshadows/mods/432)
and holds the source code and build steps for the release.

Download from [Nexus Mods](https://www.nexusmods.com/spidermanwebofshadows/mods/432?tab=files),
or get `RawMouseCamera-SpiderManWoS-1.1.zip` from the
[Releases page](../../releases/tag/v1.1) (the same file). Version 1.0 is still
on the [1.0 release](../../releases/tag/v1.0).

## Changes in 1.1

- Up and down no longer glide. In 1.0 the game still eased the camera toward
  the new up/down angle through a spring (stiffness 150, damping 10), so
  vertical movement kept sliding for about 0.3 seconds after the mouse stopped.
  1.1 makes that spring jump straight to the new angle on frames where the
  mouse moved up or down. Gamepad and the game's own camera moves still use
  the spring.
- The patcher upgrades an exe that has 1.0 installed. The backup is still the
  original exe.

## Screenshots

![Spider-Man on the street with the camera tilted up at the towers](images/2.jpg?v=1)
![Street level, looking down the avenue toward the skyline](images/3.jpg?v=1)

The Nexus Mods page banner is in [`images/header.jpg`](images/header.jpg).

## AI disclosure

Almost all of the mod was made with Claude. It reverse engineered the game's
mouse and camera code, wrote the patch (the assembly code and the patcher
programs), tested it in game, and wrote the README and this page's text. I found
the problem, decided how the camera should feel, playtested each version and
gave feedback until it felt right.

## Files

The repository has the same layout as the release zip, plus the check scripts,
the Nexus Mods page images and a CI workflow.
The compiled `RawMouseCameraPatcher.exe` is only in the release zip.

| File | What it is |
|---|---|
| `README.txt` | The readme included in the release zip |
| `raw_mouse_camera_patcher.py` | The patcher in Python, for Linux and macOS |
| `source/RawMouseCameraPatcher.c` | Source of `RawMouseCameraPatcher.exe`, including the patch table |
| `source/camera_patch.s` | Source of the 768 bytes of code the patch adds to the game exe |
| `tools/verify_build.py` | Compares your build with the released exe |
| `tools/check_patch.py` | Checks that the patch table matches `source/camera_patch.s` |
| `images/` | The screenshots and banner from the Nexus Mods page |
| `assets/` | The README icon, cropped from `images/1.jpg` |

## Building the patcher

Requirements: the 32-bit MinGW-w64 toolchain (GCC and binutils) and Python 3.
On Linux, install your distribution's `mingw-w64-gcc` package. On Windows, use
the MSYS2 MINGW32 shell with `mingw-w64-i686-gcc`, where the compiler is called
`gcc`.

```
i686-w64-mingw32-gcc -O2 -s -static -o RawMouseCameraPatcher.exe source/RawMouseCameraPatcher.c
```

The release was built with GCC 16.2.0, binutils 2.47 and mingw-w64-crt 14.0.0.

## Checking the release

Compare your build with the `RawMouseCameraPatcher.exe` from the release zip:

```
python3 tools/verify_build.py RawMouseCameraPatcher.exe path/to/released/RawMouseCameraPatcher.exe
```

With the same toolchain versions, every byte matches except the PE build
timestamp and the PE checksum, which the linker derives from the build time.
The released exe has SHA-256
`af784f64096be92e948435f2f2abf952f04fa9a9d76ac793d3f19b9679ea394a`.

Check that the patch bytes come from `source/camera_patch.s` (needs the same
MinGW binutils):

```
python3 tools/check_patch.py
```

It assembles `source/camera_patch.s` and confirms that the code cave in the
patch table is exactly that code plus its four float constants. It also confirms
that each call written or redirected in the game code lands on a label in
`camera_patch.s`, and that the Python and C patchers carry the same table.

The [CI workflow](.github/workflows/ci.yml) runs this check, compiles the
Python files and builds the patcher on every push. It uses Ubuntu's MinGW
packages, so its build will not match the released exe byte for byte.

## What the patch changes

All addresses are virtual addresses in the 1.1.77076 exe (image base 0x400000).

| Address | Change |
|---|---|
| 0x9CB340 to 0x9CB384 | Skip the minimum-movement boost on mouse X and Y |
| 0x9CB3D6, 0x9CB415, 0x9CB4B0, 0x9CB4F6 | Move the fake-stick clamp into the cave code |
| 0x9CB3E8, 0x9CB427, 0x9CB4C2, 0x9CB508 | Call `st_x2`, `st_y2`, `st_x3`, `st_y3`, which add the raw mouse counts times MouseSens times 0.3 into an angle accumulator |
| 0x9C5426 | Call `cam_active`: pending mouse movement counts as camera input |
| 0x9C548F | Call `cam_x`: rotate the camera by the accumulated angle with a time step of 1.0, then clear it, and flag a pitch snap if the mouse moved up or down |
| 0x906C48, 0x91A7B6 | Redirect the pitch spring step (0x7E9B80) to `snap_p`, which sets the spring's snap byte when flagged so it lands on the target that frame |
| 0x913292, 0x913369 | Stop the camera recenter countdowns |
| 0xB78A70 | New code from `source/camera_patch.s` in the zero padding at the end of `.text`, with constants at 0xB78F10 and runtime variables at 0xB78F00 to 0xB78F28 |
| PE header | `.text` virtual size grows to 0x778000 and the section becomes writable for the accumulators |

## License

All rights reserved. You may read and build the source and use the patcher on
your own copy of the game. Uploading the mod elsewhere, publishing modified
versions or reusing its code needs permission from the author. See
[`LICENSE`](LICENSE) for the full terms.
