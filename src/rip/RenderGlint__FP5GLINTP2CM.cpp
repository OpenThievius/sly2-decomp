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
    LO *plo;
};

extern "C" {
extern LM g_2bbb60;
extern RIPQUADRATIC D_002C1FB0, D_002C1FD0, D_002C1FF0;
extern LM D_002C1FC0, D_002C1FE0;
extern QW g_2a2da0, g_2a2dc0;
int FInsideCmFrustrum(CM *, QW, QW);
void RemoveRip(RIP *);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
MATRIX4 func_0011C288(QW, MATRIX3Q *, float);
void func_001A5EE8(ALO *, MATRIX4 *, float, float);
}

static inline float Quadratic(RIPQUADRATIC *pcoeffs, float u)
{
    return pcoeffs->c0 + u * (pcoeffs->c1 + u * pcoeffs->c2);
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

extern "C" void RenderGlint__FP5GLINTP2CM(GLINT *glint, CM *pcm)
{
    MATRIX3Q mat;
    MATRIX3Q spin;
    MATRIX3Q product;
    MATRIX4 world;
    QW offset = VectorSub(B_002DDF40.mat.row[3], glint->pos);
    float u = (g_2dded0.t - glint->tStart) / glint->dtLifetime;
    float distance = LaneX(SqrtX(SquaredLength(offset))) * 0.001f;
    float gScale = Quadratic(&glint->radius, u) * GLimitLm(&D_002C1FC0, Quadratic(&D_002C1FB0, distance));
    QW reverse = VectorScaleX(offset, VectorHolderFromFloat(-1.0f).m_q);
    if (!FInsideCmFrustrum(&B_002DDF40, reverse, VectorHolderMoveFloat(gScale * 100.0f).m_q)) {
        RemoveRip(glint);
        return;
    }
    float alpha = GLimitLm(&g_2bbb60, Quadratic(&glint->scale, u)) * GLimitLm(&D_002C1FE0, Quadratic(&D_002C1FD0, distance));
    mat = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(offset, g_2a2dc0);
    spin = LoadRotateMatrixRad(g_2a2da0, Quadratic(&D_002C1FF0, u));
    product = MultiplyRotations(mat, spin);
    world = func_0011C288(glint->pos, &product, gScale);
    func_001A5EE8(glint->palo, &world, alpha, 1.0f);
}
