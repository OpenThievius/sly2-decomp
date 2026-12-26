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
void func_0012E460(int *);
float TFindAsegLabel__FP4ASEG3OID(int, int);
void PredictAsegEffect(int, JT *, int, int, float, float, MATRIX4 *, int);
QW PosLoWorld(void *);
QW *VectorAssign_1CCC88(QW *, QW) asm("__as__6VECTORG9VU_VECTOR");
SO *func_001CCA40(JT *, SO *);
MATRIX4 ConvertAloMat(int, SO *, int);
MATRIX4 InvertMatrix4Affine(MATRIX4 *);
void func_001A58D0(SO *, int, int);
float DtSolveJumpLaunch(QW, QW, float, float, float, float);
void SetAsegaSpeed(ASEGA *, float);
QW ConvertXfPos(int, XF *, QW);
QW ConvertXfVec(int, XF *, QW);
int func_0012DE58(SO *, XF *, int, QW, QW, float);
MATRIX3Q ConvertXfMat(int, XF *, MATRIX4 *);
QW DecomposeRotateMatrixEuler(MATRIX3Q *);
int func_0012DC18(SO *, XF *, int, int, int, QW);
void SetSoNoXpsAll(SO *, int);
extern QW D_002C1EE0;
extern float g_2c1ef0;
}
MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);

// rotation rows from *pmat, translation pos
static inline void LoadMatrix4(MATRIX4 *pm, QW pos, MATRIX3Q *pmat)
{
    VectorAssign_1CCC88(&pm->row[3], pos);
    *(MATRIX3Q *)pm = *pmat;
}

extern "C" void func_001CCC88(CARRYPART *pthrow, SO *ptgt)
{
    MATRIX4 matTarget;
    MATRIX4 matEffect;
    MATRIX4 matAlo;
    MATRIX4 matLaunch;
    func_0012E460((int *)&pthrow->act94);
    func_0012E460((int *)&pthrow->act98);
    func_0012E460((int *)&pthrow->act9C);
    ASEGA *pasega = (ASEGA *)pthrow->pjt->field_0x1030;
    int paseg = (int)pasega->paseg;
    float tLabel = TFindAsegLabel__FP4ASEG3OID(paseg, 0x1C7);
    float dtLabel = (tLabel - pasega->tLocal) / pasega->svtLocal;
    SO *pobj = (SO *)pthrow->source;
    int n = (int)pobj->Slot32(&matTarget);
    PredictAsegEffect(paseg, pthrow->pjt, n, (int)pthrow->pjt->pxfRoot, tLabel, 0.0f, &matEffect, 0);
    MATRIX4 *pmatAlo = &matAlo;
    JT *palo = pthrow->pjt;
    LoadMatrix4(pmatAlo, PosLoWorld(palo), &palo->matHeading);
    matAlo.mat[2][3] = 0.0f;
    matAlo.mat[1][3] = 0.0f;
    matAlo.mat[0][3] = 0.0f;
    pmatAlo->mat[3][3] = 1.0f;
    matLaunch = *pmatAlo * matEffect * matTarget;
    SO *pobjRef = func_001CCA40(pthrow->pjt, ptgt);
    if (pobjRef) {
        MATRIX4 matRef;
        matRef = ConvertAloMat(0, ptgt, (int)pobjRef->PmatWorld());
        matLaunch = matLaunch * InvertMatrix4Affine(&matRef);
    }
    func_001A58D0(ptgt, 0, 0xF);
    QW dvGravity = *(ptgt->pphys ? &ptgt->pphys->dvGravity : &D_002C1EE0);
    QW posLaunch = matLaunch.row[3];
    float one = 1.0f;
    QW dpos = VectorSub(posLaunch, PosLoWorld(ptgt));
    float dt = DtSolveJumpLaunch(dpos, dvGravity, g_2c1ef0, -g_2c1ef0, one, -1.0f);
    dt = dtLabel >? dt;
    SetAsegaSpeed(pasega, dtLabel / dt);
    dtLabel = dt;
    float rdt = one / dtLabel;
    QW v = BlendX(VectorHolderFromFloat(rdt).m_q, dpos, VectorHolderFromFloat(dtLabel * -0.5f).m_q, dvGravity);
    QW vEnd = BlendX(VectorHolderFromFloat(rdt).m_q, dpos, VectorHolderFromFloat(dtLabel * 0.5f).m_q, dvGravity);
    ptgt->Slot35(v);
    float tDone = g_2dded0.t + dtLabel;
    QW pos = ConvertXfPos(0, ptgt->pxfLinear->pxfParent, matLaunch.row[3]);
    QW vel = ConvertXfVec(0, ptgt->pxfLinear->pxfParent, vEnd);
    *(int *)&pthrow->act94 = func_0012DE58(ptgt, ptgt->pxfLinear, 5, pos, vel, tDone);
    MATRIX3Q matRot;
    matRot = ConvertXfMat(0, ptgt->pxfAngular->pxfParent, &matLaunch);
    *(int *)&pthrow->act9C = func_0012DC18(ptgt, ptgt->pxfAngular, 5, 9, 2, DecomposeRotateMatrixEuler(&matRot));
    if (ptgt->pxfAngular->pactFirst == pthrow->act9C)
        ptgt->pxfAngular->tArrive = tDone;
    SetSoNoXpsAll(ptgt, 1);
}
