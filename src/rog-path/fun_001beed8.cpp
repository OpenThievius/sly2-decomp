// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "jt.h"
#include "swfind.h"
extern "C" {
extern SW B_003DD490;
PO *PpoSwFocusBase(SW *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
}

/* for a JT focus, its binoculars' object (BINOC::so) is taken instead */
static inline LO *Redirect(PO *focus)
{
    if (focus != 0) {
        if (FIsBasicDerivedFrom(focus, CID_JT) != 0)
            return (LO *)((JT *)focus)->psoBinoc;
    }
    return focus;
}

extern "C" void *func_001BEED8(int oid)
{
    LO *plo;
    switch (oid) {
    case 0x2AE: {
        PO *focus = PpoSwFocusBase(&B_003DD490);
        LO *ploContext = Redirect(focus);
        plo = PloFindSwObject_thunk(&B_003DD490, 1, oid, ploContext);
        break;
    }
    case 0x2AF:
        plo = PloFindSwObject_thunk(&B_003DD490, 1, 0x2AF, PpoSwFocusBase(&B_003DD490));
        break;
    default:
        plo = PloFindSwObject_thunk(&B_003DD490, 0x405, oid, 0);
        break;
    }
    return plo;
}
