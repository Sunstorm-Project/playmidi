/*
 * mt32_tables.c — defines mt32pgm[128] and n_freq[128] referenced by
 * emumidi.c (declared extern in emumidi.h) but not shipped as a source
 * file in Sunstorm-Project/playmidi.  Upstream Nathan Laredo playmidi
 * carried these in historical `mt32pgm.h` / `nrfreq.h` headers that
 * appear to have been dropped.
 *
 * n_freq[]  — GUS-native note-frequency table used for pitch-bend
 *             scaling.  Filled with a standard equal-temperament MIDI
 *             table (A4 = 440 Hz) expressed in mHz so integer arithmetic
 *             works: n_freq[note] ≈ 440000 * 2^((note-69)/12).  Degraded
 *             pitch-bend resolution if wrong, but playback still works.
 * mt32pgm[] — GM-to-MT-32 program map, only consulted when the user
 *             passes `-M` to enable MT-32 emulation.  Identity map gives
 *             pass-through behavior (GM patch N → MT-32 patch N); this
 *             is harmless for the common (non-MT-32) case, and for the
 *             MT-32 case it at least links cleanly.
 */
#include <math.h>

int mt32pgm[128] = {
      0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15,
     16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
     32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
     48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63,
     64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
     80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95,
     96, 97, 98, 99,100,101,102,103,104,105,106,107,108,109,110,111,
    112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127
};

/* Equal-temperament frequencies in millihertz, A4 = 440 Hz = 440000 mHz.
 * Generated: n_freq[n] = round(8175.799 * 2^(n/12)) — starts at C-1. */
unsigned int n_freq[128] = {
      8176,   8662,   9177,   9723,  10301,  10913,  11562,  12250,
     12978,  13750,  14568,  15434,  16352,  17324,  18354,  19445,
     20602,  21827,  23125,  24500,  25957,  27500,  29135,  30868,
     32703,  34648,  36708,  38891,  41203,  43654,  46249,  48999,
     51913,  55000,  58270,  61735,  65406,  69296,  73416,  77782,
     82407,  87307,  92499,  97999, 103826, 110000, 116541, 123471,
    130813, 138591, 146832, 155563, 164814, 174614, 184997, 195998,
    207652, 220000, 233082, 246942, 261626, 277183, 293665, 311127,
    329628, 349228, 369994, 391995, 415305, 440000, 466164, 493883,
    523251, 554365, 587330, 622254, 659255, 698456, 739989, 783991,
    830609, 880000, 932328, 987767,1046502,1108731,1174659,1244508,
   1318510,1396913,1479978,1567982,1661219,1760000,1864655,1975533,
   2093005,2217461,2349318,2489016,2637020,2793826,2959955,3135963,
   3322438,3520000,3729310,3951066,4186009,4434922,4698636,4978032,
   5274041,5587652,5919911,6271927,6644875,7040000,7458620,7902133,
   8372018,8869844,9397273,9956063,10548082,11175303,11839822,12543854
};
