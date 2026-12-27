#include "hudlabel.h"

extern "C" void SetHudLabelState(HUDLABEL *, int);

extern "C" void InitHudLabel(HUDLABEL *phudlabel)
{
    phudlabel->label = -1;
    phudlabel->labelNext = -1;
    phudlabel->pblot = 0;
    SetHudLabelState(phudlabel, HUDLABEL_STATE_Idle);
}
