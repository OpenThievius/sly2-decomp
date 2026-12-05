#include "recon.h"
extern "C" {
s32 bevy_ui_binoc_recon_2022d8(BINOCRECON *precon) {
    if (precon->fInVolume != 0)
        return 1;
    for (s32 itarget = 0; itarget < precon->ctarget; itarget++) {
        RECON *ptarget = precon->aptarget[itarget];
        if ((s32)(ptarget->grfo >> 60) & 1) {
            LO *plink = ptarget->plink;
            if (plink == 0)
                return 1;
            if ((s32)(plink->grfo >> 60) & 1) {
            } else {
                return 1;
            }
        }
    }
    return 0;
}
}
