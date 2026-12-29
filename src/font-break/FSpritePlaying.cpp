#include "fbsprite.h"
extern "C" int FSpritePlaying(SPRITE *sprite)
{
    SPRITEINST *inst = sprite->insts;
    if (inst->ilabel != 0) {
        if (inst->fPaused == 0) return 1;
    }
    return 0;
}
