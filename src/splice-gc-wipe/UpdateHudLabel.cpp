#include "clock.h"
#include "hudlabel.h"
#include "sly2.h"
extern "C" {
void SetHudLabelState(HUDLABEL *, int);
int IsBlotMovieDrawn(BLOT *);
int FBlotLabelPlaying(BLOT *, int);
}
void UpdateHudLabel(HUDLABEL *phudlabel)
{
    BLOT *pblot = phudlabel->pblot;
    if (pblot == 0)
        return;
    switch (phudlabel->state) {
    case HUDLABEL_STATE_Idle:
    default:
        return;
    case HUDLABEL_STATE_Appearing:
        if (phudlabel->pblot->blots != BLOT_STATE_VISIBLE)
            return;
        SetHudLabelState(phudlabel, HUDLABEL_STATE_Shown);
        return;
    case HUDLABEL_STATE_Shown:
        if (phudlabel->labelNext != -1) {
            SetHudLabelState(phudlabel, HUDLABEL_STATE_Switching);
            return;
        }
        if (phudlabel->tHold == 0.0f) {
            SetHudLabelState(phudlabel, HUDLABEL_STATE_Leaving);
            return;
        }
        if (phudlabel->tHold > 0.0f) {
            if (phudlabel->pblot == 0)
                return;
            if (IsBlotMovieDrawn(phudlabel->pblot) != 0)
                return;
            phudlabel->tState += g_2dded0.dt;
        }
        return;
    case HUDLABEL_STATE_Leaving:
        if (phudlabel->pblot->blots >= BLOT_STATE_VISIBLE)
            return;
        SetHudLabelState(phudlabel, HUDLABEL_STATE_Idle);
        return;
    case HUDLABEL_STATE_Switching:
        if (FBlotLabelPlaying(phudlabel->pblot, HUDLABEL_BLOT_LABEL_SWITCH) != 0)
            return;
        if (phudlabel->labelNext == -1)
            SetHudLabelState(phudlabel, HUDLABEL_STATE_Idle);
        else
            SetHudLabelState(phudlabel, HUDLABEL_STATE_Shown);
        return;
    }
}
