// SPDX-License-Identifier: GPL-3.0-or-later
#include "blot.h"
#include "fbsprite.h"

extern "C" void SetBlotState(BLOT *, int);
extern "C" void SetWantedBlotState(BLOT *, int);
extern "C" int HasSpriteLabel(BLOT *, sptr, int);

extern "C" void Blot_Show(BLOT *pblot, int labelStart) {
    if (pblot->blots == BLOT_STATE_RELEASED)
        SetBlotState(pblot, BLOT_STATE_HIDDEN);
    SetWantedBlotState(pblot, WANTED_BLOT_VISIBLE);
    pblot->labelVisible = labelStart;
    pblot->labelAppear = -1;
    pblot->labelDisappear = -1;
    if (labelStart != -1) {
        SetBlotState(pblot, BLOT_STATE_HIDDEN);
        SetBlotState(pblot, BLOT_STATE_VISIBLE);
    } else {
        pblot->labelVisible = ROOT_SPRITE_LABEL;
        if (HasSpriteLabel(pblot, pblot->asprite, 0x30F))
            pblot->labelAppear = 0x30F;
        if (HasSpriteLabel(pblot, pblot->asprite, 0x310))
            pblot->labelVisible = 0x310;
        if (HasSpriteLabel(pblot, pblot->asprite, 0x311))
            pblot->labelDisappear = 0x311;
        if (pblot->blots == BLOT_STATE_HIDDEN) {
            pblot->Update();
        }
    }
}
