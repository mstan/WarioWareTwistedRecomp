# WarioWare: Twisted! Recomp

> **Experimental preview.** This recompilation is a byproduct of developing
> [gbarecomp](https://github.com/mstan/gbarecomp): the games are the proving
> ground, while the reusable framework is the larger goal. This is not a
> finished commercial port, so expect rough edges and please report problems.
> For more context, read
> [Recomp + AI: 5 Months Later »](https://1379.tech/recomp-ai-5-months-later/).

Static recompilation of **WarioWare: Twisted!** for Windows and Android, with
native motion controls for the cartridge's built-in gyroscope.

The game ROM and Nintendo GBA BIOS are **not included**. You must provide your
own legally obtained dumps.

## Status

The game boots and runs on Windows and Android, including its menus,
microgames, cartridge saves, and gyro-controlled stages. Android has been
tested on a Galaxy S22 Ultra. These builds are experimental, so
back up important saves and report repeatable crashes or motion-control
problems.

## Quick start

### Android

1. Download the experimental APK from
   [Android Releases](../../releases/tag/android-v0.0.5) and install it.
2. Open the app and select your **WarioWare: Twisted! (USA)** ROM and retail
   GBA BIOS.
3. Hold the phone in landscape, configure the launcher if desired, and select
   **Play**.
4. Twist the phone like the original cartridge to control gyro microgames.

The display stays fixed in landscape when you turn the phone upside down,
including with Android auto-rotate enabled. Phone rotation still controls the
game's gyroscope.

Android gameplay fits the available display while preserving the game's aspect
ratio. Touch controls overlay that image and remain available alongside a
connected gamepad.

Version 0.0.4 uses the expanded native CPU corpus on Android by default.

The Android launcher uses the system file picker and remembers valid files.
Enable **Skip launcher on boot** to start the game directly on later launches.

### Windows

1. Download the Windows zip from
   [Windows Releases](../../releases/tag/v0.0.1) and extract it.
2. Run `WarioWareTwistedRecomp.exe`.
3. Select your matching ROM and retail GBA BIOS, configure controls, and
   select **Play**.

On Windows, a compatible controller's motion sensor provides gyro input.
Holding the left mouse button and dragging horizontally is the fallback.

### Linux and Steam Deck

An experimental native Linux x86_64 build and sanitized package recipe are
documented in [the Linux guide](linux/README.md). It uses SDL controller motion
and supports X11 and Wayland. Physical Steam Deck qualification is pending;
the existing Windows and Android downloads are separate packages.

## Features

- Native Windows x64 and Android arm64 builds
- Phone gyro and supported controller-motion input
- Mouse-drag gyro fallback on Windows
- Touch-friendly Android launcher and in-game menu
- ROM and BIOS setup through the shared
  [recomp-ui](https://github.com/mstan/recomp-ui) launcher
- Keyboard, controller, and touchscreen controls
- Windowed and fullscreen desktop play
- Cartridge saves and save states

## Controls

| GBA control | Keyboard |
|---|---|
| D-Pad | Arrow keys |
| A / B | X / Z |
| Start | Enter |
| Select | Right Shift |
| L / R | C / V |

Controllers are detected automatically. Gyro sensitivity and button mappings
can be changed from the launcher. On Android, use the on-screen controls and
the phone's motion sensor.

Current source builds include **Input ? Touchscreen controls** in the in-game
Settings menu. Turn it off to hide the game buttons; your choice is remembered.
The **Menu** button remains visible when the game buttons are hidden. Tap it
to reopen Settings; controller shortcuts and a long press on unused screen
space also keep working. Physical controller input remains available.

## Building from source

Initialize the pinned engine, front end and their nested dependencies:

```sh
git clone --recurse-submodules https://github.com/mstan/WarioWareTwistedRecomp.git
cd WarioWareTwistedRecomp
```

Use Python 3.11+, CMake, Ninja, a C++20 compiler and SDL2/OpenGL development
libraries. Windows builds use the MSYS2 MinGW64 toolchain. The engine's shared
entry point validates the original inputs and pins, then generates guest code
inside the build tree and builds the title:

```sh
python gbarecomp/tools/consumer_build.py --project-root . --rom <original.gba> --bios <gba_bios.bin> --build-dir build --profile quick --jobs 2
```

Supply the supported original ROM listed in `baserom.md` or the title config.
The original file remains unchanged. The engine selects its native execution
and rendering paths by default; LLE is a separate named engine build.

To create a distributable from the default branch, use the shared release
build and packager:

```sh
python gbarecomp/tools/consumer_build.py --project-root . --rom <original.gba> --bios <gba_bios.bin> --build-dir build-release --profile release --package --jobs 2 --version <version>
```

Packaging checks the release profile and stages the shared runtime, front end,
licenses and title-owned data described by `release.json`. Original inputs,
ROM-derived source, saves, caches and local paths stay out of the package.

Android instructions are in [android/README.md](android/README.md). The game
retains its original gameplay aspect and its touch and motion controls.

## License

For this project's code covered by the [PolyForm Noncommercial License](LICENSE),
[PERMISSIONS.md](PERMISSIONS.md) grants standing permission for voluntary
donations, sponsorships, and advertising revenue, including support for broader
development initiatives. Payment must not buy access to the software, games
built with it, or their updates, features, or game content, including early access.

Matthew Stanley has authority from the relevant copyright holders to grant
these permissions for the project's PolyForm-covered code. Third-party
components and code explicitly licensed under other terms retain those terms.

PolyForm Noncommercial 1.0.0 — see [`LICENSE`](LICENSE). Third-party
components retain their own licenses.

## Legal

This is an unofficial, non-commercial preservation and research project. It
is not affiliated with or endorsed by Nintendo. WarioWare and related names,
characters, artwork, and game data are trademarks or copyrights of their
respective owners.

No copyrighted game ROM or Nintendo BIOS data is distributed by this project.

---

Part of the **R.A.I.D. — Retro AI Development** static-recompilation
community.

## Gameplay diagnostics

In the launcher's or in-game menu's Mods page, **Gameplay Diagnostics > Record
Gameplay** controls the existing local input/state recorder. It is on for a
fresh installation and remembers your saved On or Off choice independently of
display settings. Existing legacy recording choices are preserved when first
opening this control. Recordings use bounded rolling storage under
`diagnostics/replays` beside the player settings.
