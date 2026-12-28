#include "fbsprite.h"
extern "C" void SeekSpriteInstanceTime(float t, SPRITE *sprite, int iinst, SLOT *slot);
extern "C" void SeekRootSpriteTime(float time, SPRITE *sprite)
{
    if (sprite->fRoot) SeekSpriteInstanceTime(time, sprite, 0, 0);
}
