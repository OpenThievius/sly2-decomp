#include "sly2.h"
#include "fbsprite.h"
extern "C" int IinstFindFreeSprite(SPRITE *psprite) {
    u16 count = psprite->cinstance;
    int index = 0;
    if (count != 0) {
        SPRITEINST *pinst = psprite->insts;
        s16 *pilabel = &pinst->ilabel;
        do {
            if (*pilabel < 0) return index;
            index += 1;
            pilabel += sizeof(SPRITEINST) / sizeof(s16);
        } while (index < (int)count);
    }
    return 0;
}
