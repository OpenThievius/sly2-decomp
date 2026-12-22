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
struct STUCK : RIP {
    s32 pxf; /* 0xF0 */
};
extern "C" {
STUCK *PripNewRipg(void *, int, void *);
QW ConvertXfPos(int, void *, QW);
float GRandInRange(float, float);
void GetNormalVectors__FP6VECTORN30(QW, QW, QW, QW *);
void LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(MATRIX3Q *, QW);
void BuildRotateVectorsMatrix(MATRIX3Q *, QW, QW);
extern char B_003DD490[];
extern QW g_2a2da0, g_2a2db0, g_2a2dc0;
}

static inline float Quadratic(RIPQUADRATIC *pcoeffs, float u)
{
    return pcoeffs->c0 + u * (pcoeffs->c1 + u * pcoeffs->c2);
}

extern "C" STUCK *CreateStuck__FP3RIPP3ALOP2SOP6VECTORT3PP5STUCK(RIP *src, ALO *palo, SO *pxf, QW pos, QW normal)
{
    STUCK *stuck = 0;
    VU_VECTOR posLocal;
    QW basis[3];
    VU_VECTOR euler;
    MATRIX3Q original;
    if (palo != 0) {
        stuck = PripNewRipg(B_003DD490, 10, 0);
        if (stuck != 0) {
            float zero = 0.0f;
            posLocal.q = ConvertXfPos(0, pxf, pos);
            float u = (g_2dded0.t - src->tStart) / src->dtLifetime;
            float scale = Quadratic(&src->radius, u) * GRandInRange(0.8f, 1.4f);
            stuck->Slot1(posLocal.q, scale, 0);
            stuck->palo = (struct ALO *)palo;
            stuck->dtLifetime = 5.0f;
            stuck->radius.c2 = -scale;
            stuck->pxf = (s32)pxf;
            basis[2] = normal;
            GetNormalVectors__FP6VECTORN30(normal, g_2a2da0, g_2a2db0, basis);
            euler.v.y = zero;
            euler.v.x = zero;
            euler.v.z = GRandInRange(zero, 6.2831855f);
            {
                MATRIX3Q em;
                MATRIX3Q product;
                LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(&em, euler.q);
                original = em;
                product.row[0] = TransformVectorRowsFirst(original.row[0], basis[0], basis[1], basis[2]);
                em.row[0] = product.row[0];
                product.row[1] = TransformVectorRowsFirst(original.row[1], basis[0], basis[1], basis[2]);
                em.row[1] = product.row[1];
                product.row[2] = TransformVectorRowsFirst(original.row[2], basis[0], basis[1], basis[2]);
                em.row[2] = product.row[2];
                stuck->field_0x40 = em.row[0];
                stuck->field_0x50 = em.row[1];
                stuck->field_0x60 = em.row[2];
            }
            if (__builtin_fabsf(LaneXMoved(DotProduct(normal, g_2a2dc0))) < 0.7f) {
                VU_VECTOR flat;
                MATRIX3Q copy;
                MATRIX3Q rot;
                flat.q = normal;
                flat.v.z = zero;
                BuildRotateVectorsMatrix(&rot, flat.q, normal);
                copy = rot;
                stuck->field_0x90 = TransformVector(VectorScaleX(g_2a2dc0, VectorHolderFromFloat(-50.0f).m_q), copy.row[0], copy.row[1], copy.row[2]);
            }
            ((VECTOR *)&stuck->pos)->z = ((VECTOR *)&stuck->pos)->z + src->pripg->field_0x158;
        }
    }
    return stuck;
}
