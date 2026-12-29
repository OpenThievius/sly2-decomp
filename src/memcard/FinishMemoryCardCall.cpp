// SPDX-License-Identifier: GPL-3.0-or-later
#include "sdk_api.h"

extern "C" int ClassifyMemoryCardCallResult(int);
extern "C" int ClassifyMemoryCardSyncResult(int);
extern "C" int MapMemoryCardErrorCode(int, int);

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_PENDING = 29,
    MEMORY_CARD_SYNC_DONE = 0x22
};

/* Finishes a card library call: when it was queued, waits for it, stores its value in *value and maps it to a result code by
   which call it was. */
extern "C" int FinishMemoryCardCall(void *card, int callResult, int call, int *value)
{
    int error = ClassifyMemoryCardCallResult(callResult);
    if (error != MEMORY_CARD_PENDING) return error;
    int finished[2]; /* the finished call's number, then its result */
    int syncResult = sceMcSync(0, &finished[0], &finished[1]);
    error = ClassifyMemoryCardSyncResult(syncResult);
    if (value != 0)
        *value = finished[1];
    if (error == MEMORY_CARD_SYNC_DONE)
        error = MapMemoryCardErrorCode(call, finished[1]);
    return error;
}
