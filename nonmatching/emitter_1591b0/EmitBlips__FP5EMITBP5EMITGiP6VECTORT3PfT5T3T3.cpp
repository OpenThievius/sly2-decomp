// SPDX-License-Identifier: GPL-3.0-or-later
#include "blip.h"
#include "cm.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" void *memset(void *, int, unsigned int);

extern "C" SW B_003DD490;
extern "C" BLIPG *PblipgNew(SW *);
extern "C" BLIP *PblipNew__FP5BLIPG(SW *, BLIPG *);
extern "C" void SetBlipgEmitb__FP5BLIPGP5EMITB(BLIPG *, EMITB *);
extern "C" int NRandInRange(int, int);
extern "C" float GRandInRange(float, float);

void EmitBlips(EMITB *pemitb, EMITG *pemitg, int cblip,
    VECTOR *apos, VECTOR *av, float *atc, float *atd, VECTOR *apos2, VECTOR *av2)
{
    BLIPG *pblipg = 0;
    if (pemitg != 0 && pemitg->ppblipg != 0)
        pblipg = *pemitg->ppblipg;
    BLIP *pblip;
    if (pblipg != 0) {
        pblip = (BLIP *)pblipg->dlBlips.head;
    } else {
        pblipg = PblipgNew(&B_003DD490);
        if (pblipg == 0)
            return;
        if (pemitg != 0 && pemitg->ppblipg != 0)
            *pemitg->ppblipg = pblipg;
        SetBlipgEmitb__FP5BLIPGP5EMITB(pblipg, pemitb);
        if (pemitg != 0 && pemitg->plo != 0)
            pblipg->SubscribeObject(pemitg->plo);
        if (pblipg == 0)
            return;
        pblip = (BLIP *)pblipg->dlBlips.head;
    }
    int iblip = 0;
    while (iblip < cblip) {
        if (pblip == 0) {
            pblip = PblipNew__FP5BLIPG(&B_003DD490, pblipg);
            if (pblip == 0)
                return;
        }
        unsigned int index = pblip->cblipe;
        if (index < 0x2B) {
            while (iblip < cblip) {
                BLIPBUF *buf = &pblip->buffers[0];
                buf->pos[index] = apos[iblip];
                buf->pos[index].w = atc[iblip];
                buf->vel[index] = av[iblip];
                buf->vel[index].w = atd[iblip];
                BLIPROW *row = &buf->row[index];
                memset(row, 0, sizeof(*row));
                row->frame = NRandInRange(0, pblipg->hasColor - 1);
                if (pblipg->fEven != 0)
                    row->frame &= ~1;
                if (pemitb->params.oidA != 0)
                    row->row = NRandInRange(0, pblipg->cqwTexture - 1);
                if (pblipg->blipok == 2) {
                    float angle = GRandInRange(pemitb->params.blipAngle.min, pemitb->params.blipAngle.max);
                    row->angle = angle;
                    if (pemitb->params.payload == 0 &&
                        LaneX(DotProduct(B_002DDF40.mat.row[1], *(QW *)&buf->vel[index])) > 0.0f)
                        row->angle = -angle;
                    if (pemitb->params.field_0x34Word != 0)
                        row->spin = GRandInRange(-3.1415927f, 3.1415927f);
                }
                if (pblipg->mode == 2) {
                    BLIPSPR *sprites = (BLIPSPR *)pblip->psp;
                    sprites[index].vel = av2[iblip];
                    sprites[index].pos = apos2[iblip];
                }
                pblip->buffers[1].pos[index] = buf->pos[index];
                pblip->buffers[1].vel[index] = buf->vel[index];
                pblip->buffers[1].row[index] = *row;
                ++index;
                ++pblip->cblipe;
                ++pblipg->cblipe;
                ++iblip;
                if (index >= 0x2B)
                    break;
            }
        }
        pblip = (BLIP *)pblip->dle.next;
    }
}
