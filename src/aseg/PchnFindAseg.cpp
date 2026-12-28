// SPDX-License-Identifier: GPL-3.0-or-later
#include "alo.h"
#include "asega.h"
#include "xf.h"

extern "C" ASEGCHN *PchnFindAseg(ASEG *paseg, SO *pso, int dof, int fStripOnly)
{
    for (int ichn = 0; ichn < paseg->cchn; ichn++) {
        ASEGCHN *pchn = &paseg->achn[ichn];
        if (fStripOnly == 0 || pchn->fStrip) {
            if (pchn->oid == pso->oid && !pchn->fAlt) {
                XF *pxf = (XF *)pso->PxfFromRef(pchn->ixf);
                if (pxf->dof == dof)
                    return pchn;
            }
        }
    }
    return 0;
}
