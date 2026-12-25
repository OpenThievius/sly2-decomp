#include "sly2.h"
#include "fbsprite.h"

static inline SPRITELABEL *LabelFromIndex(SPRITE *sprite, int index) { return &sprite->labels[index]; }

extern "C" int RestartSpriteAtDepthOnLabel(BLOT *, int, int, int, int, int);

// Puts the sprites that have the label, placed at a depth id, back on their first label.
void ResetBlotSpriteAtDepth(BLOT *blot, int label, int depthId)
{
    for (int spriteIndex = 0; spriteIndex < blot->csprite; spriteIndex++) {
        SPRITE *sprite = &((SPRITE *)blot->asprite)[spriteIndex];
        for (int labelIndex = 0; labelIndex < sprite->clabel; labelIndex++) {
            if (label == LabelFromIndex(sprite, labelIndex)->id)
                RestartSpriteAtDepthOnLabel(blot, spriteIndex, 0, depthId, 0, 0);
        }
    }
}
