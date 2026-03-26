#define RELEASE "Playmidi 2.4 (Solaris/bppmidi)"

/************************************************************************
   playmidi.h  -- patched for Solaris 7 bppmidi adapter
 *************************************************************************/

/* Default: external MIDI via bppmidi daemon socket */
#define DEFAULT_MIDI_DEV	0
#define PERCUSSION	0x0200
#define DEFAULT_PLAYBACK_MODE	PLAY_MIDI
#define PLAY_MIDI	1
#define MAX_CARDS	5
#define FM_DEFAULT_MODE	0
#define PATCH_PATH1	"/dev/null"
#define PATCH_PATH2	"/dev/null"
#define SEQUENCERBLOCKSIZE 128
#define MAXTRKS		128
#define SEQUENCER_DEV	"/tmp/bppmidi.sock"
#define O3MELODIC	"/dev/null"
#define O3DRUMS		"/dev/null"
#define SBMELODIC	"/dev/null"
#define SBDRUMS		"/dev/null"
#define ISPERC(x)	(perc & (1 << x))
#define ISGUS(x)	(play_gus & (1 << x))
#define ISFM(x)		(play_fm & (1 << x))
#define ISMIDI(x)	(play_ext & (1 << x))
#define ISAWE(x)	(play_awe & (1 << x))
#define ISPLAYING(x)	(chanmask & (1 << x))
#define NO_EXIT		100

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "solaris_midi.h"

struct chanstate {
    int program;
    int bender;
    int oldbend;
    int bender_range;
    int oldrange;
    int controller[255];
    int pressure;
};

struct voicestate {
    int note;
    int channel;
    int timestamp;
    int dead;
};

/* Non-standard MIDI file formats */
#define RIFF			0x52494646
#define CTMF			0x43544d46
/* Standard MIDI file format definitions */
#define MThd			0x4d546864
#define MTrk			0x4d54726b
#define	meta_event		0xff
#define	sequence_number 	0x00
#define	text_event		0x01
#define copyright_notice 	0x02
#define sequence_name    	0x03
#define instrument_name 	0x04
#define lyric	        	0x05
#define marker			0x06
#define	cue_point		0x07
#define channel_prefix		0x20
#define	end_of_track		0x2f
#define	set_tempo		0x51
#define	smpte_offset		0x54
#define	time_signature		0x58
#define	key_signature		0x59
#define	sequencer_specific	0x74

struct miditrack {
   unsigned char *data;
   unsigned long int length;
   unsigned long int index;
   unsigned long int ticks;
   unsigned char running_st;
};
