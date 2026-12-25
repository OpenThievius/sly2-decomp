/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "fbsprite.h"

#define NEUTRAL_ADD 0x7F7F7F7F // adds nothing: 0x7F is the zero of each byte
#define NEUTRAL_MUL 0xFFFFFFFF // leaves the color as it is
#define MOVIE_CHARACTER_SPRITE 4 // MOVIECHAR::type

extern "C" {
void StopSpriteInstance(SPRITE *, int);
void ClearSle(void *);
int IinstFindFreeSprite(SPRITE *);
void StartSpriteInstance(float, SPRITE *, int, int, void *, unsigned *, unsigned *);

// Restarts the first placed instance of a sprite on a label, looking through the slots (the root sprite's when none are
// given) and those of the sprites in them, and tells whether it found one.
int FStartSpriteLabelInstance(BLOT *blot, int spriteIndex, int labelIndex, int slotCount, SLOT *slots)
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
            StopSpriteInstance(&((SPRITE *)blot->asprite)[spriteIndex], instanceIndex);
            ClearSle(&slot->pslNext);
            slot->iinst = IinstFindFreeSprite(&((SPRITE *)blot->asprite)[spriteIndex]);
            unsigned addColor[4];
            unsigned mulColor[4];
            addColor[0] = NEUTRAL_ADD;
            mulColor[0] = NEUTRAL_MUL;
            StartSpriteInstance(0.0f, &((SPRITE *)blot->asprite)[spriteIndex], labelIndex, slot->iinst, &slot->xf, addColor, mulColor);
            return 1;
        } else {
            SPRITEINST *instances = ((SPRITE *)blot->asprite)[character->id].insts;
            if (FStartSpriteLabelInstance(blot, spriteIndex, labelIndex, instances[instanceIndex].cslot, instances[instanceIndex].aslot))
                return 1;
        }
    }
    return 0;
}
}
