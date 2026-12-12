# Nocturne extras

The Nocturne Editor and a desktop theme, both of which the Polish release later carried on its
first disc. See [checksums.md](../checksums.md) for what the columns mean, and
[mods.md](mods.md) for the fan missions.

## Nocturne Editor

Terminal Reality's own level editor, `nocedit.exe` 1.00.50, released as a free, unsupported
download after the game shipped. Its manual sends users to the fan site Spookhouse for help.
It builds and edits sets and missions, writes their scripts and packs them into PODs. It is the
same `nocedit.exe` this decomp is built from.

It came with:

- **Manuals**, as Word documents and PDFs: the editor (`Editor`), the mission script language
  (`Script`) and the file formats (`filefmts`), the last written so anyone could build an exporter.
- **POD tools**: `mount.exe` and `dismount.exe` add a POD to `pod.ini` or take it out again,
  `podview.exe` browses a POD, and `lwlcmport.exe` takes cameras from a `.lc` file into LightWave.
- **Plugins**: importers and exporters for 3ds Max 2 and 3, a LightWave plugin, and a Photoshop
  plugin for the game's `.raw` images and `.act` palettes.

The Polish release added a readme in Polish; the editor and its manuals stayed in English.

| File | Size | Version | MD5 | SHA-256 |
|---|--:|---|---|---|
| `nocedit.exe` | 2,786,816 | 1.00.50 | `2ec4f5687fd417b5c5b9791d82e61a3f` | `29e80ad39e55b5adc2292a60b0d4dc6d509b32fcf43fb4cbf7fa107e8bf112f0` |
| `tools/dismount.exe` | 47,616 | — | `252111650b4fedf4fb75fb80b7ed8ead` | `c471a2451f50345a3e81524c5e779ffc5c609d376eb7cc35286dadfcb16a395c` |
| `tools/lwlcmport.exe` | 61,440 | — | `9fc01c7000205feb1cd354f2a4a07854` | `029cd9407c5c101b0d3e647479d33e1b95c46af1110ab872c4546d13c7f2a99f` |
| `tools/mount.exe` | 48,128 | — | `0fe9d727b0488b4cec7f13e0b683fb37` | `8c7aceee085cbdccadc42c3c7be71d66ac5f2675c8d891425ab6ab3f9ff14b58` |
| `tools/podview.exe` | 64,000 | 1, 0, 0, 1 | `1e31df6b8d88f802b2179a02f28c1abd` | `3d9d0ed668ecc369d920b50af23e8b1b16a6f43b6aca8111ccae6706f7736ffe` |

| File | Size | MD5 | SHA-256 |
|---|--:|---|---|
| `doc/Editor.doc` | 252,928 | `d8f1c0c6a858a3425975405dd7f69a68` | `356e000b35d3d5fe652416e33aba0f8ac3f29877f4c1eed677cd1a92757bc822` |
| `doc/Editor.pdf` | 185,059 | `dfcffe047bbf4f41d13a3e8da2402e31` | `a8fc0c8143ce934c3228464e497c1921c9d0e36cf26826512c3396bf60a1d97b` |
| `doc/filefmts.doc` | 59,392 | `56e09718210835919eea5f60ab847fa4` | `8cfcd069f73a5adc4d937e1c627a79cdf953f197be7a9c07c19a24bf3e574166` |
| `doc/filefmts.pdf` | 36,962 | `86283916d477a4db2f5636afcf5b34cc` | `32c2cb54cf78ab53c0d6db0dc79a313038ecf56a12d5e4930b85998a44246d29` |
| `doc/Script.doc` | 212,480 | `7eccb6ff930920a080505cf8c9664b73` | `2daddecbdba5f088a22bdc6cd493914c5ea2374f3f76ace1f561edd9831b681b` |
| `doc/Script.pdf` | 111,294 | `5722822ed4071b61c31b0153347d5bdb` | `ff5506aea4da567135b117e7bf008317406d7f35b32ba6394864e8d4fe3392d0` |
| `plugins/lightwave/triplugs.p` | 79,360 | `1e3133ebb00517ce2167a43cb4fed4d4` | `51459e53a8ce47fa94cb58152bfba419eb3558934432e7c9927be0a050b5f8f3` |
| `plugins/max/autorend.dlu` | 100,864 | `f39da397ef85ab0675a250a80c984099` | `6c73f70f97d5b82cd54c530f49e568e9111ae3e6f003733dd7c7c3a3ae32f120` |
| `plugins/max/autorend3.dlu` | 135,168 | `d89b8bd21e819844c4fff0cb5d225351` | `0a0a4597963cca0ca51a5c0707293fe61991c308dd8740e9a36c9422b5f9002a` |
| `plugins/max/bonxport.dle` | 181,760 | `8a2636bf057c180d0059da9088ab333f` | `c8e14694adb33e90cb93b834f016ab918e986408f5268408d720b75951f03483` |
| `plugins/max/bonxport3.dle` | 167,936 | `ad56d0429b204463c3e1d6a9b0c391d5` | `722d2d5ad45086c0d5656432e5e0e4d40331cff18aebe07f856f1cdfdd3ab5e5` |
| `plugins/max/crsxport.dle` | 146,432 | `5b8d1a17ad974e6153b3101bdb7a6764` | `1e4b97ae0f6f5a0a50914e9eca254ea909a893219f1ffea7940ec9ec0c5db7f9` |
| `plugins/max/s3dmport.dli` | 174,080 | `84ac444a91c236e489025ba9385c416e` | `89b35d7ee9e4f1ef8d216f6d8cea5359ef87b59e4cd6101f792ebe68dd8ceffb` |
| `plugins/max/s3dxport.dle` | 203,264 | `918fe7630b7f72bbd1021f9178aa805b` | `d7d2b64820b449879aae9333e7406df27459395ef1dae31afcaff4a10bf95f85` |
| `plugins/max/s3dxport3.dle` | 184,320 | `6d78d325f38dcb4b226e62b982e791ea` | `bab0ad82f7122de4de2ea29af1585925ef9188f19612a37c813dce8eb29fdebd` |
| `plugins/photoshop/RawAct.8bi` | 13,312 | `41508a22a0a68bb150faf25c22fa9980` | `ff182f6b76028cca027f0fddb64f1e723d3bb5fa42265fd5f795cb89971a0c92` |
| `readme.txt` | 1,251 | `5445cf7639c56360188114e4509eee78` | `c86b7ddd450c6fbda986f67df1f53bd59e896fc07dcfe5da942b4d0c4897426f` |

## Desktop theme

A Windows 98 desktop theme by David Moore, made for the Spookhouse fan site's first contest
around Halloween 1999. It sets the wallpaper (800×600), desktop icons, red mouse cursors with
an animated vampire for the busy pointer, system sounds and a colour scheme, and brings a
typewriter font. With Microsoft Plus! it installs as one theme; without it each piece is set by
hand in the Control Panel.

| File | Size | MD5 | SHA-256 |
|---|--:|---|---|
| `background800.bmp` | 1,440,056 | `b6ec67fdb7cedc6c012c20b936e3f42e` | `8bcfaacc3fe94d06b70f86c751c9d3e89c684dfe959b3e0a763ae15b47691192` |
| `billempty.ico` | 3,774 | `cf5d4ba2e39b98e1d6bd364e0072d3e3` | `022c2b8258cb7713fd9ae54ddeb853e22c7330bd4bcd644dff42faaac6af127c` |
| `binfull.ico` | 3,774 | `485e5c8011be17184be40aa1b19d4b80` | `f970642976a4e1d3cde36d25cc3767f84adc5f2c28940db298d8217bc0bd7c4d` |
| `DBasterisk.wav` | 33,124 | `fdb089dd2047f22ac3f646db5faa1c97` | `cd749db338412f05f8649b46ed9173c48d8e49564f94fc4fb50b063868100b9e` |
| `DBbinempty.wav` | 126,320 | `d8255579e0a02ba1d442c82736e63d4f` | `ea048b97809dcde3e1cd8ee59bc207b79aed456e26ac0a6d36aa5d091622b1f8` |
| `DBdefault.wav` | 133,674 | `1a3dee53edec29517a2f46526fb6c768` | `de5df69168123e69f3203eaff33fe872cb0bf636fb096ee4c0d5c32c13710fe7` |
| `DBexclamation.wav` | 65,670 | `a5849c7d9b269c86cf488de718ab7cc2` | `1aa35db91e6d625f5888fbae2f4f6267ee9f44553dd42f62b4e7cda1eb621984` |
| `DBhand.wav` | 162,824 | `b6fd5517428b211bd446cc495a8de706` | `d082d5e6a3b1df902efddec53ba1174d9f0ca7b1576cc3f9b248793772fec4a5` |
| `DBquestion.wav` | 59,402 | `dd714cc9a0112d694791e21c16327f6a` | `3e351035bb2f1c2cb06a642d2582f7914b34e414a79d086da64962009abbe78d` |
| `DBshutdown.wav` | 106,040 | `eabf2f51f6491434ccfd224474fed59f` | `f8b36b9734462e986921d45b22484d1b2278e29fe80880fab499662bbef1a57b` |
| `DBstartup.wav` | 386,428 | `c65c14147e20313d19e9d80c644eec29` | `5f7ee45807d9278ea6ee6a9ef325cf90940ccd720be8833af63638922d88ca36` |
| `individual.ico` | 3,774 | `5a41daefd39362e67bc0bb05367c3d74` | `fe668c180b0d056cef256d748e2430abd67edbeec6078e77b3a7d9c743ec0a8c` |
| `mycomputer.ico` | 52,326 | `2d89dca33a32846278be79d81d026ac5` | `bcf5bfc741dfd7510e080d0a99727d73fd3d03709330426ed7bceaeacd538aa5` |
| `network.ico` | 766 | `9e8f13b6f24de3f5d1f0d6008aefa62f` | `0b532fd3a02b35e1d15c745bef3491b540c2aeff23c223d7a719a0df77d56b79` |
| `nocturne.theme` | 4,453 | `dd31226493471f63d1dddc20996981ef` | `a9fce790742f7813f93220c8395081f5ffcc8e38fbf108db3e2780be5caedce6` |
| `readme.txt` | 1,091 | `ea0f2f13427c0b2884e1b982c2684a7f` | `16719a57987d1d179fd65e6e9ef7435eb4f04461d2744e2fdf059cd623c9c383` |
| `Red Arrow.cur` | 2,238 | `cba3106cefc21e108d903c3d4b4898bf` | `80ae9401158425fa3d4d5d1a3239350188299410d7edaa4e37fa23965379eb7d` |
| `Red Beam.cur` | 2,238 | `3a53db2e444ba8c6ab2150ccaa66a1db` | `55ffb495a895ec44f8748f07cdf50feee0732bde3426db2ad6983ac1fe5d410c` |
| `Red Cross.cur` | 2,238 | `bfe4b9bdd839d1c10a26821a81fb9071` | `9bbc2a0046a8ee14c1055da291696f9170e28db500be3643f5ed503a67cca3e9` |
| `Red Help.cur` | 2,238 | `f842f7f34b274017658e2e76f42d0263` | `571fb75424a390a38be46a6c7e8b1dd5a3e33e8bc67c3821438498ab42fb1b32` |
| `Red Move.cur` | 2,238 | `9084ca272d566ca0269fac9d5898839f` | `3d4144e7ab06cccac02aa06e8363e15eb1fafe32fff4d097116057a23c5318fd` |
| `Red No.cur` | 2,238 | `bb29bcdd6aa82dd52d5122185c3a130a` | `e536816e920623b4a440afb3084f628b42e2225772726aa1099e6cc1c4d6d173` |
| `Red Pen.cur` | 2,238 | `125c96628a5f1d0dbc8116df5e06c0f5` | `5ea0595294a67ac9d1be741a035b22dceaf874edf6dc4c9e0638a62ff9f539b3` |
| `Red Size NESW.cur` | 2,238 | `90666671707ac5fca770b95c64d9073a` | `7e9a7860331efc24ef2e185143d64c4533e29fd8a124dba812f2d29b45e9bbdd` |
| `Red Size NS.cur` | 2,238 | `471cddba87da34052b3b5a5756302ada` | `94f19f8ce97ea51bc07d49a8ede9545f9a899a6555940ab40ccfd85310a16cf9` |
| `Red Size NWSE.cur` | 2,238 | `98869d33c76e11be3e3a5e9f333306fb` | `52a1c57f2e3d012e04ea37d0cda55c2dd21a6063af06f9b4620ef3a4ea7fa3c1` |
| `Red Size WE.cur` | 2,238 | `ed0bd898ef747c2326863ab450130046` | `b24d796e0caf60c8e8673f90248873e0b8f95ef16c33489664303f38f29bfd43` |
| `Red up.cur` | 2,238 | `deea8a097e24da35ce07e964335c3e0e` | `f191e293efc243163bc74dfecc171d14ef8fe392838c2c26c2c75c26f75a15bb` |
| `Red Wait.ani` | 22,626 | `645b6ce1cdfc37d809c12f1900152f56` | `36681d790595f1b359ec8118b467ef335cc5b1d275a9e2362e5850aaa39f1c06` |
| `UglyTypewriter.ttf` | 21,036 | `1a01ffaebc4b1c151ccb32dcf1920e56` | `f6a1427a11e5365020f4515eddc168ff38658fb0ce8f5f5da71df8c5cc4a25ef` |
| `vamp2man.ani` | 25,070 | `6d262e36defc1efd408ef57919698089` | `02979e70f6c4e4777983dc3069febc4259d7726738c34e1ba8d636a277339415` |
