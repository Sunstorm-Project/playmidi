# playmidi

MIDI file player, patched for Solaris 7 with
parallel-port MIDI output through the bppmidi driver. The driver package
is available from the [sparchw MIDI release](https://github.com/Sunstorm-Project/sparchw/releases/tag/sparcmidi-1.1.1).

Based on playmidi 2.4 by Nathan Laredo (`laredo@gnu.org`).

## What changed

The Linux OSS `/dev/sequencer` layer has been replaced with raw MIDI
byte output to the bppmidi character device (`/dev/bppmidi0`):

- `solaris_midi.h` replaces `<sys/soundcard.h>` with raw MIDI byte
  buffering and `gettimeofday`-based timing
- `playmidi_solaris.c` opens the bppmidi device and writes raw bytes
- All FM/GUS/AWE32 synth paths are compiled as no-ops
- X11, GTK, and SVGAlib frontends removed (ncurses TUI only)

## Building

Native on Solaris:

```sh
make -f Makefile.solaris
```

Cross-compile (from sst-build-pipeline):

```sh
make -f Makefile.solaris CC=sparc-sun-solaris2.7-gcc \
    CFLAGS="--sysroot=/opt/sysroot-build -mcpu=v7" \
    LDFLAGS="--sysroot=/opt/sysroot-build"
```

Or install via [spm](https://github.com/Sunstorm-Project/spm):

```sh
spm install SSTpmidi
```

## Usage

With the bppmidi driver loaded (`modload /usr/kernel/drv/bppmidi`):

```sh
playmidi song.mid
```

## License

GPL-2.0 (see [COPYING](COPYING))
