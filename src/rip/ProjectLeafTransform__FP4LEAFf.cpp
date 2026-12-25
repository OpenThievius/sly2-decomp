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
extern CLQ g_2c2010;       /* how fast it flips, by its speed along its first axis */
extern LM g_2c2020;        /* the limits of that rate */
extern const f32 g_2c2028; /* the speed its glide settles at */
extern const f32 g_2c202c; /* how fast it settles, per second */
extern QW g_2a2da0;
MATRIX3Q LoadRotateMatrixRad(QW, float);
float SProjectVector__FP6VECTORT0(QW vector, QW glideAxis, QW *palong, QW *pacross);
void ProjectRipTransform__FP3RIPf(RIP *rip);
}

static inline float GLimitLm(LM *range, float g)
{
    float low = range->gMin;
    float high = range->gMax;
    if (g < low)
        return low;
    if (high < g)
        return high;
    return g;
}

static inline float GEvaluateClq(CLQ *curve, float u)
{
    return curve->g0 + u * (curve->g1 + u * curve->g2);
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

/* Moves a tumbling effect one step: it flips about its second axis, faster the more it moves along the first, glides along the first at a
   settling speed, and its own damping slows only the rest of the velocity. */
extern "C" void ProjectLeafTransform__FP4LEAFf(LEAF *effect, float dt)
{
    QW glideAxis = effect->field_0x40;
    QW flipAxis = effect->field_0x50;
    float glideSpeed = LaneXMoved(DotProduct(effect->field_0x90, glideAxis));
    float flipRate = GLimitLm(&g_2c2020, GEvaluateClq(&g_2c2010, glideSpeed));
    MATRIX3Q rotation = LoadRotateMatrixRad(flipAxis, flipRate * g_2dded0.dt);
    effect->field_0x90 = TransformVectorRowsFirst(effect->field_0x90, rotation.row[0], rotation.row[1], rotation.row[2]);
    {
        MATRIX3Q turned;
        RotateMatrix3(&turned, rotation, *(MATRIX3Q *)&effect->field_0x40);
        *(MATRIX3Q *)&effect->field_0x40 = turned;
    }
    float damping = effect->field_0xC4;
    effect->field_0xC4 = 0.0f;
    VECTORQW along, across;
    SProjectVector__FP6VECTORT0(effect->field_0x90, glideAxis, &along.q, &across.q);
    glideSpeed = NormalizeHolder(HolderOf(along.q), &along.q, g_2a2da0);
    float glideSpeedNext = g_2c2028 + (1.0f + g_2c202c * g_2dded0.dt) * (glideSpeed - g_2c2028);
    effect->field_0x90 = BlendX(VectorHolderFromFloat(glideSpeedNext).m_q, along.q, VectorHolderFromFloat(1.0f + damping * g_2dded0.dt).m_q, across.q);
    ProjectRipTransform__FP3RIPf(effect);
    effect->field_0xC4 = damping;
}
