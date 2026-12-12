# Checksums

The files this project was made from, and the other releases it knows, so you can check your copy
against them. None of them are in the repository.

- **Disc images** are named as the disc's title, region, languages when there is more than one,
  and disc number: `Nocturne (Europe) (En,Ja,Fr,De,Es,It) (Disc 1).iso`.
- **Executables and DLLs** are what the Ghidra project analyses. A copy that differs is a
  different build, and annotation addresses won't line up with it. The annotation tools find a
  binary by its MD5, recorded in `annotations/<program>/metadata`. The version is the FileVersion
  the executable gives itself, which `scripts/Python/extract_release.py --versions` reads straight
  off the discs.
- **PODs** are the game data. The XXH3-128 column is the hash the recreation recognises a release
  by (see [mod-support.md](mod-support.md)), and matches `recreation/data/releases/`.
  `scripts/Python/catalog_release.py` prints them for an install.

If yours differs, open an [issue](https://github.com/NearlyTRex/NocturneDecomp/issues) with your
list. It may be another release worth cataloguing.

| Page | What it covers |
|---|---|
| [Nocturne](checksums/nocturne.md) | The English retail release, v1.00.47 and v1.00.49 in six languages, the Polish release, and the patch |
| [Blair Witch Volume 1](checksums/blairwitch1.md) | Rustin Parr |
| [Blair Witch Volume 2](checksums/blairwitch2.md) | The Legend of Coffin Rock |
| [Blair Witch Volume 3](checksums/blairwitch3.md) | The Elly Kedward Tale |
| [Nocturne demos](checksums/demos.md) | The two pre-release and two final demos |
| [Nocturne extras](checksums/extras.md) | The Nocturne Editor and a desktop theme |
| [Nocturne mods](checksums/mods.md) | Fan missions: Alternate Ending, Motel 666, Unusual and the Act 5 Expansion |

## Ghidra programs

| Ghidra program | File |
|---|---|
| `nocedit.exe` | Nocturne `nocedit.exe` (1.00.50) |
| `nocturne.exe` | Nocturne `nocturne.exe` (1.00.52) |
| `tridx7.dll` | Nocturne `tridx7.dll` |
| `bw1.exe` | Blair Witch Volume 1 `nocturne.exe` (1.00.50) |
| `blairwitch2.exe` | Blair Witch Volume 2 `blairwitch2.exe` (0.95RC) |
| `bw3.exe` | Blair Witch Volume 3 `bw3.exe` (1.00.00) |

Nocturne's `tridx6.dll` and `tridx7.dll` are the same file. Each Blair Witch game ships its own
`tridx7.dll`: Volumes 1 and 2 share one, Volume 3 has another, and neither is Nocturne's.
