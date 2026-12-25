#include "types.h"

#define TRANSFORM_BYTES 0x20
#define TRANSFORM_ALLOCATION_FLAGS 0x1F

/* the allocator a blot's palloc points at (retail's vtable pointer at 0, first virtual in slot 1) */
struct BLOTALLOC {
    virtual void *Alloc(s32 size, s32 flags);
};
/* the blot's fields this function reads (blot.h's BLOT: palloc at 0xC4) */
struct BLOTTRANSFORM {
    u8 unknown_0x0[0xC4];
    BLOTALLOC *palloc;
    u8 unknown_0xC8[0x30];
    s128 *transform;
};
extern "C" {
// Sets the transform of the whole blot.
void SetBlotTransform(BLOTTRANSFORM *blot, s128 *source) {
    if (blot->transform == 0) {
        blot->transform = (s128 *)blot->palloc->Alloc(TRANSFORM_BYTES, TRANSFORM_ALLOCATION_FLAGS);
    }
    s128 *transform = blot->transform;
    transform[0] = source[0];
    transform[1] = source[1];
}
}
