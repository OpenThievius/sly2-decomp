#include "types.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
#include "ps2inline.h"
#include "vu0inline.h"
#include "so.h"
#include "ro.h"
#include "xf.h"

#ifdef __mips__
extern char B_003E12D4;
#else
#define B_003E12D4 (*(char *)&B_003DD490.field_0x3E44)
#endif
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
void *PvAllocSlotheapImpl(void *);
}

/* Gives an object with the flag bits 32 or 33 shared render options: those an ancestor already has, or new ones made at the first
   object up the chain, itself included, that has no parent or has 1 in bits 20 to 23 of grfso. Then grows the light radius (bit 32) and
   the shadow radius (bit 33) to reach this object. */
extern "C" void func_001F2500(SO *pso)
{
    if (pso->field_0xD0 & (0x3UL << 32)) {
        SO *psoWalk = pso;
        RO *pro = pso->field_0x134;
        while (pro == 0) {
            SO *psoParent = psoWalk->psoParent;
            u64 grfso = 0;
            if (psoParent != 0) {
                grfso = psoWalk->grfso;
            }
            if (psoParent == 0 || (((s32)grfso << 8) >> 28) == 1) {
                RO *proNew = (RO *)PvAllocSlotheapImpl(&B_003E12D4);
                psoWalk->field_0x134 = proNew;
                pso->field_0x134 = proNew;
                proNew->ppos = &psoWalk->pxfRoot->matWorld.row[3];
                pso->field_0x134->count += 1;
                pso->field_0x134->sShadow = pso->field_0x13C;
                pso->field_0x134->psoOwner = pso;
                if (psoWalk == pso) {
                    goto done;
                }
                pro = pso->field_0x134;
                break;
            }
            psoWalk = psoParent;
            pro = psoWalk->field_0x134;
            if (pro != 0) {
                pso->field_0x134 = pro;
            }
        }
        pro->count += 1;
done:
        QW world = PosLoWorld(pso);
        RO *proShared = pso->field_0x134;
        QW offset = VectorSub(world, *proShared->ppos);
        QW squared = SquaredLength(offset);
        QW root = SqrtX(squared);
        float reach = pso->globset.radius + LaneX(root);
        if (pso->field_0xD0 & (1UL << 32)) {
            if (proShared->uLight < reach) {
                proShared->uLight = reach;
            }
        }
        if (pso->field_0xD0 & (1UL << 33)) {
            if (pso->field_0x134->radiusShadow < reach) {
                pso->field_0x134->radiusShadow = reach;
            }
        }
    }
}
