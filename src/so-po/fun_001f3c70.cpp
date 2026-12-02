// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
#include "cm.h"

extern "C" {
void RenderGlobset(void *pglobset, void *pcm, float uAlpha, float uAlphaOther, RO *pro);
void func_001F3C10(SO *pso);

void func_001F3C70(SO *pso) {
    if (((u8 *)&pso->grfo)[5] & B_002DDF40.field_0x14) {
        func_001F3C10(pso);
        RenderGlobset(&pso->globset, 0, pso->uFade, pso->uFade, pso->field_0x134);
    }
}
}
