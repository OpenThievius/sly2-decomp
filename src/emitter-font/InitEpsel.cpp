#include "types.h"
#include "epsel.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
#ifdef __mips__
extern EPSEL *g_sw_pepsel;
#else
#define g_sw_pepsel g_sw.pepsel
#endif
struct LO;
extern "C" void InitLo(LO *);
extern "C" void InitEpsel(EPSEL *pepsel) {
    InitLo((LO *)pepsel);
    pepsel->episode = -1;
    pepsel->episodeNext = -1;
    pepsel->mode = -1;
    pepsel->sub = -1;
    g_sw_pepsel = pepsel;
}
