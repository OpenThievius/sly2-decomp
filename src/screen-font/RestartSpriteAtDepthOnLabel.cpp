/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "blot.h"
#include "fbsprite.h"

/* Retail loads slot->iinst (lw 0x58($s0)) in the delay slot of the spriteIndex test, before either branch,
 * so the source reads it into a local after the character checks; the else branch indexes the child sprite's
 * INST array with it and passes slotCount/slots straight from the instance. The add/mul colours are literal
 * stores that loop.c hoists and reload spills to 0x24/0x28, as in PlayRootSpriteLabelIndex.
 * StopSpriteInstance takes (SPRITE *, int instanceIndex) as its matched source does: retail passes instanceIndex in $a1. */

#define NEUTRAL_ADD 0x7F7F7F7F // adds nothing: 0x7F is the zero of each byte
#define NEUTRAL_MUL 0xFFFFFFFF // leaves the color as it is
#define MOVIE_CHARACTER_SPRITE 4 // MOVIECHAR::type

extern "C" {
void StopSpriteInstance(SPRITE *, int);
void ClearSle(void *);
int IinstFindFreeSprite(SPRITE *);
void StartSpriteInstance(float, SPRITE *, int, int, void *, unsigned *, unsigned *);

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
                unsigned addColor[4];
                unsigned mulColor[4];
                addColor[0] = NEUTRAL_ADD;
                mulColor[0] = NEUTRAL_MUL;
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
