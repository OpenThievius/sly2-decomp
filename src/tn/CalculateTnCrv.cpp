// SPDX-License-Identifier: GPL-3.0-or-later
#include "tn.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct M3 { QW row[3]; };
extern "C" {
extern QW g_2a2dc0;
void GetPathPosFromS(void *, QW *, QW *, float);
void BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(M3 *, QW, QW);
QW SetVectorCylind__FP6VECTORfff(float, float, float);
M3 *PmatLoWorld(void *);
QW ConvertAloPos(void *, void *, QW);

void CalculateTnCrv(TN *ptn, QW posQuery, QW *pposLocal, QW *pdirection)
{
    struct { QW posPath; M3 matrixOut; M3 matrix; M3 matrixFake; } f;
    if (ptn->pcrv) {
        GetPathPosFromS(ptn->pcrv, &f.posPath, pdirection, ptn->sClosest);
        BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(&f.matrix, *pdirection, g_2a2dc0);
        QW delta = VectorSub(posQuery, f.posPath);
        *pposLocal = RowDots(f.matrix.row[0], f.matrix.row[1], f.matrix.row[2], delta);
        f.matrixOut = f.matrix;
    } else if (ptn->fFakeCylinder) {
        QW cylinder = SetVectorCylind__FP6VECTORfff(ptn->sClosest / ptn->sRadFake, ptn->sRadFake, 0.0f);
        f.posPath = VectorAdd(ptn->posFake, cylinder);
        f.matrix.row[0] = cylinder;
        QW cross = CrossProduct(g_2a2dc0, cylinder);
        QW normal = ScaleByReciprocalX(cross, SqrtX(DotProduct(cross, cross)));
        *pdirection = normal;
        BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(&f.matrixFake, normal, g_2a2dc0);
        QW delta = VectorSub(posQuery, f.posPath);
        *pposLocal = RowDots(f.matrixFake.row[0], f.matrixFake.row[1], f.matrixFake.row[2], delta);
        f.matrixOut = f.matrixFake;
    } else {
        QW *prow = (QW *)PmatLoWorld(ptn);
        QW direction = prow[0];
        *pdirection = ScaleByReciprocalX(direction, SqrtX(DotProduct(direction, direction)));
        *pposLocal = ConvertAloPos(0, ptn, posQuery);
    }
}
}
