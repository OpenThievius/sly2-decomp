// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goals.h"
#include "so.h"
#include "phys.h"
#include "crv.h"
#include "step.h"
#include "link.h"
#include "pathzone.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "vectorquad.h"

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
MATRIX4 *PmatLoWorld(LO *plo);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
MATRIX3Q LoadRotateMatrixRad(QW, float);
void MeasureCrv(CRV *pcrv);
PATHZONE *GoalPartnerFollow_PpathzoneTarget(GOALPARTNERFOLLOW *pgoal);
int FFindPathzoneCrv(PATHZONE *, QW, QW, CRV *);
void GoalFollowCrv_SetCrv(GOALFOLLOWCRV *goal, CRV *crv, int reverse);
extern QW g_2a2dc0;
}

extern "C" void GoalPartnerFollow_UpdateFollowCrv(GOALPARTNERFOLLOW *pgoal)
{
    MATRIX3Q mat;
    VECTORQUAD posTarget;
    pgoal->posHome = PosLoWorld(pgoal->ploLeader);
    if (FIsBasicDerivedFrom(pgoal->ploLeader, 0x33)) {
        STEP *pstepLeader = (STEP *)pgoal->ploLeader;
        mat = LoadRotateMatrixRad(g_2a2dc0, pstepLeader->radHeading);
        VECTORQUAD scale;
        scale.q = VectorFromFloat(-pgoal->field_0x68);
        posTarget.q = ScaleAddX(pgoal->posHome, TransformVector(pstepLeader->velGoal, mat.row[0], mat.row[1], mat.row[2]), scale.q);
    } else {
        mat = *(const MATRIX3Q *)PmatLoWorld((LO *)pgoal->ploLeader);
        QW posLeader = pgoal->posHome;
        VectorHolder scale = VectorHolderLoadWord((u32 *)&pgoal->field_0x68);
        posTarget.q = ScaleAddXScaleFirst(posLeader, pgoal->ploLeader->GetVelocityVec(), scale.m_q);
    }
    posTarget.q = VectorAdd(posTarget.q, TransformVector(pgoal->offset, mat.row[0], mat.row[1], mat.row[2]));
    STEP *pstep = pgoal->pstep;
    CRV *pcrv = (CRV *)pstep->pcrv;
    LINK *plink = 0;
    if (pstep->pphys)
        plink = pstep->pphys->plink;
    PATHZONE *pzone = 0;
    if (plink)
        pzone = plink->zone;
    QW posSelf = PosLoWorld(pstep);
    if (!pzone) {
        pcrv->ccv = 2;
        pcrv->apos[0] = posSelf;
        pcrv->apos[1] = posTarget.q;
        MeasureCrv(pcrv);
    } else if (GoalPartnerFollow_PpathzoneTarget(pgoal) != pzone) {
        FFindPathzoneCrv(pzone, posSelf, posSelf, pcrv);
    } else {
        if (!FFindPathzoneCrv(pzone, posSelf, posTarget.q, pcrv))
            FFindPathzoneCrv(pzone, posSelf, posSelf, pcrv);
    }
    GoalFollowCrv_SetCrv((GOALFOLLOWCRV *)pgoal->pgoalChild, pcrv, 0);
}
