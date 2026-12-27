// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "recon.h"
extern "C" void bevy_ui_binoc_recon_202030(BINOCRECON *pbinocrecon)
{
    pbinocrecon->clist = 0;
    for (int itarget = 0; itarget < pbinocrecon->ctarget; ++itarget) {
        RECON *precon = pbinocrecon->aptarget[itarget];
        if (precon->idList == -1)
            continue;
        TASK *ptask = precon->ptask;
        if (ptask != 0) {
            int state = ptask->state;
            if (state != 1) {
                if (state != 2)
                    continue;
            }
        }
        unsigned count = pbinocrecon->clist;
        if (count < 5) {
            pbinocrecon->aptargetList[count] = precon;
            pbinocrecon->clist = count + 1;
        }
    }
}
