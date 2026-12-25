// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "memcard.h"

/* Whether a job runs on the card thread (threadId is -1 when none does). */
s32 FMemcardThreadValid__FP7MEMCARD(MEMCARD *card) {
    return ~card->threadId != 0;
}
