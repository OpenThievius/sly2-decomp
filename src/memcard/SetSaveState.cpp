// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "types.h"
#include "memcard.h"
#include "clock.h"
#include "sw.h"

/* SAVE's state and cardState: what the last look at the card found */
enum {
    MEMORY_CARD_STATE_CHECKING = 0,
    MEMORY_CARD_STATE_NO_CARD = 1,
    MEMORY_CARD_STATE_FORMATTED = 3,
    MEMORY_CARD_STATE_READY = 6
};

/* the card menu's phase (SetMemoryCardDisplayMode) */
enum {
    CARD_MENU_PHASE_REPORT = 1,
    CARD_MENU_PHASE_FAILED = 3
};

/* the card menu's state: the prompt it shows, by the id of its text */
enum {
    CARD_PROMPT_AUTOSAVE_FAILED = 35,
    CARD_PROMPT_CARD_REMOVED = 36
};

/* a pointer to member function (MCPMF) as retail loads it: eight unaligned bytes */
struct CallbackConstant { s64 v; } __attribute__((packed));
struct MENU { u8 unknown_0x0[0x44]; int phase; };
extern "C" {
extern SW B_003DD490;
extern MENU B_002E6550;
extern char B_002E65A0[];   /* the busy menu */
extern const CallbackConstant g_2a6ba0;   /* PollMemoryCard */
extern const CallbackConstant g_2a6ba8;   /* LoadMemoryCardSaveSlots */
void SetMemoryCardDisplayMode(MENU *, int);
int BusyMenu_FShowing(void *);
void BusyMenu_Hide(void *);
void MemcardMenu_SetState(MENU *, int);
void StartBackgroundJob(MEMCARD *, MCPMFARG);
CRef RefGetGameSaveValue(void *, void *);
void ResetSaveKeepingOptions(SLOT *, int);
int CompareMemoryCardEntryTimes(MCFILEINFO *, MCFILEINFO *);
}

/* Enters a card state: a new or missing card is polled, a formatted one is scanned for the save, and with the slots read the newest
   used one is picked. Leaving the ready state with a save in use tells the player that the card is gone. */
void SetSaveState(SAVE *save, int state)
{
    if (state == save->state) return;
    if (save->state == MEMORY_CARD_STATE_READY) {
        save->pslotNewest = 0;
        if (save->pslotCur != 0 && B_002E6550.phase == CARD_MENU_PHASE_REPORT) {
            SetMemoryCardDisplayMode(&B_002E6550, CARD_MENU_PHASE_FAILED);
            if (BusyMenu_FShowing(B_002E65A0) != 0) {
                MemcardMenu_SetState(&B_002E6550, CARD_PROMPT_AUTOSAVE_FAILED);
                BusyMenu_Hide(B_002E65A0);
            } else {
                MemcardMenu_SetState(&B_002E6550, CARD_PROMPT_CARD_REMOVED);
            }
        }
    }
    switch (state) {
    case MEMORY_CARD_STATE_CHECKING:
    case MEMORY_CARD_STATE_NO_CARD:
        StartBackgroundJob(&save->mc, MCPMF_ARG(g_2a6ba0));
        break;
    case MEMORY_CARD_STATE_FORMATTED:
        StartBackgroundJob(&save->mc, MCPMF_ARG(g_2a6ba8));
        break;
    case MEMORY_CARD_STATE_READY:
        save->pslotNewest = &save->aslot[0];
        for (int slotIndex = 0; slotIndex < 3; slotIndex++) {
            SLOT *slot = &save->aslot[slotIndex];
            float playTime = RefGetGameSaveValue(B_003DD490.psavepathDt, slot).m_tag.m_g;
            if (playTime != 0.0f) {
                if (CompareMemoryCardEntryTimes(&save->pslotNewest->info, &slot->info) < 0)
                    save->pslotNewest = slot;
            }
#ifndef VERSION_EU
            else {
                ResetSaveKeepingOptions(slot, 0);
            }
#endif
        }
        break;
    }
    save->state = state;
    save->tStamp = g_2dded0.tReal;
}
