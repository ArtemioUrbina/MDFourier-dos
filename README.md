# MDFourier for DOS WIP

Currently working on a **16-bit DOS target build** for MDFourier. The decision was cut from 32 bit due to timing issues and aligning the pulses. It runs in real mode, no DOS extender needed. Every note starts on a VGA vertical retrace, so a VGA card is required.

Pure DOS is the reference. A Windows 3.x/9x DOS box also works, with looser timing and a watermark in the recording. Windows NT, 2000 and XP are refused, they have no access to the hardware.

It detects and plays using:

- **FM**: OPL2, the two OPL2 of the SB Pro 1, OPL3 and OPL3 clones (OPL3-SAx, ESS ESFM)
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

- `/C` CMS sequence, for the SB 2.0 and Game Blaster, CMS at BLASTER A or the given port (`/C:220`). Runs on any card: a source it lacks gets a filler and its clock block stays silent, so MDFourier skips it
- `/K` keep the current mixer settings
- `/L` log to this file instead of the first free `MDF000.TXT` to `MDF999.TXT`
- `/M` MIDI sequence, recorded from the synth output. Mode `GM` (default), `GS`, `XG` or `MT32`, instrument set `GM` or `MT32`, and the MPU-401 port if not BLASTER P or 330: `/M:GS`, `/M:GS,MT32` for a GS synth's MT-32 map, `/M:XG,300`
- `/MT` the same as `/M:MT32`, for an MT-32, CM-32L or LAPC-I
- `/R` print the mixer settings and exit
- `/T` 30 s frame timing test without sound
- `/V` verbose on screen: BLASTER, mixer, DSP and IRQ details, which the log always has. On a Crystal CS4236/CS4237B codec (Orpheus II and other cards with one) also the codec's levels, as the card translated the SB mixer into them, and whether it is in SB or WSS mode
- `/W` 16-bit through a WSS codec: `AUTO`, `OFF` or set by hand. A Crystal CS4236/CS4237B codec plays it without `/W`, on BLASTER's IRQ and DMA

Every run also saves what it printed, with the `/V` details, the date, command line and `BLASTER`, to the first free `MDF000.TXT` to `MDF999.TXT`, or the `/L` file. It's kept in memory and written at exit, so the disk isn't used while the sequence plays.

The `BLASTER` variable is needed for PCM and the mixer. Exit codes, for batch files:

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

## Current targets / audio cards

After reading https://nerdlypleasures.blogspot.com/2018/01/opl23-frequency-1hz-ish-difference.html I went into having MDfourier detect and classify the chip using a 6khz tone. The current MDfourier source code can ID and display this.

The values below were measured with MDFourier on real hardware. With `-j` it measures each clock tone with a **1/16 Hz FFT** and peak interpolation, then compares the blocks on 1 Hz bins, as with `-z`. The interpolation was validated against a synthetic **6002.30 Hz** tone.

| Card | FM Chip | Tone | Estimated Clock |
|---|---|---:|---:|
| Sound Blaster 2.0 CT1350B | OPL2 | 6002.3139 Hz | 49717.8503 Hz |
| Sound Blaster 16 CT1740 | OPL3 | 6003.2374 Hz | 49725.4998 Hz |
| Yamaha Audician 32 Plus | OPL3-SAx | 5978.3547 Hz | 49519.3937 Hz |
| Compaq ES1869 | ESS ESFM | 5991.0690 Hz | 49624.7075 Hz |

The Orpheus II (CS4237B) plays SB Pro stereo with left and right swapped against an SB16 and an OPL3-SAx, with or without the silent byte before the transfer. MDF records it as the card plays it. Its 16-bit stereo, played through the codec, and its FM come out in order in the same take.

Measured so far, with the findings in the manual: Sound Blaster 2.0 CT1350B with CMS, Sound Blaster Pro 1 CT1330A, SB16 CT1740, SB16 Vibra CT2960, Audician 32 Plus, Compaq ES1869, Orpheus II and SB Live! SB0100; for MIDI, the MT-32, SC-55, SC-88 and MU2000EX. Still to test: ESS Solo-1, Montego II (Vortex 2), Audigy 2 ZS and CMI8738.

## MIDI

`/M` doesn't touch the sound card: MDF only sends MIDI, and the synth line out is recorded. Pick the mode the synth plays natively, the profile tells the synth by its tuning:

- **GM synths**: `/M`. A Yamaha MU2000EX plays XG as GM, `/M` and `/M:XG` come out the same
- **Roland GS (SC-55, SC-88)**: `/M:GS`. An SC-88 after a GM reset plays 5 cents flat with poor stereo separation
- **MT-32, CM-32L, LAPC-I**: `/MT`. A GS synth plays the same sequence from its MT-32 map with `/M:GS,MT32`

Profiles: `DOS: MIDI GM` for the GM set, `DOS: MIDI MT-32` for the MT-32 set.

Compare takes made in the same mode only: a synth can tune and sound differently in each. In the wrong mode a synth ignores the reset and the capture means nothing.

## MDFourier

MDFourier's description and analysis tools are available here:

http://junkerhq.net/MDFourier

## Build / testing

Builds with the **Open Watcom compiler** and `wmake`, using the **16-bit tools**. The `MAKEFILE` uses the medium memory model: the code is over 64 KB with CMS.

Needs a 386DX-33 with cache or faster, with the CPU caches enabled: the main sequence ran on a **386DX-33 with 64 KB of cache**. Developed and tested on machines ranging from a **486 DX2 through Pentium III**.

## Thanks

- h0laPlaneta for helping a lot in acquiring the hardware
- Paco MSX for helping us acquire the hardware
- Chris from Displaced Gamers for testing
- Omar Lira for first testing the SB Pro

## AI assistance

Some of the code and documentation is written after learning using Claude. I am not an expert in DOS programming, amd I have learned a lot over the past months while writting this.

I take the time to read, review and understand every change, rewrite and restructure all the code when needed, and test it on real hardware. My aim is not speed, but understanding and results that are as correct as I can make them.
