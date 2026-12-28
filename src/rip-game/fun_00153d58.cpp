// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "lo.h"
#include "sw.h"
#define LO_FLAGS_IN_PLACE 1 /* grfSw holds the flags itself; else pgrfentry points at them */
#define LO_FLAG_UPDATED 2

extern "C" {
void InitXfm(LO *);
void SetAloFreezeMode(LO *plo, int freezeMode);
void func_00153D58(LO *object) {
    InitXfm(object);
    SetAloFreezeMode(object, 1);
    u32 flags = object->grfSw;
    if ((flags ^ LO_FLAGS_IN_PLACE) & LO_FLAGS_IN_PLACE) {
        object->pgrfentry->grf |= LO_FLAG_UPDATED;
        return;
    }
    object->grfSw = flags | LO_FLAG_UPDATED;
}
}
