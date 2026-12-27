// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "recon.h"
extern "C" void ShowReconLinks(BINOCRECON *pbinocrecon)
{
    for (int itarget = 0; itarget < pbinocrecon->ctarget; ++itarget) {
        RECON *precon = pbinocrecon->aptarget[itarget];
        if (((precon->grfo >> 60) & 1) == 0)
            continue;
        LO *plink = precon->plink;
        if (plink != 0)
            plink->Add();
    }
}
