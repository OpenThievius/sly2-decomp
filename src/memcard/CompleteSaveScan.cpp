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
int ValidateSaveSlot(SAVE *, SAVESLOT *);
#ifdef VERSION_EU
void ApplyLanguageFromSave(SAVEDATA *);
#endif
}

#ifdef VERSION_EU
#define VALIDATE_APPLY_LANGUAGE 0x100

/* Once the card's slots are read and g_savedata_3e0ea8 is set, validates the slots and moves on to the ready state; the flag asks for the
   newest slot's language too. */
extern "C" void CompleteSaveScan(SAVE *save, int flags)
{
    if (save->state == MEMORY_CARD_STATE_SLOTS_READ && g_savedata_3e0ea8 != 0) {
        SAVESLOT *slot = save->aslot;
        WaitForBackgroundJob(&save->mc);
        int applyLanguage = flags & VALIDATE_APPLY_LANGUAGE;
        for (int index = SAVE_SLOT_COUNT - 1; index >= 0; index--, slot++)
            ValidateSaveSlot(save, slot);
        save->cardState = MEMORY_CARD_STATE_READY;
        SetSaveState(save, MEMORY_CARD_STATE_READY);
        if (applyLanguage && save->pslotNewest != 0)
            ApplyLanguageFromSave(&save->pslotNewest->data);
    }
}
#else
/* Once the card's slots are read and g_savedata_3e0ea8 is set, validates the slots and moves on to the ready state. */
extern "C" void CompleteSaveScan(SAVE *save)
{
    if (save->state == MEMORY_CARD_STATE_SLOTS_READ && g_savedata_3e0ea8 != 0) {
        SAVESLOT *slot = save->aslot;
        WaitForBackgroundJob(&save->mc);
        for (int index = SAVE_SLOT_COUNT - 1; index >= 0; index--, slot++)
            ValidateSaveSlot(save, slot);
        save->cardState = MEMORY_CARD_STATE_READY;
        SetSaveState(save, MEMORY_CARD_STATE_READY);
    }
}
#endif
