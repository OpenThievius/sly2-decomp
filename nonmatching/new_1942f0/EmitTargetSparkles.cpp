// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "jt.h"
#include "emitter.h"
#include "vu0inline.h"

union VU_SCALE { QW q; VECTOR v; };

/* the target a TGT names, as this function sees it: slot 5 picks a point on it and the normal there */
struct TARGETVIEW : TGTDEF {
    virtual void GetPoint(float s, VECTOR *ppos, VECTOR *pnormal);
};

struct JTSPARKLE { u8 unknown_0x0[0x12F8]; EMITTER *pemitter; };

extern float g_2dded0[];
float GRandInRange(float, float);
void OnEmitterValuesChanged(EMITTER *);
void EmitBlips(EMITB *, EMITG *, int, VECTOR *, VECTOR *, float *, float *, VECTOR *, VECTOR *);

static inline float GRandInLm(LM *plm) { return GRandInRange(plm->gMin, plm->gMax); }

void EmitTargetSparkles(SW *psw, JT *pjt, int ctgt, TGT *atgt)
{
    EMITTER *pemitter = ((JTSPARKLE *)pjt)->pemitter;
    if (pemitter == 0)
        return;
    if (pemitter->ensured)
        OnEmitterValuesChanged(pemitter);
    EMITV *pemitv = &pemitter->pemitb->emitv;
    VECTOR apos[10];
    VECTOR av[10];
    float atCreated[10];
    float atDestroy[10];
    int cblip = 0;
    for (int itgt = 0; itgt < ctgt; itgt++) {
        TGT *ptgt = &atgt[itgt];
        if (ptgt->iRank == -1)
            continue;
        float uBlips = pemitter->lmRate.gMax * g_2dded0[1];
        float uRand = GRandInRange(0.0f, 1.0f);
        int cblipNew = (int)uBlips;
        if (uRand < uBlips - cblipNew)
            cblipNew++;
        while (--cblipNew >= 0) {
            VECTOR pos;
            VECTOR normal;
            VECTOR v;
            VU_SCALE scale;
            ((TARGETVIEW *)ptgt->ptgtdef)->GetPoint(ptgt->s, &pos, &normal);
            scale.q = VectorFromFloat(GRandInLm((LM *)pemitv));
            *(QW *)&v = VectorScaleX(*(QW *)&normal, scale.q);
            float tNow = g_2dded0[0];
            float tCreated = tNow - GRandInLm(&pemitv->fields.birth);
            atCreated[cblip] = tCreated;
            atDestroy[cblip] = tCreated + pemitv->fields.duration;
            if (pemitv->fields.skip.gMin != pemitv->fields.skip.gMax) {
                QW posStart = *(QW *)&pos;
                scale.q = VectorFromFloat(GRandInLm(&pemitv->fields.skip));
                *(QW *)&pos = ScaleAddX(posStart, *(QW *)&v, scale.q);
            }
            apos[cblip] = pos;
            av[cblip] = v;
            cblip++;
            if ((unsigned)cblip >= 10)
                goto LEmit;
        }
    }
LEmit:
    if (cblip > 0) {
        EMITG emitg;
        memset(&emitg, 0, sizeof(emitg));
        emitg.plo = pemitter;
        emitg.ppblipg = &pemitter->pblipg;
        EmitBlips(pemitter->pemitb, &emitg, cblip, apos, av, atCreated, atDestroy, 0, 0);
    }
}
