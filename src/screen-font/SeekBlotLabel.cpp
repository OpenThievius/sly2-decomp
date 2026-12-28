#include "blot.h"
#include "fbsprite.h"
extern "C" void SeekRootSpriteFraction(SPRITE *, float);
extern "C" void SeekSpriteInstanceFraction(SPRITE *, int, float, SLOT *);

// Moves the newest playing instance of the sprite that has the label to a fraction of its length.
extern "C" void SeekBlotLabel(float fraction, BLOT *blot, int label)
{
    if (label == ROOT_SPRITE_LABEL) {
        SeekRootSpriteFraction((SPRITE *)blot->asprite, fraction);
        return;
    }
    for (int spriteIndex = 0; spriteIndex < blot->csprite; spriteIndex++) {
        SPRITE *sprite = &((SPRITE *)blot->asprite)[spriteIndex];
        for (int labelIndex = 0; labelIndex < sprite->clabel; labelIndex++) {
            int lastPlaying = -1;
            SPRITELABEL *spriteLabel = &sprite->labels[labelIndex];
            if (label == spriteLabel->id) {
                for (int instanceIndex = 0; instanceIndex < sprite->cinstance; instanceIndex++) {
                    if (sprite->insts[instanceIndex].ilabel != -1) lastPlaying = instanceIndex;
                }
                if (lastPlaying >= 0) SeekSpriteInstanceFraction(sprite, lastPlaying, fraction, 0);
            }
        }
    }
}
