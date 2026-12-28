#include "fbsprite.h"
extern "C" void SeekSpriteInstanceTime(float, SPRITE *, int, int);
extern "C" void func_00218038(float time, SPRITE *sprite)
{
    if (sprite->fRoot) SeekSpriteInstanceTime(time, sprite, 0, 0);
}
