// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "vu0inline.h"
#include "jt.h"
#include "asega.h"
#include "xf.h"
#include "phys.h"
#include "clock.h"
#include "carrypart.h"
#include "matrix3q.h"
extern "C" {
void ReleaseAct(int *);
float TFindAsegLabel__FP4ASEG3OID(ASEG *, int);
struct ALO;
void PredictAsegEffect(ASEG *paseg, ALO *paloRoot, float t, float svt, XF *pxfLeaf, XF *pxfBasis, MATRIX4 *pmat, MATRIX4 *pmatRate);
struct LO;
s128 PosLoWorld(LO *plo);
QW *VectorAssign_1CCC88(QW *, QW) asm("__as__6VECTORG9VU_VECTOR");
CARRYANCHOR *PloFindCarryAnchor(JT *pjt, LO *ploContext);
struct LO;
struct MATRIX4;
MATRIX4 ConvertAloMat(LO *paloFrom, LO *paloTo, MATRIX4 *pmat);
MATRIX4 InvertMatrix4Affine(MATRIX4 *);
struct LO;
void AttachLo(LO *plo, LO *ploParent, int grf);
float DtSolveJumpLaunch(QW, QW, float, float, float, float);
void SetAsegaSpeed(ASEGA *, float);
QW ConvertXfPos(XF *pxfFrom, XF *pxfTo, QW pos);
QW ConvertXfVec(XF *pxfFrom, XF *pxfTo, QW vec);
struct ACTVAL;
ACTVAL *CreateXfActval(float tGoal, ALO *palo, XF *pxf, int priority, QW posGoal, QW velGoal);
MATRIX3 *ConvertXfMat(MATRIX3 *pmatConverted, XF *pxfFrom, XF *pxfTo, const MATRIX3Q *pmat);
struct MATRIX3;
QW DecomposeRotateMatrixEuler(MATRIX3 *pmat);
struct ACT1;
ACT1 *CreateXfAct1(ALO *palo, XF *pxf, int priority, int xfk, int mode, QW posTarget);
void SetSoNoXpsAll(SO *, int);
extern QW g_dvGravityDefault;
extern float g_2c1ef0;
}
MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);

// The rotation rows from *pmat, the translation from pos.
static inline void LoadMatrix4(MATRIX4 *pm, QW pos, MATRIX3Q *pmat)
{
    VectorAssign_1CCC88(&pm->row[3], pos);
    *(MATRIX3Q *)pm = *pmat;
}

/* Launches pso to arrive where the current animation has it at the label 0x1C7, slowing the animation if the jump takes longer */
extern "C" void Carry_LaunchObject(CARRYPART *pcarry, SO *pso)
{
    MATRIX4 matTarget;
    MATRIX4 matEffect;
    MATRIX4 matAlo;
    MATRIX4 matLaunch;
    ReleaseAct((int *)&pcarry->act94);
    ReleaseAct((int *)&pcarry->act98);
    ReleaseAct((int *)&pcarry->act9C);
    ASEGA *pasega = (ASEGA *)pcarry->pjt->field_0x1030;
    ASEG *paseg = pasega->paseg;
    float tLabel = TFindAsegLabel__FP4ASEG3OID(paseg, 0x1C7);
    float dtLabel = (tLabel - pasega->tLocal) / pasega->svtLocal;
    SO *psoSource = (SO *)pcarry->source;
    XF *pxfSource = (XF *)psoSource->Slot32(&matTarget);
    PredictAsegEffect(paseg, (ALO *)pcarry->pjt, tLabel, 0.0f, pxfSource, pcarry->pjt->pxfRoot, &matEffect, 0);
    MATRIX4 *pmatAlo = &matAlo;
    JT *pjt = pcarry->pjt;
    LoadMatrix4(pmatAlo, PosLoWorld(pjt), &pjt->matHeading);
    matAlo.mat[2][3] = 0.0f;
    matAlo.mat[1][3] = 0.0f;
    matAlo.mat[0][3] = 0.0f;
    pmatAlo->mat[3][3] = 1.0f;
    matLaunch = *pmatAlo * matEffect * matTarget;
    SO *panchor = (SO *)PloFindCarryAnchor(pcarry->pjt, pso);
    if (panchor) {
        MATRIX4 matAnchor;
        matAnchor = ConvertAloMat(0, pso, panchor->PmatWorld());
        matLaunch = matLaunch * InvertMatrix4Affine(&matAnchor);
    }
    AttachLo(pso, 0, 0xF);
    QW dvGravity = *(pso->pphys ? &pso->pphys->dvGravity : &g_dvGravityDefault);
    QW posLaunch = matLaunch.row[3];
    QW dpos = VectorSub(posLaunch, PosLoWorld(pso));
    float dt = DtSolveJumpLaunch(dpos, dvGravity, g_2c1ef0, -g_2c1ef0, 1.0f, -1.0f);
    dt = dtLabel >? dt;
    SetAsegaSpeed(pasega, dtLabel / dt);
    dtLabel = dt;
    float rdt = 1.0f / dtLabel;
    QW velStart = BlendX(VectorHolderFromFloat(rdt).m_q, dpos, VectorHolderFromFloat(dtLabel * -0.5f).m_q, dvGravity);
    QW vEnd = BlendX(VectorHolderFromFloat(rdt).m_q, dpos, VectorHolderFromFloat(dtLabel * 0.5f).m_q, dvGravity);
    pso->Slot35(velStart);
    float tDone = g_2dded0.t + dtLabel;
    QW pos = ConvertXfPos(0, pso->pxfLinear->pxfParent, matLaunch.row[3]);
    QW vel = ConvertXfVec(0, pso->pxfLinear->pxfParent, vEnd);
    pcarry->act94 = CreateXfActval(tDone, (ALO *)pso, pso->pxfLinear, 5, pos, vel);
    MATRIX3Q matRot;
    MATRIX3Q converted;
    ConvertXfMat((MATRIX3 *)&converted, 0, pso->pxfAngular->pxfParent, (const MATRIX3Q *)&matLaunch);
    matRot = converted;
    pcarry->act9C = CreateXfAct1((ALO *)pso, pso->pxfAngular, 5, 9, 2, DecomposeRotateMatrixEuler((MATRIX3 *)&matRot));
    if (pso->pxfAngular->pactFirst == pcarry->act9C)
        pso->pxfAngular->tArrive = tDone;
    SetSoNoXpsAll(pso, 1);
}
