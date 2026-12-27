#include "types.h"
#include "epsel.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
#ifdef __mips__
extern EPSEL *B_003E1C04;
#else
#define B_003E1C04 B_003DD490.pepsel
#endif
void InitLo();
extern "C" void InitEpsel(EPSEL *pepsel) {
    InitLo();
    pepsel->episode = -1;
    pepsel->episodeNext = -1;
    pepsel->mode = -1;
    pepsel->sub = -1;
    B_003E1C04 = pepsel;
}
