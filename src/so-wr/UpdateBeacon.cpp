// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "jt.h"
#include "sw.h"
#include "beacon.h"
#include "po.h"

#define ALERT_LEVEL_FULL 2
#define SPLICE_EVENT_ACTIVATED 5
#define SPLICE_EVENT_DEACTIVATED 6

extern SW B_003DD490;

extern "C" {
struct SO;
void UpdateSo(SO *pso);
PO *PpoSwFocusBase(SW *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
s128 PosLoWorld(LO *plo);
}

// Makes the beacon active while the focused object is near it, and tells its script when that changes.
extern "C" void UpdateBeacon(BEACON *beacon)
{
    QW focusPosition;
    f32 range;
    s32 active;
    UpdateSo(beacon);
    PO *focus = PpoSwFocusBase(&B_003DD490);
    if (focus == 0) {
        active = 0;
    } else if (!FIsBasicDerivedFrom(focus, beacon->focusClass)) {
        active = 0;
    } else {
        range = beacon->active ? beacon->farDistance : beacon->nearDistance;
        active = 1;
        focusPosition = PosLoWorld(focus);
        if (LaneX(SqrtX(SquaredLength(VectorSub(focusPosition, PosLoWorld(beacon))))) < range) {
        } else
            active = 0;
    }
    s32 kind = beacon->kind;
    if (kind == BEACON_KIND_NO_JOB || kind == BEACON_KIND_ALL_CLUES) {
        active = (B_003DD490.pjobCurrent != 0) ? 0 : active;
    }
    // No change while the player is in the air or seen.
    if (active != 0 && FIsBasicDerivedFrom(focus, CID_JT) && (((JT *)focus)->jmpState != -1 || focus->NAlertLevel() == ALERT_LEVEL_FULL)) {
        active = beacon->active;
    }
    if (active != beacon->active) {
        beacon->active = active;
        if (active != 0)
            beacon->HandleSpliceEvent(SPLICE_EVENT_ACTIVATED, 0, 0, 0, 0);
        else
            beacon->HandleSpliceEvent(SPLICE_EVENT_DEACTIVATED, 0, 0, 0, 0);
    }
}
