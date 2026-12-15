/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "fbsprite.h"
struct P16 { RGBA v; u8 unknown_0x4[12]; };
struct TMP { union { AFFINE2D dummy; struct { RGBA t0; u8 unknown_0x4[12]; RGBA t1; u8 unknown_0x14[12]; } c; } v; union { AFFINE2D lerped, prod; struct { RGBA t2; u8 unknown_0x4[12]; RGBA t3; } c; } u; };
struct FRAME { AFFINE2D xf; P16 outAdd, outMul, s40, s50, s60; TMP tmp; };
extern "C" void ClearSle(void *);
extern "C" void CombineColorTransforms(RGBA *, RGBA *, RGBA *, RGBA *, RGBA *, RGBA *);
extern "C" void func_00215850(MOVIECHAR *, SLOT *, float, AFFINE2D *, RGBA *, RGBA *);
extern "C" void func_00215730(MOVIECHAR *, SLOT *, AFFINE2D *, RGBA *, RGBA *);
extern "C" void func_002158C0(MOVIECHAR *, SLOT *);
#include "lm.h"
extern float GLimitLm__FP2LMf(LM *, float);
extern "C" void *MemsetPlain(void *, int, unsigned int) __asm__("memset");
static inline unsigned char LerpByte(int from, int to, float u)
{
    if (from == to) return to;
    if (from < to) return from + (int)(u * ((float)to + 0.999f - (float)from));
    float inv = 1.0f - u;
    return to + (int)(inv * ((float)from + 0.999f - (float)to));
}
extern "C" void PlaceSpriteKeyCharacters(float tKey, float gAdvance, SPRITELABEL *label, int ikey, int iinst, AFFINE2D *pxf, RGBA *prgbaAdd, RGBA *prgbaMul)
{
    SLOT *aslot;
    SPRITEKEY *pkey = &label->akey[ikey];
    aslot = (label->psprite->insts + iinst)->aslot;
    if (pkey->cplace == 0) return;
    unsigned defAdd = 0x7F7F7F7F;
    unsigned defMul = 0xFFFFFFFF;
    int iplace = 0;
    do {
        FRAME fr;
        SPRITEPLACE *pplace = &pkey->aplace[iplace];
        int islot = pplace->islot;
        int cmask = pplace->cmask;
        int idChar = pplace->idChar;
        SLOT *slot = &aslot[islot];
        SPRITEPAIR *pcolor = 0;
        if (pplace->icolor >= 0) pcolor = pkey->apair + pplace->icolor;
        *(unsigned *)&fr.s40.v = *(unsigned *)&slot->rgbaAddFrom = defAdd;
        *(unsigned *)&fr.s50.v = *(unsigned *)&slot->rgbaMulFrom = defMul;
        if (pcolor) {
            fr.s40.v = slot->rgbaAddFrom = pcolor->add;
            fr.s50.v = slot->rgbaMulFrom = pcolor->mul;
        }
        slot->pxfFrom = &pplace->xf;
        slot->tFrom = pkey->t;
        slot->pxfTo = 0;
        slot->tTo = 0.0f;
        if (pplace->fTween != 0) {
            int ikeyNext = ikey + 1;
            if (ikeyNext < label->ckey) {
                do {
                    SPRITEKEY *pkeyNext = &label->akey[ikeyNext];
                    if (pkeyNext->cplace != 0) {
                        int iplaceNext = 0;
                        do {
                            SPRITEPLACE *pplaceNext = &pkeyNext->aplace[iplaceNext];
                            if (pplaceNext->islot == islot) {
                                slot->pxfTo = &pplaceNext->xf;
                                slot->tTo = pkeyNext->t;
                                if (pplaceNext->icolor >= 0) {
                                    SPRITEPAIR *pcolorNext = pkeyNext->apair + pplaceNext->icolor;
                                    slot->rgbaAddTo = pcolorNext->add;
                                    slot->rgbaMulTo = pcolorNext->mul;
                                } else {
                                    slot->rgbaAddTo = slot->rgbaAddFrom;
                                    slot->rgbaMulTo = slot->rgbaMulFrom;
                                }
                                break;
                            }
                        } while (++iplaceNext < pkeyNext->cplace);
                    }
                } while (++ikeyNext < label->ckey && slot->pxfTo == 0);
            }
        }
        if (pplace->fTween != 0 && slot->pxfTo != 0 && slot->tFrom < slot->tTo) {
            MemsetPlain(&fr.tmp.v.c.t1, 0, 8);
            ((float *)&fr.tmp.v.c.t1)[0] = slot->tFrom;
            ((float *)&fr.tmp.v.c.t1)[1] = slot->tTo;
            *(LM *)&fr.tmp.v.c.t0 = *(LM *)&fr.tmp.v.c.t1;
            float u = (GLimitLm__FP2LMf((LM *)&fr.tmp.v.c.t0, gAdvance) - slot->tFrom) / (slot->tTo - slot->tFrom);
            const float *from = &slot->pxfFrom->a;
            const float *to = &slot->pxfTo->a;
            float *out = &fr.tmp.u.lerped.a;
            for (int ig = 0; ig < 6; ig++) {
                out[ig] = (1.0f - u) * from[ig] + u * to[ig];
            }
            fr.tmp.v.dummy = fr.tmp.u.lerped;
            fr.xf = fr.tmp.u.lerped;
            fr.tmp.v.c.t1 = slot->rgbaAddFrom;
            fr.tmp.u.c.t2 = slot->rgbaAddTo;
            fr.tmp.u.c.t3.r = LerpByte(fr.tmp.v.c.t1.r, fr.tmp.u.c.t2.r, u);
            fr.tmp.u.c.t3.g = LerpByte(fr.tmp.v.c.t1.g, fr.tmp.u.c.t2.g, u);
            fr.tmp.u.c.t3.b = LerpByte(fr.tmp.v.c.t1.b, fr.tmp.u.c.t2.b, u);
            fr.tmp.u.c.t3.a = LerpByte(fr.tmp.v.c.t1.a, fr.tmp.u.c.t2.a, u);
            fr.tmp.v.c.t0 = fr.tmp.u.c.t3;
            fr.s40.v = fr.tmp.v.c.t0;
            fr.tmp.v.c.t1 = slot->rgbaMulFrom;
            fr.tmp.u.c.t2 = slot->rgbaMulTo;
            fr.tmp.u.c.t3.r = LerpByte(fr.tmp.v.c.t1.r, fr.tmp.u.c.t2.r, u);
            fr.tmp.u.c.t3.g = LerpByte(fr.tmp.v.c.t1.g, fr.tmp.u.c.t2.g, u);
            fr.tmp.u.c.t3.b = LerpByte(fr.tmp.v.c.t1.b, fr.tmp.u.c.t2.b, u);
            fr.tmp.u.c.t3.a = LerpByte(fr.tmp.v.c.t1.a, fr.tmp.u.c.t2.a, u);
            fr.tmp.v.c.t0 = fr.tmp.u.c.t3;
            fr.s60.v = fr.tmp.v.c.t0;
        } else {
            fr.xf = *slot->pxfFrom;
            fr.s40.v = slot->rgbaAddFrom;
            fr.s60.v = slot->rgbaMulFrom;
        }
        fr.tmp.u.lerped.a = fr.xf.a * pxf->a + fr.xf.b * pxf->c;
        fr.tmp.u.lerped.b = fr.xf.a * pxf->b + fr.xf.b * pxf->d;
        fr.tmp.u.lerped.c = fr.xf.c * pxf->a + fr.xf.d * pxf->c;
        fr.tmp.u.lerped.d = fr.xf.c * pxf->b + fr.xf.d * pxf->d;
        fr.tmp.u.lerped.e = fr.xf.e * pxf->a + fr.xf.f * pxf->c + pxf->e;
        fr.tmp.u.lerped.f = fr.xf.e * pxf->b + fr.xf.f * pxf->d + pxf->f;
        fr.xf = fr.tmp.u.lerped;
        fr.tmp.v.dummy = fr.tmp.u.lerped;
        fr.tmp.v.c.t0 = *prgbaMul;
        fr.tmp.v.c.t1 = *prgbaAdd;
        fr.tmp.u.c.t2 = fr.s60.v;
        fr.tmp.u.c.t3 = fr.s40.v;
        CombineColorTransforms(&fr.tmp.v.c.t0, &fr.tmp.v.c.t1, &fr.tmp.u.c.t2, &fr.tmp.u.c.t3, &fr.outMul.v, &fr.outAdd.v);
        if (idChar > 0) {
            MOVIECHAR *pcharOld = slot->pchar;
            MOVIECHAR *pcharNew = (MOVIECHAR *)((u8 *)label->pblot->achar + idChar * 0x40);
            if (pcharOld == 0) {
                fr.tmp.v.c.t0 = fr.outAdd.v;
                fr.tmp.v.c.t1 = fr.outMul.v;
                func_00215730(pcharNew, slot, &fr.xf, &fr.tmp.v.c.t0, &fr.tmp.v.c.t1);
            } else if (pcharOld->idChar == idChar) {
                fr.tmp.v.c.t0 = fr.outAdd.v;
                fr.tmp.v.c.t1 = fr.outMul.v;
                func_00215850(pcharOld, slot, gAdvance, &fr.xf, &fr.tmp.v.c.t0, &fr.tmp.v.c.t1);
            } else {
                func_002158C0(pcharOld, slot);
                fr.tmp.v.c.t0 = fr.outAdd.v;
                fr.tmp.v.c.t1 = fr.outMul.v;
                func_00215730(pcharNew, slot, &fr.xf, &fr.tmp.v.c.t0, &fr.tmp.v.c.t1);
            }
        } else {
            fr.tmp.v.c.t0 = fr.outAdd.v;
            fr.tmp.v.c.t1 = fr.outMul.v;
            func_00215850(slot->pchar, slot, gAdvance, &fr.xf, &fr.tmp.v.c.t0, &fr.tmp.v.c.t1);
        }
        slot->tUpdated = tKey;
        slot->xf = fr.xf;
        slot->rgbaAdd = fr.outAdd.v;
        slot->rgbaMul = fr.outMul.v;
        slot->fTween = pplace->fTween;
        slot->flag = pplace->flag;
        slot->idDepth = pplace->idDepth;
        ClearSle(&slot->pslNext);
        if (cmask == 0) {
            if (slot->maskMode != 4) slot->maskMode = 0;
        } else {
            slot->maskMode = 1;
            aslot[islot + cmask].maskMode = 4;
        }
    } while (++iplace < pkey->cplace);
}
