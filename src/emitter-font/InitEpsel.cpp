#include "types.h"
#include "epsel.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
#ifdef __mips__
extern EPSEL *B_003E1C04;
#else
#define B_003E1C04 g_sw.pepsel
#endif
struct LO;
extern "C" void InitLo(LO *);
extern "C" void InitEpsel(EPSEL *pepsel) {
    InitLo((LO *)pepsel);
    pepsel->episode = -1;
    pepsel->episodeNext = -1;
    pepsel->mode = -1;
    pepsel->sub = -1;
    B_003E1C04 = pepsel;
}
