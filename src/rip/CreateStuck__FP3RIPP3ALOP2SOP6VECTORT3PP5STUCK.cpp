// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "rip.h"
#include "alloc.h"
#include "matrix3q.h"
#include "vu0inline.h"

struct ALO;
struct SO;
union VU_VECTOR { QW q; VECTOR v; };
/* a hit mark: an effect held on what was hit */
struct STUCK : RIP {
    s32 anchor; /* 0xF0: the transform its position is given in */
};
#define RIPKIND_HIT_MARK 10

extern "C" {
STUCK *PripNewRipg(void *, int, void *);
QW ConvertXfPos(int, void *, QW);
float GRandInRange(float, float);
void GetNormalVectors__FP6VECTORN30(QW, QW, QW, QW *);
void LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(MATRIX3Q *, QW);
MATRIX3Q BuildRotateVectorsMatrix(QW, QW);
extern char B_003DD490[];
extern QW g_2a2da0, g_2a2db0, g_2a2dc0;
}

static inline float Quadratic(RIPQUADRATIC *curve, float u)
{
    return curve->c0 + u * (curve->c1 + u * curve->c2);
}

/* Leaves a hit mark where an effect hit: `shown` drawn on the surface at `pos`, turned at random about the normal, held in the space of
   `anchor`, shrinking to nothing in five seconds. On a steep surface it also slides down. */
extern "C" STUCK *CreateStuck__FP3RIPP3ALOP2SOP6VECTORT3PP5STUCK(RIP *source, ALO *shown, SO *anchor, QW pos, QW normal)
{
    STUCK *mark = 0;
    VU_VECTOR posLocal;
    QW basis[3];
    VU_VECTOR euler;
    MATRIX3Q turn;
    if (shown != 0) {
        mark = PripNewRipg(B_003DD490, RIPKIND_HIT_MARK, 0);
        if (mark != 0) {
            float zero = 0.0f;
            posLocal.q = ConvertXfPos(0, anchor, pos);
            float lifeFraction = (g_2dded0.t - source->tStart) / source->dtLifetime;
            float scale = Quadratic(&source->radius, lifeFraction) * GRandInRange(0.8f, 1.4f);
            mark->Slot1(posLocal.q, scale, 0);
            mark->palo = shown;
            mark->dtLifetime = 5.0f;
            mark->radius.c2 = -scale;
            mark->anchor = (s32)anchor;
            basis[2] = normal;
            GetNormalVectors__FP6VECTORN30(normal, g_2a2da0, g_2a2db0, basis);
            euler.v.y = zero;
            euler.v.x = zero;
            euler.v.z = GRandInRange(zero, 6.2831855f);
            {
                MATRIX3Q rotation;
                MATRIX3Q product;
                LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(&rotation, euler.q);
                turn = rotation;
                product.row[0] = TransformVectorRowsFirst(turn.row[0], basis[0], basis[1], basis[2]);
                rotation.row[0] = product.row[0];
                product.row[1] = TransformVectorRowsFirst(turn.row[1], basis[0], basis[1], basis[2]);
                rotation.row[1] = product.row[1];
                product.row[2] = TransformVectorRowsFirst(turn.row[2], basis[0], basis[1], basis[2]);
                rotation.row[2] = product.row[2];
                mark->field_0x40 = rotation.row[0];
                mark->field_0x50 = rotation.row[1];
                mark->field_0x60 = rotation.row[2];
            }
            if (__builtin_fabsf(LaneXMoved(DotProduct(normal, g_2a2dc0))) < 0.7f) {
                VU_VECTOR normalFlat;
                MATRIX3Q downhill;
                normalFlat.q = normal;
                normalFlat.v.z = zero;
                MATRIX3Q tilt = BuildRotateVectorsMatrix(normalFlat.q, normal);
                downhill = tilt;
                mark->field_0x90 = TransformVector(VectorScaleX(g_2a2dc0, VectorHolderFromFloat(-50.0f).m_q), downhill.row[0], downhill.row[1], downhill.row[2]);
            }
            ((VECTOR *)&mark->pos)->z = ((VECTOR *)&mark->pos)->z + source->pripg->field_0x158;
        }
    }
    return mark;
}
