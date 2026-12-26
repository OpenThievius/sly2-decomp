// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "xf.h"
#include "vectorquad.h"
#include "lo.h"
#include "asega.h"
#include "carrypart.h"
extern "C" {
QW PosLoWorld(void *);
void FindCrvClosestPointFromS(void *, QW, float, int, QW *, int, int, float *);
MATRIX4 InvertMatrix4Affine(MATRIX4 *);
MATRIX4 __ml__FRC7MATRIX4T0(const MATRIX4 &, const MATRIX4 &);
QW ConvertAloPos(void *, void *, QW);
float Carry_SDistStartCurves(void *, float);
float Carry_SDistEndCurves(void *, float);
void MinimizeRange__FPFPvf_fPvffffPfT6(float (*)(void *, float), void *, float *, float *, float, float, float, float);
void func_001CC1F8(CARRYPART *, QW, float *, int, float);
void func_001CC168(CARRYPART *, QW, float *, int, float);
MATRIX4 ConvertXfMat(void *, void *, QW *);
QW DecomposeRotateMatrixEuler(QW *);
void func_0012D108(void *, QW);
void SeekAsega(void *, int, float, float);
void ReblendAsegbl(void *);
void SetStepRadTargetDir(void *, QW);
void FixStepAngularVelocity__FP4STEP(void *);
}

extern "C" void func_001CC2E8(CARRYPART *carry)
{
    if (carry->state == -1)
        return;
    VECTORQUAD posTarget;
    QW rot[3];
    switch (carry->field_0x90) {
    case 0: {
        LO *crv = carry->plo;
        FindCrvClosestPointFromS(crv, PosLoWorld(carry->pjt), carry->sPath, 0, &posTarget.q, 0, 0, &carry->sPath);
        break;
    }
    case 1:
        posTarget.q = PosLoWorld(carry->ploAnchor);
        break;
    case 2: {
        MATRIX4 mat;
        LO *target = carry->ploAnchor;
        mat = __ml__FRC7MATRIX4T0(*target->PmatWorld(), InvertMatrix4Affine(&carry->matBase));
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
    probe.pcarry = carry;
    QW posLocal = ConvertAloPos(0, carry->pjt, posTarget.q);
    QW squared = DotProductXy(posLocal, posLocal);
    flat.q = posLocal;
    QW root = SqrtX(squared);
    flat.v.y = 0.0f;
    *(u32 *)&flat.v.x = VectorWordX(root);
    probe.posFlat = ConvertAloPos(carry->pjt, 0, flat.q);
    float u, sdist, gblend;
    if (carry->field_0x90 == 2) {
        MinimizeRange__FPFPvf_fPvffffPfT6(Carry_SDistEndCurves, &probe, &u, &sdist, 0.5f, 0.1f, 0.0f, 1.0f);
        func_001CC1F8(carry, probe.posFlat, &gblend, 0, u);
        QW rot2[3];
        MATRIX4 inParent = ConvertXfMat(0, carry->pxfSource->pxfParent, rot);
        rot2[0] = inParent.row[0];
        rot2[1] = inParent.row[1];
        rot2[2] = inParent.row[2];
        func_0012D108(carry->actLook, DecomposeRotateMatrixEuler(rot2));
    } else {
        MinimizeRange__FPFPvf_fPvffffPfT6(Carry_SDistStartCurves, &probe, &u, &sdist, 0.5f, 0.1f, 0.0f, 1.0f);
        func_001CC168(carry, probe.posFlat, &gblend, 0, u);
    }
    SeekAsega(*(void **)carry->ppasega, 0, u * ((ASEG *)carry->pasegbl)->tLength, 0.0f);
    carry->ablend[1].g = gblend;
    carry->ablend[0].g = 1.0f - gblend;
    ReblendAsegbl(carry->pasegbl);
    QW target = posTarget.q;
    QW posJt = PosLoWorld(carry->pjt);
    SetStepRadTargetDir(carry->pjt, VectorSub(target, posJt));
    FixStepAngularVelocity__FP4STEP(carry->pjt);
}
