#include "sly2.h"
#include "blot.h"
#include "blotsprite.h"
#include "fbsprite.h"
extern "C" {
int FSpritePaused(void *);
int FSpritePlaying(void *);
int FBlotLabelPlaying(BLOT *pblot, int label)
{
    if (label == -1)
        return 0;
    if (pblot->cur == -1)
        return 0;
    if (label == ROOT_SPRITE_LABEL)
        return FSpritePaused((void *)pblot->asprite) == 0;
    for (int isprite = 0; isprite < pblot->csprite; isprite++) {
        BLOTSPRITE *psprite = &((BLOTSPRITE *)pblot->asprite)[isprite];
        for (int ilabel = 0; ilabel < psprite->clabel; ilabel++) {
            if (label == psprite->alabel[ilabel].id)
                return FSpritePlaying(psprite);
        }
    }
    return 0;
}
}
