#include "blotsprite.h"

// Whether the sprite has the label.
extern "C" s32 HasSpriteLabel(s32 blot, BLOTSPRITE *sprite, s32 label) {
    if (label == -1) return 0;
    for (s32 labelIndex = 0; labelIndex < sprite->clabel; labelIndex++) {
        if (label == sprite->alabel[labelIndex].id) return 1;
    }
    return 0;
}
