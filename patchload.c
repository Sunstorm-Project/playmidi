/* patchload.c — stubbed for Solaris (no FM/GUS synth hardware) */
#include "playmidi.h"
extern int patchloaded[256], fmloaded[256];

int gus_load(int patch) {
    (void)patch;
    return 0;
}

void loadfm(void) {
    /* no FM synth on Solaris */
}
