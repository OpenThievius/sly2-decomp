// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "tn.h"
#include "so.h"
#include "cm.h"
#include "clock.h"

#define SPLICE_EVENT_ACTIVATED 5
#define SPLICE_EVENT_DEACTIVATED 6

void SetCmPolicy(CM *, CPP, CPLCY *, SO *, void *);
void RevokeCmPolicy(CM *, int, CPP, CPLCY *, SO *, void *);

// Turns the tunnel on or off: gives the camera its policy or takes it back, and tells the script.
void SetTnTns(TN *tn, TNS tns)
{
    if (tns == tn->tns)
        return;
    switch (tns) {
    case TNS_ON:
        SetCmPolicy(&B_002DDF40, (CPP)(tn->pri + CPP_TUNNEL_PRI0), &B_002DDF40.cptn, tn->psoFocus, tn);
        tn->HandleSpliceEvent(SPLICE_EVENT_ACTIVATED, 1, 0, 0, 0);
        tn->tns = tns;
        break;
    case TNS_OFF:
        RevokeCmPolicy(&B_002DDF40, 8, CPP_NONE, 0, 0, tn);
        tn->HandleSpliceEvent(SPLICE_EVENT_DEACTIVATED, 1, 0, 0, 0);
    default:
        tn->tns = tns;
        break;
    }
    tn->tTns = g_2dded0.t;
}
