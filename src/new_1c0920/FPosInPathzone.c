#include "m2c_macros.h"

void *PcgtPointInCgQuick(void *, QW, s32);

s32 FPosInPathzone(void *ppathzone, QW pos, s32 arg2) {
    return PcgtPointInCgQuick((char *)ppathzone + 0xE0, pos, arg2) != 0;
}
