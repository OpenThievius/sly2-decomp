#include "blot.h"
#include "blotsprite.h"
extern "C" void func_00218038(void *);
extern "C" void SeekSpriteInstanceTime(void *, float, int, int);

#define ROOT_SPRITE_LABEL 0x314 // the label that stands for the blot's root sprite

// Moves the newest playing instance of the sprite that has the label to a time.
extern "C" void SeekBlotLabelTime(float time, BLOT *blot, int label)
{
    if (label == ROOT_SPRITE_LABEL) {
        func_00218038((BLOTSPRITE *)blot->asprite);
        return;
    }
    for (int spriteIndex = 0; spriteIndex < blot->csprite; spriteIndex++) {
        BLOTSPRITE *sprite = &((BLOTSPRITE *)blot->asprite)[spriteIndex];
        for (int labelIndex = 0; labelIndex < sprite->clabel; labelIndex++) {
            int lastPlaying = -1;
            BLOTSPRITELABEL *spriteLabel = &sprite->alabel[labelIndex];
            if (label == spriteLabel->id) {
                for (int instanceIndex = 0; instanceIndex < sprite->cinstance; instanceIndex++) {
                    if (sprite->ainstance[instanceIndex].state != -1) lastPlaying = instanceIndex;
                }
                if (lastPlaying >= 0) SeekSpriteInstanceTime(sprite, time, lastPlaying, 0);
            }
        }
    }
}
