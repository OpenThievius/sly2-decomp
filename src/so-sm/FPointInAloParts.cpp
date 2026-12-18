// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct ALOBJ { char pad[0x70]; QW pos; };
struct PART { ALOBJ *palo; int unk4; float radius; int unkc; unsigned long grf; char pad[0x74 - 0x18]; void *pcbsp; char pad2[0xB0 - 0x78]; };
struct ALO { char pad[0xE0]; int cpart; PART *aparts; };
extern "C" int PcgtPointInCbspQuick__FP4CBSPP6VECTOR(void *, int, QW);

int FPointInAloParts(ALO *palo, QW pos)
{
    for (int ipart = 0; ipart < palo->cpart; ipart++) {
        PART *ppart = &palo->aparts[ipart];
        unsigned long grf = ppart->grf;
        if ((grf & 0x4000000000000UL) != 0) continue;
        if ((grf & 0x2000000000000UL) != 0) {
            float radius = ppart->radius;
            float distanceSquared = LaneX(SquaredLength(VectorSub(pos, ppart->palo->pos)));
            int inside = distanceSquared < radius * radius;
            if (inside) return 1;
        }
        if (ppart->pcbsp != 0) {
            if (PcgtPointInCbspQuick__FP4CBSPP6VECTOR(ppart->pcbsp, 0x7FFFFFFF, pos) != 0) return 1;
        }
    }
    return 0;
}
