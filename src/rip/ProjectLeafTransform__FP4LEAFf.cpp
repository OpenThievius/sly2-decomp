// SPDX-License-Identifier: GPL-3.0-or-later
#include "rip.h"
#include "clock.h"
#include "clq.h"
#include "goals.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorops.h"

struct LEAF : RIP {};

extern "C" {
extern CLQ g_2c2010;
extern LM g_2c2020;
extern const f32 g_2c2028;
extern const f32 g_2c202c;
extern QW g_2a2da0;
MATRIX3Q LoadRotateMatrixRad(QW, float);
float SProjectVector__FP6VECTORT0(QW vector, QW axis, QW *palong, QW *pacross);
void ProjectRipTransform__FP3RIPf(RIP *rip);
}

static inline float GLimitLm(LM *plm, float g)
{
    float lo = plm->gMin;
    float hi = plm->gMax;
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}

static inline float GEvaluateClq(CLQ *pclq, float u)
{
    return pclq->g0 + u * (pclq->g1 + u * pclq->g2);
}

/* the rows of mat each rotated by the three rows of rotation, into out */
static inline void RotateMatrix3(MATRIX3Q *out, const MATRIX3Q &rotation, const MATRIX3Q &mat)
{
    MATRIX3Q result;
    out->row[0] = TransformVectorRowsFirst(mat.row[0], rotation.row[0], rotation.row[1], rotation.row[2]);
    result.row[0] = out->row[0];
    out->row[1] = TransformVectorRowsFirst(mat.row[1], rotation.row[0], rotation.row[1], rotation.row[2]);
    result.row[1] = out->row[1];
    result.row[2] = TransformVectorRowsFirst(mat.row[2], rotation.row[0], rotation.row[1], rotation.row[2]);
    out->row[2] = result.row[2];
}

static inline QW NormalizeOrFallback(QW *presult, const QW *pvector, const QW *pfallback)
{
    QW vector = QuadOf(*pvector);
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        *presult = *pfallback;
    else
        *presult = ScaleByReciprocalX(vector, length);
    return length;
}

extern "C" void ProjectLeafTransform__FP4LEAFf(LEAF *leaf, float dt)
{
    QW axis = leaf->field_0x40;
    QW normal = leaf->field_0x50;
    float component = LaneXMoved(DotProduct(leaf->field_0x90, axis));
    float rate = GLimitLm(&g_2c2020, GEvaluateClq(&g_2c2010, component));
    MATRIX3Q rotation = LoadRotateMatrixRad(normal, rate * g_2dded0.dt);
    leaf->field_0x90 = TransformVectorRowsFirst(leaf->field_0x90, rotation.row[0], rotation.row[1], rotation.row[2]);
    {
        MATRIX3Q product;
        RotateMatrix3(&product, rotation, *(MATRIX3Q *)&leaf->field_0x40);
        *(MATRIX3Q *)&leaf->field_0x40 = product;
    }
    float damping = leaf->field_0xC4;
    leaf->field_0xC4 = 0.0f;
    VECTORQW along, across;
    SProjectVector__FP6VECTORT0(leaf->field_0x90, axis, &along.q, &across.q);
    component = LaneXMoved(NormalizeOrFallback(&along.q, &along.q, &g_2a2da0));
    float speed = g_2c2028 + (1.0f + g_2c202c * g_2dded0.dt) * (component - g_2c2028);
    leaf->field_0x90 = BlendX(VectorHolderFromFloat(speed).m_q, along.q, VectorHolderFromFloat(1.0f + damping * g_2dded0.dt).m_q, across.q);
    ProjectRipTransform__FP3RIPf(leaf);
    leaf->field_0xC4 = damping;
}
