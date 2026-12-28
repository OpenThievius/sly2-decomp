/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtholder.h"

void TurnStepToLo(struct JTVIEW *pjt, sptr pguard);

void bevy_player_p25_137218(struct JTHOLDER *pholder) {
    struct JTVIEW *pjt;
    sptr pguard;

    pjt = pholder->pjt;
    pguard = pjt->field_0x10DC;
    if (pguard != 0) {
        TurnStepToLo(pjt, pguard);
    }
}
