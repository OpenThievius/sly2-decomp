// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "jt.h"
extern "C" {
extern SW B_003DD490;
PO *PpoSwFocusBase(SW *);
int FIsBasicDerivedFrom(void *, int);
void *PloFindSwObject_thunk(SW *, int, int, void *);
}

static inline void *Redirect(PO *focus)
{
    if (focus != 0) {
        if (FIsBasicDerivedFrom(focus, 0x34) != 0)
            return ((JT *)focus)->psoBinoc;
    }
    return focus;
}

void *func_001BEED8(int oid)
{
    void *plo;
    switch (oid) {
    case 0x2AE: {
        PO *focus = PpoSwFocusBase(&B_003DD490);
        void *target = Redirect(focus);
        plo = PloFindSwObject_thunk(&B_003DD490, 1, oid, target);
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
