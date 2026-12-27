# EAX reverb: the original algorithm and the port's

**Status:** implemented in both, on by default: the decomp's shim (`shims/directx/reverb.{h,cpp}`,
heard with hardware mixing on) and the recreation (`sound/sndmain/reverb.{h,cpp}`). The overall
trim, `kLevel` in each, is 1 and has not been tuned by ear.

[eax.md](eax.md) covers what the game sends and when. This page covers what the sound card does with
it, and the design of the same reverb in the decomp's DirectSound shim and the recreation, with an
on/off line in Sound Options.

## Summary

- The game contains no reverb code. It sends three numbers (volume, decay time, damping), and the
  card's driver and DSP do the rest.
- The reference is the Sound Blaster Live! with its LiveWare 3.0 driver (August 1999). The driver's
  code gives the conversion of the three numbers, and its DSP program gives the reverb.
- Every sound the game plays through the hardware mixer gets reverb, music included. Positioned
  sounds get an amount set by distance, the others a fixed -10 dB.
- One constant is not known: the level of the whole reverb against the dry sound.

## Where it is heard

Counted from the `.SET` data of the four games. "Cameras" are those with a preset
set, whichever they end up using; "set default" is what a camera following the set's fog uses
instead.

| Game | Archive | Cameras | Set default |
|---|---|---|---|
| Nocturne | `castle.pod` | 5 STONECORRIDOR, of 149 | none |
| Nocturne | `mansion.pod` | 11 CONCERTHALL, of 176 | STONECORRIDOR in one set |
| Nocturne | `mine.pod` | 13 CAVE, 6 HANGAR, 1 SEWERPIPE, of 97 | STONEROOM in one set |
| Nocturne | `temple.pod` | 23 CAVE, 2 HANGAR, of 97 | STONECORRIDOR in one set |
| Nocturne | `trans.pod` | none, of 8 | STONEROOM in one set |
| Blair Witch 2 | `cemetery`, `ravine`, `burktown`, `steubhouse` | none | FOREST in seven sets |
| Blair Witch 1, 3 | all | none | none |

So seven presets matter: CAVE, CONCERTHALL, HANGAR, STONECORRIDOR, SEWERPIPE, STONEROOM and
FOREST. The other scenes are dry.

`CSound::configure` also sends 0, 0, 0 when it sets up the menus' sound, so menus are dry.

## What the original did

### Confirmed

- **One reverb for the listener.** EAX 1.0 has a single listener property set plus one per-buffer
  value, the wet mix. A buffer's mix can be `EAX_REVERBMIX_USEDISTANCE` (-1), where the engine works
  out the mix from distance ([EAX.H][eaxh]). The game never sets a buffer's mix.
- **Always the GENERIC environment**, with the preset's three values ([eax.md](eax.md)).
- **On a Sound Blaster Live! it ran on the EMU10K1's effects processor.** That is a programmable
  DSP doing 32-bit fixed-point multiply-accumulates with a 67-bit accumulator. It has a small
  on-chip delay memory and a large one in the PC's own memory, reached over PCI ([Savell][emu]).
  Linux's driver header adds that delay data is stored compressed to 16 bits, and that a program
  can use 128 on-chip and 32 external delay taps ([emu10k1.h][linux]).

The last point is a property of that card. Other EAX 1.0 cards could run any reverb they liked, so
EAX 1.0 has no single sound.

### Creative's program

The kX driver project, an independent driver for these cards, has a dump of the DSP program
(["CLEAX2Reverb"][kx], copyright E-mu/Creative 2000) and of its registers for 64 named presets,
including every environment the game uses ([presets][kxp]). The description below comes from that
dump. Native copies, labelled `FDNReverb-EAX2.0 version`, accompany an [emulator of the
DSP][fxemu]. The program is 84 instructions, run once per sample at 48 kHz:

```
in ─► two one-pole low-passes ─► long delay ─┬─► early: 4 taps, each through an all-pass ──► 4 outs
                                             └─► late: 8 taps ─► 8 delay lines ◄──────┐       ▲
                                                                 gain + low-pass each │       │
                                                                 8×8 mix ─────────────┴───────┘
```

- **Late reverb:** a feedback delay network of eight lines. Each line's output is scaled, mixed with
  a tap of the input, and low-passed. All eight then go through three rounds of sums and
  differences (a Hadamard matrix) back into the lines. Four of the mixed signals are the outputs,
  two of them delayed about 2 ms.
- **Diffusion** is a factor `k` inside those sums: 1 mixes fully, 0 leaves the lines separate.
- **Decay:** each line's gain is `10^(-3 * len / decay_time)`, divided by the matrix's own gain,
  `(1 + k²)^1.5`.
- **Early reflections:** four taps 0 to 5 ms apart, one per output, each through an all-pass of
  9 to 13 ms with coefficient 0.4 (GENERIC's figures).
- **One line can be slowly modulated.** GENERIC leaves that off; DRUGGED, DIZZY and UNDERWATER use it.
- **Level is corrected for decay time.** GENERIC and HANGAR ask for the same late level in EAX 2,
  but the program's late gain is 0.178 for GENERIC and 0.087 for HANGAR, whose tail is longer.

The decay worked back out of the raw register values matches Creative's published EAX 2 figures:

| Preset | Decay, decoded / published (s) | HF ratio, decoded / published | First reflection, late reverb (ms) |
|---|---|---|---|
| GENERIC | 1.49 / 1.49 | 0.83 / 0.83 | 7, 18 |
| CONCERTHALL | 3.92 / 3.92 | 0.70 / 0.70 | 20, 49 |
| HANGAR | 10.05 / 10.05 | 0.23 / 0.23 | 20, 50 |
| STONECORRIDOR | 2.70 / 2.70 | 0.79 / 0.79 | 13, 34 |
| SEWERPIPE | 2.81 / 2.81 | 0.14 / 0.14 | 14, 35 |
| CAVE | 2.91 / 2.91 | **1.02** / 1.30 | 15, 37 |

- **CAVE differs.** The program's low-passes can't make highs outlast lows, so a ratio above 1 comes
  out as about 1. PARKINGLOT and DRUGGED do the same.
- **One line is unresolved.** The dump sets no length for the eighth line. Its gains imply 3,648
  samples in GENERIC, which is used below.
- STONEROOM's and FOREST's dumps use other values than the published EAX 2 presets.

### Other sources from its designers

- Jot's [ICMC 1997][jot] paper describes this family of design.
- [US 6,188,769][p769] (Jot, Dicker, Dahl; priority Nov 1998) describes the whole path: each sound
  has its own direct, early and late sends into one shared reverb, with rules for distance. Its
  late reverb is also a delay network with a feedback matrix.
- [US 7,149,314][p314] (Dahl, Jot; filed Dec 2000) describes a different, all-pass design. The
  program above is not that one.

### The driver's side

LiveWare 3.0's `SBLFX.DLL` (25 August 1999, from the [archived CD][lw3]) handles the EAX 1.0
properties. It holds a program with the same label, `FDNReverb-EAX2.0 version`. By address in the
DLL:

- **Environment** (`1001f820`) loads a full set of EAX 2 style settings from a table kept just for
  EAX 1.0 (`1005cf40`), which is not the EAX 2 table. The three values then change it.
- **Sounds with 3D switched off get reverb too** (`1001bc4b`), at a fixed -10 dB. The game sets that
  mode, `DS3DMODE_DISABLE`, on every sound with flag 1, music among them.
- **A sound's own volume scales both its dry and its reverb level** (`10020f78`).
- **Two speakers** get the front and rear outputs added, at equal level: left is output 1 plus 3,
  right is output 2 plus 4. The driver's `SB2Mixer` program has one four-channel input, which must
  be the reverb's: the driver names its outputs "Reverb L, R, LS, RS" and its other effects are
  stereo. The addition is confirmed from the program; the match to the reverb is inferred.

## What the three values mean

GENERIC's row in the EAX 1.0 table, which is what the game always starts from:

| Setting | Value |
|---|---|
| Room (level of everything) | -6.02 dB |
| Room HF (extra loss at 5 kHz) | -1 dB |
| Decay time, HF ratio | 1.49 s, 0.83 |
| Reflections, delay | -20 dB, 7 ms |
| Reverb, delay after the first reflection | +8.02 dB, 11 ms |
| Diffusion | full |
| Reference frequency for `damping` | 12 kHz |

The driver then applies the game's values:

- **`volume`** (`1001ebac`): Room becomes `20 * log10(volume)` dB, limited to -100 to 0.
- **`decay_time`** (`1001ebce`): limited to 0.1 to 20 s. Reverb also becomes
  `8.02 + 10 * log10(decay_time / 1.49)` dB, so a longer tail does not start quieter.
- **`damping`** (`1001ec19`): a decay ratio at 12 kHz, converted to one at 5 kHz:

  ```
  ratio = 1 / (1 + 0.2066 * (1 / damping - 1))      limited to 0.1 .. 2
  0.2066 = (1 - cos(2π * 5000 / 48000)) / (1 - cos(2π * 12000 / 48000))
  ```

  From 1 up, `damping` is used as it is.

GENERIC's own `damping`, 0.5, gives 0.83, the ratio in the table. With their own reference
frequencies, ten of twelve other environments also give their table's ratio to within 0.01. CITY
and FOREST do not.

So the game's presets sound like this:

| Preset | Room (dB) | Reverb (dB) | Decay (s) | Ratio at 5 kHz |
|---|---:|---:|---:|---:|
| CAVE | -6.0 | 10.9 | 2.886 | 1.304, in effect 1 |
| CONCERTHALL | -6.0 | 12.3 | 3.961 | 0.83 |
| HANGAR | -6.0 | 16.3 | 10.0 | 0.68 |
| STONECORRIDOR | -7.1 | 10.6 | 2.697 | 0.90 |
| STONEROOM | -6.0 | 9.9 | 2.309 | 0.98 |
| SEWERPIPE | -3.7 | 10.9 | 2.886 | 0.62 |
| FOREST | -19.1 | 11.3 | 3.145 | 0.81 |

They are all brighter than the EAX 2 presets of the same names, because the game always sends
GENERIC and so gets GENERIC's 12 kHz reference.

### Limits to handle

- `volume` 0 means off. The driver treats it as -100 dB, so the work can be skipped.
- OFF also has a decay time of 0, which must be limited to 0.1 before any division.
- A ratio above 1 (CAVE, on more Nocturne cameras than any other preset) asks for highs that
  outlast lows. Creative's program can't do that, so treat it as 1.

## The port's reverb

One small class with no dependencies and the structure above: mono in, stereo out. Every preset is
sent as GENERIC, so its fixed parts are GENERIC's and only the level, decay and damping change.

**Signal path:** sends → -1 dB at 5 kHz low-pass → delay → early taps at 7 ms and late taps at 18 ms →
the eight-line network → level → added to the dry mix.

- **Rate.** Lengths below are at 48 kHz, the card's rate; scale them for others.
- **Line lengths** in samples: 11983, 4433, 10180, 2850, 6306, 4036, 4560, 3648. Line 7 has a further
  5 ms in series, where the modulation would act.
- **Late input taps:** 0, 2.46, 5.62, 9.62, 14.73, 21.21, 29.48 and 40 ms after the late reverb's
  start, feeding lines 7, 5, 3, 1, 8, 6, 4 and 2.
- **Gain per line,** with `T` the decay time: `10^(-3 * len / T) / √8`, as `k` is 1.
- **Low-pass per line:** one pole, set so the line's gain at 5 kHz is `-60 * len / (T * ratio)` dB in
  all, with the converted ratio. Cap the pole at 0.98, or a very short decay silences the reverb.
- **Late level,** as linear gains: `room × reverb × 0.17 × sqrt(1 - 10^(-0.784 / T))`. The 0.17 and
  the square root are a fit to the program's register values. They match the eight presets with full
  diffusion and rooms of 7.5 m or more, as GENERIC has, to about 1%.
- **Early level:** `room × reflections × 0.5`, the 0.5 from the same register values.
- **One overall trim,** the same for every preset. This is the unknown constant.
- **Stereo:** left is output 1 plus 3, right is output 2 plus 4.

**Changing preset.** Camera cuts change it often, so new values must not click. Fade the send out
and in over about 20 ms and leave the old tail to ring out with its own settings, or, simpler, ramp
the gains and keep the delay contents. Delay lengths never change, so there is nothing to resample.

**Denormals.** A long tail fades into tiny floats that are slow on some CPUs. Clear the state once
the output has been below -100 dB for a second.

### Prototype results

Decay times of a C++ version of the late network, measured from its impulse response:

| Preset | Wanted low / 5 kHz (s) | 500 Hz | 1 kHz | 5 kHz |
|---|---|---:|---:|---:|
| CAVE | 2.886 / 2.886 | 2.93 | 2.87 | 2.90 |
| CONCERTHALL | 3.961 / 3.284 | 4.04 | 3.93 | 3.30 |
| HANGAR | 10.000 / 6.750 | 9.95 | 9.82 | 6.88 |
| STONECORRIDOR | 2.697 / 2.414 | 2.70 | 2.68 | 2.46 |
| STONEROOM | 2.309 / 2.251 | 2.26 | 2.32 | 2.30 |
| SEWERPIPE | 2.886 / 1.781 | 2.90 | 2.77 | 1.83 |
| FOREST | 3.145 / 2.554 | 3.18 | 3.10 | 2.60 |

500 Hz and 1 kHz fall between the two targets, as a one-pole filter should make them. It uses about
0.1% of one desktop core. These figures cover decay only, not level or how it sounds.

### Which sounds go in, and how much

- **Positioned sounds.** The game never sets a buffer's mix, so the driver works it out from distance
  (`1001c251`). With `d` the distance in metres, kept between the sound's minimum and maximum:

  ```
  mix  = (0.8 + 0.75 * d) / (d + 4)
  send = direct gain, distance loss included, * mix / (1 - mix)
  ```

  The send is 12 dB below the direct sound at the listener and rises to 9.5 dB above it far away.
  The game works in feet and gives the card 0.3048 as its distance factor, so multiply by that.
- **Sounds without a position** (flag 1, music among them) are sent at -10 dB, a gain of 0.316, after
  their own volume.
- **Movies** stay dry. They don't go through these buffers.
- **Menus** are dry because the game sends a volume of 0 there, not because of the sounds' flag.

## In the decomp shim

`annotations/nocedit.exe/pseudocode/shims/directx/dsound.cpp`. The game's own code already does
everything up to the card, so the shim only has to act like one with EAX:

1. `ds3d_QueryInterface` returns an `IKsPropertySet` for `g_IID_IKsPropertySet`, and
   `DSERR_UNSUPPORTED` for anything else.
2. Its `Set` stores the 16-byte EAX payload under the audio lock and accepts the voice-manager
   property without doing anything. Any other set is `DSERR_UNSUPPORTED`. `Release` frees it.
3. `mix_voice` also adds the voice to a mono send buffer when it has a 3D view: at the distance gain
   above, or at 0.316 when its mode is `DS3DMODE_DISABLE`.
4. `dsound_mix_callback` runs the reverb on the send buffer and adds the result before saturating.
   It keeps running while no voice plays, or tails would be cut.

The reverb itself goes in a new `shims/directx/reverb.{h,cpp}`.

**It needs hardware mixing.** With `HwMixingEnabled=0` the game mixes everything into one buffer
itself, so the shim sees no separate sounds and no 3D views. The card is in the same position: only
hardware buffers have EAX.

**No new authenticity flag.** The game asking for reverb is shipped behaviour; the shim refusing it
is the deviation. The menu line is an addition, and belongs to the existing
`NOCTURNE_AUTHENTIC_MENU`.

## In the recreation

1. **`CReverb`** in `recreation/sound/sndmain/`: the class above, on `std::span<float>`, with no
   miniaudio in it, so its tests need no device.
2. **`CSfxMixer`** mixes one channel more than it plays. Each `CSfxVoice` goes through a `CSfxSend`,
   which puts the sound's middle on that channel at the voice's send gain; the mixer takes the
   channel off again and runs the reverb on it.
3. **`CSfxSlot`** works out the send gain where it works out its channel volumes, with
   0.316 of the channel volume when `isPositional()` is false.
4. **The original's three calls:** `CSndMain::setReverb` (`0x005ab6e0`), `CSound::setReverb`
   (`0x005b3c90`) and the body of `CSound::setReverbPreset`, with the preset table. These carry the
   usual address tags.
5. **All output formats.** The recreation can run at 11,050 Hz and in mono. Scale the delay lengths
   by the rate, and average the two outputs for mono.

Unlike the shim, it has no software-mixing mode, so reverb always works there.

## The Sound Options line

| | Decomp shim | Recreation |
|---|---|---|
| Page | `shims/game/sound_options.cpp`, new `SOUND_REVERB` | `CSoundOptionsPage`, new `ESoundLine::Reverb` |
| Text | `Reverb : On` / `Reverb : Off`, through `localized()` | `sound_reverb` / `sound_reverb_off` in each `data/games/*.toml` |
| Shown | Only while hardware mixing is on | Always |
| Saved | `Reverb=1` in the INI's `[Sound]`, beside `MovieVolume` | The same key |

- **On by default:** it is what the game does on a card with EAX. Off is what it does on any other.
- **Place it after Movie Vol**, with the other lines about what is heard, before the output format.
- **Off stops the sends and clears the tail.** The game's chosen preset is still remembered, so
  turning it back on takes effect at once.
- The menus send a volume of 0, so the change is heard on returning to the game.
- **The pause menu holds the reverb with the sounds:** its tail stops and carries on afterwards. A
  choice that leaves the scene (Load, Quit) drops it.

## Testing

Automatic, with no sound device:

- Decay time at 500 Hz and 5 kHz for each of the seven presets, within 10% of what the filters
  should give.
- Silence in gives silence out; every preset's tail ends; the longest (DIZZY, 17 s) never grows.
- OFF, damping 0 and damping 2 (CARPETEDHALLWAY) give finite output.
- Switching presets mid-tail makes no jump larger than the signal's own.
- Off is bit-identical to the mix without a reverb.
- A sound without a position is sent at -10 dB whatever its position and the listener's.
- A volume of 0 gives no reverb, for both kinds of sound.
- The conversion gives the table above for each preset, and the send gives -12 dB at distance 0.

By ear: the temple and mine (CAVE), the mansion (CONCERTHALL), the castle (STONECORRIDOR), each with
and without music. Only the overall trim is open to tuning. A recording from a Sound Blaster Live!
would fix it, as would running Creative's reverb and mixer programs together in the DSP emulator.

The shim has its own copy of the reverb, as the two codebases share no source. A new trim goes in
both.

## Sources

- [EAX.H, EAX 1.0][eaxh], as shipped in the Aliens versus Predator source release
- kX driver: [the reverb program][kx], [its presets][kxp]
- [EMU10K1 FX8010 emulator][fxemu], with native copies of the program
- [Sound Blaster Live!Ware 3.0 CD][lw3], Internet Archive: `AUDIO/ENGLISH/WIN9XDRV/SBLFX.DLL`
- Thomas C. Savell, [The EMU10K1 Digital Audio Processor][emu], IEEE Micro, March-April 1999
- [emu10k1.h][linux], Linux kernel
- Jean-Marc Jot, [Efficient models for reverberation and distance rendering][jot], ICMC 1997
- [US 6,188,769][p769], Environmental reverberation processor, and its continuation
  [US 6,917,686][p686]
- [US 7,149,314][p314], Reverberation processor based on absorbent all-pass filters
- OpenAL Soft: [reverb.cpp][alsoft], [efx-presets.h][efx]

[eaxh]: https://github.com/OpenSourcedGames/Aliens-vs-Predator/blob/master/source/AvP_vc/3dc/avp/win95/EAX.H
[kx]: https://github.com/kxproject/kx-audio-driver/blob/master/kxfx_pack/da_ReverbEax2.cpp
[kxp]: https://github.com/kxproject/kx-audio-driver/blob/master/kxfx_pack/ReverbEax2.cpp
[fxemu]: https://github.com/noneofyourbisness/emu10k1-fx8010-emulator
[lw3]: https://archive.org/details/sound-blaster-liveware-version-3.0-cd-rom-iso
[emu]: http://nic.vajn.icu/PDF/sblive/emu10k1-overview.pdf
[linux]: https://github.com/torvalds/linux/blob/master/include/uapi/sound/emu10k1.h
[jot]: http://articles.ircam.fr/textes/Jot97b/
[p769]: https://patents.google.com/patent/US6188769B1/en
[p686]: https://patents.google.com/patent/US6917686B2/en
[p314]: https://patents.google.com/patent/US7149314B2/en
[alsoft]: https://github.com/kcat/openal-soft/blob/master/al/effects/reverb.cpp
[efx]: https://github.com/kcat/openal-soft/blob/master/include/AL/efx-presets.h
