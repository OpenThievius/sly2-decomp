/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "blot.h"
#include "fbsprite.h"

extern "C" {
void ClearSle(void *);
int IinstFindFreeSprite(SPRITE *);
void StartSpriteInstance(float, SPRITE *, int, int, AFFINE2D *, RGBA *, RGBA *);

// Restarts the instance of a sprite placed at a depth id on a label, looking through the slots (the root sprite's when none
// are given) and those of the sprites in them, and tells whether it found one.
int RestartSpriteAtDepthOnLabel(BLOT *blot, int spriteIndex, int labelIndex, int depthId, int slotCount, SLOT *slots)
{
    if (slots == 0) {
        SPRITEINST *root = ((SPRITE *)blot->asprite)[0].insts;
        slotCount = root->cslot;
        slots = root->aslot;
    }
    for (int slotIndex = 0; slotIndex < slotCount; slotIndex++) {
        SLOT *slot = &slots[slotIndex];
        MOVIECHAR *character = slot->pchar;
        if (character == 0 || character->type != MOVIE_CHARACTER_SPRITE)
            continue;
        int instanceIndex = slot->iinst;
        if (character->id == spriteIndex) {
            if (depthId == slot->idDepth) {
                StopSpriteInstance(&((SPRITE *)blot->asprite)[spriteIndex], instanceIndex);
                ClearSle(&slot->pslNext);
                slot->iinst = IinstFindFreeSprite(&((SPRITE *)blot->asprite)[spriteIndex]);
                RGBA addColor[4];
                RGBA mulColor[4];
                *(u32 *)&addColor[0] = NEUTRAL_ADD;
                *(u32 *)&mulColor[0] = NEUTRAL_MUL;
                StartSpriteInstance(0.0f, &((SPRITE *)blot->asprite)[spriteIndex], labelIndex, slot->iinst, &slot->xf, addColor, mulColor);
                return 1;
            }
        } else {
            SPRITEINST *instances = ((SPRITE *)blot->asprite)[character->id].insts;
            if (RestartSpriteAtDepthOnLabel(blot, spriteIndex, labelIndex, depthId, instances[instanceIndex].cslot, instances[instanceIndex].aslot))
                return 1;
        }
    }
    return 0;
}
}
