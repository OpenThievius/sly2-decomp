// SPDX-License-Identifier: GPL-3.0-or-later
#include "swfind.h"

extern "C" {
extern SW B_003DD490; /* the world */
void DcbSetOptionPlo(LO *plo, OPTSET *poptset) {
    *(LO **)((char *)plo + poptset->ib) = PloFindSwObject_thunk(&B_003DD490, 4, poptset->oid, plo);
}
}
