#include "sly2.h"
#include "fbsprite.h"

static inline SPRITELABEL *LabelFromIndex(SPRITE *sprite, int index) { return &sprite->labels[index]; }

extern "C" int RestartSpriteOnLabel(BLOT *, int, int, int, int);

// Stops a label: puts its sprite back on the first label when it is playing, else drops the label it was to start on.
void StopBlotSpriteLabel(BLOT *blot, int label)
{
    for (int spriteIndex = 0; spriteIndex < blot->csprite; spriteIndex++) {
        SPRITE *sprite = &((SPRITE *)blot->asprite)[spriteIndex];
        for (int labelIndex = 0; labelIndex < sprite->clabel; labelIndex++) {
            if (label != LabelFromIndex(sprite, labelIndex)->id)
                continue;
            int playing = 0;
            for (int instanceIndex = 0; instanceIndex < sprite->cinstance; instanceIndex++) {
                if (sprite->insts[instanceIndex].ilabel != -1)
                    playing = 1;
            }
            if (playing) {
                RestartSpriteOnLabel(blot, spriteIndex, 0, 0, 0);
                return;
            }
            sprite->ilabelPending = -1;
            return;
        }
    }
}
