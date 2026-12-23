// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "vu0inline.h"

struct ALO;

struct XFACTVIEW {
    s32 field_0x0;
    ALO *palo; /* 0x4 */
};

extern "C" {
void RefreshXfActSegment(ALO *, XF *);
MATRIX4 GetXfLocalRateMatrix(XF *);
MATRIX4 InvertMatrix4Affine(MATRIX4 *);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
extern QW g_2a2dd0;
}

/* a point through an affine matrix: its three rows by x, y and z, plus the position row */
static inline QW PosThroughMatrix(const MATRIX4 &matrix, const QW &pos)
{
    return TransformPoint(pos, matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]);
}

/* a direction through the same matrix, without the position row */
static inline QW VecThroughMatrix(const MATRIX4 &matrix, QW vec)
{
    return TransformVector(vec, matrix.row[0], matrix.row[1], matrix.row[2]);
}

extern "C" QW VelocityXfAtPos(XF *pxf, XF *pxfBase, QW pos)
{
    MATRIX4 rate;
    QW velocity = VectorZero();
    for (; pxf != pxfBase; pxf = pxf->pxfParent) {
        switch (pxf->kind) {
        case 0:
        case 3:
        case 10:
        case 12:
        case 15:
        case 19:
            break;
        default:
            switch (pxf->dof) {
            case 1:
            case 4:
            case 5:
            case 9:
            case 10: {
                QW local;
                switch (pxf->kind) {
                case 1:
                case 2:
                case 7:
                case 8:
                case 9:
                case 11:
                case 17:
                case 18:
                case 20:
                case 21:
                    local = pxf->vel;
                    break;
                case 5:
                case 6:
                    if (pxf->pactFirst != 0)
                        RefreshXfActSegment(((XFACTVIEW *)pxf->pactFirst)->palo, pxf);
                    switch (pxf->sub) {
                    case 3:
                    case 4:
                        local = pxf->velGoal;
                        break;
                    case 1: {
                        VECTOR velBezier;
                        EvaluateBezierPos__FfffP6VECTORN63(pxf->tMax - pxf->tMin, *pxf->ptMin - pxf->tMin, *pxf->ptMax, pxf->posGoal,
                                                           pxf->velGoal, pxf->field_0xE0, pxf->accelQ, 0, (QW *)&velBezier, 0);
                        local = *(QW *)&velBezier;
                        break;
                    }
                    case 0:
                    case 2:
                    case 5:
                    default:
                        local = g_2a2dd0;
                        break;
                    }
                    break;
                }
                XF *pxfParent = pxf->pxfParent;
                if (pxfParent != 0)
                    velocity = VectorAdd(velocity, VecThroughMatrix(pxfParent->matWorld, local));
                else
                    velocity = VectorAdd(velocity, local);
                break;
            }
            default: {
                if (pxf->pactFirst != 0)
                    RefreshXfActSegment(((XFACTVIEW *)pxf->pactFirst)->palo, pxf);
                rate = GetXfLocalRateMatrix(pxf);
                XF *pxfParent = pxf->pxfParent;
                if (pxfParent != 0) {
                    const MATRIX4 &matParent = pxfParent->matWorld;
                    MATRIX4 inverse = InvertMatrix4Affine(&pxf->matWorld);
                    velocity = VectorAdd(velocity, VecThroughMatrix(matParent, PosThroughMatrix(rate, PosThroughMatrix(inverse, pos))));
                } else {
                    MATRIX4 inverse = InvertMatrix4Affine(&pxf->matWorld);
                    velocity = VectorAdd(velocity, PosThroughMatrix(rate, PosThroughMatrix(inverse, pos)));
                }
                break;
            }
            }
            break;
        }
    }
    if (pxfBase != 0) {
        const MATRIX4 &inverse = InvertMatrix4Affine(&pxfBase->matWorld);
        velocity = VecThroughMatrix(inverse, velocity);
    }
    return velocity;
}
