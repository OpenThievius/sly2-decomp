// SPDX-License-Identifier: GPL-3.0-or-later
/* HUDLABEL, the HUD's label slot (0x2C bytes; InitHudLabel, ClearHudLabel, SetHudLabelState, ShowHudLabel, UpdateHudLabel): a
   label shown through a blot, the one waiting behind it. Our name; fields from SetHudLabelState (state, tState, label, tHold,
   labelNext, tHoldNext, pblot) and the two functions here that agree with it. C++ only. */
#ifndef SLY2_HUDLABEL_H
#define SLY2_HUDLABEL_H
#include "blot.h"

/* HUDLABEL::state */
enum HUDLABELSTATE {
    HUDLABEL_STATE_Idle = 0,
    HUDLABEL_STATE_Appearing = 1,
    HUDLABEL_STATE_Shown = 2,
    HUDLABEL_STATE_Leaving = 3,
    HUDLABEL_STATE_Switching = 4
};

#define HUDLABEL_BLOT_LABEL_SHOWN 0x310  /* the blot label played when the next label replaces the shown one */
#define HUDLABEL_BLOT_LABEL_SWITCH 0x312 /* the blot label played while switching */

struct HUDLABEL {
    u8 unknown_0x0[0x10];
    /* 0x10 */ s32 state;        /* HUDLABELSTATE: ShowHudLabel, UpdateHudLabel, SetHudLabelState */
    /* 0x14 */ f32 tState;       /* UpdateHudLabel advances it while shown */
    /* 0x18 */ s32 label;        /* ShowHudLabel sets the label id shown; SetHudLabelState */
    /* 0x1C */ f32 tHold;        /* ShowHudLabel: the value (how long it is held); UpdateHudLabel */
    /* 0x20 */ s32 labelNext;    /* ShowHudLabel queues the next label id; UpdateHudLabel switches to it (-1: none) */
    /* 0x24 */ f32 tHoldNext;    /* ShowHudLabel: the queued label's value */
    /* 0x28 */ BLOT *pblot;      /* UpdateHudLabel, SetHudLabelState */
};

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void SetHudLabelState(HUDLABEL *phudlabel, int state);
}
#endif

#endif
