# Ports

Where the game runs today. This covers the decompilation, which is what's playable. The
recreation builds and runs on its own but can't play the game yet. For how to *add* a platform,
see [porting.md](porting.md). For the presets and prerequisites, see [building.md](building.md).

## Netplay testers wanted

Netplay works but needs more play between real machines, on any platform. Both players need the
same version, and not a `vanilla` build, which leaves netplay out. Two machines on the same
platform and architecture are the most likely to stay in step
([why](building.md#architectures)). Start from MULTIPLAYER on the main menu.

Open an [issue](https://github.com/NearlyTRex/NocturneDecomp/issues) or a
[discussion](https://github.com/NearlyTRex/NocturneDecomp/discussions) with what you found: both
machines' OS and architecture, the version, how they were connected (one network or over the
internet), the mission and how long you played, and whether the game connected, stayed in step
and ended cleanly. If it went wrong, attach the `nocturne_*.log` files from both machines. A
report that it works is as useful as a bug report.

## Status

| Platform | Presets | Built in CI | Status |
|---|---|:---:|---|
| Linux x86_64 | `exe-linux-x86_64` (default), `exe-linux-asan-x86_64`, `exe-linux-gles-x86_64` | Yes | Playable; the main development platform |
| Windows x86_64 | `exe-windows-x86_64` (cross from Linux), `exe-windows-msys2`, `exe-windows-msvc` | Yes, tests under wine and on Windows | Playable |
| macOS Apple silicon | `exe-macos-arm64` | Yes, with the unit tests | Playable |
| macOS Intel | `exe-macos-x86_64` | Yes, with the unit tests under Rosetta 2 | Playable |
| Linux aarch64 | `exe-linux-aarch64` | Yes, with the unit tests | Playable |
| Consoles | none yet | No | Planned, built from the recreation |

Each platform also has a `vanilla` preset with no sanitizers, which is the one to play on.

## Linux x86_64

The platform the project is developed on. Software and hardware rendering, sound, music, FMV,
controllers and netplay all work. The OpenGL ES lane (`exe-linux-gles-x86_64`) builds the ES 3.0
path against desktop Mesa so it can be compared with the desktop renderer.

## Windows x86_64

Builds three ways: cross-compiled from Linux with clang and lld, natively under MSYS2, and with
clang-cl against the Microsoft runtime. The test suite runs under wine for the cross build and on
a Windows runner for MSVC.

## macOS

Apple silicon and Intel both build and pass the unit tests in CI, and macOS asks for a
forward-compatible OpenGL 3.3 context.

## Linux aarch64

Builds and passes the unit tests on GitHub's Arm runners. The GLES path may suit some boards
better.

## Consoles

*Placeholder.* Console ports (Xbox, Nintendo Switch, PlayStation) are planned, built from the
recreation once it is playable. The decompilation already has the pieces a console needs:
OpenGL ES, a fixed display, no quit, system keyboards, and a platform file for out-of-tree
SDKs. See "Consoles and packaged apps" in [porting.md](porting.md).

| Console | Status |
|---|---|
| Xbox (UWP) | Not started |
| Nintendo Switch | Not started |
| PlayStation | Not started |
