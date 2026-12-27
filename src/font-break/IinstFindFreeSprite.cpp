#include "sly2.h"
#include "fbsprite.h"
extern "C" int IinstFindFreeSprite(SPRITE *psprite) {
    for (int iinst = 0; iinst < psprite->cinstance; iinst++) {
        if (psprite->insts[iinst].ilabel < 0) return iinst;
    }
    return 0;
}
