#include "hudlabel.h"

// Drops the shown or the queued label with this id; -1 drops both.
extern "C" void ClearHudLabel(HUDLABEL *phudlabel, int label)
{
    if (label == -1) {
        phudlabel->labelNext = -1;
        phudlabel->tHold = 0;
    } else if (label == phudlabel->label) {
        phudlabel->tHold = 0;
    } else if (label == phudlabel->labelNext) {
        phudlabel->labelNext = -1;
    }
}
