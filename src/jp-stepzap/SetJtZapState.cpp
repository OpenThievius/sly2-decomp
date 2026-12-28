// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "sly.h"
#include "cm.h"
#include "jtzap.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "clock.h"
#include "joy.h"
#include "vectorquad.h"
#include "clq.h"
#include "types.h"

#define SINGLE_MAX 3.4028235e38f
#define PI 3.1415927f

// the parts of Sly this reads: two objects whose transforms carry a glow color
struct GLOWXF { char pad[0x20]; VECTOR rgba; };
struct GLOWSO { char pad[0x60]; GLOWXF *pxf; };
struct GLOWLO { char pad[0xA8]; GLOWSO *pso; };
struct SLYGLOW { char pad[0x19B8]; GLOWLO *aplo[2]; };

extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
s128 PosLoWorld(LO *plo);
float RadYawSo(SO *pso);
float atan2f(float, float);
struct STEP;
void SetStepRadTarget(STEP *pstep, float rad);
void SetStepRadTargetDir(STEP *pstep, QW delta);
struct SO;
void MarkSoOxaDirty(SO *pso);
void RetractAsegaHandle(ASEGA **ppasega);
void RetractSmaRef(SMA **ppsma);
void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
void ReplaceSma(SM *psm, ALO *paloRoot, int oidInitial, int grfapl, SMA **ppsma);
extern VECTOR D_002BFA00;
extern VECTOR D_002BFA10;
extern CLQ D_002BFA20;
extern LM g_2bbb60;
extern QW g_2a2dd0;
extern CM g_cm;
}
float RadNormalize(float);

static inline float Quadratic(CLQ *pcoeffs, float u)
{
    return pcoeffs->g0 + u * (pcoeffs->g1 + u * pcoeffs->g2);
}

static inline float GLimitLm(LM *plm, float g)
{
    float gMin = plm->gMin;
    float gMax = plm->gMax;
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}
void FixStepAngularVelocity(STEP *);

extern "C" void SetJtZapState(JTZAP *pzap, int state)
{
    VECTORQUAD vel;
    ASEG *paseg;
    int grf;
    int stateOld = pzap->state;

    if (state == stateOld)
        return;

    switch (stateOld) {
    case -1:
        if (FIsBasicDerivedFrom(pzap->pjt, CID_SLY)) {
            SLYGLOW *psly = (SLYGLOW *)pzap->pjt;
            psly->aplo[0]->pso->pxf->rgba = D_002BFA00;
            psly->aplo[1]->pso->pxf->rgba = D_002BFA00;
        }
        pzap->pjt->Slot91();
        {
            VECTOR *pvel = (VECTOR *)&pzap->pjt->velGoal;
            pvel->z = 0.0f;
            pvel->y = 0.0f;
            pvel->x = 0.0f;
        }
        pzap->pjt->magnet.field_0x0 = 0;
        pzap->tFlash = SINGLE_MAX;
        break;
    case 3:
    case 10:
        if (FIsBasicDerivedFrom(pzap->pjt, CID_SLY)) {
            VECTOR *prgba = &((SLYGLOW *)pzap->pjt)->aplo[0]->pso->pxf->rgba;
            prgba->z = 0.0f;
            prgba->y = 0.0f;
            prgba->x = 0.0f;
        }
        break;
    }

    paseg = 0;
    grf = 1;
    switch (state) {
    case -1:
        if (FIsBasicDerivedFrom(pzap->pjt, CID_SLY)) {
            SLYGLOW *psly = (SLYGLOW *)pzap->pjt;
            VECTOR *prgba = &psly->aplo[0]->pso->pxf->rgba;
            prgba->z = 0.0f;
            prgba->y = 0.0f;
            prgba->x = 0.0f;
            prgba = &psly->aplo[1]->pso->pxf->rgba;
            prgba->z = 0.0f;
            prgba->y = 0.0f;
            prgba->x = 0.0f;
        }
        pzap->pjt->magnet.field_0x0 = 1;
        pzap->tFlash = g_2dded0.t;
        break;
    case 8: {
        QW velNow = pzap->pjt->GetVelocityVec();
        if (-250.0f < LaneXMoved(DotProduct(velNow, pzap->pjt->matHeading.row[0]))) {
            state = 9;
        } else {
            vel.q = pzap->pjt->GetVelocityVec();
            float speed = LaneXMoved(SqrtX(SquaredLengthXy(vel.q)));
            float clamped = GLimitLm(&g_2bbb60, Quadratic(&D_002BFA20, speed));
            SetStepRadTarget(pzap->pjt, pzap->pjt->radHeading +
                                            RadNormalize(atan2f(vel.v.y, vel.v.x) + PI - pzap->pjt->radHeading) * clamped);
            FixStepAngularVelocity(pzap->pjt);
        }
    }
    case 9:
        grf = 0x21;
        paseg = (ASEG *)pzap->aaseg[state];
        break;
    case 10:
        grf = 0x21;
        {
            QW posTarget = g_cm.mat.row[3];
            SetStepRadTargetDir(pzap->pjt, VectorSub(posTarget, PosLoWorld(pzap->pjt)));
        }
    case 3:
        paseg = (ASEG *)pzap->aaseg[state];
        if (FIsBasicDerivedFrom(pzap->pjt, CID_SLY))
            ((SLYGLOW *)pzap->pjt)->aplo[0]->pso->pxf->rgba = D_002BFA10;
        break;
    case 5:
    case 11:
        {
            QW posTarget = g_cm.mat.row[3];
            SetStepRadTargetDir(pzap->pjt, VectorSub(posTarget, PosLoWorld(pzap->pjt)));
        }
        if (state == 11)
            grf = 0x21;
        paseg = (ASEG *)pzap->aaseg[state];
        break;
    case 0:
    case 6:
    case 7:
        paseg = (ASEG *)pzap->aaseg[state];
        break;
    case 4:
    case 12:
        pzap->pjt->Slot36(g_2a2dd0);
        SetStepRadTarget(pzap->pjt, RadYawSo(pzap->pjt));
        if (state == 12)
            grf = 0x21;
        pzap->pjt->pjoy->radStick = pzap->pjt->radHeading;
        paseg = (ASEG *)pzap->aaseg[state];
        break;
    case 1:
    case 2:
        grf = 0;
        SetStepRadTarget(pzap->pjt, RadYawSo(pzap->pjt));
        pzap->pjt->pjoy->radStick = pzap->pjt->radHeading;
        paseg = (ASEG *)pzap->aaseg[state];
        break;
    }

    MarkSoOxaDirty(pzap->pjt);
    pzap->state = state;
    pzap->tState = g_2dded0.t;
    if (state != -1) {
        if (paseg == 0)
            paseg = (ASEG *)pzap->aaseg[state < 8 ? 0 : 8];
        RetractAsegaHandle((ASEGA **)&pzap->pjt->field_0x1030);
        RetractSmaRef((SMA **)&pzap->pjt->field_0x1034);
        ApplyAsegToHandle(paseg, (ALO *)pzap->pjt, 0.0f, 1.0f, grf, (ASEGA **)&pzap->pjt->field_0x1030);
        ReplaceSma(0, (ALO *)pzap->pjt, -1, 0, (SMA **)&pzap->pjt->field_0x1034);
        pzap->pjt->Slot90();
    }
}
