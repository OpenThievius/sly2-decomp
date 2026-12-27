#include "sly2.h"
#include "fbsprite.h"
/* two quadword-aligned temporaries, each a transform or a pair of colours */
struct SCRATCH {
    union { AFFINE2D xf; struct { RGBA rgba0; u8 unknown_0x4[12]; RGBA rgba1; u8 unknown_0x14[12]; } colors; } first;
    union { AFFINE2D xf; struct { RGBA rgba0; u8 unknown_0x4[12]; RGBA rgba1; } colors; } second;
};
extern "C" void ClearSle(void *psle);
extern "C" void CombineColorTransforms(RGBA *, RGBA *, RGBA *, RGBA *, RGBA *, RGBA *);

static inline float ItoF(int v) { return (float)v; }
// steer-ok: returns char, not unsigned char: the insn count before GCSE decides which of two equal-priority addresses gets the lower register (matching.md "Register allocation"); the code is otherwise identical
static inline char LerpByte(int from, int to, float u)
{
    if (from == to) return to;
    if (from < to) return from + (int)(u * (ItoF(to) + 0.999f - ItoF(from)));
    float inv = 1.0f - u;
    return to + (int)(inv * (ItoF(from) + 0.999f - ItoF(to)));
}
extern "C" void RefreshSpriteInstance(float dt, SPRITELABEL *label, int iinst, AFFINE2D *pxf, RGBA *prgbaAdd, RGBA *prgbaMul)
{
    SPRITEINST *inst = (SPRITEINST *)(iinst * sizeof(SPRITEINST) + (uptr)label->psprite->insts);
    SLOT *aslot = inst->aslot;
    int cslot = inst->cslot;
    float t = inst->t;
    for (int islot = 0; islot < cslot; islot++) {
        SLOT *slot = &aslot[islot];
        if (slot->pchar == 0) {
            slot->tUpdated = t;
            ClearSle(&slot->pslNext);
            continue;
        }
        AFFINE2D xf;
        RGBA outAdd, outMul;
        RGBA mulSlot, addSlot;
        SCRATCH scratch;
        if (slot->fTween != 0 && slot->pxfTo != 0) {
            float u = (t - slot->tFrom) / (slot->tTo - slot->tFrom);
            const float *from = &slot->pxfFrom->a;
            const float *to = &slot->pxfTo->a;
            float *out = &scratch.second.xf.a;
            for (int ig = 0; ig < 6; ig++) {
                out[ig] = (1.0f - u) * from[ig] + u * to[ig];
            }
            scratch.first.xf = scratch.second.xf;
            xf = scratch.second.xf;
            scratch.first.colors.rgba1 = slot->rgbaAddFrom;
            scratch.second.colors.rgba0 = slot->rgbaAddTo;
            scratch.second.colors.rgba1.r = LerpByte((unsigned char)scratch.first.colors.rgba1.r, (unsigned char)scratch.second.colors.rgba0.r, u);
            scratch.second.colors.rgba1.g = LerpByte((unsigned char)scratch.first.colors.rgba1.g, (unsigned char)scratch.second.colors.rgba0.g, u);
            scratch.second.colors.rgba1.b = LerpByte((unsigned char)scratch.first.colors.rgba1.b, (unsigned char)scratch.second.colors.rgba0.b, u);
            scratch.second.colors.rgba1.a = LerpByte((unsigned char)scratch.first.colors.rgba1.a, (unsigned char)scratch.second.colors.rgba0.a, u);
            scratch.first.colors.rgba0 = scratch.second.colors.rgba1;
            addSlot = scratch.first.colors.rgba0;
            scratch.first.colors.rgba1 = slot->rgbaMulFrom;
            scratch.second.colors.rgba0 = slot->rgbaMulTo;
            scratch.second.colors.rgba1.r = LerpByte((unsigned char)scratch.first.colors.rgba1.r, (unsigned char)scratch.second.colors.rgba0.r, u);
            scratch.second.colors.rgba1.g = LerpByte((unsigned char)scratch.first.colors.rgba1.g, (unsigned char)scratch.second.colors.rgba0.g, u);
            scratch.second.colors.rgba1.b = LerpByte((unsigned char)scratch.first.colors.rgba1.b, (unsigned char)scratch.second.colors.rgba0.b, u);
            scratch.second.colors.rgba1.a = LerpByte((unsigned char)scratch.first.colors.rgba1.a, (unsigned char)scratch.second.colors.rgba0.a, u);
            scratch.first.colors.rgba0 = scratch.second.colors.rgba1;
            mulSlot = scratch.first.colors.rgba0;
        } else {
            xf = *slot->pxfFrom;
            addSlot = slot->rgbaAddFrom;
            mulSlot = slot->rgbaMulFrom;
        }
        scratch.second.xf.a = xf.a * pxf->a + xf.b * pxf->c;
        scratch.second.xf.b = xf.a * pxf->b + xf.b * pxf->d;
        scratch.second.xf.c = xf.c * pxf->a + xf.d * pxf->c;
        scratch.second.xf.d = xf.c * pxf->b + xf.d * pxf->d;
        scratch.second.xf.e = xf.e * pxf->a + xf.f * pxf->c + pxf->e;
        scratch.second.xf.f = xf.e * pxf->b + xf.f * pxf->d + pxf->f;
        scratch.first.xf = scratch.second.xf;
        xf = scratch.second.xf;
        scratch.first.colors.rgba0 = *prgbaMul;
        scratch.first.colors.rgba1 = *prgbaAdd;
        scratch.second.colors.rgba0 = mulSlot;
        scratch.second.colors.rgba1 = addSlot;
        CombineColorTransforms(&scratch.first.colors.rgba0, &scratch.first.colors.rgba1, &scratch.second.colors.rgba0, &scratch.second.colors.rgba1, &outMul, &outAdd);
        if (slot->pchar != 0) {
            scratch.first.colors.rgba0 = outAdd;
            scratch.first.colors.rgba1 = outMul;
            UpdateMovieCharacter(slot->pchar, slot, dt, &xf, &scratch.first.colors.rgba0, &scratch.first.colors.rgba1);
        }
        slot->tUpdated = t;
        slot->xf = xf;
        slot->rgbaAdd = outAdd;
        slot->rgbaMul = outMul;
        ClearSle(&slot->pslNext);
    }
}
