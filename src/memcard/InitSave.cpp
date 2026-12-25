/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "memcard.h"

/* SAVE's state and cardState: what the last look at the card found */
enum {
    MEMORY_CARD_STATE_NONE = -1,
    MEMORY_CARD_STATE_CHECKING = 0
};

extern "C" void InitMemcard__FP7MEMCARD(MEMCARD *);
extern "C" int sceMcInit();
extern "C" void InitSave(SAVE *save, int port, int slot) {
    sceMcInit();
    InitMemcard__FP7MEMCARD(&save->mc);
    save->port = port;
    save->slot = slot;
    save->state = MEMORY_CARD_STATE_NONE;
    save->cardState = MEMORY_CARD_STATE_CHECKING;
    save->tStamp = save->tNext = 0.0f;
    save->cardType = 0;
    save->cFree = 0;
    save->formatted = 0;
}
