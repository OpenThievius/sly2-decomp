// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rgba.h"
#include "fbsprite.h"
/* a colour in a quadword of its own */
struct RGBAQUAD { RGBA v; u8 unknown_0x4[12]; };
/* two quadword-aligned temporaries, each a transform or a pair of colours */
struct SCRATCH {
    union { AFFINE2D xf; struct { RGBA rgba0; u8 unknown_0x4[12]; RGBA rgba1; u8 unknown_0x14[12]; } colors; } first;
    union { AFFINE2D xf; struct { RGBA rgba0; u8 unknown_0x4[12]; RGBA rgba1; } colors; } second;
};
struct FRAME { AFFINE2D xf; RGBAQUAD outAdd, outMul, rgbaAdd, rgbaMul, rgbaMulSlot; SCRATCH scratch; };
extern "C" void ClearSle(void *psle);
extern "C" void ApplySpriteKeySounds(SPRITELABEL *, int, int);
extern "C" void func_002190F8(SPRITELABEL *, int, int);
extern "C" void ClearSpriteKeySlots(SPRITELABEL *, int, int);
extern "C" void PlaceSpriteKeyCharacters(float, float, SPRITELABEL *, int, int, AFFINE2D *, RGBA *, RGBA *);
extern "C" void CombineColorTransforms(RGBA *, RGBA *, RGBA *, RGBA *, RGBA *, RGBA *);

static inline unsigned char LerpByte(int from, int to, float u)
{
    if (from == to) return to;
    if (from < to) return from + (int)(u * ((float)to + 0.999f - (float)from));
    float inv = 1.0f - u;
    return to + (int)(inv * ((float)from + 0.999f - (float)to));
}
static inline SPRITEINST *PinstFromLabel(SPRITELABEL *label, int iinst)
{
    return (SPRITEINST *)(iinst * sizeof(SPRITEINST) + (uptr)label->psprite->insts);
}
extern "C" void AdvanceSpriteInstance(float dt, SPRITELABEL *label, int iinst, AFFINE2D *pxf, RGBA *prgbaAdd, RGBA *prgbaMul)
{
    FRAME fr;
    SPRITEINST *inst;
    int cslot;
    SLOT *aslot;
    cslot = PinstFromLabel(label, iinst)->cslot;
    int ikey = (unsigned short)PinstFromLabel(label, iinst)->ikeyNext;
    int firstPass = (ikey == 0);
    float tNow = PinstFromLabel(label, iinst)->t;
    float tLast = tNow;
    aslot = PinstFromLabel(label, iinst)->aslot;
    do {
        if (ikey < label->ckey) {
            SPRITEKEY *key = (SPRITEKEY *)(ikey * sizeof(SPRITEKEY) + (uptr)label->akey);
            float tKey = key->t;
            if (tKey <= tNow) {
                tLast = tKey;
                ApplySpriteKeySounds(label, ikey, iinst);
                func_002190F8(label, ikey, iinst);
                ClearSpriteKeySlots(label, ikey, iinst);
                fr.rgbaAdd.v = *prgbaAdd;
                fr.rgbaMul.v = *prgbaMul;
                PlaceSpriteKeyCharacters(tKey, dt, label, ikey, iinst, pxf, &fr.rgbaAdd.v, &fr.rgbaMul.v);
                ikey++;
                PinstFromLabel(label, iinst)->ikeyNext += 1;
                inst = PinstFromLabel(label, iinst);
                if (label->ckey < (unsigned short)inst->ikeyNext) {
                    inst->ikeyNext = label->ckey;
                }
            }
        }
        for (int islot = 0; islot < cslot; islot++) {
            SLOT *slot = &aslot[islot];
            if (slot->pchar == 0 || slot->tUpdated == tLast) continue;
            if (firstPass) {
                RemoveMovieCharacter(slot->pchar, slot);
                continue;
            }
            if (slot->fTween != 0 && slot->pxfTo != 0) {
                float u = (tLast - slot->tFrom) / (slot->tTo - slot->tFrom);
                const float *from = &slot->pxfFrom->a;
                const float *to = &slot->pxfTo->a;
                float *out = &fr.scratch.second.xf.a;
                for (int ig = 0; ig < 6; ig++) {
                    out[ig] = (1.0f - u) * from[ig] + u * to[ig];
                }
                fr.scratch.first.xf = fr.scratch.second.xf;
                fr.xf = fr.scratch.second.xf;
                fr.scratch.first.colors.rgba1 = slot->rgbaAddFrom;
                fr.scratch.second.colors.rgba0 = slot->rgbaAddTo;
                fr.scratch.second.colors.rgba1.r = LerpByte((unsigned char)fr.scratch.first.colors.rgba1.r, (unsigned char)fr.scratch.second.colors.rgba0.r, u);
                fr.scratch.second.colors.rgba1.g = LerpByte((unsigned char)fr.scratch.first.colors.rgba1.g, (unsigned char)fr.scratch.second.colors.rgba0.g, u);
                fr.scratch.second.colors.rgba1.b = LerpByte((unsigned char)fr.scratch.first.colors.rgba1.b, (unsigned char)fr.scratch.second.colors.rgba0.b, u);
                fr.scratch.second.colors.rgba1.a = LerpByte((unsigned char)fr.scratch.first.colors.rgba1.a, (unsigned char)fr.scratch.second.colors.rgba0.a, u);
                fr.scratch.first.colors.rgba0 = fr.scratch.second.colors.rgba1;
                fr.rgbaAdd.v = fr.scratch.first.colors.rgba0;
                fr.scratch.first.colors.rgba1 = slot->rgbaMulFrom;
                fr.scratch.second.colors.rgba0 = slot->rgbaMulTo;
                fr.scratch.second.colors.rgba1.r = LerpByte((unsigned char)fr.scratch.first.colors.rgba1.r, (unsigned char)fr.scratch.second.colors.rgba0.r, u);
                fr.scratch.second.colors.rgba1.g = LerpByte((unsigned char)fr.scratch.first.colors.rgba1.g, (unsigned char)fr.scratch.second.colors.rgba0.g, u);
                fr.scratch.second.colors.rgba1.b = LerpByte((unsigned char)fr.scratch.first.colors.rgba1.b, (unsigned char)fr.scratch.second.colors.rgba0.b, u);
                fr.scratch.second.colors.rgba1.a = LerpByte((unsigned char)fr.scratch.first.colors.rgba1.a, (unsigned char)fr.scratch.second.colors.rgba0.a, u);
                fr.scratch.first.colors.rgba0 = fr.scratch.second.colors.rgba1;
                fr.rgbaMulSlot.v = fr.scratch.first.colors.rgba0;
            } else {
                fr.xf = *slot->pxfFrom;
                fr.rgbaAdd.v = slot->rgbaAddFrom;
                fr.rgbaMulSlot.v = slot->rgbaMulFrom;
            }
            fr.scratch.second.xf.a = fr.xf.a * pxf->a + fr.xf.b * pxf->c;
            fr.scratch.second.xf.b = fr.xf.a * pxf->b + fr.xf.b * pxf->d;
            fr.scratch.second.xf.c = fr.xf.c * pxf->a + fr.xf.d * pxf->c;
            fr.scratch.second.xf.d = fr.xf.c * pxf->b + fr.xf.d * pxf->d;
            fr.scratch.second.xf.e = fr.xf.e * pxf->a + fr.xf.f * pxf->c + pxf->e;
            fr.scratch.second.xf.f = fr.xf.e * pxf->b + fr.xf.f * pxf->d + pxf->f;
            fr.scratch.first.xf = fr.scratch.second.xf;
            fr.xf = fr.scratch.second.xf;
            fr.scratch.first.colors.rgba0 = *prgbaMul;
            fr.scratch.first.colors.rgba1 = *prgbaAdd;
            fr.scratch.second.colors.rgba0 = fr.rgbaMulSlot.v;
            fr.scratch.second.colors.rgba1 = fr.rgbaAdd.v;
            CombineColorTransforms(&fr.scratch.first.colors.rgba0, &fr.scratch.first.colors.rgba1, &fr.scratch.second.colors.rgba0, &fr.scratch.second.colors.rgba1, &fr.outMul.v, &fr.outAdd.v);
            fr.scratch.first.colors.rgba0 = fr.outAdd.v;
            fr.scratch.first.colors.rgba1 = fr.outMul.v;
            UpdateMovieCharacter(slot->pchar, slot, dt, &fr.xf, &fr.scratch.first.colors.rgba0, &fr.scratch.first.colors.rgba1);
            slot->tUpdated = tLast;
            slot->xf = fr.xf;
            slot->rgbaAdd = fr.outAdd.v;
            slot->rgbaMul = fr.outMul.v;
            ClearSle(&slot->pslNext);
        }
        firstPass = 0;
    } while (ikey < label->ckey && label->akey[ikey].t <= tNow);
}
