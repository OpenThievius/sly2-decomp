// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "jt.h"
#include "so.h"
#include "sw.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "vectorquad.h"
#include "targetlist.h"

extern "C" {
QW PosLoWorld(LO *);
MATRIX3Q LoadRotateMatrixRad(QW, float);
QW ConvertAloPos(LO *, int, QW);
void PredictXfTransform(void *, void *, float, MATRIX4 *, void *);
void FindClosestPointOnSegment(QW, QW, QW, void *, float *, float *);
LO *PloFindSwObjectByClass(SW *, unsigned, int, LO *);
float RadNormalize__Ff(float);
float atan2f(float, float);
extern QW g_2a2dc0;
#ifdef __mips__
extern TGTXFM *B_003E13B4;
#else
#include "sw.h"
extern SW B_003DD490;
#define B_003E13B4 (*(TGTXFM **)&B_003DD490.dlTarget)
#endif
extern SW B_003DD490;
extern float D_002BF4B8;
}

extern "C" void ChooseJtAttackTarget__FP2JTiP6VECTORffPP6TARGETT2(JT *jt, int grf, QW *poffset, float radHeading, float dt, TARGET **pptarget, QW *pvecDir, float radMax)
{
    MATRIX3Q heading;
    VECTORQUAD posLead, posConv, posAim, aimMinus, posTarget;
    MATRIX4 pred;
    VECTORQUAD outVec;
    TGTXFM *best = 0;
    float sBest = 300.0f;
    {
        MATRIX3Q matRotate = LoadRotateMatrixRad(g_2a2dc0, radHeading);
        VECTOR vecUnused; // frame: retail has 16 unread bytes after matRotate (0x100)
        heading.row[0] = matRotate.row[0];
        heading.row[2] = matRotate.row[2];
        heading.row[1] = matRotate.row[1];
    }
    QW posJt = PosLoWorld(jt);
    {
        VectorHolder scale = VectorHolderMoveFloat(dt);
        posLead.q = ScaleAddXScaleFirst(posJt, jt->GetVelocityVec(), scale.m_q);
    }
    posConv.q = ConvertAloPos(jt, 0, *poffset);
    posAim.q = VectorAdd(TransformVector(*poffset, heading.row[0], heading.row[1], heading.row[2]), posLead.q);
    aimMinus.q = VectorSub(posAim.q, posConv.q);
    for (TGTXFM *obj = B_003E13B4; obj; obj = (TGTXFM *)obj->dleList.next) {
        if (!(obj->grf & grf))
            continue;
        struct { MATRIX4 local; float closest[2]; } m;
        posTarget.q = PosLoWorld(obj);
        void *xf = obj->Slot32(&m.local);
        PredictXfTransform(xf, 0, dt, &pred, 0);
        QW posSub = TransformPoint(m.local.row[3], pred.row[0], pred.row[1], pred.row[2], pred.row[3]);
        FindClosestPointOnSegment(posAim.q, posTarget.q, posSub, 0, &m.closest[0], &m.closest[1]);
        if (PloFindSwObjectByClass(&B_003DD490, 3, 0x33, obj))
            m.closest[1] += D_002BF4B8;
        if (m.closest[1] < sBest) {
            VECTORQUAD dpos;
            QW posTargetCopy = posTarget.q;
            dpos.q = VectorSub(posTargetCopy, PosLoWorld(jt));
            float rel = RadNormalize__Ff(atan2f(dpos.v.y, dpos.v.x) - radHeading);
            if (radMax < __builtin_fabsf(rel))
                continue;
            best = obj;
            outVec.q = VectorSub(pred.row[3], posLead.q);
            sBest = m.closest[1];
        }
    }
    *pptarget = (TARGET *)(void *)best;
    *pvecDir = outVec.q;
}
