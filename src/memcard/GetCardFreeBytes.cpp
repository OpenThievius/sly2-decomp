// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"

/* the card library's calls, by the number McErrorFromResult reads a result with */
enum {
    MEMORY_CARD_CALL_GET_INFO = 1
};

/* the game's card result codes (McErrorFromResult) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_CHANGED_FORMATTED = 9,
    MEMORY_CARD_CHANGED_UNFORMATTED = 10,
    MEMORY_CARD_UNFORMATTED = 12
};

extern "C" int sceMcGetInfo(int, int, int *, int *, int *);
extern "C" int McSync(void *, int, int, int *);
int GetCardFreeBytes(SAVE *save, int *freeBytes)
{
    MEMCARD *card = &save->mc;
    int callResult = sceMcGetInfo(save->port, save->slot, &save->cardType, &save->cFree, &save->formatted);
    int error = McSync(card, callResult, MEMORY_CARD_CALL_GET_INFO, 0);
    switch (error) {
    case MEMORY_CARD_CHANGED_FORMATTED:
        error = MEMORY_CARD_OK;
        break;
    case MEMORY_CARD_CHANGED_UNFORMATTED:
        error = MEMORY_CARD_UNFORMATTED;
        break;
    }
    if (error == MEMORY_CARD_OK)
        *freeBytes = save->cFree << 10; /* blocks of 1 KiB */
    else
        *freeBytes = 0;
    return error;
}
