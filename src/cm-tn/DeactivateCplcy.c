/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cplcy.h"

void SetCmNearClip(struct CM *, f32);
extern struct CM g_cm;

void DeactivateCplcy(struct CPLCY *policy, struct SO *pso, void *pv) {
    policy->active = 0;
    SetCmNearClip(&g_cm, policy->savedNearClip);
    g_cm.radFovTarget = (f32) policy->savedRadFovTarget;
}
