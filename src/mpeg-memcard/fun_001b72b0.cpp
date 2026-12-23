// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "so.h"
#include "xf.h"
#include "xfm.h"
#include "murray.h"
#include "carry.h"
#include "matrix3q.h"

/* local view of the carry object past what carry.h declares (g++ 2.95 starts a derived class's fields at 0x188, after CARRY's 0x184):
   the grip Murray holds it by, a transform and an offset in it */
struct CARRYGRIP : CARRY { XFM *pxfm; };

extern "C" {
MATRIX3Q ConvertXfMat(XF *pxfFrom, XF *pxfTo, const MATRIX4 *pmat);
MATRIX4 ConvertXfMatrix4(XF *pxfFrom, XF *pxfTo, const MATRIX4 *pmat);
QW ConvertXfPos(XF *pxfFrom, XF *pxfTo, QW pos);
QW DecomposeRotateMatrixEuler(const MATRIX3Q &mat);
MATRIX4 InvertMatrix4Affine(const MATRIX4 &mat);
MATRIX3Q LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(QW eul);
VECTOR *__as__6VECTORG9VU_VECTOR(VECTOR *pvec, QW value);
extern MATRIX4 RO_002A2D30;
}
MATRIX4 operator*(const MATRIX4 &matLeft, const MATRIX4 &matRight);

// whether two transforms are the same one
// steer-ok: gives the five values the loops keep on the stack retail's order of slots (10 words differ with a plain ==, no other change). The dump
// (-dG, -dl): its copies of the parameters make GCSE's hash table 137 buckets, 133 with a plain ==, and the PRE pseudos, whose spill slots go in
// number order, are numbered in bucket order (docs/toolchain/cse-and-pre.md)
static inline int FSameXf(XF *pxf, XF *pxfOther)
{
    return pxf == pxfOther;
}

// The angles and position to give the carried object so that its grip sits at *pmat in pxfRef: through the chain of transforms
// from the grip up to pxfRef when there is a grip, else straight into the object's own parents.
extern "C" void func_001B72B0(MURRAY *const pmurray, XF *pxfRef, const MATRIX4 *pmat, QW *peul, QW *ppos)
{
    if (!((CARRYGRIP *)pmurray->ploCarried)->pxfm) {
        MATRIX3Q mat;
        mat = ConvertXfMat(pxfRef, ((CARRYGRIP *)pmurray->ploCarried)->pso->pxfAngular->pxfParent, pmat);
        *peul = DecomposeRotateMatrixEuler(mat);
        *ppos = ConvertXfPos(pxfRef, ((CARRYGRIP *)pmurray->ploCarried)->pso->pxfLinear->pxfParent, pmat->row[3]);
    } else {
        SO *pso = ((CARRYGRIP *)pmurray->ploCarried)->pso;
        XF *apxf[16];
        VECTOR eul;
        VECTOR pos;
        MATRIX4 matInv = InvertMatrix4Affine(*pmat);
        int cpxf = 0;
        int ipxfLinear = -1;
        int ipxfAngular = -1;
        for (XF *pxf = ((CARRYGRIP *)pmurray->ploCarried)->pxfm->pxf; !FSameXf(pxf, pxfRef); pxf = pxf->pxfParent) {
            apxf[cpxf] = pxf;
            if (FSameXf(pxf, pso->pxfLinear))
                ipxfLinear = cpxf;
            if (FSameXf(pxf, pso->pxfAngular))
                ipxfAngular = cpxf;
            cpxf++;
        }
        MATRIX4 matGrip = ConvertXfMatrix4(((CARRYGRIP *)pmurray->ploCarried)->pxfm->pxf, pso->pxfAngular, &RO_002A2D30);
        MATRIX4 matParent = ConvertXfMatrix4(pso->pxfAngular->pxfParent, pxfRef, &RO_002A2D30);
        matGrip = matGrip * ((CARRYGRIP *)pmurray->ploCarried)->pxfm->matLocal;
        *(QW *)&eul = DecomposeRotateMatrixEuler((const MATRIX3Q &)InvertMatrix4Affine(matGrip * matInv * matParent));
        MATRIX4 matStep;
        {
            MATRIX3Q matRot = LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(*(QW *)&eul);
            MATRIX4 *pmatStep = &matStep;
            __as__6VECTORG9VU_VECTOR((VECTOR *)&pmatStep->row[3], apxf[ipxfAngular]->mat.row[3]);
            pmatStep->row[0] = matRot.row[0];
            pmatStep->row[1] = matRot.row[1];
            pmatStep->row[2] = matRot.row[2];
            matStep.mat[2][3] = 0.0f;
            matStep.mat[1][3] = 0.0f;
            matStep.mat[0][3] = 0.0f;
            pmatStep->mat[3][3] = 1.0f;
        }
        MATRIX4 matAbove = RO_002A2D30;
        MATRIX4 matBelow = RO_002A2D30;
        for (int ipxf = cpxf - 1; ipxf > ipxfLinear; ipxf--) {
            // named, as in func_001EA000: the test written inside the if swaps the spill slots (13 words)
            int fAngular = ipxf == ipxfAngular;
            if (fAngular)
                matAbove = matAbove * matStep;
            else {
                matAbove = matAbove * apxf[ipxf]->mat;
            }
        }
        for (int ipxf = ipxfLinear - 1; ipxf >= 0; ipxf--) {
            // named, as in func_001EA000: the test written inside the if swaps the spill slots (13 words)
            int fAngular = ipxf == ipxfAngular;
            if (fAngular)
                matBelow = matBelow * matStep;
            else {
                matBelow = matBelow * apxf[ipxf]->mat;
            }
        }
        matBelow = matBelow * ((CARRYGRIP *)pmurray->ploCarried)->pxfm->matLocal;
        *(QW *)&pos = InvertMatrix4Affine(matBelow * matInv * matAbove).row[3];
        if (peul)
            *peul = *(QW *)&eul;
        if (ppos)
            *ppos = *(QW *)&pos;
    }
}
