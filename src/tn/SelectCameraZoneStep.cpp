// SPDX-License-Identifier: GPL-3.0-or-later
#include "tn.h"

#define MAX_CAMERA_STEPS 4

/* one camera step of a tunnel, 0x90 bytes: the first word is the class it applies to */
struct Step { s32 classId; u8 unknown_0x4[0xC]; QW unknown_0x10[8]; };
extern "C" void ClearCameraZoneStep(TN *);
extern Step D_002C4120; // the default step

// Makes the step of a class the current one, adding it as a copy of the last step (or the default) while there is room. Once the
// steps are fixed, an unknown class gets the first one.
extern "C" void SelectCameraZoneStep(TN *tn, int classId)
{
    ClearCameraZoneStep(tn);
    if (tn->cstep < MAX_CAMERA_STEPS) {
        for (int index = 0; index < tn->cstep; index++) {
            if (((Step *)tn->pstep)[index].classId == classId) {
                tn->pstepCurrent = &((Step *)tn->pstep)[index];
                return;
            }
        }
        Step *steps = (Step *)tn->pstep;
        if (tn->fStepsFixed != 0) {
            tn->pstepCurrent = steps;
            return;
        }
        Step *added = &steps[tn->cstep++];
        tn->pstepCurrent = added;
        if (tn->cstep >= 2)
            *added = steps[tn->cstep - 2];
        else
            *added = D_002C4120;
        ((Step *)tn->pstepCurrent)->classId = classId;
    }
}
