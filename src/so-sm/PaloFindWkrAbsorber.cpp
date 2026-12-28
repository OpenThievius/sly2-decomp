// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "so.h"
extern "C" {
s32 GrficFromAlo(SO *palo, s32 grftak);

LO *PaloFindWkrAbsorber(LO *palo, s32 grftak) {
    for (; palo != 0; palo = palo->psoParent) {
        if (GrficFromAlo((SO *)palo, grftak) != 0)
            return palo;
    }
    return 0;
}

}
