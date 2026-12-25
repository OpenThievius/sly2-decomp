#include "fbsprite.h"
#include "sly2.h"
extern "C" int FStartSpriteLabelInstance(BLOT *, int, int, int, SLOT *);

// Plays a label: at once when its sprite is playing, else when the sprite next starts.
void func_00213B00(BLOT *blot, int label)
{
    if (label == -1) return;
    for (int spriteIndex = 0; spriteIndex < blot->csprite; spriteIndex++) {
        SPRITE *sprite = &((SPRITE *)blot->asprite)[spriteIndex];
        for (int labelIndex = 0; labelIndex < sprite->clabel; labelIndex++) {
            SPRITELABEL *spriteLabel = &sprite->labels[labelIndex];
            if (label != spriteLabel->id)
                continue;
            int playing = 0;
            for (int instanceIndex = 0; instanceIndex < sprite->cinstance; instanceIndex++)
                if (sprite->insts[instanceIndex].ilabel != -1) playing = 1;
            if (playing) {
                FStartSpriteLabelInstance(blot, spriteIndex, labelIndex, 0, 0);
                return;
            }
            sprite->ilabelPending = labelIndex;
            return;
        }
    }
}
