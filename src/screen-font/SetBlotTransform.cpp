#include "blot.h"
#include "heapalloc.h"
#include "fbsprite.h"

#define TRANSFORM_ALLOCATION_FLAGS 0x1F

extern "C" {
// Sets the transform of the whole blot.
void SetBlotTransform(BLOT *blot, s128 *source) {
    if (blot->field_0xF8 == 0) {
        blot->field_0xF8 = (AFFINE2D *)((HEAPALLOC *)blot->palloc)->Alloc(sizeof(AFFINE2D), TRANSFORM_ALLOCATION_FLAGS);
    }
    s128 *transform = (s128 *)blot->field_0xF8;
    transform[0] = source[0];
    transform[1] = source[1];
}
}
