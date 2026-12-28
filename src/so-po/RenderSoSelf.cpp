// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
#include "cm.h"

extern "C" {
void RenderGlobset(void *pglobset, void *pcm, float uAlpha, float uAlphaOther, RO *pro);

void RenderSoSelf(SO *pso) {
    if (((u8 *)&pso->grfo)[5] & g_cm.field_0x14) {
        RefreshSoRenderOptions(pso);
        RenderGlobset(&pso->globset, 0, pso->uFade, pso->uFade, pso->field_0x134);
    }
}
}
