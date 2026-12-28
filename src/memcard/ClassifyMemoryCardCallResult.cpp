// SPDX-License-Identifier: GPL-3.0-or-later
/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_PENDING = 29,
    MEMORY_CARD_IMMEDIATE = 30,
    MEMORY_CARD_ERROR = 31
};

/* Sorts a card call's immediate result: 0 means it was queued and must be waited for, a positive value is an answer already. */
extern "C" int ClassifyMemoryCardCallResult(int result)
{
    if (result == 0) return MEMORY_CARD_PENDING;
    if (result > 0) return MEMORY_CARD_IMMEDIATE;
    return MEMORY_CARD_ERROR;
}
