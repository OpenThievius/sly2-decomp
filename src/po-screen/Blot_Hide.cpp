#include "blot.h"
extern "C" {
void SetBlotState(BLOT *, s32);
void SetWantedBlotState(BLOT *, s32);
void Blot_Hide(BLOT *pblot) {
    SetWantedBlotState(pblot, WANTED_BLOT_HIDDEN);
    if (pblot->labelDisappear == -1) {
        SetBlotState(pblot, BLOT_STATE_HIDDEN);
    }
}
}
