#include "fbsprite.h"
#include "sly2.h"
extern "C" int RestartSpriteAtDepthOnLabel(BLOT *, int, int, int, int, SLOT *);

// Plays a label of the sprite placed at a depth id.
extern "C" void PlayBlotSpriteLabelAtDepth(BLOT *blot, int label, int depthId)
{
    for (int spriteIndex = 0; spriteIndex < blot->csprite; spriteIndex++) {
        SPRITE *sprite = &((SPRITE *)blot->asprite)[spriteIndex];
        for (int labelIndex = 0; labelIndex < sprite->clabel; labelIndex++) {
            SPRITELABEL *spriteLabel = &sprite->labels[labelIndex];
            if (label == spriteLabel->id) {
                RestartSpriteAtDepthOnLabel(blot, spriteIndex, labelIndex, depthId, 0, 0);
                return;
            }
        }
    }
}
