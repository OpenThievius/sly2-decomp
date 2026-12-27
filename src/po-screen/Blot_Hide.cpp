#include "blot.h"
extern "C" {
void SetBlotState(BLOT *, s32);
void SetWantedBlotState(BLOT *, s32);
void Blot_Hide(BLOT *pblot) {
    SetWantedBlotState(pblot, 1);
    if (pblot->labelDisappear == -1) {
        SetBlotState(pblot, 1);
    }
}
}
