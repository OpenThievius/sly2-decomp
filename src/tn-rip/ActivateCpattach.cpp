// SPDX-License-Identifier: GPL-3.0-or-later
#include "cplcy.h"
extern "C" {

void ActivateCplcy(CPLCY *self, struct CPATTACHSOURCE *fActive, void *pv);
void SetCmNearClip(CM *pcm, f32 sNearClip);
extern struct CM g_cm;

void ActivateCpattach(struct CPATTACH *self, struct CPATTACHSOURCE *source, void *pv) {
    ActivateCplcy(self, source, pv);
    SetCmNearClip(&g_cm, 49.0f);
    g_cm.radFovTarget = source->radFov;
}
}
