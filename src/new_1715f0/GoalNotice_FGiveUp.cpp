// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" int func_0020A7E0(ALERT *);
extern "C" int GoalNotice_FGiveUp(GOALNOTICE *pnotice)
{
    int result;
    if (pnotice->field_0x40) {
        result = 0;
    } else {
        STEPGUARD *pguard = (STEPGUARD *)pnotice->pstep;
        if (pguard->field_0x3D4)
            result = 0;
        else
            result = func_0020A7E0(pguard->palert);
    }
    return result;
}
