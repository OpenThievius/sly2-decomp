/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
#include "jt.h"
struct VOLUME;
extern "C" {
extern const float D_FLT_002C3D90;
extern const float D_FLT_002C3D94;
void GetJtFocusScore(JT *, STEPGUARD *, STEPGUARD **, float *, float *);
u64 GrfsgsFromSgs(int);
s32 FIsGuardInSgs(struct STEPGUARD *pguard, s32 sgs);
struct GOAL *FindStepGoal(struct STEPGUARD *pguard, s32 type);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int FVolumeContainsPoint(VOLUME *, QW);
struct LO;
s128 PosLoWorld(LO *plo);
}
struct LM;
int FCheckLm(LM *, float);
extern "C" int GetGuardAlertOfJt(STEPGUARD *pguard, JT *pjt, float *pscore)
{
    float distance;
    float dz;
    GetJtFocusScore(pjt, pguard, &pjt->field_0x10DC, &distance, &dz);
    if (pscore != 0)
        *pscore = distance;
    if ((pguard->grfsgs & GrfsgsFromSgs(1)) == 0) {
        if (pguard->field_0x364 != 0 && pjt->field_0x10F0 != 0) {
            BASIC *pheld;
            if (FIsGuardInSgs(pguard, 0x1D)) {
                pheld = pguard->pbasicAlert;
            } else if (FIsGuardInSgs(pguard, 5)) {
                pheld = (BASIC *)((GOALHIT *)FindStepGoal(pguard, GOALCID_HitA1))->args.arg;
            } else if (FIsGuardInSgs(pguard, 6)) {
                pheld = (BASIC *)((GOALHIT *)FindStepGoal(pguard, GOALCID_HitA2))->args.arg;
            } else if (FIsGuardInSgs(pguard, 0x17)) {
                pheld = ((GOALGRAB *)FindStepGoal(pguard, GOALCID_Grab))->psoHeld;
                if (pheld == pjt)
                    *pscore = *pscore + D_FLT_002C3D90;
            } else {
                pheld = 0;
            }
            if (pheld != 0) {
                if (pheld == pjt)
                    return 4;
                if (FIsBasicDerivedFrom(pheld, CID_JT))
                    return 4;
            }
        }
        LO *pvolume;
        if (pguard == pjt->field_0x10DC && pjt->focusKind == 3)
            pvolume = pguard->field_0x3F8;
        else
            pvolume = pguard->field_0x3F4;
        if (pvolume != 0 && ((int)(pvolume->grfo >> 60) & 1) != 0) {
            if (FVolumeContainsPoint((VOLUME *)pvolume, PosLoWorld(pjt)))
                return 3;
        }
    }
    LM *plm = FIsGuardInSgs(pguard, 0x17) ? &pguard->field_0x368 : &pguard->field_0x370;
    if (distance <= pguard->field_0x378 * D_FLT_002C3D94 && FCheckLm(plm, dz) && pguard->field_0x364 != 0)
        return 2;
    if (distance <= pguard->field_0x388) {
        if (!FCheckLm(&pguard->field_0x380, dz))
            return 0;
        if (pguard->field_0x37C != 0)
            return 1;
    }
    return 0;
}
