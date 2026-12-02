#include "types.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
struct Epsel { u8 unknown_0x0[0x110]; int f110; int f114; int f118; int f11C; int f120; };
#ifdef __mips__
extern Epsel *B_003E1C04;
#else
#define B_003E1C04 (*(Epsel * *)&B_003DD490.ptarget)
#endif
void InitLo();
extern "C" void InitEpsel(Epsel *self) {
    InitLo();
    self->f110 = -1;
    self->f114 = -1;
    self->f11C = -1;
    self->f120 = -1;
    B_003E1C04 = self;
}
