/* SPDX-License-Identifier: GPL-3.0-or-later */
/* PAUSEMENU: the pause menu object (g_pausemenu): a BASIC (the controller at 0x10) with a stack of pages. Shared by the
   module's sources (src/smartguard-ac). C++ only. Names are ours, from what PauseMenu_* and PauseMenu_PushPage do. Page n of the
   stack lives at 0x28 + 0x1C * n; a push increments depth, a pop decrements it. A page's blot is a BLOT (blot.h):
   PauseMenu_SetState selects its labels through the blot's select slot and PauseMenu_Update hides it through the hide slot, as
   virtuals. */
#ifndef SLY2_PAUSEMENU_H
#define SLY2_PAUSEMENU_H
#include "types.h"
#include "lo.h"
#include "blot.h"

struct JOY;
struct PAUSEITEM;
struct PAUSELABELS;
typedef void (*PFNPAUSEITEM)(PAUSEITEM *);

/* PAUSEITEM::grf: what PauseMenu_Update does after pfnActivate; with neither it closes the menu */
#define PAUSEITEMF_PopPage 0x1
#define PAUSEITEMF_KeepOpen 0x2

/* PAUSEITEM::kind of the options (other items have kinds of their own) */
enum PAUSEKIND {
    PAUSEKIND_ScreenPosition = 0x3F,
    PAUSEKIND_VibrationOn = 0x48,
    PAUSEKIND_VibrationOff = 0x49,
    PAUSEKIND_MixerMode1 = 0x4C,
    PAUSEKIND_MixerMode2 = 0x4D,
    PAUSEKIND_MixerMode0 = 0x4E,
    PAUSEKIND_HeadsetOn = 0x4F,
    PAUSEKIND_HeadsetOff = 0x50,
    PAUSEKIND_LookAroundNormal = 0x51,
    PAUSEKIND_LookAroundReversed = 0x52,
    PAUSEKIND_AimNormal = 0x53,
    PAUSEKIND_AimReversed = 0x54,
    PAUSEKIND_MusicVolume = 0x67,
    PAUSEKIND_EffectsVolume = 0x68
};

/* PAUSEMENU::state */
enum PAUSESTATE {
    PAUSESTATE_Hidden = 0,
    PAUSESTATE_Enter = 1,        /* a pushed page appears */
    PAUSESTATE_Leave = 2,        /* the top page is popped */
    PAUSESTATE_SwitchOut = 3,    /* to another page on the same blot: the old labels leave */
    PAUSESTATE_SwitchIn = 4,     /* then the new ones appear */
    PAUSESTATE_NextItem = 5,
    PAUSESTATE_PreviousItem = 6,
    PAUSESTATE_Idle = 7,         /* takes input */
    PAUSESTATE_Close = 8,
    PAUSESTATE_AdjustEnd = 9,
    PAUSESTATE_Adjust = 10,      /* the player changes an option's value */
    PAUSESTATE_AdjustBegin = 11
};

/* the slot pages, by the id of the title's text (PauseMenu_SlotPage) */
enum SLOTPAGE {
    SLOTPAGE_Save = 0x19,
    SLOTPAGE_NewGame = 0x1E,
    SLOTPAGE_Load = 0x1F
};

/* one 0x20-byte menu item: PauseMenu_Update (pfnUpdate, pfnActivate, grf), PauseMenu_Push and PauseMenu_PushPage (pfnEnter),
   OpenPauseMenu (kind, grf) */
struct PAUSEITEM {
    s32 kind;
    PFNPAUSEITEM pfnActivate;
    s32 citemSub;          /* OpenSubPage: the sub-page's item count */
    PAUSEITEM *aitemSub;   /* OpenSubPage: the sub-page's items */
    PFNPAUSEITEM pfnUpdate;
    PFNPAUSEITEM pfnEnter;
    PAUSELABELS *plabelsSub; /* 0x18: OpenSubMenu passes it to PauseMenu_Push as the sub-page's labels (the push's last argument,
                                PAUSELABELS * in PauseMenu_Push's own signature); one reader on a certain struct */
    u32 grf; /* PAUSEITEMF_* */
};

/* a page's label table: words 0 to 2 are selector words PauseMenu_SetState hands to the blot's select slot, words 3 to 7 label ids it plays */
struct PAUSELABELS {
    s32 selEnter;
    s32 selIdle;
    s32 selBack;
    s32 labelEnter;
    s32 labelIdle;
    s32 labelBack;
    s32 labelUp;
    s32 labelDown;
};

struct PAUSEPAGE {
    s32 citem;            /* PauseMenu_Push, PauseMenu_Update */
    PAUSEITEM *aitem;     /* PauseMenu_Push, PauseMenu_Update */
    BLOT *pblot;          /* the page's blot */
    s32 fSub;             /* PauseMenu_Update: nonzero pops through PauseMenu_PopPage */
    u8 unknown_0x10[0x4];
    s32 iitemCur;         /* PauseMenu_SetState, PauseMenu_Update */
    PAUSELABELS *plabels; /* PauseMenu_Push stores its last argument here */
};

struct PAUSEMENU : BASIC {
    virtual void Update() SLY2_HOST_TRAP /* 7: PauseMenu_Update */
    virtual void Slot8() SLY2_HOST_TRAP  /* 8: func_001AF388 */
    virtual void Freeze(s32 fResetNav) SLY2_HOST_TRAP /* 9: PauseMenu_Freeze */
    virtual void Slot10() SLY2_HOST_TRAP /* 10: PauseMenu_Show; PauseMenu_SetState calls it on leaving state 0 */
    virtual void Slot11() SLY2_HOST_TRAP /* 11: PauseMenu_Hide; PauseMenu_SetState calls it on entering state 0 */
    /* 0x10 */ struct JOY *pjoy;
    u8 unknown_0x14[0xC];
    /* 0x20 */ BLOT *pblot; /* OpenPauseMenu: no menu without it */
    /* 0x24 */ s32 depth;   /* pages on the stack */
    /* 0x28 */ PAUSEPAGE apage[16];
    /* 0x1E8 */ s32 state;     /* PauseMenu_SetState */
    /* 0x1EC */ s32 depthNext; /* -1 when none */
};
#if defined(__mips__)
SLY2_SIZE_CHECK(PAUSEPAGE, 0x1C);
SLY2_SIZE_CHECK(PAUSEITEM, 0x20);
SLY2_OFFSET_CHECK(PAUSEMENU, pblot, 0x20);
SLY2_OFFSET_CHECK(PAUSEMENU, apage, 0x28);
SLY2_OFFSET_CHECK(PAUSEMENU, state, 0x1E8);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void PauseMenu_Pop(PAUSEMENU *pmenu);
void PauseMenu_PopPage(PAUSEMENU *pmenu);
s32 FPauseMenuOnSlotPage(PAUSEMENU *pmenu);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct BLOT;

extern "C" {
void PauseMenu_ApplyOption(PAUSEMENU *pmenu, PAUSEITEM *pitem);
void PauseMenu_Close(PAUSEMENU *pmenu);
void PauseMenu_Push(PAUSEMENU *pmenu, int citem, PAUSEITEM *aitem, BLOT *pblot, PAUSELABELS *plabels);
void PauseMenu_SetState(PAUSEMENU *pmenu, unsigned state);
}
#endif

#endif
