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

// The card's poll job: asks for the card's type, free blocks and format, sets cardState from the answer and the time of the
// next poll.
// Retail lays out one block per case (0xB, 9, 10/12, 0) and every case ends in
// one shared `sw v0, 0xC(s1)`. Case 9's `li v0, 3; b` stays its own block: with
// the stores written per case, the jump pass merges only the stores, not the
// constant 3 of case 9 with the one at the end of case 0 (a shared local for the
// new state merged them, score 9). Case 0 leaves the state alone when the card is
// formatted and the state is already past 2 (the branch over the store).
// Retail computes the memcard address (s0 = save + 0xFD5C) before the
// sceMcGetInfo call: the source takes it into card first, as the original did.
int PollMemoryCard(SAVE *save)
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
