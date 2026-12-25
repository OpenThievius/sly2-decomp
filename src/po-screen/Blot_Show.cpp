// SPDX-License-Identifier: GPL-3.0-or-later
#include "blot.h"

enum TIMERS { TIMERS_dummy };
extern "C" void SetBlotState(BLOT *, int);
extern "C" void SetWantedBlotState(BLOT *, TIMERS);
extern "C" int HasSpriteLabel(BLOT *, sptr, int);

void Blot_Show(BLOT *pblot, int labelStart) {
    if (pblot->blots == 0)
        SetBlotState(pblot, 1);
    SetWantedBlotState(pblot, (TIMERS)2);
    pblot->labelVisible = labelStart;
    pblot->labelAppear = -1;
    pblot->labelDisappear = -1;
    if (labelStart != -1) {
        SetBlotState(pblot, 1);
        SetBlotState(pblot, 2);
    } else {
        pblot->labelVisible = 0x314;
        if (HasSpriteLabel(pblot, pblot->asprite, 0x30F))
            pblot->labelAppear = 0x30F;
        if (HasSpriteLabel(pblot, pblot->asprite, 0x310))
            pblot->labelVisible = 0x310;
        if (HasSpriteLabel(pblot, pblot->asprite, 0x311))
            pblot->labelDisappear = 0x311;
        if (pblot->blots == 1) {
            pblot->Update();
        }
    }
}
