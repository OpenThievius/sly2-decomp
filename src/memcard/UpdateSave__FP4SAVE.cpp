// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "sly2.h"
#include "memcard.h"
extern "C" {
int FSwLoadBusy(void *);
extern char B_003DD490[];
extern void *g_2deb4c;
struct MENU { u8 unknown_0x0[0x44]; int phase; };
extern MENU B_002E6550;
/* a pointer to member function (MCPMF) as retail loads it: eight unaligned bytes */
struct CallbackConstant { s64 v; } __attribute__((packed));
extern const CallbackConstant g_2a6ba0; /* PollMemoryCard */
void StartBackgroundJob(MEMCARD *, MCPMFARG);
void func_001AB630(SAVE *, int);
void SetSaveState(SAVE *, int);
int IsMoviePlaying(void *);
int func_001B01E8(void *);
void MemcardMenu_SetState(MENU *, int);
extern char B_002F66B0[]; /* the movie player */
extern char B_003D9ED0[]; /* the pause menu */
}
int FMemcardThreadValid(MEMCARD *);

/* SAVE's state and cardState: what the last look at the card found */
enum {
    MEMORY_CARD_STATE_NO_CARD = 1,
    MEMORY_CARD_STATE_UNFORMATTED = 2,
    MEMORY_CARD_STATE_FORMATTED = 3,
    MEMORY_CARD_STATE_FULL = 4,
    MEMORY_CARD_STATE_READY = 6
};

/* the card menu's phase (SetMemoryCardDisplayMode) */
enum {
    CARD_MENU_PHASE_REPORT = 1,
    CARD_MENU_PHASE_FAILED = 3
};

/* the card menu's state: the prompt it shows, by the id of its text */
enum {
    CARD_PROMPT_NO_CARD = 17,
    CARD_PROMPT_UNFORMATTED = 18,
    CARD_PROMPT_NO_SAVE_FILES = 21,
    CARD_PROMPT_CARD_FULL = 24,
    CARD_PROMPT_LOAD_NEEDS_CARD = 46
};

#define CARD_PROMPT_DELAY 0.3f

/* The save object's update: with no job on the card thread it polls the card or enters the state the last job found, and while the
   card menu reports, shows the prompt of a state a moment after it was entered. */
void UpdateSave(SAVE *save)
{
    if (FSwLoadBusy(B_003DD490) != 0) return;
    if (g_2deb4c != 0) return;
    if (B_002E6550.phase == CARD_MENU_PHASE_FAILED) return;
    MEMCARD *card = &save->mc;
    if (FMemcardThreadValid(card) != 0) return;
    if (save->state == save->cardState) {
        if (save->tNext <= g_2dded0.tReal)
            StartBackgroundJob(card, MCPMF_ARG(g_2a6ba0));
        else
#ifdef VERSION_EU
            func_001AB630(save, 0);
#else
            func_001AB630(save, save->cardState);
#endif
    } else {
        SetSaveState(save, save->cardState);
    }
    if (FMemcardThreadValid(&save->mc) != 0) return;
    if (IsMoviePlaying(B_002F66B0) != 0) return;
    int phase = B_002E6550.phase;
    if (phase != CARD_MENU_PHASE_REPORT) return;
    if (CARD_PROMPT_DELAY <= g_2dded0.tReal - save->tStamp) {
        if (func_001B01E8(B_003D9ED0) != 0) {
            if (save->state != MEMORY_CARD_STATE_READY)
                MemcardMenu_SetState(&B_002E6550, CARD_PROMPT_LOAD_NEEDS_CARD);
            return;
        }
        switch (save->state) {
        case MEMORY_CARD_STATE_NO_CARD: MemcardMenu_SetState(&B_002E6550, CARD_PROMPT_NO_CARD); break;
        case MEMORY_CARD_STATE_UNFORMATTED: MemcardMenu_SetState(&B_002E6550, CARD_PROMPT_UNFORMATTED); break;
        case MEMORY_CARD_STATE_FORMATTED: MemcardMenu_SetState(&B_002E6550, CARD_PROMPT_NO_SAVE_FILES); break;
        case MEMORY_CARD_STATE_FULL: MemcardMenu_SetState(&B_002E6550, CARD_PROMPT_CARD_FULL); break;
        }
    }
}
