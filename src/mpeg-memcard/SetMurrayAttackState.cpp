// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "joy.h"
#include "asega.h"
#include "clock.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "murray.h"

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
float RadNormalize__Ff(float);
float atan2f(float, float);
void RetractAsegaHandle(ASEGA **);
void RetractSmaRef(void *);
void SetStepRadTarget(STEP *, float);
void FixStepAngularVelocity__FP4STEP(STEP *);
void ApplyAsegToHandle(ASEG *, LO *, float, float, int, void *);
float *PeaFindAsegLabel(ASEG *, int);
void func_00131A90(ASEGA *, float);
struct SO;
ASEGCHN *PchnFindAseg(ASEG *paseg, SO *pso, int dof, int fStripOnly);
void func_001431D0(JT *);
extern const float RO_002C09F0;
extern QW g_2a2dd0;
}

extern "C" void SetMurrayAttackState(MURRAY *murray, int attack)
{
    if (attack == murray->field_0x1810)
        return;
    murray->field_0x1810 = attack;
    murray->tAttackState = g_2dded0.t;
    if (attack == -1)
        return;
    murray->fCanChain = 0;
    murray->field_0x1818 = 0;
    murray->field_0x181C = 0;
    if (murray->field_0x190C != 0)
        RetractAsegaHandle(&murray->field_0x190C);
    ASEG *paseg = murray->apasegAttack[attack];
    LO *ptarget = (LO *)murray->field_0x10DC;
    murray->velGoal = g_2a2dd0;
    if (ptarget != 0 && murray->focusKind >= 2 && !(murray->pjoy->grfbtn & JOYBTN_R1)) {
        QW posTarget = PosLoWorld(ptarget);
        QW offset = VectorSub(posTarget, PosLoWorld(murray));
        float rad = atan2f(LaneYInGeneralRegister(offset), LaneX(offset));
        if (__builtin_fabsf(RadNormalize__Ff(rad - murray->radHeading)) < RO_002C09F0) {
            SetStepRadTarget(murray, rad);
            FixStepAngularVelocity__FP4STEP(murray);
        }
    }
    float tLabel = 0.0f;
    RetractSmaRef(&murray->field_0x1034);
    ApplyAsegToHandle(paseg, murray, 0.0f, 1.0f, 1, &murray->field_0x1030);
    if (paseg != 0) {
        float *plabel = PeaFindAsegLabel(paseg, 0x1AC);
        if (plabel != 0)
            tLabel = *plabel;
    }
    if (tLabel != 0.0f) {
        ASEGA *pasega = (ASEGA *)murray->field_0x1030;
        func_00131A90(pasega, g_2dded0.t + tLabel / pasega->svtLocal);
    }
    ASEGA *pasegaRun = (ASEGA *)murray->field_0x1030;
    if (pasegaRun != 0) {
        ASEGCHN *pchn = PchnFindAseg(pasegaRun->paseg, murray, 1, 1);
        if (pchn != 0) {
            VECTOR posStart, posEnd;
            pchn->panim->GetValues(0.0f, 0.0f, &posStart.x, 0);
            pchn->panim->GetValues(((ASEGA *)murray->field_0x1030)->paseg->tLength, 0.0f, &posEnd.x, 0);
            QW posWorld = PosLoWorld(murray);
            MATRIX3Q *pmat = &murray->matHeading;
            QW travel = TransformVector(VectorSub(*(QW *)&posEnd, *(QW *)&posStart), pmat->row[0], pmat->row[1], pmat->row[2]);
            murray->field_0x1830 = VectorAdd(posWorld, travel);
        } else {
            murray->field_0x1830 = PosLoWorld(murray);
        }
    }
    func_001431D0(murray);
}
