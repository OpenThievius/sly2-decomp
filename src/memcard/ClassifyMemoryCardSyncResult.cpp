// SPDX-License-Identifier: GPL-3.0-or-later
/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_ERROR = 31,
    MEMORY_CARD_SYNC_NO_REQUEST = 0x20,
    MEMORY_CARD_SYNC_RUNNING = 0x21,
    MEMORY_CARD_SYNC_DONE = 0x22
};

extern "C" {
/* Sorts sceMcSync's result: 0 the request still runs, 1 it is finished, -1 nothing was asked. */
int ClassifyMemoryCardSyncResult(int syncResult) {
    switch (syncResult) {
    case 0: return MEMORY_CARD_SYNC_RUNNING;
    case 1: return MEMORY_CARD_SYNC_DONE;
    case -1: return MEMORY_CARD_SYNC_NO_REQUEST;
    }
    return MEMORY_CARD_ERROR;
}
}
