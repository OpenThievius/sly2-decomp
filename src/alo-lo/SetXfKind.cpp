/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "alo.h"
#include "xf.h"

extern "C" int FXfKindDynamic(int kind);
extern "C" int FXfKindHasVelocity(int kind);
extern "C" int FXfKindStatic(int kind);
extern "C" MATRIX4 GetXfLocalRateMatrix(XF *);
extern "C" MATRIX4 InvertMatrix4Affine(MATRIX4 *);
MATRIX4 operator*(const MATRIX4 &matrixLeft, const MATRIX4 &matrixRight);
extern "C" void func_0022C818(ALO *, XF *);

static inline void SetVectorXyz(VECTOR *pvec, float x, float y, float z)
{
    pvec->x = x;
    pvec->y = y;
    pvec->z = z;
}

/* Changes a transform's kind: a kind that gains a velocity starts with its local rate, read out of the rate matrix by degree of freedom. */
void SetXfKind(ALO *palo, XF *pxf, int kind)
{
    if (kind == pxf->kind)
        return;
    if (FXfKindHasVelocity(kind) && !FXfKindHasVelocity(pxf->kind)) {
        MATRIX4 rate;
        rate = GetXfLocalRateMatrix(pxf);
        switch (pxf->dof) {
        case 1:
        case 4:
        case 5:
        case 9:
        case 10:
            pxf->vel = rate.row[3];
            break;
        case 11: {
            SetVectorXyz((VECTOR *)&pxf->vel, rate.mat[1][0], rate.mat[2][0], rate.mat[2][1]);
            break;
        }
        case 12: {
            SetVectorXyz((VECTOR *)&pxf->vel, rate.mat[0][0], rate.mat[1][1], rate.mat[2][2]);
            break;
        }
        case 6:
        case 7: {
            rate = rate * InvertMatrix4Affine(&pxf->mat);
            SetVectorXyz((VECTOR *)&pxf->vel, rate.mat[1][2], rate.mat[2][0], rate.mat[0][1]);
            break;
        }
        }
    }
    switch (kind) {
    case 1:
    case 2:
    case 3:
        if (!FXfKindDynamic(pxf->kind)) {
            VECTOR *paccel = (VECTOR *)&pxf->accelQ;
            paccel->z = 0.0f;
            paccel->y = 0.0f;
            paccel->x = 0.0f;
        }
        func_0022C818(palo, pxf);
        break;
    case 0:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 20:
    case 21:
        func_0022C818(palo, pxf);
        break;
    }
    pxf->kind = kind;
    if (!FXfKindStatic(kind))
        palo->SetGrfField(4);
}
