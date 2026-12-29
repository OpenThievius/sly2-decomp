// SPDX-License-Identifier: GPL-3.0-or-later
#include "jtholder.h"
extern "C" s32 FAsegaGone(ASEGA *asega);
extern "C" void bevy_player_p25_1371c8(JTHOLDER *pholder)
{
    if (FAsegaGone((ASEGA *)pholder->pjt->field_0x1030) != 0) {
        JT *pjt = pholder->pjt;
        pjt->SetMode(0);
    }
}
