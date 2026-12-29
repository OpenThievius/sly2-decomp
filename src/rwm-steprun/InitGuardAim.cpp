// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "guard.h"
extern "C" void InitLo(LO *);
extern "C" void ResetAnimref(struct ANIMREF *ref, struct STEPGUARD *pguard);
extern "C" const float RO_FLT_002A88C8;
extern "C" void InitGuardAim(AIMSTATE *paim) {
    InitLo(paim);
    paim->field_0x50 = 0;
    paim->field_0x54 = 300.0f;
    paim->field_0x58 = -5000.0f;
    paim->field_0x5C = 5000.0f;
    paim->field_0x60 = 0.2f;
    paim->field_0x64 = 0.5f;
    paim->radLimit = 0.17453295f;
    paim->field_0xA8 = 1;
    paim->oidA = -1;
    paim->oidB = -1;
    paim->oidLabel = -1;
    paim->field_0x6C = RO_FLT_002A88C8;
    ResetAnimref(&paim->animref, paim->pguard);
}
