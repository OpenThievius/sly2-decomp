// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "recon.h"
extern "C" void ClearReconVisibility(BINOCRECON *pbinocrecon)
{
    for (int itarget = 0; itarget < pbinocrecon->ctarget; ++itarget)
        pbinocrecon->aptarget[itarget]->vis = RECONVIS_Unknown;
}
