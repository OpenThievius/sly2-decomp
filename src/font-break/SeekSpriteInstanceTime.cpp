#include "sly2.h"
#include "fbsprite.h"
extern "C" {
int FindSpriteTransform(SPRITEMOVIE *, int, AFFINE2D *, RGBA *, RGBA *, int, void *);
void UpdateSpriteInstance(float, SPRITE *, int, AFFINE2D *, RGBA *, RGBA *);
}
extern "C" void SeekSpriteInstanceTime(float t, SPRITE *sprite, int iinst, SLOT *slot)
{
    /* each colour has a quadword of its own */
    struct { AFFINE2D xf; RGBA add[4]; RGBA mul[4]; RGBA addPass[4]; RGBA mulPass[4]; RGBA mulSeek[4]; } args;
    if (sprite->insts[iinst].ilabel < 0)
        return;
    float dt = sprite->labels[sprite->insts[iinst].ilabel].dt;
    float tc = GClamp(t, 0.0f, dt);
    if (slot != 0) {
        args.xf = slot->xf;
        args.add[0] = slot->rgbaAdd;
        args.mul[0] = slot->rgbaMul;
    } else {
        SPRITEMOVIE *pmovie = sprite->pmovie;
        int isprite = (int)(sprite - pmovie->asprite);
        if (!FindSpriteTransform(pmovie, isprite, &args.xf, args.add, args.mul, 0, 0))
            return;
    }
    ClearSpriteInstance(sprite, iinst);
    sprite->insts[iinst].t = 0.0f;
    sprite->insts[iinst].ikeyNext = 0;
    sprite->insts[iinst].fPaused = 0;
    args.addPass[0] = args.add[0];
    args.mulPass[0] = args.mul[0];
    UpdateSpriteInstance(0.0f, sprite, iinst, &args.xf, args.addPass, args.mulPass);
    sprite->insts[iinst].fPaused = 0;
    args.addPass[0] = args.add[0];
    args.mulSeek[0] = args.mul[0];
    UpdateSpriteInstance(tc, sprite, iinst, &args.xf, args.addPass, args.mulSeek);
    sprite->insts[iinst].fPaused = 1;
}
