// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"
extern "C" {
s32 FSoDescendsFrom(struct ATTACHPT *, s32);

s32 func_00184380(struct LIFTPT *plift, struct ATTACHPT *pattach) {
    if (pattach->member.field_0x14 != plift->oidLast) {
        return 1;
    }
    return FSoDescendsFrom(pattach, plift->field_0x180);
}
}
