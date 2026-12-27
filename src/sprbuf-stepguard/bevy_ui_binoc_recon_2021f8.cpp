#include "sly2.h"
#include "recon.h"
extern int D_002C3588[];
extern "C" int FReconTargetDone(RECON *);
extern "C" void PlayBlotSpriteLabelAtDepth(BLOT *, int, int);
extern "C" void bevy_ui_binoc_recon_2021f8(BINOCRECON *pbinocrecon)
{
    for (int ilist = 0; ilist < pbinocrecon->clist; ++ilist) {
        RECON *precon = pbinocrecon->aptargetList[ilist];
        int depth = D_002C3588[ilist];
        if (FReconTargetDone(precon) != 0)
            PlayBlotSpriteLabelAtDepth(pbinocrecon->pblotA, 0x33A, depth);
        else
            PlayBlotSpriteLabelAtDepth(pbinocrecon->pblotA, 0x33B, depth);
    }
}
