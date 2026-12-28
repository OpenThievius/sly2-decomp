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
s128 PosLoWorld(LO *plo);
MATRIX3Q LoadRotateMatrixRad(QW, float);
QW ConvertAloPos(LO *from, LO *to, QW position);
void PredictXfTransform(void *pxfFirst, void *pxfLast, float dt, float *pmat, float *pmatRate);
void FindClosestPointOnSegment(QW pos, QW lineStart, QW lineEnd, QW *closestOut, float *parameterOut, float *distanceOut);
LO *PloFindSwObjectByClass(SW *psw, int grffso, int cid, LO *ploContext);
float RadNormalize__Ff(float);
float atan2f(float, float);
extern QW g_2a2dc0;
#ifdef __mips__
extern TGTXFM *g_sw_dlTarget;
#else
#include "sw.h"
extern SW g_sw;
#define g_sw_dlTarget (*(TGTXFM **)&g_sw.dlTarget)
#endif
extern SW g_sw;
extern float D_002BF4B8;
}

// Picks an attack's target among those with one of grf's flags, within radMax of the heading: the one whose movement over dt passes
// closest (under 300) to the point *poffset reaches ahead of the player; one with a class 0x33 object counts as closer (D_002BF4B8
// is negative). pvecDir gets the way to it.
extern "C" void ChooseJtAttackTarget__FP2JTiP6VECTORffPP6TARGETT2(JT *jt, int grf, QW *poffset, float radHeading, float dt, TARGET **pptarget, QW *pvecDir, float radMax)
{
    MATRIX3Q heading;
    VECTORQUAD posLead, dposOffset, posAim, posAimOrigin, posTarget;
    MATRIX4 pred;
    VECTORQUAD vecBest;
    TGTXFM *ptgtxfmBest = 0;
    float sBest = 300.0f;
    {
        MATRIX3Q matRotate = LoadRotateMatrixRad(g_2a2dc0, radHeading);
        VECTOR vecUnused;
        heading.row[0] = matRotate.row[0];
        heading.row[2] = matRotate.row[2];
        heading.row[1] = matRotate.row[1];
    }
    QW posJt = PosLoWorld(jt);
    {
        VectorHolder scale = VectorHolderMoveFloat(dt);
        posLead.q = ScaleAddXScaleFirst(posJt, jt->GetVelocityVec(), scale.m_q);
    }
    dposOffset.q = ConvertAloPos(jt, 0, *poffset);
    posAim.q = VectorAdd(TransformVector(*poffset, heading.row[0], heading.row[1], heading.row[2]), posLead.q);
    posAimOrigin.q = VectorSub(posAim.q, dposOffset.q);
    for (TGTXFM *ptgtxfm = g_sw_dlTarget; ptgtxfm; ptgtxfm = (TGTXFM *)ptgtxfm->dleList.next) {
        if (!(ptgtxfm->grf & grf))
            continue;
        struct { MATRIX4 local; float closest[2]; } m;
        posTarget.q = PosLoWorld(ptgtxfm);
        void *xf = ptgtxfm->Slot32(&m.local);
        PredictXfTransform(xf, 0, dt, pred.mat[0], 0);
        QW posTargetLead = TransformPoint(m.local.row[3], pred.row[0], pred.row[1], pred.row[2], pred.row[3]);
        FindClosestPointOnSegment(posAim.q, posTarget.q, posTargetLead, 0, &m.closest[0], &m.closest[1]);
        if (PloFindSwObjectByClass(&g_sw, 3, 0x33, ptgtxfm))
            m.closest[1] += D_002BF4B8;
        if (m.closest[1] < sBest) {
            VECTORQUAD dpos;
            QW posTargetCopy = posTarget.q;
            dpos.q = VectorSub(posTargetCopy, PosLoWorld(jt));
            float rel = RadNormalize__Ff(atan2f(dpos.v.y, dpos.v.x) - radHeading);
            if (radMax < __builtin_fabsf(rel))
                continue;
            ptgtxfmBest = ptgtxfm;
            vecBest.q = VectorSub(pred.row[3], posLead.q);
            sBest = m.closest[1];
        }
    }
    *pptarget = (TARGET *)(void *)ptgtxfmBest;
    *pvecDir = vecBest.q;
}
