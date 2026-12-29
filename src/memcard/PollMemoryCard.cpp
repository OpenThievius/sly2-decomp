// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "sly2.h"
#include "memcard.h"

extern "C" {
int sceMcGetInfo(int, int, int *, int *, int *);
int FinishMemoryCardCall(void *, int, int, int *);
}

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_GET_INFO = 1
};

/* SAVE's state and cardState: what the last look at the card found */
enum {
    MEMORY_CARD_STATE_NO_CARD = 1,
    MEMORY_CARD_STATE_UNFORMATTED = 2,
    MEMORY_CARD_STATE_FORMATTED = 3
};

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_CHANGED_FORMATTED = 9,
    MEMORY_CARD_CHANGED_UNFORMATTED = 10,
    MEMORY_CARD_NO_CARD = 11,
    MEMORY_CARD_UNFORMATTED = 12
};

#define CARD_TYPE_PS2 2
#define CARD_POLL_INTERVAL 0.3f

/* The card's poll job: asks for the card's type, free blocks and format, sets cardState from the answer and the time of the next poll.
   A formatted card whose state is already past unformatted keeps that state. */
extern "C" int PollMemoryCard(SAVE *save)
{
    MEMCARD *card = &save->mc;
    int callResult = sceMcGetInfo(save->port, save->slot, &save->cardType, &save->cFree, &save->formatted);
    int error = FinishMemoryCardCall(card, callResult, MEMORY_CARD_CALL_GET_INFO, 0);
    switch (error) {
    case MEMORY_CARD_NO_CARD:
        save->cardState = MEMORY_CARD_STATE_NO_CARD;
        break;
    case MEMORY_CARD_CHANGED_FORMATTED:
        save->cardState = MEMORY_CARD_STATE_FORMATTED;
        break;
    case MEMORY_CARD_CHANGED_UNFORMATTED:
    case MEMORY_CARD_UNFORMATTED:
        save->cardState = MEMORY_CARD_STATE_UNFORMATTED;
        error = MEMORY_CARD_UNFORMATTED;
        break;
    case MEMORY_CARD_OK:
        if (save->formatted != 0) {
            if (save->cardState > MEMORY_CARD_STATE_UNFORMATTED)
                break;
            save->cardState = MEMORY_CARD_STATE_FORMATTED;
        } else
            save->cardState = MEMORY_CARD_STATE_UNFORMATTED;
        break;
    }
    if (error == MEMORY_CARD_OK || error == MEMORY_CARD_UNFORMATTED) {
        if (save->cardType != CARD_TYPE_PS2) {
            error = MEMORY_CARD_NO_CARD;
            save->cardState = MEMORY_CARD_STATE_NO_CARD;
        }
    }
    save->tNext = g_2dded0.tReal + CARD_POLL_INTERVAL;
    return error;
}
