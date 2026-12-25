#include "fbsprite.h"

#define MOVIE_CHARACTER_SPRITE 4 // MOVIECHAR::type

// Finds the slot a sprite is placed in, looking through the slots (the root sprite's when none are given) and those of the
// sprites in them, and gives its transform and colors.
extern "C" int FGetSpriteSlotTransform(BLOT *blot, int spriteIndex, AFFINE2D *transform, RGBA *addColor, RGBA *mulColor, int count, SLOT *slots)
{
    if (slots == 0) {
        SPRITEINST *root = ((SPRITE *)blot->asprite)->insts;
        count = root->cslot;
        slots = root->aslot;
    }
    int index = 0;
    if (index < count) {
        SLOT *slot = slots;
        do {
            MOVIECHAR *character = slot->pchar;
            if (character != 0 && character->type == MOVIE_CHARACTER_SPRITE) {
                if (spriteIndex == character->id) {
                    *transform = slot->xf;
                    *addColor = slot->rgbaAdd;
                    *mulColor = slot->rgbaMul;
                    return 1;
                }
                SPRITE *sprite = (SPRITE *)(character->id * sizeof(SPRITE) + (uptr)blot->asprite);
                SPRITEINST *instance = (SPRITEINST *)(slot->iinst * sizeof(SPRITEINST) + (uptr)sprite->insts);
                if (FGetSpriteSlotTransform(blot, spriteIndex, transform, addColor, mulColor, instance->cslot, instance->aslot)) return 1;
            }
            index++;
            slot++;
        } while (index < count);
    }
    return 0;
}
