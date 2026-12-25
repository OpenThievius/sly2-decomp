#include "blot.h"
extern "C" {
void SetBlotState(BLOT *, s32);
void SetWantedBlotState(BLOT *, s32);
void Blot_Hide(BLOT *arg0) {
    SetWantedBlotState(arg0, 1);
    if (arg0->labelDisappear == -1) {
        SetBlotState(arg0, 1);
    }
}
}
