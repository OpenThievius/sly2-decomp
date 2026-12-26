#include "types.h"
#include "epsel.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
#ifdef __mips__
extern EPSEL *B_003E1C04;
#else
#define B_003E1C04 (*(EPSEL * *)&B_003DD490.ptarget)
#endif
void InitLo();
extern "C" void InitEpsel(EPSEL *self) {
    InitLo();
    self->episode = -1;
    self->episodeNext = -1;
    self->mode = -1;
    self->sub = -1;
    B_003E1C04 = self;
}
