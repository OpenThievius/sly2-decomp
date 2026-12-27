#include "fbsprite.h"
#include "sly2.h"
extern "C" int RestartSpriteOnLabel(BLOT *, int, int, int, SLOT *);

// Plays a label: at once when its sprite is playing, else when the sprite next starts.
void PlayBlotSpriteLabel(BLOT *blot, int label)
{
    if (label == -1) return;
    for (int spriteIndex = 0; spriteIndex < blot->csprite; spriteIndex++) {
        SPRITE *sprite = &((SPRITE *)blot->asprite)[spriteIndex];
        for (int labelIndex = 0; labelIndex < sprite->clabel; labelIndex++) {
            SPRITELABEL *spriteLabel = &sprite->labels[labelIndex];
            if (label != spriteLabel->id)
                continue;
            if (IsSpritePlaying(sprite)) {
                RestartSpriteOnLabel(blot, spriteIndex, labelIndex, 0, 0);
                return;
            }
            sprite->ilabelPending = labelIndex;
            return;
        }
    }
}
