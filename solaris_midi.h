/*
 * solaris_midi.h — OSS soundcard.h compatibility for Solaris 7
 *
 * Replaces <sys/soundcard.h>, <linux/ultrasound.h>, and <awe_voice.h>
 * with a minimal implementation that sends raw MIDI bytes to the
 * bppmidi character device instead of the Linux OSS kernel sequencer.
 *
 * Only the external MIDI path is functional (-e mode).  All FM, GUS,
 * and AWE32 synth paths compile but are no-ops.
 */

#ifndef _SOLARIS_MIDI_H
#define _SOLARIS_MIDI_H

#include <sys/types.h>
#include <sys/time.h>
#include <unistd.h>

/* ------------------------------------------------------------------ */
/*  MIDI status bytes (same values as OSS)                             */
/* ------------------------------------------------------------------ */

#define MIDI_NOTEOFF        0x80
#define MIDI_NOTEON         0x90
#define MIDI_KEY_PRESSURE   0xA0
#define MIDI_CTL_CHANGE     0xB0
#define MIDI_PGM_CHANGE     0xC0
#define MIDI_CHN_PRESSURE   0xD0
#define MIDI_PITCH_BEND     0xE0
#define MIDI_SYSTEM_PREFIX  0xF0

/* ------------------------------------------------------------------ */
/*  Controller numbers                                                 */
/* ------------------------------------------------------------------ */

#define CTL_BANK_SELECT             0
#define CTL_MODWHEEL                1
#define CTL_BREATH                  2
#define CTL_FOOT                    4
#define CTL_PORTAMENTO_TIME         5
#define CTL_DATA_ENTRY              6
#define CTL_MAIN_VOLUME             7
#define CTL_BALANCE                 8
#define CTL_PAN                     10
#define CTL_EXPRESSION              11
#define CTL_GENERAL_PURPOSE1        16
#define CTL_GENERAL_PURPOSE2        17
#define CTL_GENERAL_PURPOSE3        18
#define CTL_GENERAL_PURPOSE4        19
#define CTL_DAMPER_PEDAL            0x40
#define CTL_SUSTAIN                 0x40
#define CTL_HOLD                    0x40
#define CTL_PORTAMENTO              0x41
#define CTL_SOSTENUTO               0x42
#define CTL_SOFT_PEDAL              0x43
#define CTL_HOLD2                   0x45
#define CTL_GENERAL_PURPOSE5        0x50
#define CTL_GENERAL_PURPOSE6        0x51
#define CTL_GENERAL_PURPOSE7        0x52
#define CTL_GENERAL_PURPOSE8        0x53
#define CTL_EXT_EFF_DEPTH           0x5B
#define CTL_TREMOLO_DEPTH           0x5C
#define CTL_CHORUS_DEPTH            0x5D
#define CTL_DETUNE_DEPTH            0x5E
#define CTL_CELESTE_DEPTH           0x5E
#define CTL_PHASER_DEPTH            0x5F
#define CTL_DATA_INCREMENT          0x60
#define CTL_DATA_DECREMENT          0x61
#define CTL_NONREG_PARM_NUM_LSB     0x62
#define CTL_NONREG_PARM_NUM_MSB     0x63
#define CTL_REGIST_PARM_NUM_LSB     0x64
#define CTL_REGIST_PARM_NUM_MSB     0x65

/* ------------------------------------------------------------------ */
/*  Synth types (for struct synth_info — unused but must compile)       */
/* ------------------------------------------------------------------ */

#define SYNTH_TYPE_FM           0
#define SYNTH_TYPE_SAMPLE       1
#define SAMPLE_TYPE_GUS         1
#define SAMPLE_TYPE_AWE32       2
#define FM_PATCH                0x01
#define OPL3_PATCH              0x03
#define SEQ_VOLMODE             0x0100
#define VOL_METHOD_LINEAR       1

/* ------------------------------------------------------------------ */
/*  Stub ioctl numbers (never actually called on Solaris)               */
/* ------------------------------------------------------------------ */

#define SNDCTL_SEQ_RESET        0
#define SNDCTL_SEQ_NRSYNTHS     1
#define SNDCTL_SYNTH_INFO       2
#define SNDCTL_SEQ_NRMIDIS      3
#define SNDCTL_FM_4OP_ENABLE    4
#define SNDCTL_SEQ_SYNC         5
#define SNDCTL_SEQ_RESETSAMPLES 6

/* ------------------------------------------------------------------ */
/*  Minimal structs                                                    */
/* ------------------------------------------------------------------ */

struct synth_info {
    int device;
    int synth_type;
    int synth_subtype;
    int nr_voices;
    char name[32];
};

struct sbi_instrument {
    int device;
    int channel;
    int key;
    unsigned char operators[32];
};

/* ------------------------------------------------------------------ */
/*  Sequencer buffer macros — raw MIDI byte buffering                  */
/* ------------------------------------------------------------------ */

/*
 * Unlike the OSS sequencer which uses 4-byte event packets, our
 * buffer stores raw MIDI bytes that go directly to the bppmidi device.
 */

#define SEQ_DEFINEBUF(size) \
    unsigned char _seqbuf[size]; \
    int _seqbuflen = (size); \
    int _seqbufptr = 0

#define SEQ_USE_EXTBUF() \
    extern unsigned char _seqbuf[]; \
    extern int _seqbuflen; \
    extern int _seqbufptr

extern void seqbuf_dump(void);

#define SEQ_MIDIOUT(dev, byte) \
    do { \
        _seqbuf[_seqbufptr++] = (unsigned char)(byte); \
        if (_seqbufptr >= _seqbuflen) seqbuf_dump(); \
    } while (0)

#define SEQ_DUMPBUF() seqbuf_dump()

/* ------------------------------------------------------------------ */
/*  Timing — gettimeofday-based delay                                  */
/* ------------------------------------------------------------------ */

/*
 * OSS SEQ_WAIT_TIME inserts a timer event that the kernel sequencer
 * uses to delay playback.  On Solaris, we do the delay in userspace.
 * Ticks are in centiseconds (1/100 sec).
 */

extern struct timeval _solaris_midi_start;

#define SEQ_START_TIMER() \
    gettimeofday(&_solaris_midi_start, NULL)

#define SEQ_WAIT_TIME(ticks) \
    do { \
        struct timeval _now, _target; \
        long _elapsed_centiseconds; \
        long _delay_microseconds; \
        seqbuf_dump(); \
        _target.tv_sec = _solaris_midi_start.tv_sec + ((ticks) / 100); \
        _target.tv_usec = _solaris_midi_start.tv_usec + \
                          ((ticks) % 100) * 10000; \
        if (_target.tv_usec >= 1000000) { \
            _target.tv_sec++; \
            _target.tv_usec -= 1000000; \
        } \
        gettimeofday(&_now, NULL); \
        _delay_microseconds = \
            (_target.tv_sec - _now.tv_sec) * 1000000 + \
            (_target.tv_usec - _now.tv_usec); \
        if (_delay_microseconds > 0 && _delay_microseconds < 10000000) \
            usleep((unsigned int)_delay_microseconds); \
    } while (0)

/* ------------------------------------------------------------------ */
/*  Synth-specific macros — no-ops (external MIDI only)                */
/* ------------------------------------------------------------------ */

#define SEQ_START_NOTE(dev, voice, note, vel) \
    do { (void)(dev); (void)(voice); (void)(note); (void)(vel); } while (0)
#define SEQ_STOP_NOTE(dev, voice, note, vel) \
    do { (void)(dev); (void)(voice); (void)(note); (void)(vel); } while (0)
#define SEQ_SET_PATCH(dev, voice, pgm) \
    do { (void)(dev); (void)(voice); (void)(pgm); } while (0)
#define SEQ_BENDER(dev, voice, val) \
    do { (void)(dev); (void)(voice); (void)(val); } while (0)
#define SEQ_BENDER_RANGE(dev, voice, range) \
    do { (void)(dev); (void)(voice); (void)(range); } while (0)
#define SEQ_CONTROL(dev, voice, ctl, val) \
    do { (void)(dev); (void)(voice); (void)(ctl); (void)(val); } while (0)
#define SEQ_KEY_PRESSURE(dev, voice, note, vel) \
    do { (void)(dev); (void)(voice); (void)(note); (void)(vel); } while (0)
#define SEQ_WRPATCH(patch, size) \
    do { (void)(patch); (void)(size); } while (0)

/* AWE32-specific — all no-ops */
#define AWE_SET_CHANNEL_MODE(dev, mode)     do { (void)(dev); (void)(mode); } while (0)
#define AWE_DRUM_CHANNELS(dev, mask)        do { (void)(dev); (void)(mask); } while (0)
#define AWE_TERMINATE_ALL(dev)              do { (void)(dev); } while (0)
#define AWE_KEY_PRESSURE(dev, ch, note, vel) do { (void)(dev); (void)(ch); (void)(note); (void)(vel); } while (0)
#define AWE_CHN_PRESSURE(dev, ch, vel)      do { (void)(dev); (void)(ch); (void)(vel); } while (0)

/* ------------------------------------------------------------------ */
/*  Default device — points to bppmidi character device                */
/* ------------------------------------------------------------------ */

#define MIDI_DEFAULT_DEV    0
#define DEFAULT_FM_MODE     0

#endif /* _SOLARIS_MIDI_H */
