# The save file container

A save is text, as `CGame::saveGame` writes it. The text is wrapped differently by different builds:

- **nocedit** writes the text as it is.
- **Retail Nocturne and the three Blair Witch builds** compress it behind a four-byte magic.

Every build's loader reads both forms.

## Writing

| Build | `saveGame` | Form | File |
|---|---|---|---|
| nocedit | `0x004e0cd0` | plain text | `save\<name>.noc`, written directly (`getFile("save", name, "wt")`) |
| retail | `0x004a3b90` | compressed | `save\$$SAVE$$.TMP`, then `save\<name>.noc` |
| bw1 | `0x004d6420` | compressed | as retail |
| blairwitch2 | `0x004bb9b0` | compressed | as retail |
| bw3 | `0x004bda10` | compressed | as retail, named `.sav` |

nocedit's compressor is linked but unreachable. Its save clears the compress flag
(`MOV [ESP+0x550],EBX` with `EBX = 0` at `0x004e0d9f`), so the branch that compresses is never
taken.

The compressing builds write in two passes:

1. The text goes to `save\$$SAVE$$.TMP`, opened `"wt"`. Each line therefore ends CR LF.
2. The temporary file is read back raw and compressed into `save\<name>`. The output is the
   magic `EFD\0` followed by the stream. The temporary file is then removed.

Retail streams with `ifstream`/`ofstream` and writes the magic with `ostream::write`
(`0x004a3ef3`). The BW builds use `CInStreamFile`/`COutStreamFile` and `COutStreamFile::write`:

| Build | `COutStreamFile::write` |
|---|---|
| bw1 | `0x004d675a` |
| bw2 | `0x004bbce8` |
| bw3 | `0x004bdd71` |

The bytes are `45 46 44 00` in all four binaries. Because the temporary file is written in text
mode, the compressed text carries the CR of every CR LF.

A failure to open either file shows "Warning!  Your game didn't save." Nothing is left behind
but the temporary file, which the next save or load removes.

## Property comments

Each actor property can be followed by a comment naming it (`    // location`). The global
`g_IncludeCommentsWhenWriting` (`archiveDescription`, nocedit `0x0040b290`) works the other way
round from its name: **1 leaves the comments out**.

| Build | Setting before the text is written | Result |
|---|---|---|
| retail, bw1, bw2, bw3 | sets the flag to 1 (retail `0x004a3c5d`) | no property comments; each property is a bare, tab-indented value |
| nocedit | never sets it | its plain-text saves carry the comments |
| the recreation | | no property comments, as retail |

The section comments (`// CEventList version` and the like) are written by `fprintf` directly
and appear in every build's saves. Actor references are written by `CDemonMission::saveActor`,
which ignores the flag; see [actors.md](actors.md).

## Reading

`CGame::loadGame`, in every build:

1. Removes `save\$$SAVE$$.TMP`.
2. Opens `save\<name>` with `getFile(…, "rt")`.
3. Reads four bytes, then seeks back to the start.
4. Compares the four bytes with `EFD\0`, and if that fails, the first three with `LZW`.

| Build | `EFD\0` compare | `LZW` compare |
|---|---|---|
| nocedit | `0x004e14c4` | `0x004e14e4` |
| retail | `0x004a439b` | `0x004a43bb` |
| bw1 | `0x004d6bb3` | `0x004d6bd3` |
| bw2 | `0x004bc198` | `0x004bc1b8` |
| bw3 | `0x004be1f9` | `0x004be219` |

**If either magic matches**, the stream starts after the fourth byte, whichever magic it was.
It is decompressed into `save\$$SAVE$$.TMP`, which is reopened `"rt"`.

- If the reopen fails, the game quits with "Can't reopen %s".
- nocedit and retail count the bytes still to decompress from the file's size less 4. When any
  remain, they show "Error writing temp file to load saved game."; the BW builds have no such
  check.
- Every build shows "Can't open saved game file." if the save won't open, and "Can't create
  temp file to load saved game file." if the temporary file can't be created.

**If neither magic matches**, the file is read as it is, as plain text.

Either way the text is read in text mode, so CR LF and LF both end a line.

No magic in any build marks the game or the version. The version is the second line of the
text ([sections.md](sections.md)).

## The compression

LZW over bytes, made by `CLZWCompress(0x8000, 8)` and read by `CLZWDecompress(0x8000, 8)`:

- **Dictionary:** 32768 entries, the first 256 the single byte values.
- **Code width:** the width of a code is the bit length of the highest code so far, 8 to start.
  The width grows by one when an entry is added at a power of two.
- **Bit order:** codes are written most significant bit first, a bit at a time. The bits are
  packed into bytes least significant bit first.
- **Short codes:** a code's leading bits are left out for as long as the highest code so far has
  them clear. So a code never takes more bits than that highest code needs, and fewer when it is
  smaller.
- **Delayed entry:** writing a code adds the entry *before* it, the previously written code
  extended by the first byte of this one. The decoder therefore always knows a code before it
  reads it, and there is no special case for a code that refers to itself.
- **Full dictionary:** when the dictionary is full it starts again at 256 entries, sending
  nothing. The first code after that adds no entry.
- **End of stream:** there is no clear code and no end code. The stream ends with the last
  partial byte, padded with zero bits. The decoder stops when a code runs past the data.

Functions:

| | nocedit | retail | bw1 | bw2 | bw3 |
|---|---|---|---|---|---|
| `CLZWCompress::ctor` | `0x0043f2d0` | `0x00439830` | `0x00443490` | `0x00434770` | `0x004410f0` |
| `CLZWCompress::process` | `0x0043f360` | `0x004398c0` | `0x00443530` | `0x00434810` | `0x00441190` |
| `CLZWCompress::finalize` | `0x0043f440` | `0x004399a0` | `0x00443630` | `0x00434910` | `0x00441290` |
| `CLZWDecompress::ctor` | `0x0043f490` | `0x004399f0` | `0x004436b0` | `0x00434990` | `0x00441310` |
| `CLZWDecompress::process` | `0x0043f510` | `0x00439a70` | `0x00443730` | `0x00434a10` | `0x00441390` |
| `CLZWDictionary::addNode` | `0x0043ef90` | `0x004394f0` | `0x00443110` | `0x004343f0` | `0x00440d70` |
| `CLZWDictionary::writeCodeBits` | `0x0043f170` | `0x004396d0` | `0x00443290` | `0x00434570` | `0x00440ef0` |

The codec is the same in all five builds. The recreation's `support/codec/` is a port of it
whose round trip is tested, and `scripts/Python/dump_save.py` decodes saves the same way.

## File names

| | nocedit, retail | bw1, bw2 | bw3 |
|---|---|---|---|
| Extension | `.noc` | `.noc` | `.sav` |
| Header line | `// .NOC file version` | `// .NOC file version` | `// .SAV file version` |
| Typed-name dialog | `%s.noc` | `%s.noc` | `%s.sav` |
| Load list | `save\*.noc` | `save\*.noc` | `save\*.sav` |
| Quick save (`processHotkeys`) | `quicksavedgame.noc` | `quicksavedgame.noc` | `quicksavedgame.sav` |

The typed name is split with `_splitpath`, so a path in it keeps only the last component.

The decompilation's save list and autosave (`SAVE_SLOTS`, `AUTOSAVE`) add these names:

- `SLOT01.NOC` to `SLOT99.NOC`, the lowest free number taken for a new save.
- `AUTO.NOC`, written when a cutscene ends, and when a mission is reached other than by
  loading. Never in a network game.

The recreation keeps both. In the recreation's format, which both write (the decompilation's
`SAVE_FORMAT`), each name ends `.NSAV` in place of `.NOC`, and the quick save is
`quicksavedgame.nsav`.
