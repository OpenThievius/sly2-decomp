/* SPDX-License-Identifier: GPL-3.0-or-later */
/* KEYPAD: the PO subclass of src/new_1c76d0 (PostKeypadLoad PostKeypadLoad at slot 15, Keypad_SetState the state switch, InitKeypad
   its init, UpdateKeypad its update). Its size is not known; the fields start at PO's 0x180. Names are ours, from what those
   functions do. C++ gets the class, C a view with the same offsets. */
#ifndef SLY2_KEYPAD_H
#define SLY2_KEYPAD_H
#include "types.h"
#include "xf.h"

#ifdef __cplusplus
#include "po.h"

/* KEYPAD::state */
enum {
    KEYPAD_Nil = -1,
    KEYPAD_Idle = 0,
    KEYPAD_Approach = 1,
    KEYPAD_Entry = 2,
    KEYPAD_Correct = 3,
    KEYPAD_Wrong = 4,
    KEYPAD_Open = 5
};

/* KEYPAD::stateCell */
enum {
    KEYCELL_Nil = -1,
    KEYCELL_Select = 0,
    KEYCELL_Move = 1,
    KEYCELL_Press = 2,
    KEYCELL_Done = 3
};

struct JSG;

struct KEYPAD : PO {
    /* 0x180 */ s32 state;        /* KEYPAD_* */
    /* 0x184 */ f32 tState;       /* Keypad_SetState: the clock when the state last changed */
    /* 0x188 */ s32 stateCell;   /* KEYCELL_*, set by Keypad_SetCellState */
    /* 0x18C */ f32 tStateCell;  /* Keypad_SetCellState: the clock when stateCell last changed */
    /* 0x190 */ PO *ppoUser;      /* Keypad_SetState: the object using it (a PO); Keypad_SetState calls its SetPlayable(1) and clears it in states 0 and 5 */
    /* 0x194 */ s32 icell;        /* the cell pointed at; KEYPAD_Entry starts on 5 */
    /* 0x198 */ s32 codeEntered;  /* the last three digits pressed, as one decimal number: cell n is the digit n + 1 */
    /* 0x19C */ struct JSG *jsg;  /* Keypad_SetState starts and stops it; UpdateKeypad */
    /* 0x1A0 */ void *hAsega;    /* Keypad_SetCellState: the asega handle it releases and ApplyAsegToHandle fills (one reader) */
    /* 0x1A4 */ s32 stream;       /* Keypad_SetState: the playing stream, stopped on every state change */
    /* 0x1A8 */ void *acell[9];  /* Keypad_SetCellState: the objects the player is attached to, indexed by icell (one reader) */
    /* 0x1CC */ void *aaseg[9];  /* Keypad_SetCellState: the animation played for the cell icell (one reader) */
    /* 0x1F0 */ s32 code;         /* what codeEntered must equal to open: InitKeypad sets 123 */
    /* 0x1F4 */ s32 streamB;      /* Keypad_SetState starts it in state 2 */
    /* 0x1F8 */ s32 streamClue;  /* InitKeypad sets -1 like streamA and B; StartKeypad starts it when set */
    /* 0x1FC */ s32 streamA;      /* Keypad_SetState starts it when leaving state 3 */
    /* 0x200 */ s32 gadget;       /* Keypad_SetState marks it acquired in state 3 */
    /* 0x204 */ XF *pxf;          /* PostKeypadLoad stores PxfFindSo's result */
    /* 0x208 */ void *pcamera;   /* Keypad_SetCellState (stateCell 1): what the player is attached to while the camera moves (one reader) */
    /* 0x20C */ struct JSG *ajsg[8]; /* Keypad_SetState indexes it by state */
};
#if defined(__mips__)
SLY2_OFFSET_CHECK(KEYPAD, state, 0x180);
SLY2_OFFSET_CHECK(KEYPAD, ppoUser, 0x190);
SLY2_OFFSET_CHECK(KEYPAD, jsg, 0x19C);
SLY2_OFFSET_CHECK(KEYPAD, stream, 0x1A4);
SLY2_OFFSET_CHECK(KEYPAD, streamB, 0x1F4);
SLY2_OFFSET_CHECK(KEYPAD, pxf, 0x204);
SLY2_OFFSET_CHECK(KEYPAD, ajsg, 0x20C);
#endif
#else
struct KEYPAD {
    u8 unknown_0x0[0x204];
    struct XF *pxf;
};
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void Keypad_SetCellState(KEYPAD *pkeypad, int state);
}
#endif

#endif
