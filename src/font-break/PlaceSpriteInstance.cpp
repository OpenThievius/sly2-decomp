#include "sly2.h"
#include "fbsprite.h"
extern SPRITESTAMP g_2ddf18;
extern "C" void StartSpriteInstance(float, SPRITE *, int, int, AFFINE2D *, RGBA *, RGBA *);

extern "C" void PlaceSpriteInstance(SPRITE *sprite, int id, int iinst, AFFINE2D *xf, RGBA *add, RGBA *mul)
{
    float start = 0.0f;
    int ilabel;
    if (id == ROOT_SPRITE_LABEL) {
        ilabel = sprite->ilabelPending;
        if (ilabel != -1) {
            sprite->ilabelPending = -1;
        } else {
            if (sprite->stamp.value == g_2ddf18.value) {
                start = sprite->tStopped;
                ilabel = sprite->ilabelStopped;
            } else {
                sprite->tStopped = 0.0f;
                ilabel = 0;
                sprite->ilabelStopped = 0;
            }
        }
    } else {
        for (ilabel = 0; ilabel < sprite->clabel; ilabel++) {
            if (sprite->labels[ilabel].id == id) break;
        }
        if (ilabel >= sprite->clabel) return;
    }
    RGBA addCopy = *add;
    RGBA mulCopy = *mul;
    StartSpriteInstance(start, sprite, ilabel, iinst, xf, &addCopy, &mulCopy);
}
