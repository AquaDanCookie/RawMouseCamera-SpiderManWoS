Raw Mouse Camera for Spider-Man: Web of Shadows (PC)
Version 1.1


What it does

The PC version turns mouse movement into a fake joystick. It divides by
frame time, boosts small movements, clamps to full stick, then runs the
camera's gamepad deadzone, response curve and turn speed. Fast mouse
movements hit the stick limit, so the camera turns less than you moved.
That is where the joystick feel comes from.

This patch sends the mouse straight to the camera:
  - each mouse count turns the camera by a fixed angle on the next frame
  - no turn-rate emulation, deadzones, response curve, speed cap,
    acceleration or smoothing
  - a fast flick and a slow drag over the same distance end at the same
    heading
  - the camera stays where you point it instead of swinging back behind
    Spider-Man
  - gamepad camera control works as before, and also stays where you
    leave it


Changes in 1.1

  - Up and down no longer glide. In 1.0 the game still eased the camera
    toward the new up/down angle through a spring, so vertical movement
    kept sliding for about 0.3 seconds after the mouse stopped. 1.1 makes
    that spring jump straight to the new angle whenever the mouse moves.
    Gamepad and the game's own camera moves still use the spring.
  - Upgrading: run the 1.1 patcher on an exe that has 1.0 installed and it
    upgrades it in place. The backup is still your original exe.


Requirements

Spider-Man: Web of Shadows for PC with game exe version 1.1.77076
(right-click the exe > Properties > Details > File version).

The patcher compares every byte it would change before writing. On a
different build it tells you so and leaves the exe alone.


Install on Windows

  1. Close the game.
  2. Copy RawMouseCameraPatcher.exe into the game folder, next to
     Spider-Man Web of Shadows.exe.
  3. Run RawMouseCameraPatcher.exe. It saves a copy of your exe as
     Spider-Man Web of Shadows.exe.rawmouse-backup, then patches.

You can also drag the game exe onto RawMouseCameraPatcher.exe.


Install on Linux, Steam Deck, Proton or Wine

Run RawMouseCameraPatcher.exe with Wine or Proton the same way, or use
the Python version:

    python3 raw_mouse_camera_patcher.py "/path/to/Spider-Man Web of Shadows.exe"


Uninstall

Run the patcher again on the patched exe and it puts the original bytes
back. To remove 1.0, use the 1.0 patcher, or upgrade to 1.1 first. Copying the .rawmouse-backup file over the exe also works.


Sensitivity

Set it with the game's mouse sensitivity option (MouseSens in
Config.xml). At the default of 100, one mouse count turns the camera
about 0.086 degrees. Invert X and invert Y still work.


Technical details

The patch changes 17 places in the exe:
  - mouse input conversion, from 0x9CB338
  - camera controller, at 0x9C5426 and 0x9C548F
  - the two camera recenter timers, at 0x913292 and 0x913369
  - the two pitch spring calls, at 0x906C48 and 0x91A7B6
  - 768 bytes of new code in the unused padding at the end of .text
    (0xB78A70), with .text marked writable for the accumulators

source/camera_patch.s is the injected code and
source/RawMouseCameraPatcher.c is the patcher. The download contains no
game files.
