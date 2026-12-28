// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cplcy.h"

extern "C" void DeactivateCplcy(struct CPLCY *policy, struct SO *pso, void *pv);

// Lets go of the tunnel and its camera step.
extern "C" void DeactivateFollowCameraController(CPTN *pcptn, SO *pso, void *pv)
{
    pcptn->ptn = 0;
    pcptn->ptnfn = 0;
    DeactivateCplcy(pcptn, pso, pv);
}
