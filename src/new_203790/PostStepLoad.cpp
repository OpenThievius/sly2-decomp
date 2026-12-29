// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "goals.h"
struct SO;
extern "C" void PostSoLoad(SO *pso);
struct CRV;
extern "C" CRV *PcrvNew(int oid, int ccv);
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
struct GEOM;
struct SO;
extern "C" GEOM *PpartFindAlo(SO *pso, int alo);
extern "C" void CloneStepHullGeom(STEP *pstep, GEOM *pgeomSource);
extern "C" void HideSoGeom(SO *pso, GEOM *pgeom);
extern "C" void GoalStack_AllocGoals(GOALSTACK *);
extern "C" void PostStepLoad(STEP *pstep)
{
    PostSoLoad(pstep);
    pstep->pcrv = PcrvNew(0x2C9, 0x10);
    SetXfKind(pstep, pstep->pxfLinear, 1);
    SetXfKind(pstep, pstep->pxfAngular, 1);
    if (pstep->keyHull != -1) {
        GEOM *pgeom = PpartFindAlo(pstep, pstep->keyHull);
        pstep->pasegDefault = pgeom;
        if (pgeom != 0) {
            CloneStepHullGeom(pstep, pgeom);
            HideSoGeom(pstep, (GEOM *)pstep->pasegDefault);
        }
    }
    GoalStack_AllocGoals(pstep->pgoalstack());
}
