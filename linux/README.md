# WarioWare: Twisted! — native Linux x86_64

This experimental package runs natively, without Proton.

Extract the archive into a writable folder and run `./run.sh`. Keep the binary,
`assets`, `lib`, and `variants` together. Supply your own WarioWare: Twisted! USA
ROM and retail GBA BIOS in the launcher. Neither input is included.

The launcher stores its settings beside the executable and the game uses the
`saves` folder. When updating, preserve those files. The archive never includes
player settings, imported inputs or saves.

Gameplay Diagnostics > Record Gameplay is visible in Mods and defaults On.
Its saved On/Off choice is independent of display settings; existing legacy
recording choices are preserved. Local recordings use bounded rolling storage
under `diagnostics/replays`.

The standalone package includes SDL2-compat and its SDL3 backend, and needs
glibc 2.31 or newer, a compatible
C++ runtime, OpenGL, FreeType, HarfBuzz and an X11 or Wayland desktop. A Steam
runtime's existing library selection takes precedence over the bundled libraries.
The build targets Valve's Steam Linux Runtime 3 SDK.

## Controls and motion

Keyboard: arrows, X/Z for A/B, Enter for Start, Right Shift for Select, C/V for
L/R. Compatible SDL controllers supply buttons and gyro. Twist around the
controller's face normal. Holding the left mouse button and dragging
horizontally remains a motion fallback. Sensitivity is configurable in the
launcher.

For direct Deck motion, SDL must see the native sensor-capable controller.
If Steam Input exposes only a virtual controller without gyro, use the
per-game Steam Input setting to allow direct controller access, then restart
the game. Do not change system controller permissions or install a motion
server merely to run this package.

The startup log reports the selected controller and whether its gyro enabled.
For a useful diagnostic log, run `./run.sh 2>controller.log`. Check actual game
response in both twist directions; a controller name alone does not establish
motion support. No controller is required for the mouse fallback.

SDL selects the desktop video driver normally. To select a backend explicitly,
use `SDL_VIDEODRIVER=wayland ./run.sh` or `SDL_VIDEODRIVER=x11 ./run.sh`.
Fullscreen and windowed modes are available in the display settings.

## Building and packaging

Use the engine's shared Linux build and packager from the source checkout, as
described in the main README. It generates game and BIOS code inside the build
tree and stages runtime libraries and their notices. Do not commit generated
code, original images, test snapshots or imported user data.
