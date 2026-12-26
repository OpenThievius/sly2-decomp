#include "blot.h"
#include "heapalloc.h"

#define TRANSFORM_BYTES 0x20
#define TRANSFORM_ALLOCATION_FLAGS 0x1F

extern "C" {
// Sets the transform of the whole blot.
void SetBlotTransform(BLOT *blot, s128 *source) {
    if (blot->field_0xF8 == 0) {
        blot->field_0xF8 = (struct AFFINE2D *)((HEAPALLOC *)blot->palloc)->Alloc(TRANSFORM_BYTES, TRANSFORM_ALLOCATION_FLAGS);
    }
    s128 *transform = (s128 *)blot->field_0xF8;
    transform[0] = source[0];
    transform[1] = source[1];
}
}
