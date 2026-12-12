# MDFourier for DOS

MDFourier for DOS (MDF) plays a test sequence on DOS sound hardware: FM, PCM, CMS, ADPCM and MIDI synths. Record the line out, then use [MDFourier](https://junkerhq.net/MDFourier) to compare it against another recording of another card, another revision, or an emulator or FPGA.

MDFourier compares recordings block by block in the frequency domain, so the sequence must play with exact timing: MDF starts and stops every note on the VGA vertical retrace. It's a 16-bit real mode program, so it needs no DOS extender.

## Requirements

- A 386DX-33 with cache or faster, CPU caches on
- A VGA card
- Pure DOS. A Windows 3.x/9x DOS box works with looser timing and a watermark in the recording; NT, 2000 and XP are refused
- `BLASTER` set, for PCM and the mixer
- A way to record the line out, ideally 192 kHz 24-bit

## Quick start

1. Start recording the line out, then run `MDF` (or `MDF /C`, `/M`, `/MT`)
2. Keep the recording and the `MDFxxx.TXT` log
3. Compare two recordings in MDFourier with the matching profile. The quick guide (`DOCS/mdfquick/mdfquick.pdf`) shows how, from the GUI or the command line

The profiles need MDFourier 1.20 or later.

## What it plays

- **FM**: OPL2, the two OPL2 of the SB Pro 1, OPL3 and OPL3 clones (OPL3-SAx, ESS ESFM, Creative CQM, Crystal FM)
- **PCM 8-bit mono**: any Sound Blaster DSP, 1.xx and up; at 44 kHz in high-speed mode on DSP 2.01 and up
- **ADPCM 4, 2.6 and 2-bit**: Creative DSPs 1.xx to 4.xx, in the CMS sequence; probed first, clones may not have it
- **PCM 8-bit stereo**: DSP 3.xx and 4.xx
- **PCM 16-bit stereo**: DSP 4.xx, ESS ES18xx in Extended mode, the WSS codec of the OPL3-SAx (`/W`), and Crystal CS4236/CS4237B codecs (Orpheus II)
- **CMS**: Game Blaster, or the CMS chips on a Sound Blaster 1.x/2.0 (`/C`)
- **MIDI**: a GM, GS, XG or MT-32 synth, through an MPU-401 in UART mode at BLASTER P or 330 (`/M`, `/MT`)

Where a card can't play a section, a filler takes its place so the sequence keeps the same timing on every card. The mixer is set for capture and restored at exit. 

On Crystal CS4236/CS4237B codecs (Orpheus II and others), MDF sets the codec's FM synth input to 0 dB and turns SRS 3D off for the capture, and restores both at exit. `/K` leaves them as they are; a capture with SRS on is marked as unverified.

## Sequences

| Sequence | Option | Contents | Length at 70 Hz |
|---|---|---|---:|
| FM and PCM | none | sync, chip ID, FM sweeps, steps and separation, PCM mono and high-speed mono with and without the SB Pro output filter, stereo and 16-bit | ~123 s |
| CMS | `/C` | sync from FM, or CMS on a Game Blaster; FM chip ID, sweep, levels and separation; CMS notes, levels, voices, separation, noise, envelopes; ADPCM 4, 2.6 and 2-bit; PCM 8-bit mono | ~96 s |
| MIDI GM | `/M`, `/M:GS`, `/M:XG` | sync and tuning from a plain tone; tone sweep, levels and pan; 8 GM instruments, 8 notes each; 8 drums | ~58 s |
| MIDI MT-32 | `/MT`, `/M:GS,MT32` | the same with the MT-32's programs, then a custom clock timbre and 5 games' custom timbres | ~84 s |

## Usage

```
MDF [/C[:port]] [/K] [/L:file] [/M[:mode][,set][,port]] [/MT[:port]] [/R] [/T] [/V]
    [/W:AUTO | /W:OFF | /W:port,irq,dma]
```

- `/C` CMS sequence, for the SB 1.x/2.0, the Game Blaster and Creative's ADPCM, CMS at BLASTER A or the given port (`/C:220`). Runs on any card: a source it lacks gets a filler and its clock block stays silent, so MDFourier skips it
- `/K` keep the current mixer settings
- `/L` log to this file instead of the first free `MDF000.TXT` to `MDF999.TXT`
- `/M` MIDI sequence, recorded from the synth output. Mode `GM` (default), `GS`, `XG` or `MT32`, instrument set `GM` or `MT32`, and the MPU-401 port if not BLASTER P or 330: `/M:GS`, `/M:GS,MT32` for a GS synth's MT-32 map, `/M:XG,300`
- `/MT` the same as `/M:MT32`, for an MT-32, CM-32L or LAPC-I
- `/R` print the mixer settings and exit
- `/T` 30 s frame timing test without sound
- `/V` verbose on screen: BLASTER, mixer, DSP and IRQ details, which the log always has. On a Crystal CS4236/CS4237B codec (Orpheus II and other cards with one) also the codec's levels, as the card translated the SB mixer into them, and whether it is in SB or WSS mode
- `/W` 16-bit through a WSS codec: `AUTO`, `OFF` or set by hand. A Crystal CS4236/CS4237B codec plays it without `/W`, on BLASTER's IRQ and DMA

Every run also saves what it printed, with the `/V` details, the date, command line and `BLASTER`, to the first free `MDF000.TXT` to `MDF999.TXT`, or the `/L` file. It's kept in memory and written at exit, so the disk isn't used while the sequence plays.

Exit codes, for batch files:

| Code | Meaning |
|---:|---|
| 0 | complete, capture usable |
| 1 | bad command line |
| 2 | Windows NT, 2000 or XP |
| 3 | no usable vertical retrace |
| 4 | no FM at 0x388, under `/C` no CMS either |
| 5 | ESC pressed |
| 6 | a frame out of tolerance, discard the capture |
| 7 | WSS codec found, `/W` needed |
| 8 | the DSP raises another IRQ than BLASTER I |
| 9 | `/M`: no MPU-401 answered |

## Tested on

| Card | FM | DSP |
|---|---|---|
| Sound Blaster 2.0 CT1350B, with CMS | OPL2 | 2.02 |
| Sound Blaster Pro 1 CT1330A | two OPL2 | 3.01 |
| SB16 CT1740 | OPL3 | 4.05 |
| SB16 Vibra CT2960 | CQM | 4.13 |
| Audician 32 Plus | OPL3-SA2 | 3.01 |
| Compaq ES1869 | ESFM | 3.01 |
| ESS Solo-1 | ESFM | 3.01 |
| Orpheus II (CS4237B) | Crystal FM, OPL3-L | 3.02 |
| Montego II (Vortex 2) | emulated | 3.02 |
| SB Live! SB0100 | emulated | |
| Audigy 2 ZS SB0350 | emulated | 4.13 |

MIDI: Roland MT-32, SC-55 and SC-88, Yamaha MU2000EX.

PCs: 386DX-33 to Pentium 4.

The SB Live! and Audigy 2 ZS play through Creative's DOS SB16 emulation driver. MDFourier needs `-TTTT` to find the sync in their recordings.

## MIDI

`/M` doesn't touch the sound card: MDF only sends MIDI, and the synth line out is recorded. Pick the mode the synth plays natively, the profile tells the synth by its tuning:

- **GM and XG synths**: `/M`, or `/M:XG` for XG
- **Roland GS (SC-55, SC-88)**: `/M:GS`
- **MT-32, CM-32L, LAPC-I**: `/MT`. A GS synth plays the same sequence from its MT-32 map with `/M:GS,MT32`

Profiles: `DOS: MIDI GM` (`mdfblocks-msdos-midi-gm.mfn`) for the GM set, `DOS: MIDI MT-32` (`mdfblocks-msdos-midi-mt32.mfn`) for the MT-32 set.

Compare takes made in the same mode only: a synth can tune and sound differently in each. In the wrong mode a synth ignores the reset and the capture means nothing.

## Documentation and profiles

- A video showing MDF and MDFourier in use: https://youtu.be/6aMCiAA-7N4
- `DOCS/mdfdos.pdf`: the manual. How to record a card and what to look for, then how MDF works and drives each piece of hardware
- `DOCS/mdfquick/mdfquick.pdf`: a quick guide to comparing two recordings with MDFourier
- `profiles`: the MDFourier profiles, `mdfblocks-msdos.mfn` (FM and PCM), `mdfblocks-msdos-cms.mfn` (`/C`) and the two MIDI ones

## Building

Builds with the **Open Watcom compiler** and `wmake`, using the **16-bit tools**. The `MAKEFILE` uses the medium memory model: the code is over 64 KB with CMS, ADPCM and MIDI. `wmake` builds `MDF.EXE`; the manual's Building chapter has the details and the profile check.

## Thanks

- h0laPlaneta for helping a lot in acquiring the hardware
- Paco MSX for helping us acquire the hardware
- Chris from Displaced Gamers for testing
- Omar Lira for first testing the SB Pro

## AI assistance

Some of the code and documentation is written after learning using Claude. I am not an expert in DOS programming, and I have learned a lot over the past months while writing this.

I take the time to read, review and understand every change, rewrite and restructure all the code when needed, and test it on real hardware. My aim is not speed, but understanding and results that are as correct as I can make them.
