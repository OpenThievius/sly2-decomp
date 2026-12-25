// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "clock.h"
#include "vu0inline.h"
#include "sly2.h"
#include "rip.h"
#include "alo.h"
#include "cm.h"
#include "matrix3q.h"

/* a GLINT follows an object: its RIP is followed by the object at 0xF0 (ProjectGlintTransform) */
struct GLINT : RIP {
    LO *host;
};

extern "C" {
extern LM g_2bbb60;
extern RIPQUADRATIC D_002C1FB0; /* the size over the distance, in thousands of units */
extern LM D_002C1FC0;           /* its limits */
extern RIPQUADRATIC D_002C1FD0; /* the opacity over the distance */
extern LM D_002C1FE0;           /* its limits */
extern RIPQUADRATIC D_002C1FF0; /* the roll over its life */
extern QW g_2a2da0, g_2a2dc0;
int FInsideCmFrustrum(CM *, QW, QW);
void RemoveRip(RIP *);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
MATRIX4 func_0011C288(QW, MATRIX3Q *, float);
void func_001A5EE8(ALO *, MATRIX4 *, float, float);
}

static inline float Quadratic(RIPQUADRATIC *curve, float u)
{
    return curve->c0 + u * (curve->c1 + u * curve->c2);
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

/* the rows of right each rotated by the three rows of left */
static inline MATRIX3Q MultiplyRotations(const MATRIX3Q &left, const MATRIX3Q &right) return product
{
    MATRIX3Q result;
    result.row[0] = TransformVectorRowsFirst(right.row[0], left.row[0], left.row[1], left.row[2]);
    product.row[0] = result.row[0];
    result.row[1] = TransformVectorRowsFirst(right.row[1], left.row[0], left.row[1], left.row[2]);
    product.row[1] = result.row[1];
    result.row[2] = TransformVectorRowsFirst(right.row[2], left.row[0], left.row[1], left.row[2]);
    product.row[2] = result.row[2];
}

/* Draws the object the effect shows turned to the camera and rolling, larger and fainter with the distance; removes the effect once it is out
   of sight. */
extern "C" void RenderGlint__FP5GLINTP2CM(GLINT *effect, CM *camera)
{
    MATRIX3Q facing;
    MATRIX3Q roll;
    MATRIX3Q rotation;
    MATRIX4 world;
    QW toCamera = VectorSub(B_002DDF40.mat.row[3], effect->pos);
    float lifeFraction = (g_2dded0.t - effect->tStart) / effect->dtLifetime;
    float distance = LaneX(SqrtX(SquaredLength(toCamera))) * 0.001f;
    float size = Quadratic(&effect->radius, lifeFraction) * GLimitLm(&D_002C1FC0, Quadratic(&D_002C1FB0, distance));
    QW fromCamera = VectorScaleX(toCamera, VectorHolderFromFloat(-1.0f).m_q);
    if (!FInsideCmFrustrum(&B_002DDF40, fromCamera, VectorHolderMoveFloat(size * 100.0f).m_q)) {
        RemoveRip(effect);
        return;
    }
    float opacity = GLimitLm(&g_2bbb60, Quadratic(&effect->scale, lifeFraction)) * GLimitLm(&D_002C1FE0, Quadratic(&D_002C1FD0, distance));
    facing = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(toCamera, g_2a2dc0);
    roll = LoadRotateMatrixRad(g_2a2da0, Quadratic(&D_002C1FF0, lifeFraction));
    rotation = MultiplyRotations(facing, roll);
    world = func_0011C288(effect->pos, &rotation, size);
    func_001A5EE8(effect->palo, &world, opacity, 1.0f);
}
