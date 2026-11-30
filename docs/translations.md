# Translations

A localised release of Nocturne translates through the `msglist.txt` in its language POD. That
file only knows the 1999 game's own strings. Everything this project added (new options,
cheats, warps, the automap legend, controller names) would stay English on it. The files in
`translations/` fill that gap, and both the decomp and the recreation read them.

> **The translations here are initial guesses.** They were written for this project, not by
> native speakers, and haven't been checked in game. Corrections and better wording are always
> welcome. Open a pull request or an [issue](https://github.com/NearlyTRex/NocturneDecomp/issues),
> see [CONTRIBUTING.md](../CONTRIBUTING.md).

## Layout

```
translations/
  <game>/            a data/games/ id: nocturne, blairwitch1, ...
    <region>/        de, es, fr, it, ja, pl
      msglist.txt    the text
      shipped.txt    the releases it is for
```

Each game's lists are its own. Nocturne has lists for the six languages its releases shipped
in: German, French, Italian, Spanish and Japanese (v1.00.47), and Polish (2001).

### msglist.txt

The same format as the game's own file: a six-line header, then one `"key","text"` pair a line.

```
Version
0
Double byte support
0
Double byte font
"Arial"
"Upscaler : ","Hochskalierung : "
```

- **Keys** are the English text exactly as the code asks for it, trailing spaces included. A
  trailing space is part of a label a value follows.
- **Text** can't hold a `"`. An empty font name (`""`) can't be read either.
- **Encoding** is the release's own codepage, not UTF-8: Windows-1252 for the western
  languages, Windows-1250 for Polish, and Shift-JIS (cp932) for Japanese. Japanese turns on
  double-byte text in its header, as its shipped file does.
- **Retail text** doesn't belong here. A key the shipped file already has is skipped, so the
  release's own translation always wins.

### shipped.txt

The release's own `msglist.txt` that a list is for, by XXH3-128 in canonical hex, one a line. A
line starting `#` is a comment saying which release it is:

```
# Nocturne (1999, German, v1.00.47), in its GERMAN.POD
331f9285ba0e35131a8c143361aa30d6
```

A list merges only into a release whose message file has one of these hashes. That's how a list
finds its language without copying any of the shipped text into this repository. English
releases ship no `msglist.txt`, so nothing merges and the text stays English.

## How the decomp reads them

- **Compiled in.** `cmake/message_lists.cmake` embeds every `translations/nocturne/*/` list
  into the shims as bytes at configure time. It's Nocturne's decomp, so the other games'
  folders are left out.
- **Merged after the shipped file.** The `readMessageFile` keep
  (`src/support/newmsg.cpp/readMessageFile_FUN_00543e40.keep.cpp`) calls
  `nocturne_merge_message_lists` in `shims/core/message_lists.cpp` once it has read the
  release's file. The shim hashes that file, finds the list whose `shipped.txt` names it, and
  appends each key the table lacks. The game's own sort runs after, so lookups find them.
- **Sizes.** A key holds 127 bytes and a text 255, as in the original; a longer entry is
  skipped. The table holds 1024 messages, widened from the original's 500 by the exporter's
  `GLOBAL_TYPE_OVERRIDES` (`scripts/Python/ghidra_annotations/annotations/pseudocode/globals.py`).
  A shipped file over 500 is still refused, as the original refused it.
- **Switching it off.** `NOCTURNE_AUTHENTIC_MESSAGE_LISTS=1` turns the merge off (see
  [authenticity-flags.md](authenticity-flags.md)).

## How the recreation reads them

- **Compiled in.** `recreation/CMakeLists.txt` embeds every `translations/<game>/<region>/`
  list. The build fails on a folder that isn't a game in `recreation/data/games/`, or a list
  without its `shipped.txt`.
- **Merged at startup.** `initializeGameSystems` reads the release's `msglist.txt`, then calls
  `CNewMsg::mergeMessageLists`, which picks the list by hash and fills the gaps as the decomp
  does. There is no 500-message cap.
- **Then the packages.** A package's `[text.translation.<lang>]` goes over both. The menus' text
  starts as `[text.labels]` in each game's manifest, by label id, and is then looked up like any
  other key (see [mod-support.md](mod-support.md)).

## Adding a language or a release

1. **Find the shipped message file.** Extract the release (see
   [extracting-game-files.md](extracting-game-files.md)) and pull `msglist.txt` out of its
   language POD with `scripts/Python/extract_pod.py`.
2. **Hash it.** Use XXH3-128 (`python3 -c "import xxhash,sys; print(xxhash.xxh3_128(open(sys.argv[1],'rb').read()).hexdigest())" msglist.txt`).
3. **Write the folder.** Create `translations/<game>/<region>/` with `shipped.txt` naming that
   hash. Start `msglist.txt` from another region's, keeping its keys and translating the text.
4. **Save it in the release's codepage.** A list for another release of the same language
   needs only that release's hash added to the existing `shipped.txt`.

The next configure picks up a new folder. The recreation's
`tests/support/newmsg/newmsg_functions_test.cpp` checks that every list parses and names a
release.
