/*
 * playmidi_solaris.c — Solaris-specific replacements for playmidi.c
 *
 * Provides:
 *   - Unix socket connection to bppmidi daemon
 *   - synth_setup() that forces external MIDI mode
 *   - seqbuf_dump() that writes raw MIDI bytes to socket
 *   - Timing state for SEQ_WAIT_TIME
 */

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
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

int solaris_open_midi(const char *socket_path)
{
    struct sockaddr_un server_address;
    int socket_fd;

    /* Try Unix socket first (bppmidi daemon) */
    socket_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("socket");
        return -1;
    }

    memset(&server_address, 0, sizeof(server_address));
    server_address.sun_family = AF_UNIX;
    strncpy(server_address.sun_path, socket_path,
        sizeof(server_address.sun_path) - 1);

    if (connect(socket_fd, (struct sockaddr *)&server_address,
        sizeof(server_address)) < 0) {
        /* Fall back to opening as a regular device */
        close(socket_fd);
        socket_fd = open(socket_path, O_WRONLY, 0);
        if (socket_fd < 0) {
            fprintf(stderr, "playmidi: cannot connect to %s: %s\n",
                socket_path, strerror(errno));
            return -1;
        }
    }

    return socket_fd;
}
