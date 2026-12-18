// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "vu0inline.h"
struct MATRIX4 { float m[4][4]; } __attribute__((aligned(16)));
struct MATRIX3 { float m[3][4]; } __attribute__((aligned(16)));
struct VT_1CCC88 {
    char pad0[0xF8];
    short dF8; short iF8; int (*GetXf)(void *);
    short d100; short i100; int (*GetMatrix)(void *, MATRIX4 *);
    char pad108[0x118 - 0x108];
    short d118; short i118; void (*SetVelocity)(void *, QW);
};
struct OBJ_1CCC88 { char pad0[0xC]; VT_1CCC88 *vt; };
struct ASEGA_1CCC88 { char pad0[0x14]; int paseg; char pad18[0x1C - 0x18]; float tLocal; char pad20[0x40 - 0x20]; float svtLocal; };
struct XFH_1CCC88 { char pad0[0x90]; int idResult; char pad94[0xA0 - 0x94]; int pxf; char padA4[0xA8 - 0xA4]; float tDone; };
struct EXPL_1CCC88 { char pad0[0x80]; QW dv; };
struct SO_1CCC88 {
    char pad0[0xC];
    VT_1CCC88 *vt;
    char pad10[0x58 - 0x10];
    XFH_1CCC88 *pxfhPos;
    XFH_1CCC88 *pxfhRot;
    char pad60[0x60 - 0x60];
    int n60;
    char pad64[0x1B0 - 0x64];
    MATRIX3 mat;
    char pad1E0[0xE8 - 0xE8];
};
struct SO2_1CCC88 { char pad0[0xE8]; EXPL_1CCC88 *pexpl; };
struct ALO_1CCC88 {
    char pad0[0x60];
    int n60;
    char pad64[0x1B0 - 0x64];
    MATRIX3 mat;
    char pad1E0[0x1030 - 0x1E0];
    ASEGA_1CCC88 *pasega;
};
struct TGT_1CCC88 {
    char pad0[0xC];
    VT_1CCC88 *vt;
    char pad10[0x58 - 0x10];
    XFH_1CCC88 *pxfhPos;
    XFH_1CCC88 *pxfhRot;
    char pad60[0xE8 - 0x60];
    EXPL_1CCC88 *pexpl;
};
struct THROW_1CCC88 {
    ALO_1CCC88 *palo;
    char pad4[0x34 - 4];
    OBJ_1CCC88 *pobj;
    char pad38[0x94 - 0x38];
    int h94;
    int h98;
    int h9C;
};
extern "C" {
void func_0012E460(int *);
float TFindAsegLabel__FP4ASEG3OID(int, int);
void PredictAsegEffect(int, ALO_1CCC88 *, int, int, float, float, MATRIX4 *, int);
QW PosLoWorld(void *);
QW *VectorAssign_1CCC88(QW *, QW) asm("__as__6VECTORG9VU_VECTOR");
OBJ_1CCC88 *func_001CCA40(ALO_1CCC88 *, TGT_1CCC88 *);
MATRIX4 ConvertAloMat(int, TGT_1CCC88 *, int);
MATRIX4 InvertMatrix4Affine(MATRIX4 *);
void func_001A58D0(TGT_1CCC88 *, int, int);
float DtSolveJumpLaunch(QW, QW, float, float, float, float);
void SetAsegaSpeed(ASEGA_1CCC88 *, float);
QW ConvertXfPos(int, int, QW);
QW ConvertXfVec(int, int, QW);
int func_0012DE58(TGT_1CCC88 *, XFH_1CCC88 *, int, QW, QW, float);
MATRIX3 ConvertXfMat(int, int, MATRIX4 *);
QW DecomposeRotateMatrixEuler(MATRIX3 *);
int func_0012DC18(TGT_1CCC88 *, XFH_1CCC88 *, int, int, int, QW);
void SetSoNoXpsAll(TGT_1CCC88 *, int);
extern QW D_002C1EE0;
extern float g_2c1ef0;
}
struct CLOCK_1CCC88 { float t; };
extern "C" CLOCK_1CCC88 g_2dded0;
MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);

// rotation rows from *pmat, translation pos
static inline void LoadMatrix4(MATRIX4 *pm, QW pos, MATRIX3 *pmat)
{
    VectorAssign_1CCC88((QW *)pm->m[3], pos);
    *(MATRIX3 *)pm = *pmat;
}

extern "C" void func_001CCC88(THROW_1CCC88 *pthrow, TGT_1CCC88 *ptgt)
{
    MATRIX4 matTarget;
    MATRIX4 matEffect;
    MATRIX4 matAlo;
    MATRIX4 matLaunch;
    func_0012E460(&pthrow->h94);
    func_0012E460(&pthrow->h98);
    func_0012E460(&pthrow->h9C);
    ASEGA_1CCC88 *pasega = pthrow->palo->pasega;
    int paseg = pasega->paseg;
    float tLabel = TFindAsegLabel__FP4ASEG3OID(paseg, 0x1C7);
    float dtLabel = (tLabel - pasega->tLocal) / pasega->svtLocal;
    OBJ_1CCC88 *pobj = pthrow->pobj;
    int n = pobj->vt->GetMatrix((char *)pobj + pobj->vt->d100, &matTarget);
    PredictAsegEffect(paseg, pthrow->palo, n, pthrow->palo->n60, tLabel, 0.0f, &matEffect, 0);
    MATRIX4 *pmatAlo = &matAlo;
    ALO_1CCC88 *palo = pthrow->palo;
    LoadMatrix4(pmatAlo, PosLoWorld(palo), &palo->mat);
    matAlo.m[2][3] = 0.0f;
    matAlo.m[1][3] = 0.0f;
    matAlo.m[0][3] = 0.0f;
    pmatAlo->m[3][3] = 1.0f;
    matLaunch = *pmatAlo * matEffect * matTarget;
    OBJ_1CCC88 *pobjRef = func_001CCA40(pthrow->palo, ptgt);
    if (pobjRef) {
        MATRIX4 matRef;
        matRef = ConvertAloMat(0, ptgt, pobjRef->vt->GetXf((char *)pobjRef + pobjRef->vt->dF8));
        matLaunch = matLaunch * InvertMatrix4Affine(&matRef);
    }
    func_001A58D0(ptgt, 0, 0xF);
    QW dvGravity = *(ptgt->pexpl ? &ptgt->pexpl->dv : &D_002C1EE0);
    QW posLaunch = *(QW *)matLaunch.m[3];
    float one = 1.0f;
    QW dpos = VectorSub(posLaunch, PosLoWorld(ptgt));
    float dt = DtSolveJumpLaunch(dpos, dvGravity, g_2c1ef0, -g_2c1ef0, one, -1.0f);
    dt = dtLabel >? dt;
    SetAsegaSpeed(pasega, dtLabel / dt);
    dtLabel = dt;
    float rdt = one / dtLabel;
    QW v = BlendX(VectorHolderFromFloat(rdt).m_q, dpos, VectorHolderFromFloat(dtLabel * -0.5f).m_q, dvGravity);
    QW vEnd = BlendX(VectorHolderFromFloat(rdt).m_q, dpos, VectorHolderFromFloat(dtLabel * 0.5f).m_q, dvGravity);
    ptgt->vt->SetVelocity((char *)ptgt + ptgt->vt->d118, v);
    float tDone = g_2dded0.t + dtLabel;
    QW pos = ConvertXfPos(0, ptgt->pxfhPos->pxf, *(QW *)matLaunch.m[3]);
    QW vel = ConvertXfVec(0, ptgt->pxfhPos->pxf, vEnd);
    pthrow->h94 = func_0012DE58(ptgt, ptgt->pxfhPos, 5, pos, vel, tDone);
    MATRIX3 matRot;
    matRot = ConvertXfMat(0, ptgt->pxfhRot->pxf, &matLaunch);
    pthrow->h9C = func_0012DC18(ptgt, ptgt->pxfhRot, 5, 9, 2, DecomposeRotateMatrixEuler(&matRot));
    if (ptgt->pxfhRot->idResult == pthrow->h9C)
        ptgt->pxfhRot->tDone = tDone;
    SetSoNoXpsAll(ptgt, 1);
}
