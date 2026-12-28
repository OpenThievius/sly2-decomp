#include "fbsprite.h"
extern "C" void SeekSpriteInstanceFraction(SPRITE *, int, float, SLOT *);
extern "C" void SeekRootSpriteFraction(SPRITE *sprite, float fraction)
{
    if (sprite->fRoot) SeekSpriteInstanceFraction(sprite, 0, fraction, 0);
}
