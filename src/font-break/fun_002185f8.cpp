#include "fbsprite.h"

extern "C" {
void QueueSpriteInstanceSlots(SPRITELABEL *, s32, s32);

void func_002185F8(SPRITE *sprite, s32 iinst, s32 fFade) {
    s16 ilabel = sprite->insts[iinst].ilabel;
    if (ilabel >= 0) {
        QueueSpriteInstanceSlots(&sprite->labels[ilabel], iinst, fFade);
    }
}

}
