// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
extern QW g_2a2dd0;
extern "C" QW CalculateBlrunV(void *pvBlrun)
{
    char *pbase = (char *)pvBlrun;
    float dt = *(float *)(*(char **)(*(char **)(*(char **)(pbase + 4) + 0xD0) + 8) + 4);
    QW sum = g_2a2dd0;
    char *pentry = pbase + 0x10;
    for (u32 i = 0; i < 2; i++) {
        float scale = *(float *)pentry * (*(float *)(pentry + 0x24) / dt);
        VectorHolder s = VectorHolderFromFloat(scale);
        sum = ScaleAddX(sum, *(QW *)(pentry + 0x10), s.m_q);
        pentry += 0x40;
    }
    return sum;
}
