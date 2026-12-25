// SPDX-License-Identifier: GPL-3.0-or-later
// The screen wipe that covers a level change, and RequestTransition, which starts one.
// Retail 0X22B040-0X22B720: one source file, its end from the constructor list (config/us/whole_files.tsv).
#include "splicesizes.h"
#include "sly2.h"
#include "types.h"
#include "include_asm.h"
#include "sw.h"
#include "blot.h"

#define STATIC_INIT_PRIORITY 0xFFFF // the priority g++ gives static constructors without one
#define BLOT_LABEL_APPEAR 0x30F
#define BLOT_LABEL_DISAPPEAR 0x311
#define BLOT_LABEL_ANY 0x314
#define LOAD_FLAG_SAME_LEVEL 2

enum WipeState {
    WIPE_STATE_IDLE = 0,
    WIPE_STATE_COVERING = 1,
    WIPE_STATE_UNCOVERING = 2,
    WIPE_STATE_COVERED = 3 // the load request goes out
};

#ifndef __mips__
extern "C" char B_003DD490[];
#endif

INCLUDE_ASM(0X22B040);

/* The screen wipe between levels (the global at 0x443740): its state, the load request it holds back until the wipe has
   covered the screen, and the blot that plays it. Not the WIPE class of wipe.h (an SO). */
struct SCREENWIPE {
    /* 0x0 */ int state;       /* WipeState */
    /* 0x4 */ int hasRequest;
    /* 0x8 */ LOADREQ request;
    /* 0x54 */ BLOT *blot;
    /* 0x58 */ int blotId;     /* the object id of the blot */
};

extern "C" void SetWipeWipes_22B050(SCREENWIPE* wipe, int state);

void* InitWipe(SCREENWIPE* wipe)
{
    wipe->blot = 0;
    wipe->state = -1;
    wipe->blotId = -1;
    SetWipeWipes_22B050(wipe, WIPE_STATE_IDLE);
    return wipe;
}

extern "C" char B_003DD490[];

extern "C" void SetSwLoadRequest(void *, void *);

// Enters a state: starts the blot's cover or uncover label, and once covered sends the load request out.
extern "C" void SetWipeWipes(SCREENWIPE *wipe, int newState)
{
    if (wipe->state != newState) {
        wipe->state = newState;
        switch (newState) {
        case WIPE_STATE_IDLE:
            wipe->hasRequest = 0;
            memset(&wipe->request, 0, sizeof(wipe->request));
            if (wipe->blot) {
                BLOT *blot = wipe->blot;
                blot->Hide();
            }
            break;
        case WIPE_STATE_COVERING: {
            BLOT *blot = wipe->blot;
            blot->Select(BLOT_LABEL_DISAPPEAR);
            break;
        }
        case WIPE_STATE_UNCOVERING: {
            BLOT *blot = wipe->blot;
            blot->Select(BLOT_LABEL_APPEAR);
            break;
        }
        case WIPE_STATE_COVERED:
            SetSwLoadRequest(B_003DD490, &wipe->request);
            wipe->hasRequest = 0;
            memset(&wipe->request, 0, sizeof(wipe->request));
            break;
        }
    }
}

extern "C" int FBlotLabelPlaying(BLOT *, int);

extern "C" void SetWipeWipes_22B198(SCREENWIPE *, int);

// Moves the wipe on once its blot has stopped playing: covering to covered, uncovering to idle.
void bevy_gfx_screen_22b198(SCREENWIPE *wipe)
{
    int state = wipe->state;
    switch (state) {
    case WIPE_STATE_COVERING:
        if (FBlotLabelPlaying(wipe->blot, BLOT_LABEL_ANY) == 0)
            state = WIPE_STATE_COVERED;
        break;
    case WIPE_STATE_UNCOVERING:
        if (FBlotLabelPlaying(wipe->blot, BLOT_LABEL_ANY) == 0)
            state = WIPE_STATE_IDLE;
        break;
    default:
        break;
    case WIPE_STATE_IDLE:
        break;
    }
    SetWipeWipes_22B198(wipe, state);
}

// Whether two level ids name the same level: the key is the two words combined.
static inline int IsSameLevel(LEVELID *left, LEVELID *right) {
    if (left == right) return 1;
    if (right == 0) return 0;
    if (left == 0) return 0;
    return (right->field_0x8 ^ right->field_0x38) == (left->field_0x8 ^ left->field_0x38);
}

extern "C" void *PloFindSwObject_thunk(s32 *, s32, s32, s32);

extern "C" void SetWipeWipes(SCREENWIPE *, int);

#ifdef __mips__
extern "C" LEVELID B_003E10D0;
#else
#define B_003E10D0 ((*(SW *)&B_003DD490).level)
#endif

// Keeps a load request and starts the wipe that will send it out; with no such blot the request goes out at once. A wipe already
// covering or covered keeps its own request.
extern "C" void ActivateWipe(SCREENWIPE *wipe, LOADREQ *request, int blotId, int newState) {
    switch (wipe->state) {
    case WIPE_STATE_UNCOVERING:
        SetWipeWipes(wipe, WIPE_STATE_IDLE);
    case WIPE_STATE_IDLE:
    default: {
        LEVELID *level = &request->level;
        int same = IsSameLevel(level, &B_003E10D0);
        if (same)
            request->grf |= LOAD_FLAG_SAME_LEVEL;
        else
            request->grf &= ~LOAD_FLAG_SAME_LEVEL;
        void *found = PloFindSwObject_thunk((s32 *)B_003DD490, 0x405, blotId, 0);
        wipe->blot = (BLOT *)found;
        if (found == 0) {
            SetSwLoadRequest(B_003DD490, request);
            return;
        }
        wipe->hasRequest = 1;
        wipe->request = *request;
        wipe->blotId = blotId;
        SetWipeWipes(wipe, newState);
    }
    case WIPE_STATE_COVERING:
    case WIPE_STATE_COVERED:
        return;
    }
}

extern "C" {
void *PloFindSwObject_thunk(s32 *, s32, s32, s32);

s32 SetWipeWipes_22B420(SCREENWIPE *, s32);

extern s32 B_003DD490_22B420;

// After a level load: finds the blot again in the new level and uncovers the screen.
void PostLoadWipe(SCREENWIPE *wipe) {
    void *found;

    found = PloFindSwObject_thunk(&B_003DD490_22B420, 0x405, wipe->blotId, 0);
    wipe->blot = (BLOT *)found;
    if ((found == 0) || (wipe->state != WIPE_STATE_COVERED)) {
        SetWipeWipes_22B420(wipe, WIPE_STATE_IDLE);
        return;
    }
    SetWipeWipes_22B420(wipe, WIPE_STATE_UNCOVERING);
}
}

/* LOADREQ (sw.h) with the spawn point's object ids named */
struct TRANS { unsigned flags; LEVELID level; int spawnId; int spawnParentId; };

extern char B_00443740[];

void ActivateWipe(char *, TRANS *, int, int);

void SetSwLoadRequest_22B490(SW *, TRANS *);

// Asks for a level (the current one when none is given) at a spawn point, behind a wipe when a blot is given for it.
void RequestTransition(SW *sw, void *level, int spawnId, int spawnParentId, unsigned flags, int blotId)
{
    LEVELID *current = &sw->level;
    TRANS request;
    request.level = *(LEVELID *)(level ? level : current);
    LEVELID *requested = &request.level;
    request.spawnId = spawnId;
    request.spawnParentId = spawnParentId;
    request.flags = flags;
    int same;
    if (requested == current)
        same = 1;
    else if (current == 0)
        same = 0;
    else {
        unsigned requestedKey = requested->field_0x8 ^ requested->field_0x38;
        unsigned currentKey = current->field_0x8 ^ current->field_0x38;
        same = requestedKey == currentKey;
    }
    if (same) request.flags |= LOAD_FLAG_SAME_LEVEL;
    if (blotId != -1)
        ActivateWipe(B_00443740, &request, blotId, WIPE_STATE_COVERING);
    else
        SetSwLoadRequest_22B490(sw, &request);
}

extern "C" {
s32 CreateSlotheapSwAlign(s32 *, s32, s32, s32);
extern s32 B_002DD2E0;
extern s32 B_002DD2E4;
extern s32 B_002DD2E8;
extern s32 B_002DD2EC;
extern s32 B_002DD2F0;
extern s32 B_002DD2F4;
extern s32 B_004520A8;
extern s32 B_004520D0;
extern s32 B_004520F8;
extern s32 B_00452120;
extern s32 B_00452148;
extern s32 B_00452170;

// The static initializer: counts this module in as a user of each script node heap; the first user creates the heap.
void func_0022B5C0(s32 initialize, s32 priority) {
    if ((priority == STATIC_INIT_PRIORITY) && (initialize != 0)) {
        InitWipe((SCREENWIPE *)B_00443740);
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
}

extern "C" {
s32 func_0022B5C0_22B700(s32, s32);

void func_0022B700(void) {
    func_0022B5C0_22B700(1, STATIC_INIT_PRIORITY);
}
}
