// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "fbsprite.h"
struct STARTARGS { AFFINE2D composed; QW add; QW mul; };
extern "C" void AdvanceSpriteInstance(float dt, SPRITELABEL *plabel, int iinst, AFFINE2D *pxf, RGBA *padd, RGBA *pmul);
void StartSpriteInstance(float t, SPRITE *psprite, int ilabel, int iinst, AFFINE2D *pxf, RGBA *padd, RGBA *pmul)
{
    SPRITEINST *pinst = psprite->insts + iinst;
    pinst->ilabel = ilabel;
    pinst->fPaused = 0;
    pinst->t = t;
    pinst->ikeyNext = 0;
    STARTARGS args;
    AFFINE2D *pxfUse;
    if (psprite->pxf) {
        AFFINE2D *parent = psprite->pxf;
        AFFINE2D tmp;
        float xa = pxf->a, xb = pxf->b, xc = pxf->c, xd = pxf->d, xe = pxf->e, xf = pxf->f;
        tmp.a = xa * parent->a + xb * parent->c;
        tmp.b = xa * parent->b + xb * parent->d;
        tmp.c = xc * parent->a + xd * parent->c;
        tmp.d = xc * parent->b + xd * parent->d;
        tmp.e = xe * parent->a + xf * parent->c + parent->e;
        tmp.f = xe * parent->b + xf * parent->d + parent->f;
        args.add = ((QW *)&tmp)[0];
        args.mul = ((QW *)&tmp)[1];
        args.composed = tmp;
        pxfUse = &args.composed;
    } else {
        pxfUse = pxf;
    }
    *(RGBA *)&args.add = *padd;
    *(RGBA *)&args.mul = *pmul;
    AdvanceSpriteInstance(t, psprite->labels + pinst->ilabel, iinst, pxfUse, (RGBA *)&args.add, (RGBA *)&args.mul);
}
