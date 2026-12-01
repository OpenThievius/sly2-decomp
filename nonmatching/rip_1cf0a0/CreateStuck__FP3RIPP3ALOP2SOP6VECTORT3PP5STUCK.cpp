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
            RIPQUADRATIC *quad = &src->radius;
            float scale = quad->c0 + u * (u * quad->c2 + quad->c1);
            scale = scale * GRandInRange(0.8f, 1.4f);
            stuck->Slot1(posLocal.q, scale, 0);
            stuck->palo = (struct ALO *)palo;
            stuck->dtLifetime = 5.0f;
            stuck->radius.c2 = -scale;
            stuck->pxf = (s32)pxf;
            basis[2] = normal;
            GetNormalVectors__FP6VECTORN30(normal, g_2a2da0, g_2a2db0, basis);
            euler.v.x = zero;
            euler.v.y = zero;
            euler.v.z = GRandInRange(zero, 6.2831855f);
            {
                MATRIX3Q em;
                MATRIX3Q product;
                LoadRotateMatrixEuler__FP6VECTORP7MATRIX3(&em, euler.q);
                original = em;
                product.row[0] = TransformVector(em.row[0], basis[0], basis[1], basis[2]);
                product.row[2] = TransformVector(em.row[2], basis[0], basis[1], basis[2]);
                product.row[1] = TransformVector(em.row[1], basis[0], basis[1], basis[2]);
                em = product;
                stuck->field_0x40 = em.row[0];
                stuck->field_0x50 = em.row[1];
                stuck->field_0x60 = em.row[2];
            }
            float limit = 0.7f;
            float dot = LaneXMoved(DotProduct(normal, g_2a2dc0));
            if ((dot < 0 ? -dot : dot) < limit) {
                VU_VECTOR flat;
                MATRIX3Q copy;
                MATRIX3Q rot;
                flat.q = GeneralFromVector(normal);
                flat.v.z = zero;
                BuildRotateVectorsMatrix(&rot, flat.q, GeneralFromVector(normal));
                copy = rot;
                VectorHolder scaleUp = VectorHolderFromFloat(-50.0f);
                stuck->field_0x90 = TransformVector(VectorScaleX(g_2a2dc0, scaleUp.m_q), copy.row[0], copy.row[1], copy.row[2]);
            }
            ((VECTOR *)&stuck->pos)->z = ((VECTOR *)&stuck->pos)->z + src->pripg->field_0x158;
        }
    }
    return stuck;
}
