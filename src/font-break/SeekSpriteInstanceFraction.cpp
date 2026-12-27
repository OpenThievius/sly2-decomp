#include "fbsprite.h"
extern "C" void SeekSpriteInstanceTime(float, SPRITE *, int, SLOT *);

/* seeks to a fraction of the current label's length */
extern "C" void SeekSpriteInstanceFraction(SPRITE *sprite, int iinst, float fraction, SLOT *slot)
{
    float clamped = GClamp(fraction, 0.0f, 1.0f);
    int ilabel = sprite->insts[iinst].ilabel;
    if (ilabel >= 0)
        SeekSpriteInstanceTime(sprite->labels[ilabel].dt * clamped, sprite, iinst, slot);
}
