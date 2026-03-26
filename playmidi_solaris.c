/*
 * playmidi_solaris.c — Solaris-specific replacements for playmidi.c
 *
 * Provides:
 *   - Open bppmidi character device (/dev/bppmidi0)
 *   - synth_setup() that forces external MIDI mode
 *   - seqbuf_dump() that writes raw MIDI bytes to device
 *   - Timing state for SEQ_WAIT_TIME
 */

#include <sys/types.h>
#include <sys/time.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include "playmidi.h"

/* Global timing reference for SEQ_WAIT_TIME macro */
struct timeval _solaris_midi_start;

SEQ_USE_EXTBUF();
extern int seqfd;

int solaris_open_midi(const char *device_path)
{
    int device_fd;

    device_fd = open(device_path, O_WRONLY, 0);
    if (device_fd < 0) {
        fprintf(stderr, "playmidi: cannot open %s: %s\n",
            device_path, strerror(errno));
        return -1;
    }

    return device_fd;
}
