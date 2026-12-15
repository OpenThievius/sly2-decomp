/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "murray.h"
#include "carry.h"
#include "xf.h"
#include "rows3.h"
/* The carry's transform frame supplies the first node and its reference matrix. */
struct CARRYFRAME : LO {
    XF *pxfStart;
    u8 unknown_0x54[0xC];
    MATRIX4 mat;
};
struct CARRYLIFT : CARRY {
    CARRYFRAME *pframe;
};
typedef MATRIX4 M4;
extern "C" {
ROWS3 ConvertXfMat(XF *, XF *, ROWS3 *);
M4 ConvertXfMatrix4(XF *, XF *, M4 *);
QW ConvertXfPos(XF *, XF *, QW);
QW DecomposeRotateMatrixEuler(void *);
void InvertMatrix4Affine(M4 *, M4 *);
MATRIX3 *LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(MATRIX3 *, QW);
void *__as__6VECTORG9VU_VECTOR(void *, QW);
void __ml__FRC7MATRIX4T0(M4 *, const M4 *, const M4 *);
}
extern M4 RO_002A2D30;
static inline void MulStep(M4 *acc, M4 *tmp, M4 *step)
{
    __ml__FRC7MATRIX4T0(tmp, acc, step);
    *acc = *tmp;
}
extern "C" void func_001B72B0(MURRAY *obj, XF *xfEnd, M4 *mat, QW *outEuler, QW *outPos)
{
    struct LOCALS {
        union { XF *xfs[12]; QW tmp[3]; };
        union { QW rot[3]; ROWS3 rotMatrix; };
        M4 inv, mA, mE, mW, mR, mI, mT, mQ, mZ;
    } l;
    if (((CARRYLIFT *)obj->ploCarried)->pframe == 0) {
        l.rotMatrix = ConvertXfMat(xfEnd, ((CARRY *)obj->ploCarried)->pso->pxfAngular->pxfParent, (ROWS3 *)mat);
        l.tmp[0] = l.rot[0];
        l.tmp[1] = l.rot[1];
        l.tmp[2] = l.rot[2];
        *outEuler = DecomposeRotateMatrixEuler(l.tmp);
        *outPos = ConvertXfPos(xfEnd, ((CARRY *)obj->ploCarried)->pso->pxfLinear->pxfParent, mat->row[3]);
        return;
    }
    SO *bone = ((CARRY *)obj->ploCarried)->pso;
    InvertMatrix4Affine(&l.inv, mat);
    int count = 0;
    int idxA = -1;
    int idxB = -1;
    M4 *pcE = &l.mE;
    M4 *pmA = &l.mA;
    QW *pbPos = &l.mW.row[3];
    M4 *pdQ = &l.mQ;
    M4 *paZ = &l.mZ;
    M4 *pmW = &l.mW;
    M4 *pmR = &l.mR;
    M4 *pmI = &l.mI;
    M4 *pmT = &l.mT;
    XF *cur = ((CARRYLIFT *)obj->ploCarried)->pframe->pxfStart;
    if (cur != xfEnd) {
        do {
            l.xfs[count] = cur;
            idxA = cur == bone->pxfLinear ? count : idxA;
            idxB = cur == bone->pxfAngular ? count : idxB;
            cur = cur->pxfParent;
            count++;
        } while (cur != xfEnd);
    }
    count--;
    int idxAm1 = idxA - 1;
    l.mA = ConvertXfMatrix4(((CARRYLIFT *)obj->ploCarried)->pframe->pxfStart, bone->pxfAngular, &RO_002A2D30);
    l.mE = ConvertXfMatrix4(bone->pxfAngular->pxfParent, xfEnd, &RO_002A2D30);
    __ml__FRC7MATRIX4T0(pmW, pmA, &((CARRYLIFT *)obj->ploCarried)->pframe->mat);
    l.mA = l.mW;
    __ml__FRC7MATRIX4T0(pmI, pmA, &l.inv);
    __ml__FRC7MATRIX4T0(pmR, pmI, pcE);
    InvertMatrix4Affine(pmW, pmR);
    QW euler = DecomposeRotateMatrixEuler(pmW);
    l.rot[1] = euler;
    LoadRotateMatrixEuler__FP6VECTORP7MATRIX3((MATRIX3 *)pmR, euler);
    __as__6VECTORG9VU_VECTOR(pbPos, l.xfs[idxB]->mat.row[3]);
    l.mW.row[0] = l.mR.row[0];
    l.mW.row[1] = l.mR.row[1];
    l.mW.row[2] = l.mR.row[2];
    ((float *)&l.mW)[7] = 0;
    ((float *)&l.mW)[3] = 0;
    ((float *)&l.mW)[11] = 0;
    ((float *)&l.mW)[15] = 1.0f;
    l.mR = l.mI = RO_002A2D30;
    for (; idxA < count; count--) {
        M4 *step = count != idxB ? &l.xfs[count]->mat : pmW;
        MulStep(pmR, pmT, step);
    }
    for (int index = idxAm1; index >= 0; index--) {
        M4 *step = index != idxB ? &l.xfs[index]->mat : pmW;
        MulStep(pmI, pmT, step);
    }
    MulStep(pmI, pmT, &((CARRYLIFT *)obj->ploCarried)->pframe->mat);
    __ml__FRC7MATRIX4T0(paZ, pmI, &l.inv);
    __ml__FRC7MATRIX4T0(pdQ, paZ, pmR);
    InvertMatrix4Affine(pmT, pdQ);
    l.rot[2] = l.mT.row[3];
    if (outEuler)
        *outEuler = l.rot[1];
    if (outPos)
        *outPos = l.rot[2];
}
