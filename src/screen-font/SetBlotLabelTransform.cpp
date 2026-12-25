#include "blot.h"
#include "blotsprite.h"
#include "heapalloc.h"
#include "sly2.h"

#define TRANSFORM_BYTES 0x20
#define TRANSFORM_ALLOCATION_FLAGS 0x1F

// Sets the transform of the sprite that has the label.
void SetBlotLabelTransform(BLOT *blot, int label, QW *source)
{
    for (int spriteIndex = 0; spriteIndex < blot->csprite; spriteIndex++) {
        BLOTSPRITE *sprite = &((BLOTSPRITE *)blot->asprite)[spriteIndex];
        for (int labelIndex = 0; labelIndex < sprite->clabel; labelIndex++) {
            BLOTSPRITELABEL *spriteLabel = &sprite->alabel[labelIndex];
            if (spriteLabel->id != label)
                continue;
            if (sprite->transform == 0) {
                HEAPALLOC *heap = (HEAPALLOC *)blot->palloc;
                sprite->transform = (QW *)heap->Alloc(TRANSFORM_BYTES, TRANSFORM_ALLOCATION_FLAGS);
            }
            QW *transform = sprite->transform;
            transform[0] = source[0];
            transform[1] = source[1];
            return;
        }
    }
}
