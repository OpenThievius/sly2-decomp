// SPDX-License-Identifier: GPL-3.0-or-later
/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_GET_INFO = 1,
    MEMORY_CARD_CALL_OPEN = 2,
    MEMORY_CARD_CALL_CLOSE = 3,
    MEMORY_CARD_CALL_READ = 5,
    MEMORY_CARD_CALL_WRITE = 6,
    MEMORY_CARD_CALL_MAKE_DIRECTORY = 11,
    MEMORY_CARD_CALL_READ_DIRECTORY = 13,
    MEMORY_CARD_CALL_DELETE = 15,
    MEMORY_CARD_CALL_FORMAT = 16,
    MEMORY_CARD_CALL_FREE_ENTRIES = 18
};

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_NO_SPACE = 1,
    MEMORY_CARD_FORMAT_FAILED = 4,
    MEMORY_CARD_CHANGED_FORMATTED = 9,
    MEMORY_CARD_CHANGED_UNFORMATTED = 10,
    MEMORY_CARD_NO_CARD = 11,
    MEMORY_CARD_UNFORMATTED = 12,
    MEMORY_CARD_BAD_PATH = 13,
    MEMORY_CARD_NOT_FOUND = 14,
    MEMORY_CARD_ALREADY_EXISTS = 24,
    MEMORY_CARD_IMMEDIATE = 30,
    MEMORY_CARD_ERROR = 31
};

/* The code of a negative result no case names: one at or above limit is a plain error, a lower one gets code. */
#define UnlistedCardError(result, code, limit) ((result) >= (limit) ? MEMORY_CARD_ERROR : (code))

/* Turns the result of a finished card call into the game's own code, by which call it was. The calls and codes left as numbers are
   ones nothing else in the game uses. */
extern "C" int MapMemoryCardErrorCode(int call, int result)
{
    int code;
    switch (call) {
    case MEMORY_CARD_CALL_GET_INFO:
        switch (result) {
        case 0: return MEMORY_CARD_OK;
        case -1: return MEMORY_CARD_CHANGED_FORMATTED;
        case -2: return MEMORY_CARD_CHANGED_UNFORMATTED;
        case -5: return MEMORY_CARD_NO_CARD;
        }
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case MEMORY_CARD_CALL_OPEN:
        switch (result) {
        case -2: return MEMORY_CARD_UNFORMATTED;
        case -3: return MEMORY_CARD_NO_SPACE;
        case -4: return MEMORY_CARD_BAD_PATH;
        case -5: return 6;
        case -7: return 25;
        }
        if (result >= 0) return MEMORY_CARD_OK;
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case MEMORY_CARD_CALL_CLOSE:
        switch (result) {
        case 0: return MEMORY_CARD_OK;
        case -2: return MEMORY_CARD_UNFORMATTED;
        case -4: return 16;
        }
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case 4:
        switch (result) {
        case -2: return MEMORY_CARD_UNFORMATTED;
        case -4: return 16;
        }
        if (result >= 0) return MEMORY_CARD_OK;
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case MEMORY_CARD_CALL_READ:
        switch (result) {
        case -2: return MEMORY_CARD_UNFORMATTED;
        case -4: return 16;
        case -5: return 17;
        }
        if (result >= 0) return MEMORY_CARD_OK;
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case MEMORY_CARD_CALL_WRITE:
        switch (result) {
        case -2: return MEMORY_CARD_UNFORMATTED;
        case -3: return MEMORY_CARD_NO_SPACE;
        case -4: return 16;
        case -5: return 18;
        case -8: return 26;
        }
        if (result >= 0) return MEMORY_CARD_OK;
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case 10:
        switch (result) {
        case 0: return MEMORY_CARD_OK;
        case -2: return MEMORY_CARD_UNFORMATTED;
        case -4: return 16;
        }
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case MEMORY_CARD_CALL_MAKE_DIRECTORY:
        switch (result) {
        case 0: return MEMORY_CARD_OK;
        case -2: return MEMORY_CARD_UNFORMATTED;
        case -3: return MEMORY_CARD_NO_SPACE;
        case -4: return MEMORY_CARD_ALREADY_EXISTS;
        }
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case 12:
        switch (result) {
        case 0: return MEMORY_CARD_OK;
        case -2: return MEMORY_CARD_UNFORMATTED;
        case -4: return 21;
        }
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case MEMORY_CARD_CALL_READ_DIRECTORY:
        switch (result) {
        case -2: return MEMORY_CARD_UNFORMATTED;
        case -4: return 21;
        }
        if (result >= 0) return MEMORY_CARD_OK;
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case 14:
        switch (result) {
        case 0: return MEMORY_CARD_OK;
        case -2: return MEMORY_CARD_UNFORMATTED;
        case -4: return 22;
        }
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case MEMORY_CARD_CALL_DELETE:
        switch (result) {
        case 0: return MEMORY_CARD_OK;
        case -2: return MEMORY_CARD_UNFORMATTED;
        case -4: return MEMORY_CARD_NOT_FOUND;
        case -5: return 19;
        case -6: return 23;
        }
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case MEMORY_CARD_CALL_FORMAT:
        code = MEMORY_CARD_OK;
        if (result != 0) return UnlistedCardError(result, MEMORY_CARD_FORMAT_FAILED, 0);
        break;
    case 17:
        code = MEMORY_CARD_OK;
        if (result != 0) return UnlistedCardError(result, 5, 0);
        break;
    case MEMORY_CARD_CALL_FREE_ENTRIES:
        switch (result) {
        case -2: return MEMORY_CARD_UNFORMATTED;
        }
        if (result >= 0) return MEMORY_CARD_OK;
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case 19:
        switch (result) {
        case 0: return MEMORY_CARD_OK;
        case -2: return MEMORY_CARD_UNFORMATTED;
        case -4: return 22;
        }
        return UnlistedCardError(result, MEMORY_CARD_NO_CARD, -9);
    case 20:
        switch (result) {
        case 0: return MEMORY_CARD_OK;
        case -403: return 35;
        }
        return MEMORY_CARD_ERROR;
    case 21:
        if (result >= 0) return MEMORY_CARD_OK;
        if ((unsigned)(result + 100) < 100) return MEMORY_CARD_ERROR;
        return UnlistedCardError(result, MEMORY_CARD_IMMEDIATE, -99);
    default:
        code = MEMORY_CARD_ERROR;
        break;
    }
    return code;
}
