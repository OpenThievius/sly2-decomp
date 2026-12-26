// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" int func_0020A7E0(ALERT *);
int func_00176060(GOALNOTICE *obj)
{
    int result;
    if (obj->field_0x40) {
        result = 0;
    } else {
        STEPGUARD *parent = (STEPGUARD *)obj->pstep;
        if (parent->field_0x3D4)
            result = 0;
        else
            result = func_0020A7E0(parent->palert);
    }
    return result;
}
