#include "sly2.h"
#include "sly.h"
#include "vectorquad.h"
#include "new_204250_api.h"
#include "asegbl.h"
#include "gmath.h"
extern "C" void ReblendAsegbl(ASEGBL *pasegbl);
void FixStepAngularVelocity(STEP *pstep);
extern "C" void ChooseJtAttackTarget__FP2JTiP6VECTORffPP6TARGETT2(JT *, int, QW *, float, float, TARGET **, QW *, float);
extern "C" char D_002BF4C0[];
// The cane sweep: looks for a target, blends the two sweep animations by its height and, in state 0, turns to it.
extern "C" void ChooseJtSweepTarget__FP2JTP2BLP6ASEGBL(SLY *pjt, BL *pbl, ASEGBL *pasegbl)
{
    struct { VECTORQUAD vecDir; TARGET *ptarget; } found;
    float radMax = pjt->jts == 0 ? 3.15f : 1.6f;
    ChooseJtAttackTarget__FP2JTiP6VECTORffPP6TARGETT2(pjt, 2, (QW *)D_002BF4C0, pjt->radHeading, 0.15f, &found.ptarget, &found.vecDir.q, radMax);
    float blend;
    if (found.ptarget != 0)
        blend = GLimit((found.vecDir.v.z - -50.0f) * (1.0f / 110.0f), 0.0f, 1.0f);
    else
        blend = 1.0f;
    pbl->aw[3] = blend;
    pbl->aw[0] = 1.0f - blend;
    ReblendAsegbl(pasegbl);
    pjt->ptarget = found.ptarget;
    if (found.ptarget != 0 && pjt->jts == 0) {
        SetStepRadTargetDir(pjt, found.vecDir.q);
        FixStepAngularVelocity(pjt);
    }
}
