// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
#include "sly2.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "xf.h"
#include "vectorquad.h"
#include "lo.h"
#include "asega.h"
#include "carrypart.h"
#include "carrythrow.h"
#include "types.h"
struct ASEGBL;
struct LOOKATGOAL;
struct CONSTR;
extern "C" {
s128 PosLoWorld(LO *plo);
void FindCrvClosestPointFromS(CRV *pcrv, QW pos, float s, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
MATRIX4 InvertMatrix4Affine(MATRIX4 *);
MATRIX4 __ml__FRC7MATRIX4T0(const MATRIX4 &, const MATRIX4 &);
QW ConvertAloPos(LO *from, LO *to, QW position);
float Carry_SDistStartCurves(void *, float);
float Carry_SDistEndCurves(void *, float);
void MinimizeRange__FPFPvf_fPvffffPfT6(float (*)(void *, float), void *, float *, float *, float, float, float, float);
void Carry_ClosestPointOnEndCurves(CARRYPART *pcarry, float u, QW pos, float *pu, float *ps);
void Carry_ClosestPointOnStartCurves(CARRYPART *, QW, float *, int, float);
MATRIX3 *ConvertXfMat(MATRIX3 *pmatConverted, XF *pxfFrom, XF *pxfTo, const MATRIX3Q *pmat);
QW DecomposeRotateMatrixEuler(MATRIX3 *pmat);
void SetAct1Target(LOOKATGOAL *plookat, QW pos);
void SeekAsega(ASEGA *, int, float, float);
void ReblendAsegbl(ASEGBL *pasegbl);
void SetStepRadTargetDir(STEP *pstep, QW delta);
void FixStepAngularVelocity__FP4STEP(void *);
}

/* The reach's update: aims the two animations at the target, picks how far along their curves and how to weigh them, and turns the player toward it */
extern "C" void Carry_UpdateReach(CARRYPART *pcarry)
{
    if (pcarry->state == CARRYTHROWS_Nil)
        return;
    VECTORQUAD posTarget;
    QW rot[3];
    switch (pcarry->kind) {
    case CARRYKIND_CURVE: {
        LO *pcrv = pcarry->plo;
        FindCrvClosestPointFromS((CRV *)pcrv, PosLoWorld((LO *)pcarry->pjt), pcarry->sPath, 0, &posTarget.q, 0, 0, &pcarry->sPath);
        break;
    }
    case CARRYKIND_OBJECT:
        posTarget.q = PosLoWorld(pcarry->ploAnchor);
        break;
    case CARRYKIND_ANCHOR: {
        MATRIX4 mat;
        LO *ploTarget = pcarry->ploAnchor;
        mat = __ml__FRC7MATRIX4T0(*ploTarget->PmatWorld(), InvertMatrix4Affine(&pcarry->matBase));
        posTarget.q = mat.row[3];
        QW *rows = mat.row;
        rot[0] = rows[0];
        rot[1] = rows[1];
        rot[2] = rows[2];
        break;
    }
    }
    CARRYPROBE probe;
    VECTORQUAD flat;
    probe.pcarry = pcarry;
    QW posLocal = ConvertAloPos(0, pcarry->pjt, posTarget.q);
    QW squared = DotProductXy(posLocal, posLocal);
    flat.q = posLocal;
    QW root = SqrtX(squared);
    flat.v.y = 0.0f;
    *(u32 *)&flat.v.x = VectorWordX(root);
    probe.posFlat = ConvertAloPos(pcarry->pjt, 0, flat.q);
    float u, sDist, gBlend;
    if (pcarry->kind == CARRYKIND_ANCHOR) {
        MinimizeRange__FPFPvf_fPvffffPfT6(Carry_SDistEndCurves, &probe, &u, &sDist, 0.5f, 0.1f, 0.0f, 1.0f);
        Carry_ClosestPointOnEndCurves(pcarry, u, probe.posFlat, &gBlend, 0);
        QW rot2[3];
        MATRIX3Q inParent;
        ConvertXfMat((MATRIX3 *)&inParent, 0, pcarry->pxfSource->pxfParent, (const MATRIX3Q *)rot);
        rot2[0] = inParent.row[0];
        rot2[1] = inParent.row[1];
        rot2[2] = inParent.row[2];
        SetAct1Target((LOOKATGOAL *)pcarry->actLook, DecomposeRotateMatrixEuler((MATRIX3 *)rot2));
    } else {
        MinimizeRange__FPFPvf_fPvffffPfT6(Carry_SDistStartCurves, &probe, &u, &sDist, 0.5f, 0.1f, 0.0f, 1.0f);
        Carry_ClosestPointOnStartCurves(pcarry, probe.posFlat, &gBlend, 0, u);
    }
    SeekAsega(*pcarry->ppasega, 0, u * ((ASEG *)pcarry->pasegbl)->tLength, 0.0f);
    pcarry->ablend[1].g = gBlend;
    pcarry->ablend[0].g = 1.0f - gBlend;
    ReblendAsegbl((ASEGBL *)pcarry->pasegbl);
    QW target = posTarget.q;
    QW posJt = PosLoWorld((LO *)pcarry->pjt);
    SetStepRadTargetDir(pcarry->pjt, VectorSub(target, posJt));
    FixStepAngularVelocity__FP4STEP(pcarry->pjt);
}
