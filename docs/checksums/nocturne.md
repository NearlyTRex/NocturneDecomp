# Nocturne

Every Nocturne release the recreation knows, by its id in `recreation/data/releases/`. See
[checksums.md](../checksums.md) for what the columns mean. The English retail release comes
first, in full; the others list only the files that differ from it.

| Release | Version | From |
|---|---|---|
| `1999-en-nocturne-1.00.52` | 1.00.52 | The US release with Patch 2, which this project was made from |
| `1999-<language>-nocturne-1.00.47` | 1.00.47 | The six-language discs of the US release, also on the European budget release |
| `1999-<language>-nocturne-1.00.49` | 1.00.49 | The six-language discs of the Korean release |
| `2001-pl-nocturne-1.00.52` | 1.00.52 | The Polish release |

The six languages are English (`en`), German (`de`), French (`fr`), Italian (`it`), Spanish
(`es`) and Japanese (`ja`). Setup asks which to install, and puts that language's POD in place of
`ENGLISH.POD`. `extract_release.py --language` picks one.

## English retail release, v1.00.52

### Executables and DLLs

| File | Size | Version | MD5 | SHA-256 |
|---|--:|---|---|---|
| `nocedit.exe` | 2,786,816 | 1.00.50 | `2ec4f5687fd417b5c5b9791d82e61a3f` | `29e80ad39e55b5adc2292a60b0d4dc6d509b32fcf43fb4cbf7fa107e8bf112f0` |
| `nocturne.exe` | 1,948,160 | 1.00.52 | `24acd9b17f6846225123a9d8354b09e1` | `333e12d182294b13ded2ffca4c51828dff663c6c420a8c6c673efbae4b0d7325` |
| `tri3dfx.dll` | 114,688 | — | `59c8ad340d3a1dd1b1a9a94977547767` | `7f3d88a040b24e9af37d72451ef945407902bf932371b63cb8952a28abeaa020` |
| `trid3d.dll` | 98,304 | — | `867a34753b3399472f7431fa0919860b` | `fe0bb2317590fbda24f7799b4a2d7061a287d7f033e2585611e923cd50cb753d` |
| `tridx6.dll` | 112,640 | — | `1b5164e6073ccb4de26885d7c06e769b` | `a272ee4f48f0baec68fb3f633838d41f5fa2bc30c637f82a1deaa862ac3a1c03` |
| `tridx7.dll` | 112,640 | — | `1b5164e6073ccb4de26885d7c06e769b` | `a272ee4f48f0baec68fb3f633838d41f5fa2bc30c637f82a1deaa862ac3a1c03` |

`nocedit.exe` is the editor. It isn't part of this release; it was a separate download, and the
Polish release carries the same file (see [extras.md](extras.md)).

### PODs

| POD | Size | MD5 | XXH3-128 |
|---|--:|---|---|
| `ACT1.POD` | 11,550,130 | `f03ddf6cea696600107234f3e0274833` | `b8a086b973c62dd8e71eafb51015af35` |
| `ACT1SND.POD` | 11,299,886 | `3af83dbbcf7f3a649887daa6ca0c6e16` | `9aad0924f80e4e13c398ac047a40e614` |
| `ACT2.POD` | 9,054,297 | `201aa8ab15bc116b65c46e0de6bd6e91` | `d9c1e477d69a977f7bbf9c49a5caecb2` |
| `act2snd.pod` | 13,577,936 | `57c6457f7ae31f5ca2fbd8c4841087df` | `f1de0061cfd4a86796e2a562477ec149` |
| `ACT3.POD` | 29,336,425 | `6073db4ed13dc979dd6075b28a71a207` | `9a5f17a10676c6acd0053f9b74e6f876` |
| `act3snd.pod` | 26,069,450 | `7d1aa2156f3b30753959dfd3c0423848` | `a756680904be9ddd8abd5e356f295324` |
| `ACT4.POD` | 10,197,985 | `ca5a1e2621ef12cb7bac3d7b9ce9d763` | `b696c74e40a62eb7a165d58649a7f4fa` |
| `ACT4SND.POD` | 6,957,369 | `d255c8971d9f5a635bdf2a16b3cbe643` | `d5c16584f27b3225221f40e1febc7f07` |
| `ACT5.POD` | 1,274,794 | `34450b2c7d57bedfb1a57b6e4694f8bd` | `39174137b885b70ae30091b80aba000a` |
| `ACT5SND.POD` | 25,441 | `e7fb39d75942f280309d3c2e6f15f6c9` | `6e0ec5c790b4114c84fcc416c706ca4f` |
| `castle.pod` | 66,293,695 | `9076c4ad4d36cc82b7443d8c9a148541` | `1832e8436ee2cebcad9e20bf4a46f011` |
| `chicago.pod` | 102,366,326 | `94c824278d0d76bafd42786d1b05c7a8` | `1b0e0a45d1e69aefa3851761c5aec42e` |
| `DUNGEON.POD` | 37,162,349 | `fd2da62ac05215c113fe832d43bc797c` | `b263a3398d3dc8a63757346abaf5aea4` |
| `enemy.pod` | 61,331,990 | `311eb11bc05518e635126836cdb0bf37` | `39c3af631309666316153f7304f68738` |
| `ENGLISH.POD` | 23,246,970 | `515ba50c977adb21f9f8fe18a55a683b` | `13cb4379c9d7a969dbced4e8326898d3` |
| `FACTORY.POD` | 20,685,575 | `abc9e18740dea18f685d08c0ac30581d` | `eeedbbbfbd4a6a90fec0c5f7b0923117` |
| `forest.pod` | 71,671,112 | `784d7ae81e15db9c04738ea9f95fca77` | `ccd6284cb2d8cf3db8349aa1fa91c356` |
| `GRAVE.POD` | 57,677,842 | `96dc851cc65acedf5eab480a6e2b8a01` | `59d0af9bc8991fb0164c79a41629fd3a` |
| `GTOWN.POD` | 47,793,179 | `2b081f45e5ea093b0a6c1e9d9eb12314` | `4b830fb329798dca1e266ab218a733cb` |
| `hero.pod` | 35,187,958 | `be3cac317947136dbfb54d85ece639ae` | `1ec87305f22a700c4ac76b8483f7807a` |
| `HQ.POD` | 18,446,627 | `5c3d471e2d86fdd4d3f14f41bc75a9c0` | `32cc3b106b36d97351f7685761f08858` |
| `HQWRECK.POD` | 18,046,985 | `8a4df566b07cd6f30f8ad34c1e24bf47` | `9f3b0a6f8f59b17dae71250af9d406dd` |
| `INTFACT.POD` | 23,710,255 | `131aeda41b7a3c82c63ae0072929bc38` | `cac1579438fc4f81ac06934fad3d2a68` |
| `MANSION.POD` | 73,765,503 | `b02f6830ca97d88645ea370b51d5fbf3` | `a318beeeb9f4a0112ea5e1eca17d48c1` |
| `mine.pod` | 40,616,719 | `9679ec634353dd23bf18e404e4885f54` | `cb4a1d4d0211181a0b9a966bdd92449f` |
| `MOVIE3.POD` | 9,118,503 | `b5db619ceda56bdaed0cd2c4061f27c2` | `81e91c6f66c12b238e034cd24173f41c` |
| `MOVIE4.POD` | 11,609,493 | `b8fa61596cc4747fa343b28acb605eb9` | `9d5319c0d13f02328ecf3932867a37d3` |
| `MOVIE5.POD` | 16,589,607 | `fd75f696cb08e56403afa4bf51f4d261` | `4cfcef79b3b88f1bcb93598366f3841e` |
| `music.pod` | 33,296,815 | `1c0317be8b328f2fb8d304f0dd4c9a04` | `94f269d4e2252b69dc87589f179fa096` |
| `npc.pod` | 32,097,316 | `50df51dc68213528129fc5ef82e17435` | `41a9360ad3393a3157abc971065dd062` |
| `SOUND.POD` | 81,149,498 | `3e775e165f05c7a7046c386d6c526c97` | `5d33f558aa3660a42376d21fc9286582` |
| `SPEAK.POD` | 9,116,660 | `c9e3c35a5bdcdf22dd16ef0b49941f25` | `d80224f5e7215489aac1ba1703dcbcf6` |
| `STARTUP.POD` | 30,025,625 | `97090b51caeb04790eb7653a0a3a5ab7` | `408d46be88e10bf5e93ea6aecc4ae673` |
| `temple.pod` | 38,410,752 | `47b3b5dddc9382c009833e4cc3649c6b` | `a885903c4b22e5f4eb14b2ad301f5654` |
| `tground.pod` | 4,315,796 | `515013dbbc56352ca4b65d7a8aa348b7` | `d851e1f8f8ee60e2d5415f08dc7b020d` |
| `theater.pod` | 44,732,475 | `4d8da3f62c43c23cb09ef69a45b8f314` | `6c8861040add84ff6154287d3cefc565` |
| `town.pod` | 47,259,097 | `7095f1c013fe90ffd82b4735cc47e99b` | `601e9f8fba0544b731518424a32be9ba` |
| `train.pod` | 26,546,027 | `a006c0e6f5e64bf9f97a3ad0b2401df1` | `4090d56d1092e3f652d2bdfaf712a6b3` |
| `TRANS.POD` | 6,915,910 | `b2bcb33ebdd091c4cc3681c2645b2fb6` | `686b4c4bbd2754af55890b60e0a80773` |
| `WARE2.POD` | 36,989,845 | `0022d6288a34163184608c7dda23ef7e` | `c2b7cff399a61389b93d5ec869cf4ea1` |
| `WWORKS.POD` | 8,357,404 | `18f0f6464e4d57b2e4614bd0ed837063` | `b6a2ed00c138473f49aa182f498d7a02` |

### Movies

The attract movies stay on the disc, in `AVI/`; `extract_release.py` copies them into `video/`.
Every release below carries the same four. `opening.avi` is the movie the installer puts in
`video/` itself.

| File | Size | MD5 | SHA-256 |
|---|--:|---|---|
| `video/NOC1.AVI` | 35,623,478 | `ea36fc6a26ec8b06c7f72241c62d8efa` | `b22e2d6c1cef24d6ebebd96213247666b4ab9d32bb99e50acf97c75736a5f0d7` |
| `video/NOC2.AVI` | 44,747,596 | `29adcaef3c737fd883ae117187d0a789` | `c8d5af2be0d9f04dfa4cb46d7d531252325365bec34a7e739dabe7e932226e75` |
| `video/NOC3.AVI` | 31,478,618 | `1adc746ebd8aea7906f156ce902ae028` | `a83e640aa1c3832ac5703074c8ab30341681a3925265f083ca8e7c929132cb7f` |
| `video/NOC4.AVI` | 41,213,870 | `25d7dae9d8b78af2b7c180e1b4fb49bb` | `45ccc055db05366c59471606455f1652f6c9a01ef0d6f2e0ff0930b009466c3f` |
| `video/opening.avi` | 42,492,642 | `089bd5209ae76113ad5d93ace74a5487` | `7e79151a79dd66c6d0a6fff8e0f6173719f84320b8b6a1ab11a24b8b0fc6e74b` |

## Patch 2

`nocturnepatch2.exe` is a self-extracting zip holding `nocpatch2.exe`, an RTPatch 5.20 patcher
that brings an install to 1.00.52 (its readme is dated January 25, 2000), and that readme. The
European release carries it in `patch/`. Nothing here applies it.

| File | Size | MD5 | SHA-256 |
|---|--:|---|---|
| `nocturnepatch2.exe` | 3,517,440 | `b21932266aea03a2e960d8ca37781d31` | `27ca77d106cb8f85e03984114609bdaa9cb78e08d507db7d2622f0a6772c68a3` |
| `nocpatch2.exe` | 3,657,699 | `e9ff33f410bc24ef8ae476fd3f54c6a5` | `ce7be99e7286b4f8c3f9f3dccad49a5dfc6b775d98816976fd34aea0df627439` |
| `readme.txt` | 1,558 | `da01d277a484434a5b253ca7911e2912` | `ea3e834fc25199e06163050ceb5d7876b3c8d93728f76c157dfeab489a885c50` |

## v1.00.47, six languages

The US release's discs (volume labels `NOCTURNE_1` and `NOCTURNE_2`). Installed in English and
patched with Patch 2, they give the English retail release above.

| Image | Size | CRC32 | MD5 | SHA-1 |
|---|--:|---|---|---|
| `Nocturne (USA) (En,Ja,Fr,De,Es,It) (Disc 1).iso` | 477,829,120 | `148374d6` | `3d4c7cb72290059fbe1e6bc042f418c5` | `379e9e0e740619ccafab0543891607698427f2cb` |
| `Nocturne (USA) (En,Ja,Fr,De,Es,It) (Disc 2).iso` | 621,125,632 | `8b33b479` | `7fb8567a7a4ad3c8688d9cf6c2f4f600` | `f335dc9a658ebe5840d2d25e192150099d8f2126` |

The European budget release (its first disc's volume label is `XPLOSIVNOCTURNE`) has the same
second disc. Its first disc is the US one with Patch 2, the manual as a PDF, Acrobat Reader 4.05
and an autorun menu added.

| Image | Size | CRC32 | MD5 | SHA-1 |
|---|--:|---|---|---|
| `Nocturne (Europe) (En,Ja,Fr,De,Es,It) (Disc 1).iso` | 491,225,088 | `a678864e` | `a0f241db5e76bc819ce93663f2f51da1` | `d282448cdfa6fdb21d413cfa242d9a211ed318c0` |
| `Nocturne (Europe) (En,Ja,Fr,De,Es,It) (Disc 2).iso` | 621,125,632 | `8b33b479` | `7fb8567a7a4ad3c8688d9cf6c2f4f600` | `f335dc9a658ebe5840d2d25e192150099d8f2126` |

| File | Size | Version | MD5 | SHA-256 |
|---|--:|---|---|---|
| `nocturne.exe` | 1,942,016 | 1.00.47 | `cb98ab8bd3f544bcf1fbeda8b963bf8c` | `216205a09fb00008b37f115820e82c588d083873a34164f41c4d353761a3a844` |
| `tri3dfx.dll` | 114,688 | — | `4b54653ed5ed78932be948694f7aef4f` | `48e5e4962cc748c0de0ace8544ab35a7a9e0a1d1c026918a199a8d715169cb15` |

The other DLLs match the English release's. Every language's PODs differ from it in these:

| POD | Size | MD5 | XXH3-128 |
|---|--:|---|---|
| `ACT1.POD` | 11,546,852 | `ff7e4adc99945cbaa04bfa9e50dab183` | `7de4e31901276b48172e7563eacaf7cf` |
| `ACT2.POD` | 9,048,510 | `59521bed31dfd5dd943984e190314b59` | `04caa23cc28fb8a4bfa77aca1c1f4f80` |
| `act2snd.pod` | 15,465,444 | `f1cf7c5255bcdb5eb661fbd05237d4ff` | `730d5a5831a461bf950ba4984605419b` |
| `ACT4.POD` | 10,197,783 | `76a9c5b4274d1d55552801f5f39f7ab7` | `19de33aeb02ae6aa6e04ce0b9bdde6e2` |
| `enemy.pod` | 61,330,118 | `a5de08ea881d51dc6adb927384c928f2` | `5e1799654c1b958332d97ce948354f96` |
| `SOUND.POD` | 79,260,430 | `1d5a7039301ffc3a01adfdc6b774ad04` | `0af5b2eb0bb21d7ca945b46db3d3b9dd` |

English keeps the English release's `ENGLISH.POD`. The others install their own in its place:

| POD | Size | MD5 | XXH3-128 |
|---|--:|---|---|
| `GERMAN.POD` | 21,856,796 | `462f9d8e01d0d5ceee776f2b35b83aa8` | `77e2defa5da0108ef044c3efc3a010b9` |
| `FRENCH.POD` | 22,744,511 | `dbf0e686f1a054a1b2a5d4c778b4f382` | `53c9d428808cba3bb6b55e9b8b10658b` |
| `ITALIAN.POD` | 24,672,754 | `4feb380a3c436f17fa6b25540430da57` | `c62b24a2586a236fa8a336365c70757d` |
| `spanish.pod` | 23,959,516 | `f081053633734cb8ac8c1dd86dd05cdb` | `7335ce4a6944cef0cc072d9b213c210b` |
| `japanese.pod` | 23,080,154 | `bafac975fe75236c5738cb3ad7c82a77` | `66db130fe56a18e81d22a3c890a6567e` |

## v1.00.49, six languages

From the Korean release (volume labels `TEENNOCTURNE1` and `TEENNOCTURNE2`). It has the same
six-language installer, and no Korean. It differs from v1.00.47 in the executable and in
`enemy.pod`, which is the English release's.

Published in Korea in 2000 as 녹턴 by Kama Digital Entertainment, with KM mall and Dajun Media,
in a cardboard sleeve rated 12+ (12세 이용가). The sleeve is in Korean; the game is not.

| Image | Size | CRC32 | MD5 | SHA-1 |
|---|--:|---|---|---|
| `Nocturne (Korea) (En,Ja,Fr,De,Es,It) (Disc 1).iso` | 477,825,024 | `c6e8b4a4` | `d9449d012c64c9c61196497eaa2b301d` | `57093aa9e4a9f0f8af6a2bcc58ada60ef16cd52d` |
| `Nocturne (Korea) (En,Ja,Fr,De,Es,It) (Disc 2).iso` | 621,125,632 | `e2203c55` | `77feebd659a4eb0fa2479d966b94bf53` | `1493dea814589e507518ebffc5e5cffdb94e68e0` |

| File | Size | Version | MD5 | SHA-256 |
|---|--:|---|---|---|
| `nocturne.exe` | 1,944,576 | 1.00.49 | `6964763ac4342bca8e9c54cf974f5bea` | `5430e5aab56f379794c340d55ab4bc7b0fc587d604db38df1168a26307a229f2` |

The same executable is in the final Town demo (see [demos.md](demos.md)).

## Polish release, v1.00.52

Polish only. Its executable is the English 1.00.52 with the message box captions translated. The
install also gets `nocturne.icd`, an executable that calls itself 1.00.47 (it isn't the 1.00.47
`nocturne.exe`), which nothing runs. The first disc's
`edytor/`, `misje/` and `pulpit/` folders hold the editor and desktop theme in
[extras.md](extras.md) and the fan missions in [mods.md](mods.md).

| Image | Size | CRC32 | MD5 | SHA-1 |
|---|--:|---|---|---|
| `Nocturne (Poland) (Disc 1).iso` | 653,549,568 | `69708d6f` | `99af463b5f3b6eba002f9f1759258941` | `6564486fb1f18dbce5ef6210657595236204af3f` |
| `Nocturne (Poland) (Disc 2).iso` | 382,052,352 | `d5f9aaee` | `e42c6904ddadec283fd3e7be328dceee` | `b28b687a813e4165bd541d27da89cfecdaca3193` |

| File | Size | Version | MD5 | SHA-256 |
|---|--:|---|---|---|
| `nocturne.exe` | 1,948,160 | 1.00.52 | `306f17d534162dfee79260b7e724814c` | `eec68173b840ef99bdd8bf9e09c43de32398fe277a014c703d32fe359d0e89bc` |
| `nocturne.icd` | 1,942,061 | 1.00.47 | `9a4ce9537c9f7db288c935258f15a432` | `60298e18c88b8cc6d89f9a93528abfb1d7e32d3ed0ecadfb7430d0d19b9f8f0c` |

| POD | Size | MD5 | XXH3-128 |
|---|--:|---|---|
| `ACT1.POD` | 11,157,010 | `6819de100b4be8657429253fdaadd4da` | `edcbe9c9715409c48054f8780be04219` |
| `ACT2.POD` | 8,615,937 | `194ab61b18c7b5b237c2ff739453db9a` | `9937425b7121cf9a6568e8ffa5a2b3d6` |
| `ACT3.POD` | 28,911,481 | `e97b9f68baa35ce37d80391f0953528d` | `fc1c9d1e74a93f2e75ab15caf4188613` |
| `ACT4.POD` | 9,909,073 | `19b3f49b8c7913ad69b6af90cbebf28d` | `02a6b9b3ea3d1b104bfe722f7f8f19f8` |
| `ENGLISH.POD` | 22,265,836 | `7564f998398b20d634e471a2010b7c00` | `8c546a3ae93a2fb99e9934bec70e578b` |
| `STARTUP.POD` | 29,673,774 | `58c93b02638be5e817f05762c62dd265` | `39af05d6aa990555601555e241411e63` |
