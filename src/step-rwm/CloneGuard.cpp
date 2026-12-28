// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
#include "so.h"
extern "C" {
void CloneStep(STEP *pstep, STEP *pstepSource);
struct GUARDHEADING;
struct STEP;
void SetGuardHeadingStepClone(struct GUARDHEADING *pheading, struct STEP *pstep);
void CloneGuardAnimrefs(STEPGUARD *);
void CloneGuard(STEPGUARD *pguard, STEPGUARD *psource) {
    SENSOR *psensor = pguard->psensor;
    CloneStep(pguard, psource);
    SetGuardHeadingStepClone(&pguard->heading, pguard);
    pguard->psensor = psensor;
    psensor->Slot41((SO *)psource->psensor);
    CloneGuardAnimrefs(pguard);
}
}
