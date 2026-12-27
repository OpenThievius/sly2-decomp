// SPDX-License-Identifier: GPL-3.0-or-later
#include "stgswitch.h"

extern "C" void AddStgSwitchClass(STGSWITCH *self, int cid, int field_0x4)
{
    int cclass = self->cclass;
    if (cclass < CSTGCLASS_MAX) {
        STGCLASS *pclass = self->aclass + cclass;
        self->cclass = cclass + 1;
        pclass->cid = cid;
        pclass->field_0x4 = field_0x4;
    }
}
