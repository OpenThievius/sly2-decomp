// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "asega.h"
#include "chn.h"
extern QW g_2a2dd0;
extern "C" s32 FAsegaGone(ASEGA *asega);
extern "C" ASEGCHN *PchnFindAseg(ASEG *paseg, SO *pso, int dof, int fStripOnly);
extern "C" QW VelAsegaChannel6(float t, void *plo, ASEGA *asega)
{
    QW vel = g_2a2dd0;
    if (asega) {
        if (FAsegaGone(asega))
            return vel;
        CHN *chn = (CHN *)PchnFindAseg(asega->paseg, (SO *)plo, 6, 1);
        if (chn) {
            chn->curve->Eval(t, asega->svtLocal, 0, &vel);
        }
    }
    return vel;
}
