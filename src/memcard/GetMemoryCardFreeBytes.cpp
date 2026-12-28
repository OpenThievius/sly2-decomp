// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_GET_INFO = 1
};

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_CHANGED_FORMATTED = 9,
    MEMORY_CARD_CHANGED_UNFORMATTED = 10,
    MEMORY_CARD_UNFORMATTED = 12
};

#define CARD_BLOCK_SIZE 0x400

extern "C" int sceMcGetInfo(int, int, int *, int *, int *);
extern "C" int FinishMemoryCardCall(void *, int, int, int *);
/* Asks the card for its free space, in bytes: 0 when the card gives no answer or is not formatted. */
extern "C" int GetMemoryCardFreeBytes(SAVE *save, int *freeBytes)
{
    MEMCARD *card = &save->mc;
    int callResult = sceMcGetInfo(save->port, save->slot, &save->cardType, &save->cFree, &save->formatted);
    int error = FinishMemoryCardCall(card, callResult, MEMORY_CARD_CALL_GET_INFO, 0);
    switch (error) {
    case MEMORY_CARD_CHANGED_FORMATTED:
        error = MEMORY_CARD_OK;
        break;
    case MEMORY_CARD_CHANGED_UNFORMATTED:
        error = MEMORY_CARD_UNFORMATTED;
        break;
    }
    if (error == MEMORY_CARD_OK)
        *freeBytes = save->cFree * CARD_BLOCK_SIZE;
    else
        *freeBytes = 0;
    return error;
}
