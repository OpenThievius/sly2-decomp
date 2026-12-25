// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "memcard.h"

/* SAVE's state and cardState: what the last look at the card found */
enum {
    MEMORY_CARD_STATE_SLOTS_READ = 5,
    MEMORY_CARD_STATE_READY = 6
};

extern "C" {
extern int g_savedata_3e0ea8;
void SetMemcardThreadHighPrio__FP7MEMCARD(MEMCARD *);
int ValidateSaveSlot(SAVE *, SLOT *);
void SetSaveState(SAVE *, int);
}
/* Once the card's slots are read and g_savedata_3e0ea8 is set, validates the slots and moves on to the ready state. */
void func_001AB630(SAVE *save)
{
    if (save->state == MEMORY_CARD_STATE_SLOTS_READ && g_savedata_3e0ea8 != 0) {
        SLOT *slot = save->aslot;
        SetMemcardThreadHighPrio__FP7MEMCARD(&save->mc);
        for (int index = 2; index >= 0; index--, slot++)
            ValidateSaveSlot(save, slot);
        save->cardState = MEMORY_CARD_STATE_READY;
        SetSaveState(save, MEMORY_CARD_STATE_READY);
    }
}
