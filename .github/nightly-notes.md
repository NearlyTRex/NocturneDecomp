<!-- GitHub shows the release title above these notes, so they start at level 2. -->
<!-- A release page breaks the line at every newline, so each paragraph is one line. -->
<!-- markdownlint-disable-file MD013 MD041 -->
## An automatic build, not a release

This holds the newest changes, and nobody may have played it yet. Expect rough edges, and back up your saves first. Otherwise, get the [latest release](https://github.com/{repository}/releases/latest).

The next nightly replaces this one, so when you report a bug, include the archive's `VERSION.txt`, which names the exact build.

## No game data is included

These archives hold the engine only, so you need your own copy of **Nocturne** (1999) to play.

## Which file?

| System | Enhanced | Vanilla |
|---|---|---|
| Windows, 64-bit | `nocturne-{version}-exe-windows-x86_64.zip` | `nocturne-{version}-exe-windows-vanilla-x86_64.zip` |
| Linux, x86-64 | `nocturne-{version}-exe-linux-x86_64.tar.gz` | `nocturne-{version}-exe-linux-vanilla-x86_64.tar.gz` |
| Linux, 64-bit Arm | `nocturne-{version}-exe-linux-aarch64.tar.gz` | `nocturne-{version}-exe-linux-vanilla-aarch64.tar.gz` |
| macOS, Apple silicon | `nocturne-{version}-exe-macos-arm64.tar.gz` | `nocturne-{version}-exe-macos-vanilla-arm64.tar.gz` |
| macOS, Intel | `nocturne-{version}-exe-macos-x86_64.tar.gz` | `nocturne-{version}-exe-macos-vanilla-x86_64.tar.gz` |

**Enhanced** has the project's additions and fixes; **Vanilla** plays as the retail game did, bugs included. If the macOS files are missing, GitHub had no Mac to build them on that night.

Setup is the same as for a release: follow the steps in the [latest release's notes](https://github.com/{repository}/releases/latest).
