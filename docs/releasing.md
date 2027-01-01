# Releasing

## Where the version lives

`CMakeLists.txt`'s `project(NocturneDecomp VERSION x.y.z ...)` is the only place the number is
written. Everything else derives from it:

| Thing | Where it comes from |
|---|---|
| `NOCTURNE_VERSION` | the `project()` line |
| `NOCTURNE_VERSION_GIT` | `git describe` at build time, from the last `v*` tag |
| `NOCTURNE_VERSION_BUILD` | `NOCTURNE_BUILD_TAG`, set per preset in `CMakePresets.json` |

`cmake/write_version.cmake` writes `build/<preset>/generated/nocturne_version.h` from
`cmake/nocturne_version.h.in`. It runs on **every build**, not only on reconfigure — `git
describe` answers differently after every commit, and a version that refreshes only when cmake
happens to re-run names a commit that is not the one in the binary. The write goes through
`copy_if_different`, so an unchanged answer rebuilds nothing.

Only `shims/core/version.cpp` includes the generated header. Everything else asks through
`shims/core/version.h`, which is reached from `nocturne.h` like any other shim. That split is
what keeps a new commit from rebuilding the whole tree.

## Where it shows

```sh
./build/exe-linux-x86_64/nocturne --version
NocturneDecomp 0.1.0 (v0.1.0-12-gae024d0-dirty), exe-linux-x86_64
```

A release build names its release exactly:

```sh
./nocturne --version
NocturneDecomp 0.1.0 (v0.1.0), exe-linux-x86_64
```

The `Release` workflow only creates the tag after the archives are built, so each build tags its
own checkout first, locally and never pushed, with the same tag on the same commit. Without that,
`git describe` would find no tag and stamp a bare commit hash, which is what v0.1.0 shipped with.

`--version` answers before any initialisation, so it works on a binary that cannot open a
window or find the game data. The same line goes to the console at session start, next to the
shipped `game.cpp built on` banner, so it is in every `nocturne_debug.log` anyone sends.

The menu corner carries `git describe`, right-aligned under the copyright line, behind
`NOCTURNE_AUTHENTIC_MENU` — see [authenticity-flags.md](authenticity-flags.md).

## The vanilla lane

A release ships in two flavours. The default lane is the enhanced build — the automap, the save
slots, the gamepad layer, the fixes to the original's defects. The **vanilla** lane answers every
authenticity toggle the way the shipped game did, so it plays as the retail game played, bugs
included.

```sh
cmake --preset exe-linux-vanilla-x86_64
-- vanilla: 90 toggles set to the shipped behaviour
-- vanilla: 7 left at their defaults (host): FORMAT_STRINGS, WINDOWS,
   UI_CURSOR_WARP, SOUND_DEVICE, RENDERER_DLL, HEAP_REPORT, SOUND_ERROR_LOG
```

`NOCTURNE_VANILLA=ON` includes `cmake/vanilla.cmake`, which reads the toggles out of
`shim_config_authentic.h`'s own index table and sets them by **kind** rather than by name:

| Kind | Vanilla | Why |
|---|---|---|
| `defect` | 1 | the shipped bug, restored |
| `choice` | 1 | the shipped answer rather than the one we prefer |
| `addition` | 1 | the feature absent, since the shipped game had none of it |
| `host` | default | at 1 these ask for a Windows that is not there |
| `binary` | 0 | these pick *which* binary; vanilla is retail nocturne.exe, acceleration included |

Reading the kinds instead of listing names means a toggle added later is authentic in vanilla the
moment it exists, with nobody having to remember this file. The `host` exceptions are not a
matter of taste: `RENDERER_DLL` at 1 wants the renderer as a file on disk when it is compiled
in, and `UI_CURSOR_WARP` at 1 turns `SetCursorPos` into an SDL warp that drags the pointer away
every frame. A vanilla build nobody can run would not be a faithful one.

An explicit `-D` still wins, so `-DNOCTURNE_VANILLA=ON -DNOCTURNE_AUTHENTIC_AUTOMAP=0` is a
vanilla build that still has the automap.

Both lanes play the opening movie when `video/opening.avi` is present, as retail did; the
renderer starts on a built-in one (trigl) rather than the shipped default `trid3d.dll`.

**Two binaries, not one switch.** The toggles are compile-time and `shim_config.h` reaches every
translation unit, so a single binary cannot carry both sets.

**Most of the game compiles once.** Only a few hundred of its ~6,500 sources read a toggle, so
`package_release.sh` given a lane and then its vanilla twin links the rest from the first build into
the second:

```sh
./scripts/Bash/package_release.sh exe-linux-x86_64 exe-linux-vanilla-x86_64
```

`cmake/shared_objects.py` shares an object only when its source names no toggle and includes only
`nocturne.h`, and only while that header reads the same under both sets of toggles. So a shim header
that `nocturne.h` reaches must not put a declaration behind `#if NOCTURNE_AUTHENTIC_*`: the configure
then warns, and the vanilla build compiles everything itself.

## Cutting a release

1. **Actions → Prepare Release → Run workflow**, with `patch`, `minor`, `major` or an exact
   `x.y.z`. It bumps `project(NocturneDecomp VERSION ...)` on a `release/vX.Y.Z` branch and opens
   a pull request.
2. **Merge it.** The `Release` workflow sees a version with no tag yet, builds ten lanes —
   `exe-linux-x86_64`, `exe-linux-aarch64`, `exe-windows-x86_64`, `exe-macos-x86_64`,
   `exe-macos-arm64` and their vanilla twins, each pair in one job — tags the merge commit, and
   attaches the archives and a `SHA256SUMS.txt` to a **draft** release. Don't tag it yourself:
   a tag that already exists tells the workflow the version is released, and it builds nothing.
   `exe-windows-msvc` is built by CI but not released: one Windows archive per flavour is
   enough, and the mingw one is what players have been running.
3. **Check the draft, then publish it by hand.** It becomes the *Latest* release on publishing.

The notes open with [`.github/release-notes.md`](../.github/release-notes.md), which says what
each archive is and that no game data is included, followed by GitHub's generated notes. Edit
the draft to add anything specific to the release.

A push that doesn't change the version finds its tag already there and builds nothing, so the
version in `CMakeLists.txt` and the tag cannot drift apart.

## What is built when

| When | What |
|---|---|
| Pull request | Linux x86_64 and both Windows builds with their tests, the recreation, Python and lint |
| Merge to `main` | The same, with Linux Arm and the Ubuntu 22.04 archive |
| Every night, if `main` changed | Every archive, and the macOS tests |
| Version bump merged | Every archive, as a draft release |

The recreation's build and tidy are skipped when nothing they read has changed (`recreation-changes`
in `ci.yml` lists it); its itinerary check always runs.

For a change that could break a lane its pull request leaves out, run **Actions → CI → Run workflow**
on the branch: that builds everything, macOS included.

### Nightlies

The `Release` workflow's nightly run replaces the [`nightly`](https://github.com/NearlyTRex/NocturneDecomp/releases/tag/nightly)
prerelease with archives named `nocturne-nightly-<preset>`. If a lane fails, the last nightly stays
up. If GitHub has no macOS runner, it goes out without the macOS archives: run **Release** by hand
with **force** to try again. Its notes are [`.github/nightly-notes.md`](../.github/nightly-notes.md),
which lists the archives too, so a new lane goes in both files.

The `nightly` tag moves with it, so `git describe` counts only `v*` tags.

### The dependency package

SDL, FFmpeg and the other libraries are built once per lane and kept in the `nocturne-dependencies`
package on GitHub, which `main`'s builds fill whenever their versions change. The package has to be
public for the builds to read it; GitHub makes it private when it first appears.

### When GitHub has no macOS runner

GitHub gives up on a macOS job after about 15 minutes without a runner. CI passes with a warning
then, and the release is drafted without that lane's archives; a macOS build that ran and failed
still fails CI. The release's macOS lanes share one result, so when an archive is missing, check
that none of them failed.

To add the missing archives, use **Re-run failed jobs** on the Release run until they build. The
re-run leaves the existing release alone, so attach them by hand:

```sh
gh run download <run id> --pattern 'nocturne-exe-macos-*' --dir macos
gh release download v<version> --pattern SHA256SUMS.txt
for f in macos/*/*.tar.gz; do
    grep -qF "$(basename "$f")" SHA256SUMS.txt ||
        (cd "$(dirname "$f")" && sha256sum "$(basename "$f")") >> SHA256SUMS.txt
done
gh release upload v<version> macos/*/*.tar.gz SHA256SUMS.txt --clobber
```

If you publish before then, say in the notes that the macOS archives are still to come.

The workflows come from the shared
[NearlyTRex/Workflows](https://github.com/NearlyTRex/Workflows) library; see its README for how
`release-check`, `cpp-build` and `release` fit together.

## The oldest system each archive runs on

| Platform | Floor | Held by |
|---|---|---|
| Linux | glibc 2.35 and GCC 12's libstdc++ (Ubuntu 22.04, Debian 12, Mint 21) | `cpp-build`'s `linux-image: ubuntu-22.04` |
| macOS | 11.0 Big Sur | `CMAKE_OSX_DEPLOYMENT_TARGET` in `cmake/toolchains/macos.cmake` |
| Windows | 10 | mingw-w64's defaults |

A binary asks for the system it was built on unless told otherwise, so a runner image moving on
would move every archive's floor with it. Each release lane names its floors in `release.yml`'s
`floors`, and `cpp-build`'s `os-floors` fails the lane if any binary in the archive needs more.
CI does the same for the Linux 22.04 build on every merge, and the nightly for every lane, so a
change that raises a floor fails there instead of at release. Every runner names
its image, and lint's `pinned-runners` fails on a `-latest` label.

To raise a floor, change the image or deployment target, the `floors` and `os-floors` in both
workflows, and the table here and in `.github/release-notes.md`.

## Building an archive locally

```sh
./scripts/Bash/package_release.sh                              # exe-linux-x86_64
./scripts/Bash/package_release.sh exe-windows-x86_64
./scripts/Bash/package_release.sh exe-linux-vanilla-x86_64
./scripts/Bash/package_release.sh --no-build exe-linux-x86_64
```

Archives land in `dist/`, named `nocturne-<version>-<preset>.tar.gz` (or `.zip` for Windows).
The script knows nothing about platforms: every executable build writes `build/<preset>/package.txt`
naming the binary, the archive format and the runtime libraries its platform file ships beside
it (`cmake/platforms/README.md`), and the script copies what that lists.

An archive built locally asks for the glibc of the machine that built it, so it runs there and
on newer systems; only the release lanes are held to the floors above.

The default is **not** the ASan preset that everything else in the repository defaults to. A
release must not carry sanitizer instrumentation: it is far slower, and UBSan aborts the process
on the first finding, which for a player is a crash.

## What an archive holds

The executable, the shared libraries it needs, `LICENSE`, `THIRD_PARTY_NOTICES.txt` (the
licences of the upscaling shaders compiled in), `gamecontrollerdb.txt` and its licence,
`README.md`, and a `VERSION.txt` that is the binary's own `--version` output — so an
unpacked directory can still say what it is.

**No game data.** The PODs and the original executables are not in the repository and are not
redistributable. An archive holds the engine; whoever runs it supplies their own copy of the
game, which is the arrangement the build has always had.

## The runpath, and why it is `$ORIGIN`

SDL2 and SDL2_ttf are built from source as shared objects under `build/<preset>/_deps/`, and the
link records their absolute paths. That is right for running out of the build tree and useless
anywhere else — an archive would carry a runpath naming a directory on the machine that built
it. The Linux platform file therefore appends `$ORIGIN` to the `nocturne` target's runpath
(macOS's appends `@executable_path/../Frameworks` and stages the dylibs into the app bundle,
which the manifest names as `bundle=` and the archive ships whole), and lists those libraries in the manifest under the SONAME
the loader asks for, so `package_release.sh` copies them in beside the binary. Both keep working: the build tree resolves through the absolute entries, the archive
through `$ORIGIN`.

Check an archive is self-contained by unpacking it somewhere else and running `ldd ./nocturne` —
nothing should say *not found*, and the SDL lines should point inside the unpacked directory.
