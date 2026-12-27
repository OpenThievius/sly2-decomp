#include "blot.h"
#include "hudlabel.h"
#include "clock.h"
extern "C" {
void SetBlotLabelList(BLOT *, int, int *);
void SetHudLabelState(HUDLABEL *phudlabel, int state)
{
    int statePrevious = phudlabel->state;
    if (state == statePrevious)
        return;
    switch (statePrevious) {
    case HUDLABEL_STATE_Leaving:
        if (state == HUDLABEL_STATE_Appearing && phudlabel->tState == g_2dded0.t)
            state = HUDLABEL_STATE_Shown;
        break;
    case HUDLABEL_STATE_Switching:
        phudlabel->label = phudlabel->labelNext;
        phudlabel->tHold = phudlabel->tHoldNext;
        phudlabel->labelNext = -1;
        phudlabel->tHoldNext = -1.0f;
        break;
    }
    if (state == HUDLABEL_STATE_Idle)
        phudlabel->label = -1;
    if (phudlabel->pblot != 0) {
        if (phudlabel->state == HUDLABEL_STATE_Switching && state == HUDLABEL_STATE_Shown)
            PlayBlotLabel(phudlabel->pblot, HUDLABEL_BLOT_LABEL_SHOWN);
        switch (state) {
        case HUDLABEL_STATE_Switching:
            PlayBlotLabel(phudlabel->pblot, HUDLABEL_BLOT_LABEL_SWITCH);
            break;
        case HUDLABEL_STATE_Leaving:
            phudlabel->pblot->Hide();
            break;
        case HUDLABEL_STATE_Appearing:
            SetBlotLabelList(phudlabel->pblot, 1, &phudlabel->label);
            break;
        }
    }
    phudlabel->state = state;
    phudlabel->tState = g_2dded0.t;
}
}
