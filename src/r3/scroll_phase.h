#ifndef R3_SCROLL_PHASE_H
#define R3_SCROLL_PHASE_H

#include "../types.h"

/* The scanline table follows the phase accumulators in this word buffer. */
static void add_scroll_phase(Sint16 *words, Uint32 increment) {
    Uint32 phase = ((Uint32)(Uint16)words[1] << 16) | (Uint16)words[0];
    phase += increment;
    words[0] = (Sint16)phase;
    words[1] = (Sint16)(phase >> 16);
}

#endif
