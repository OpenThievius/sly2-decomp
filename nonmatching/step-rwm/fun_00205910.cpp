// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "sw.h"
#include "goals.h"
#include "lm.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" {
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
MATRIX3Q BuildRotateVectorsMatrix(QW vec1, QW vec2);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3Q *pmat, float *prad, VECTOR *pnormal);
QW PosLoWorld(void *);
void *CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
int FFindSurfaceAlongUp(QW *ppos, int, int, float, float);
int FFilterHitTestDefault(void *, GEOM *);
void IntersectSwBoundingSphere(SW *psw, QW posCenter, float sRadius, int (*pfnFilter)(void *, GEOM *), void *pvContext, int *pcgeom, GEOM ***papgeom);
void __as__6VECTORG9VU_VECTOR(void *, QW);
extern QW g_2a2dc0;
extern float D_002C3CE0;
extern int D_002C3CE4;
extern float D_002C3CE8;
}
extern SW B_003DD490;
struct SFRAME { void *pv[2]; };

static inline float GMax(float a, float b)
{
    return a >? b;
}

/* sets the rotation rows, their w lanes cleared */
static inline void SetMatrixRotation(MATRIX4 *pmat, const MATRIX3Q &rotation)
{
    *(MATRIX3Q *)pmat = rotation;
    pmat->mat[2][3] = 0.0f;
    pmat->mat[1][3] = 0.0f;
    pmat->mat[0][3] = 0.0f;
}

static inline void LoadMatrix(MATRIX4 *pmat, const MATRIX3Q &rotation, QW pos)
{
    __as__6VECTORG9VU_VECTOR(&pmat->row[3], pos);
    SetMatrixRotation(pmat, rotation);
    pmat->mat[3][3] = 1.0f;
}

/* the unit vector of `vector`, or the fallback when it is shorter than 0.0001 */
static inline QW NormalizeOrFallback(QW vector, const QW &gfallback)
{
    QW fallback = gfallback;
    QW length = SqrtX(SquaredLength(vector));
    if (LaneX(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(vector, length);
}

/* tilts the heading matrix to the ground: drops the three points apos (local) on the surface under them, plm the reach along the up axis,
   and rotates the matrix by at most D_002C3CE8 toward the plane through them, D_002C3CE4 times */
extern "C" void func_00205910(STEP *step, LM *plm, int cpos, QW *apos)
{
    MATRIX4 mat;
    MATRIX4 matOriginal;
    LoadMatrix(&mat, LoadRotateMatrixRad(g_2a2dc0, step->radHeading), PosLoWorld(step));
    matOriginal = mat;
    float radius = -3.402823466e+38f;
    for (int ipos = 0; ipos < cpos; ipos++)
        radius = GMax(LaneX(SqrtX(SquaredLength(apos[ipos]))), radius);
    VECTOR aposGround[3];
    SFRAME frame;
    int cgeom;
    GEOM **apgeom;
    CStackFrame_Construct(&frame);
    IntersectSwBoundingSphere(&B_003DD490, mat.row[3], radius, FFilterHitTestDefault, step->poxa, &cgeom, &apgeom);
    for (int i = 0; i < D_002C3CE4; i++)
    {
        QW up = mat.row[2];
        for (int ipos = 0; ipos < cpos; ipos++)
        {
            VECTORQW pos;
            pos.q = TransformPoint(apos[ipos], mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
            if (FFindSurfaceAlongUp(&pos.q, 0, 0, plm->gMax, plm->gMin))
                *(QW *)&aposGround[ipos] = pos.q;
            else
            {
                QW posReach = pos.q;
                *(QW *)&aposGround[ipos] = ScaleAddX(posReach, up, VectorHolderFromMemory(D_002C3CE0).m_q); // retail: lw rX,off(rY); qmtc2.ni rX
            }
        }
        QW normal = NormalizeOrFallback(CrossProduct(VectorSub(*(QW *)&aposGround[1], *(QW *)&aposGround[0]), VectorSub(*(QW *)&aposGround[2], *(QW *)&aposGround[0])), g_2a2dc0);
        VECTOR axis;
        float rad;
        MATRIX3Q matRotate;
        matRotate = BuildRotateVectorsMatrix(matOriginal.row[2], normal);
        DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&matRotate, &rad, &axis);
        if (rad > D_002C3CE8)
            matRotate = LoadRotateMatrixRad(*(QW *)&axis, D_002C3CE8);
        MATRIX3Q product;
        MATRIX3Q matProduct;
        QW *prow = matOriginal.row;
        product.row[0] = TransformVectorRowsFirst(prow[0], matRotate.row[0], matRotate.row[1], matRotate.row[2]);
        matProduct.row[0] = product.row[0];
        product.row[1] = TransformVectorRowsFirst(prow[1], matRotate.row[0], matRotate.row[1], matRotate.row[2]);
        matProduct.row[1] = product.row[1];
        matProduct.row[2] = TransformVectorRowsFirst(prow[2], matRotate.row[0], matRotate.row[1], matRotate.row[2]);
        product.row[2] = matProduct.row[2];
        SetMatrixRotation(&mat, product);
    }
    step->matHeading = *(MATRIX3Q *)&mat;
    CStackFrame_Destructor(&frame, 2);
}
