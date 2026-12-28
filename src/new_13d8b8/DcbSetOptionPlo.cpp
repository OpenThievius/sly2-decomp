// SPDX-License-Identifier: GPL-3.0-or-later
#include "swfind.h"

extern "C" {
extern SW g_sw; /* the world */
void DcbSetOptionPlo(LO *plo, OPTSET *poptset) {
    *(LO **)((char *)plo + poptset->ib) = PloFindSwObject_thunk(&g_sw, 4, poptset->oid, plo);
}
}
