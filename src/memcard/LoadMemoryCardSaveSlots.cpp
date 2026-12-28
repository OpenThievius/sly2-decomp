// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "memcard.h"

extern "C" {
int sceMcGetDir(int port, int slot, const char *name, int offset, int maxEntries, void *table);
int FinishMemoryCardCall(void *, int, int, int *);
int GetMemoryCardFreeBytes(SAVE *, int *);
int ReadSaveSlot(SAVE *, SAVESLOT *);
}
extern char RO_002A6BB0[]; /* the save directory */

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_READ_DIRECTORY = 13
};

/* SAVE's state and cardState: what the last look at the card found */
enum {
    MEMORY_CARD_STATE_FULL = 4,
    MEMORY_CARD_STATE_SLOTS_READ = 5
};

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_NOT_FOUND = 14
};

/* with less free space than this a card without the save directory counts as full */
#define SAVE_MIN_FREE_BYTES 0x19000

/* The job that finds the save directory and reads its slots. */
extern "C" int LoadMemoryCardSaveSlots(SAVE *save)
{
    int counts[2]; /* the entries found, then the free bytes */
    MEMCARD *card = &save->mc;
    int callResult = sceMcGetDir(save->port, save->slot, RO_002A6BB0, 0, -1, 0);
    int error = FinishMemoryCardCall(card, callResult, MEMORY_CARD_CALL_READ_DIRECTORY, &counts[0]);
    if (counts[0] < 1) {
        GetMemoryCardFreeBytes(save, &counts[1]);
        if (counts[1] < SAVE_MIN_FREE_BYTES)
            save->cardState = MEMORY_CARD_STATE_FULL;
        return MEMORY_CARD_NOT_FOUND;
    }
    int slotIndex = 0;
    if (error == MEMORY_CARD_OK) {
        SAVESLOT *slot = save->aslot;
        do {
            ReadSaveSlot(save, slot);
            slot++;
            slotIndex++;
        } while (error == MEMORY_CARD_OK && slotIndex < SAVE_SLOT_COUNT);
        if (error == MEMORY_CARD_OK) {
            if (save->cardState < MEMORY_CARD_STATE_SLOTS_READ)
                save->cardState = MEMORY_CARD_STATE_SLOTS_READ;
        }
    }
    return error;
}
