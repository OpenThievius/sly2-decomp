// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
/* the object in GUARDHEADING::field_0x0, class unknown, and the one virtual called here */
struct XPSVT { u8 unknown_0x0[0x60]; short delta; short index; int (*fn)(void *); };
struct XPSOBJ { u8 unknown_0x0[0xC]; XPSVT *vptr; };
#include "stepguard.h"
extern "C" u64 GrfsgsFromSgs(int);
extern "C" int GrfStepCustomXps(STEP *pstep);

extern "C" int GrfGuardCustomXps(STEPGUARD *pguard)
{
    if (pguard->grfsgs & GrfsgsFromSgs(0x14))
        return 1;
    u64 mask = GrfsgsFromSgs(0x12) | GrfsgsFromSgs(0x13) | GrfsgsFromSgs(0x16);
    if (pguard->grfsgs & mask)
        return 0;
    XPSOBJ *pobj = (XPSOBJ *)pguard->heading.field_0x0;
    if (pobj != 0)
        return pobj->vptr->fn((char *)pobj + pobj->vptr->delta);
    return GrfStepCustomXps(pguard);
}
