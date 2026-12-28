// SPDX-License-Identifier: GPL-3.0-or-later
#include "cplcy.h"
extern "C" {

void ActivateCplcy();
void SetCmNearClip(CM *pcm, f32 sNearClip);
extern struct CM g_cm;

void ActivateCpattach(s32 unused, struct CPATTACHSOURCE *source) {
    ActivateCplcy();
    SetCmNearClip(&g_cm, 49.0f);
    g_cm.radFovTarget = source->radFov;
}
}
