/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BINOC, the binoculars the player holds (JT::PvBinoc()): the JT, its state machine and its view, BINOCHUD (JT::PvBinocHud()). The functions
   are in src/cnvo-steppipe/bevy_player_p15_binoc_default_file.cpp; bevy_player_p15_binoc_active reads the state too. C++ only. */
#ifndef SLY2_BINOC_H
#define SLY2_BINOC_H
#include "types.h"

struct ASEG;
struct ASEGA;
struct BINOC;
struct BINOCRECON;
struct BLOT;
struct JT;
struct STEP;

/* BINOC::state and BINOCHUD::state */
enum BINOCS {
    BINOCS_Nil = -1, /* away */
    BINOCS_Raise = 0,
    BINOCS_Up = 1,
    BINOCS_Lower = 2
};

/* the binocular view's blots and recon object, inside BINOC from 0x24 */
struct BINOCHUD {
    /* 0x00 */ BINOC *pbinoc;  /* InitBinocHud */
    /* 0x04 */ s32 state;      /* InitBinocHud sets -1; SetBinocHudState, UpdateBinocHud */
    /* 0x08 */ BLOT *pblotA;   /* PostBinocHudLoad finds it; SetBinocHudState (the left one), UpdateBinocHud; FindBinocHudTask sets its labels */
    /* 0x0C */ BLOT *pblotB;   /* PostBinocHudLoad finds it; SetBinocHudBlot falls back to it */
    /* 0x10 */ BLOT *pblotCur; /* SetBinocHudBlot sets it (the right one: SetBinocHudState, UpdateBinocHud) */
    /* 0x14 */ BINOCRECON *precon; /* InitBinocHud points it at the JT's 0x1D40; PostBinocHudLoad, SetBinocHudState */
};

/* the binoculars the player holds: its JT, its state machine and its view */
struct BINOC {
    /* 0x00 */ JT *pjt;     /* bevy_player_p15_binoc_default stores its argument; UpdateBinoc, SetBinocHudState */
    /* 0x04 */ s32 state;   /* StartBinoc, UpdateBinoc; bevy_player_p15_binoc_active tests it for 0 to 2 */
    /* 0x08 */ f32 tState;  /* SetBinocState: the clock's time when state last changed */
    /* 0x0C */ ASEG *pasegRaise; /* SetBinocState plays it in state 0 */
    /* 0x10 */ ASEG *pasegLower; /* SetBinocState plays it in state 2 */
    /* 0x14 */ ASEGA *pasega; /* UpdateBinoc waits until it is gone */
    /* 0x18 */ ASEGA *pasegaHeld; /* SetBinocState: the player's own animation, held at speed 0 while the binoculars are up */
    u8 unknown_0x1C[0x4];
    /* 0x20 */ s32 mode;    /* StartBinoc, UpdateBinoc (phase), UpdateBinocHud */
    /* 0x24 */ BINOCHUD hud;
    /* 0x3C */ f32 fov;     /* UpdateBinoc sets it from the camera manager; UpdateBinocHud, SetBinocHudState seek a label to it */
    /* 0x40 */ STEP *so;    /* StartBinoc: the object looked at or from; SetBinocState stops it (velGoal, slots 35 and 36) */
    /* 0x44 */ BLOT *blot;  /* StartBinoc */
};

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void FindBinocHudTask(BINOCHUD *phud);
}
#endif

#endif
