/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "memcard.h"

/* the game's card result codes (McErrorFromResult) */
enum {
    MEMORY_CARD_SYNC_NO_REQUEST = 0x20
};

s32 NewSema(s32, s32);

void InitMemcard__FP7MEMCARD(MEMCARD *card) {
    card->semaphoreId = NewSema(1, 1);
    card->threadId = -1; /* no thread */
    card->busy = MEMORY_CARD_SYNC_NO_REQUEST;
}
