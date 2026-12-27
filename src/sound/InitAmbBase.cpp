// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "basicvptr.h"
extern "C" {
extern u8 D_002D9D00[]; /* AMB's vtable: the class has no constructor of its own in source */

AMB *InitAmbBase(AMB *pamb)
{
    pamb->dle.next = 0;
    pamb->dle.prev = 0;
    ((BASICVPTR *)pamb)->vtable = D_002D9D00;
    pamb->volume = 1.0f;
    pamb->volAudible = 1.0f;
    pamb->lmMin = AMB_DEFAULT_LM_MIN;
    pamb->lmMax = AMB_DEFAULT_LM_MAX;
    return pamb;
}
}
