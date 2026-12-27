#include "fbsprite.h"
void StopRootSprite(SPRITE *sprite)
{
    if (sprite->fRoot) StopSpriteInstance(sprite, 0);
}
