#include "m2c_macros.h"

void *PcgtPointInCgQuick(void *, QW, s32);

/* fAnyLeaf goes to PcgtPointInCgQuick: nonzero takes any leaf region of the grid, zero only those marked 0x4000 */
s32 FPosInPathzone(void *ppathzone, QW pos, s32 fAnyLeaf) {
    return PcgtPointInCgQuick((char *)ppathzone + 0xE0, pos, fAnyLeaf) != 0;
}
