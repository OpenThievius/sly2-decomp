// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "blip.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern s32 D_002BC9C0;

void RemoveBlip(BLIP *pblip);
extern "C" {
float RadNormalize__Ff(float rad);
void ProjectBlipgTransformAccel__FP5BLIPGf(BLIPG *pblipg, float dt);
MATRIX4 CalculateEmitdvMatrix(EMITDV *);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
}

/* v as a point transformed by mat (rotation rows, then the translation row) */
static inline QW TransformPointByMatrix(QW v, const MATRIX4 &mat)
{
    return TransformPoint(v, mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
}

/* moves every particle of the group by one frame from its blip's current buffer into the other one, drops the expired ones and
   recomputes the group's bounding sphere */
void ProjectBlipgTransform(BLIPG *pblipg, float dt, int)
{
    MATRIX4 matDv;
    if (pblipg->mode == 0) {
        if (D_002BC9C0 == 0) {
            ProjectBlipgTransformAccel__FP5BLIPGf(pblipg, dt);
            return;
        }
        matDv = CalculateEmitdvMatrix(&pblipg->emitdv);
    }
    VECTOR posMin = {3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f};
    VECTOR posMax = {-3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f};
    DLI dli;
    PushDli(&dli, &pblipg->dlBlips);
    BLIP *pblip;
    for (pblip = (BLIP *)PvStep(&dli); pblip != 0; pblip = (BLIP *)PvStep(&dli)) {
        int iNew = 0;
        int cDead = 0;
        BLIPBUF *pbufOld = &pblip->buffers[pblip->iblipfLatest];
        int ibufNew = (pblip->iblipfLatest + 1) & 1;
        BLIPBUF *pbufNew = &pblip->buffers[ibufNew];
        for (int iOld = 0; iOld < pblip->cblipe; iOld++) {
            VECTOR *pposOld = &pbufOld->pos[iOld];
            VECTOR *pvelOld = &pbufOld->vel[iOld];
            BLIPROW *prowOld = &pbufOld->row[iOld];
            VECTOR *pposNew = &pbufNew->pos[iNew];
            VECTOR *pvelNew = &pbufNew->vel[iNew];
            BLIPROW *prowNew = &pbufNew->row[iNew];
            if (g_2dded0.t >= pvelOld->w) {
                cDead++;
                continue;
            }
            switch (pblipg->mode) {
            case 0: {
                QW vel = TransformPointByMatrix(*(QW *)pvelOld, matDv);
                *(QW *)pvelNew = vel;
                QW pos = *(QW *)pposOld;
                *(QW *)pposNew = ScaleAddX(pos, vel, VectorHolderFromMemory(g_2dded0.dt).m_q);
                break;
            }
            case 1: {
                QW vel = *(QW *)pvelOld;
                *(QW *)pvelNew = vel;
                QW pos = *(QW *)pposOld;
                *(QW *)pposNew = ScaleAddX(pos, vel, VectorHolderFromMemory(g_2dded0.dt).m_q);
                break;
            }
            case 2: {
                float dtLeft = pvelOld->w - g_2dded0.t;
                EvaluateBezierPos__FfffP6VECTORN63(dtLeft, dtLeft <? g_2dded0.dt, 1.0f, *(QW *)pposOld, *(QW *)pvelOld,
                                                   *(QW *)&((BLIPSPR *)pblip->psp)[iOld].vel, *(QW *)&((BLIPSPR *)pblip->psp)[iOld].pos, (QW *)pposNew, (QW *)pvelNew, 0);
                if (iNew != iOld)
                    ((BLIPSPR *)pblip->psp)[iNew] = ((BLIPSPR *)pblip->psp)[iOld];
                break;
            }
            }
            pposNew->w = pposOld->w;
            pvelNew->w = pvelOld->w;
            *prowNew = *prowOld;
            if (pblipg->blipok == 2)
                prowNew->spin = RadNormalize__Ff(prowOld->spin + prowOld->angle * g_2dded0.dt);
            *(QW *)&posMin = VectorMiniXyz(*(QW *)&posMin, *(QW *)pposNew);
            *(QW *)&posMax = VectorMaxXyz(*(QW *)&posMax, *(QW *)pposNew);
            iNew++;
        }
        pblip->cblipe -= cDead;
        pblipg->cblipe -= cDead;
        if (pblip->cblipe <= 0)
            RemoveBlip(pblip);
        else
            pblip->iblipfLatest = ibufNew;
    }
    if (pblipg->cblipe <= 0) {
        pblipg->Remove();
    } else {
        QW maximum = *(QW *)&posMax;
        VectorHolder half = VectorHolderFromFloat(0.5f);
        QW center = BlendX(half.m_q, *(QW *)&posMin, half.m_q, maximum);
        pblipg->center = center;
        pblipg->radius = LaneX(SqrtX(SquaredLength(VectorSub(center, maximum)))) + pblipg->radiusBase;
    }
    PopDli(&dli);
}
