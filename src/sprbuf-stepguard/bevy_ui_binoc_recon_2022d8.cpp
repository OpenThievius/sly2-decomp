#include "recon.h"
extern "C" {
s32 bevy_ui_binoc_recon_2022d8(BINOCRECON *pbinocrecon) {
    if (pbinocrecon->fInVolume != 0)
        return 1;
    for (s32 itarget = 0; itarget < pbinocrecon->ctarget; itarget++) {
        RECON *precon = pbinocrecon->aptarget[itarget];
        if ((s32)(precon->grfo >> 60) & 1) {
            LO *plink = precon->plink;
            if (plink == 0)
                return 1;
            if (((s32)(plink->grfo >> 60) & 1) == 0)
                return 1;
        }
    }
    return 0;
}
}
