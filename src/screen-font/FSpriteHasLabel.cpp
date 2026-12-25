#include "blotsprite.h"

s32 FSpriteHasLabel(s32 blot, BLOTSPRITE *sprite, s32 label) {
    s32 index;
    s32 *labelId;
    if (label == -1) return 0;
    index = 0;
    if (index < sprite->clabel) {
        labelId = &sprite->alabel->id;
        do {
            index++;
            if (label == *labelId) return 1;
            labelId += sizeof(BLOTSPRITELABEL) / sizeof(s32);
        } while (index < sprite->clabel);
    }
    return 0;
}
