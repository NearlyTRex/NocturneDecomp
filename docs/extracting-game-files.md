# Extracting the game files

The decomp and the recreation run on your own copy of the game, which this repository doesn't
include. `scripts/Python/extract_release.py` gets a release's game files out of its
installer without running it, so no Windows or Wine is needed. It reads the retail discs of
Nocturne and Blair Witch Volumes 1–3, as images or as folders. What it writes is laid out as a
fresh install would be.

It needs only Python 3. `catalog_release.py`, further down, also needs the `xxhash` module.

## Running it

Name every disc of the set, in any order, and an output folder:

```sh
python3 scripts/Python/extract_release.py "Nocturne cd1.iso" "Nocturne cd2.iso" -o ~/Games/Nocturne
```

A disc can be any of these:

- **An ISO**: a `.iso`, with or without Joliet names.
- **A raw rip**: a `.bin` from a `.bin`/`.cue` pair, in 2352-byte sectors, in Mode 1 or Mode 2.
- **A folder**: a mounted or copied disc, or an unpacked download. A `.zip` isn't read; unzip
  it first and name the folder it made.

It reads InstallShield 5 and 6 cabinets (`data1.hdr` and `data1.cab` on, spanning discs) and
Windows Installer packages (an `.msi` and its cabinet, beside it or inside it). It checks
each InstallShield file against the MD5 its cabinet records; the first InstallShield 5 releases,
which made the first Nocturne demo's cabinet, record none. A file that fails, or a run that
stops, leaves nothing half-written: each file is written under a temporary name and renamed
when it is whole.

| Option | What it does |
|---|---|
| `-o PATH` | The folder to write the install into |
| `--list` | Prints what would be written, and writes nothing |
| `--versions` | Prints the version each executable and DLL gives itself, and writes nothing |
| `--language NAME` | On a disc whose setup offers more than one language, picks one, such as `German`. English when not given |
| `--installer PATH` | On a disc with more than one installer, picks one by its path on the disc. The one nearest the top is read otherwise |
| `--force` | Writes over files already in the output folder. Without it, a run that would do so is refused |

### Multi-language discs

Nocturne v1.00.47 has six languages on one disc set: English, German, French, Italian, Spanish
and Japanese. Setup copies the chosen language's POD and readme from its own support cabinet
(`_user1.cab`), and so does the script:

```sh
python3 scripts/Python/extract_release.py NOCTURNE_1.bin NOCTURNE_2.bin --language Japanese -o ~/Games/Nocturne-ja
```

The European and Korean releases are this disc set too, at v1.00.47 and v1.00.49.

That release's installer never writes a `nocturne.ini`; setup's script copies one in. The
script copies the same one, so the game starts with the settings the installer would have
given it.

### Attract movies

Nocturne plays some movies straight from the disc. The script copies the disc's `AVI` folder
into `video/`, beside the opening movie the installer puts there. It does so only for an
installer at the top of the disc, not for the extras in folders of their own.

### Versions

`--versions` reads each executable's version resource straight out of the installer, without
writing the rest. A release's id in `recreation/data/releases/` ends in the game executable's
version:

```sh
$ python3 scripts/Python/extract_release.py "Nocturne (Korea) (En,Ja,Fr,De,Es,It) (Disc 1).iso" \
    "Nocturne (Korea) (En,Ja,Fr,De,Es,It) (Disc 2).iso" --versions
1.00.49       nocturne.exe
-             tri3dfx.dll
...
```

A `-` is a file without a version resource.

### Extras

The Polish release carries fan missions, the editor and a desktop theme, each in its own folder
with its own installer. Name one with `--installer`, as `--installer misje/data1.hdr`. See
[checksums/extras.md](checksums/extras.md) and [checksums/mods.md](checksums/mods.md).

## Using the files

- **The decomp** runs from the folder: `./run.sh --data-dir ~/Games/Nocturne`, or start it
  from inside the folder. See [building.md](building.md) and [porting.md](porting.md) for
  where else it looks.
- **The recreation** finds a game by its PODs. Put each game in a folder of its own under
  `games/`, such as `games/nocturne/` and `games/blairwitch1/`. See
  [mod-support.md](mod-support.md).

## Cataloguing a new release

The recreation recognises a release by its PODs, against the files `recreation/data/releases.toml`
includes. To add a release it doesn't know, print its entry from the extracted folder:

```sh
python3 scripts/Python/catalog_release.py --id 1999-de-nocturne-1.00.47 --name "Nocturne (1999, German, v1.00.47)" \
    --game nocturne ~/Games/Nocturne-de > recreation/data/releases/1999-de-nocturne-1.00.47.toml
```

Then add the file to `include` in `recreation/data/releases.toml`. The entry lists each POD by
name, size and XXH3-128. It also lists the executables, the DLLs, and the loose data in
`video/` and `WORLD/`. See [checksums.md](checksums.md) for the hashes of the releases this
project was made from.
