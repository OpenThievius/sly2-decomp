#include "blot.h"
#include "fbsprite.h"
#include "heapalloc.h"
#include "sly2.h"

#define TRANSFORM_ALLOCATION_FLAGS 0x1F

// Sets the transform of the sprite that has the label.
extern "C" void SetBlotLabelTransform(BLOT *blot, int label, AFFINE2D *source)
{
    for (int spriteIndex = 0; spriteIndex < blot->csprite; spriteIndex++) {
        SPRITE *sprite = &((SPRITE *)blot->asprite)[spriteIndex];
        for (int labelIndex = 0; labelIndex < sprite->clabel; labelIndex++) {
            SPRITELABEL *spriteLabel = &sprite->labels[labelIndex];
            if (spriteLabel->id != label)
                continue;
            if (sprite->pxf == 0) {
                HEAPALLOC *heap = (HEAPALLOC *)blot->palloc;
                sprite->pxf = (AFFINE2D *)heap->Alloc(sizeof(AFFINE2D), TRANSFORM_ALLOCATION_FLAGS);
            }
            QW *transform = (QW *)sprite->pxf;
            transform[0] = ((QW *)source)[0];
            transform[1] = ((QW *)source)[1];
            return;
        }
    }
}
