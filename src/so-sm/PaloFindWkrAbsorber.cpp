// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "so.h"
extern "C" {
s32 GrficFromAlo(LO *, s32);

LO *PaloFindWkrAbsorber(LO *palo, s32 grftak) {
    for (; palo != 0; palo = palo->psoParent) {
        if (GrficFromAlo(palo, grftak) != 0)
            return palo;
    }
    return 0;
}

}
