/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "memcard.h"

s32 ChangeThreadPriority(s32, s32);
s32 FMemcardThreadValid__FP7MEMCARD(MEMCARD *);
s32 SignalSema(s32);
s32 WaitSema(s32);

/* Waits for the job on the card thread, if any: raises its priority, then takes the job's semaphore and gives it back. */
void SetMemcardThreadHighPrio__FP7MEMCARD(MEMCARD *card) {
    if (FMemcardThreadValid__FP7MEMCARD(card) != 0) {
        ChangeThreadPriority(card->threadId, 1);
    }
    WaitSema(card->semaphoreId);
    SignalSema(card->semaphoreId);
}
