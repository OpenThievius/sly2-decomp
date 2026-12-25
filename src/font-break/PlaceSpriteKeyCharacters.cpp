// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "fbsprite.h"
#include "lm.h"
extern "C" void ClearSle(void *);
extern "C" void CombineColorTransforms(RGBA *, RGBA *, RGBA *, RGBA *, RGBA *, RGBA *);
extern "C" void PlaceMovieCharacter(MOVIECHAR *, SLOT *, void *, RGBA *, RGBA *);
extern "C" void UpdateMovieCharacter(MOVIECHAR *, SLOT *, float, AFFINE2D *, RGBA *, RGBA *);
extern "C" void RemoveMovieCharacter(MOVIECHAR *, SLOT *);
float GLimitLm(LM *, float);

static inline float ItoF(int v) { return (float)v; }
static inline int LerpByte(int from, int to, float u)
{
    if (from == to) return to;
    if (from < to) return from + (int)(u * (ItoF(to) + 0.999f - ItoF(from)));
    float inv = 1.0f - u;
    return to + (int)(inv * (ItoF(from) + 0.999f - ItoF(to)));
}
/* all four bytes at once */
static inline void SetRgbaWord(RGBA *prgba, u32 w)
{
    *(u32 *)prgba = w;
}
extern "C" void PlaceSpriteKeyCharacters(float tKey, float dt, SPRITELABEL *label, int ikey, int iinst, AFFINE2D *pxf, RGBA *prgbaAdd, RGBA *prgbaMul)
{
    SPRITEINST *inst = (SPRITEINST *)(iinst * sizeof(SPRITEINST) + (uptr)label->psprite->insts);
    SLOT *aslot = inst->aslot;
    SPRITEKEY *key = &label->akey[ikey];
    for (int iplace = 0; iplace < key->cplace; iplace++) {
        SPRITEPLACE *place = &key->aplace[iplace];
        int islot = place->islot;
        int cmask = place->cmask;
        int idChar = place->idChar;
        SLOT *slot = &aslot[islot];
        SPRITEPAIR *pair = 0;
        if (place->icolor >= 0) pair = &key->apair[place->icolor];
        AFFINE2D xf;
        RGBA outAdd, outMul;
        RGBA addSlot, mulSlot;
        SetRgbaWord(&slot->rgbaAddFrom, 0x7F7F7F7F);
        SetRgbaWord(&addSlot, 0x7F7F7F7F);
        SetRgbaWord(&slot->rgbaMulFrom, 0xFFFFFFFF);
        SetRgbaWord(&mulSlot, 0xFFFFFFFF);
        if (pair) {
            addSlot = slot->rgbaAddFrom = pair->add;
            mulSlot = slot->rgbaMulFrom = pair->mul;
        }
        slot->pxfFrom = &place->xf;
        slot->tFrom = key->t;
        slot->pxfTo = 0;
        slot->tTo = 0.0f;
        if (place->fTween != 0) {
            for (int ikeyNext = ikey + 1; ikeyNext < label->ckey && slot->pxfTo == 0; ikeyNext++) {
                SPRITEKEY *keyNext = &label->akey[ikeyNext];
                for (int iplaceNext = 0; iplaceNext < keyNext->cplace; iplaceNext++) {
                    if (keyNext->aplace[iplaceNext].islot == islot) {
                        slot->pxfTo = &keyNext->aplace[iplaceNext].xf;
                        slot->tTo = keyNext->t;
                        int icolor = keyNext->aplace[iplaceNext].icolor;
                        if (icolor >= 0) {
                            slot->rgbaAddTo = keyNext->apair[icolor].add;
                            slot->rgbaMulTo = keyNext->apair[icolor].mul;
                        } else {
                            slot->rgbaAddTo = slot->rgbaAddFrom;
                            slot->rgbaMulTo = slot->rgbaMulFrom;
                        }
                        break;
                    }
                }
            }
        }
        if (place->fTween != 0 && slot->pxfTo != 0 && slot->tFrom < slot->tTo) {
            LM limits;
            float u;
            {
                LM range;
                memset(&range, 0, sizeof(LM));
                range.gMin = slot->tFrom;
                range.gMax = slot->tTo;
                limits = range;
            }
            u = (GLimitLm(&limits, dt) - slot->tFrom) / (slot->tTo - slot->tFrom);
            {
                AFFINE2D xfLerped; /* written, never read, as in retail */
                AFFINE2D lerped;
                const float *from = &slot->pxfFrom->a;
                const float *to = &slot->pxfTo->a;
                for (int ig = 0; ig < 6; ig++) {
                    (&lerped.a)[ig] = (1.0f - u) * from[ig] + u * to[ig];
                }
                xfLerped = lerped;
                xf = lerped;
            }
            {
                RGBA color;
                RGBA from = slot->rgbaAddFrom;
                RGBA to = slot->rgbaAddTo;
                RGBA lerped;
                lerped.r = LerpByte(from.r, to.r, u);
                lerped.g = LerpByte(from.g, to.g, u);
                lerped.b = LerpByte(from.b, to.b, u);
                lerped.a = LerpByte(from.a, to.a, u);
                color = lerped;
                addSlot = color;
            }
            {
                RGBA color;
                RGBA from = slot->rgbaMulFrom;
                RGBA to = slot->rgbaMulTo;
                RGBA lerped;
                lerped.r = LerpByte(from.r, to.r, u);
                lerped.g = LerpByte(from.g, to.g, u);
                lerped.b = LerpByte(from.b, to.b, u);
                lerped.a = LerpByte(from.a, to.a, u);
                color = lerped;
                mulSlot = color;
            }
        } else {
            xf = *slot->pxfFrom;
            addSlot = slot->rgbaAddFrom;
            mulSlot = slot->rgbaMulFrom;
        }
        {
            AFFINE2D xfPlaced; /* written, never read, as in retail */
            AFFINE2D child;
            child.a = xf.a * pxf->a + xf.b * pxf->c;
            child.b = xf.a * pxf->b + xf.b * pxf->d;
            child.c = xf.c * pxf->a + xf.d * pxf->c;
            child.d = xf.c * pxf->b + xf.d * pxf->d;
            child.e = xf.e * pxf->a + xf.f * pxf->c + pxf->e;
            child.f = xf.e * pxf->b + xf.f * pxf->d + pxf->f;
            xfPlaced = child;
            xf = child;
        }
        {
            RGBA parentMul = *prgbaMul;
            RGBA parentAdd = *prgbaAdd;
            RGBA childMul = mulSlot;
            RGBA childAdd = addSlot;
            CombineColorTransforms(&parentMul, &parentAdd, &childMul, &childAdd, &outMul, &outAdd);
        }
        if (idChar > 0) {
            if (slot->pchar != 0) {
                if (slot->pchar->idChar == idChar) {
                    RGBA add = outAdd;
                    RGBA mul = outMul;
                    UpdateMovieCharacter(slot->pchar, slot, dt, &xf, &add, &mul);
                } else {
                    RemoveMovieCharacter(slot->pchar, slot);
                    RGBA add = outAdd;
                    RGBA mul = outMul;
                    PlaceMovieCharacter(&label->pblot->achar[idChar], slot, &xf, &add, &mul);
                }
            } else {
                RGBA add = outAdd;
                RGBA mul = outMul;
                PlaceMovieCharacter(&label->pblot->achar[idChar], slot, &xf, &add, &mul);
            }
        } else {
            RGBA add = outAdd;
            RGBA mul = outMul;
            UpdateMovieCharacter(slot->pchar, slot, dt, &xf, &add, &mul);
        }
        slot->tUpdated = tKey;
        slot->xf = xf;
        slot->rgbaAdd = outAdd;
        slot->rgbaMul = outMul;
        slot->fTween = place->fTween;
        slot->flag = place->flag;
        slot->idDepth = place->idDepth;
        ClearSle(&slot->pslNext);
        if (cmask != 0) {
            slot->maskMode = 1;
            aslot[islot + cmask].maskMode = 4;
        } else if (slot->maskMode != 4) {
            slot->maskMode = 0;
        }
    }
}
