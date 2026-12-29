// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "rip.h"
#include "alloc.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "vectorquad.h"
#include "hitmark.h"
#include "ripkinds.h"
#include "sw.h"
#include "xf.h"

struct ALO;

extern "C" {
RIP *CreateEffect(SW *, int, RIPG *);
QW ConvertXfPos(XF *, XF *, QW);
float GRandInRange(float, float);
void BuildPerpendicularPair(QW, QW, QW, QW *);
MATRIX3 *LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(MATRIX3 *pmatResult, QW eul);
MATRIX3Q BuildRotateVectorsMatrix(QW, QW);
extern SW g_sw;
extern QW g_2a2da0, g_2a2db0, g_2a2dc0;
}

/* Leaves a hit mark where an effect hit: `shown` drawn on the surface at `pos`, turned at random about the normal, held in the space of
   `anchor`, shrinking to nothing in five seconds. On a steep surface it also slides down. */
extern "C" STUCK *AttachHitMarkEffect(RIP *source, ALO *shown, XF *anchor, QW pos, QW normal)
{
    STUCK *mark = 0;
    VECTORQUAD posLocal;
    QW basis[3];
    VECTORQUAD euler;
    MATRIX3Q turn;
    if (shown != 0) {
        mark = (STUCK *)CreateEffect(&g_sw, RIPKIND_HIT_MARK, 0);
        if (mark != 0) {
            float zero = 0.0f;
            posLocal.q = ConvertXfPos(0, anchor, pos);
            float lifeFraction = (g_2dded0.t - source->tStart) / source->dtLifetime;
            float scale = source->radius.At(lifeFraction) * GRandInRange(0.8f, 1.4f);
            mark->Slot1(posLocal.q, scale, 0);
            mark->palo = shown;
            mark->dtLifetime = 5.0f;
            mark->radius.c2 = -scale;
            mark->anchor = anchor;
            basis[2] = normal;
            BuildPerpendicularPair(normal, g_2a2da0, g_2a2db0, basis);
            euler.v.y = zero;
            euler.v.x = zero;
            euler.v.z = GRandInRange(zero, 6.2831855f);
            {
                MATRIX3Q rotation;
                MATRIX3Q product;
                LoadRotateMatrixEuler__FP6VECTORP7MATRIX3((MATRIX3 *)&rotation, euler.q);
                turn = rotation;
                product.row[0] = TransformVectorRowsFirst(turn.row[0], basis[0], basis[1], basis[2]);
                rotation.row[0] = product.row[0];
                product.row[1] = TransformVectorRowsFirst(turn.row[1], basis[0], basis[1], basis[2]);
                rotation.row[1] = product.row[1];
                product.row[2] = TransformVectorRowsFirst(turn.row[2], basis[0], basis[1], basis[2]);
                rotation.row[2] = product.row[2];
                mark->rotation = rotation;
            }
            if (__builtin_fabsf(LaneXMoved(DotProduct(normal, g_2a2dc0))) < 0.7f) {
                VECTORQUAD normalFlat;
                MATRIX3Q downhill;
                normalFlat.q = normal;
                normalFlat.v.z = zero;
                MATRIX3Q tilt = BuildRotateVectorsMatrix(normalFlat.q, normal);
                downhill = tilt;
                mark->velocity = TransformVector(VectorScaleX(g_2a2dc0, VectorHolderFromFloat(-50.0f).m_q), downhill.row[0], downhill.row[1], downhill.row[2]);
            }
            ((VECTOR *)&mark->pos)->z += source->pripg->field_0x158;
        }
    }
    return mark;
}
