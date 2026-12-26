// SPDX-License-Identifier: GPL-3.0-or-later
#include "tn.h"
#include "tnfn.h"

#define MAX_CAMERA_STEPS 4

extern "C" void ClearCameraZoneStep(TN *);
extern TNFN D_002C4120; // the default step

// Makes the step of a class the current one, adding it as a copy of the last step (or the default) while there is room. Once the
// steps are fixed, an unknown class gets the first one.
extern "C" void SelectCameraZoneStep(TN *tn, int classId)
{
    ClearCameraZoneStep(tn);
    if (tn->cstep < MAX_CAMERA_STEPS) {
        for (int index = 0; index < tn->cstep; index++) {
            if (((TNFN *)tn->pstep)[index].cid == classId) {
                tn->pstepCurrent = &((TNFN *)tn->pstep)[index];
                return;
            }
        }
        TNFN *steps = (TNFN *)tn->pstep;
        if (tn->fStepsFixed != 0) {
            tn->pstepCurrent = steps;
            return;
        }
        TNFN *added = &steps[tn->cstep++];
        tn->pstepCurrent = added;
        if (tn->cstep >= 2)
            *added = steps[tn->cstep - 2];
        else
            *added = D_002C4120;
        ((TNFN *)tn->pstepCurrent)->cid = classId;
    }
}
