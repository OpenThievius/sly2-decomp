#include "fbsprite.h"
extern "C" void QueueRootSpriteDraw(SPRITE *sprite)
{
    if (sprite->fRoot) func_002185F8(sprite, 0, 0);
}
