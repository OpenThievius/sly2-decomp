// SPDX-License-Identifier: GPL-3.0-or-later
#include "hudlabel.h"
#include "sly2.h"
extern "C" void ClearHudLabel(HUDLABEL *, int);
extern "C" void SetHudLabelState(HUDLABEL *, int);

// Shows the label for tHold, or queues it behind the one being shown.
void ShowHudLabel(HUDLABEL *phudlabel, int label, float tHold) {
    if (label == -1) {
        ClearHudLabel(phudlabel, -1);
        return;
    }
    switch (phudlabel->state) {
    case HUDLABEL_STATE_Appearing:
        // -1 is no state: it lets the appearing state below be entered again
        SetHudLabelState(phudlabel, -1);
    case HUDLABEL_STATE_Idle:
    case HUDLABEL_STATE_Leaving:
        phudlabel->label = label;
        phudlabel->tHold = tHold;
        SetHudLabelState(phudlabel, HUDLABEL_STATE_Appearing);
        return;
    case HUDLABEL_STATE_Shown:
        if (phudlabel->label == label) {
            phudlabel->tHold = tHold;
            return;
        }
    case HUDLABEL_STATE_Switching:
        phudlabel->labelNext = label;
        phudlabel->tHoldNext = tHold;
    }
}
