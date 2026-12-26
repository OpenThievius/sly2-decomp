// SPDX-License-Identifier: GPL-3.0-or-later
#include "memcardmenu.h"

/* the card menu's state: the prompt it shows, by the id of its text */
enum {
    CARD_PROMPT_NO_CARD = 17,
    CARD_PROMPT_UNFORMATTED = 18,
    CARD_PROMPT_FORMAT_FAILED = 20,
    CARD_PROMPT_NO_SAVE_FILES = 21,
    CARD_PROMPT_CREATE_FAILED = 23,
    CARD_PROMPT_CARD_FULL = 24,
    CARD_PROMPT_CONFIRM_OVERWRITE = 28,
    CARD_PROMPT_SAVE_FAILED = 29,
    CARD_PROMPT_CONFIRM_ERASE = 32,
    CARD_PROMPT_AUTOSAVE_WARNING = 34,
    CARD_PROMPT_AUTOSAVE_FAILED = 35,
    CARD_PROMPT_CARD_REMOVED = 36,
    CARD_PROMPT_LOAD_NEEDS_CARD = 46
};

/* MemcardMenu_KindOfState: a message to dismiss, or a yes or no question */
enum {
    PROMPT_KIND_MESSAGE = 1,
    PROMPT_KIND_QUESTION = 2
};

/* How the player answers the prompt of the menu's state; 0 when it takes no answer. */
extern "C" s32 MemcardMenu_KindOfState(MEMCARDMENU *menu) {
    s32 state;

    state = menu->state;
    switch (state) {
    case CARD_PROMPT_NO_CARD:
    case CARD_PROMPT_FORMAT_FAILED:
    case CARD_PROMPT_CREATE_FAILED:
    case CARD_PROMPT_CARD_FULL:
    case 27:
    case CARD_PROMPT_SAVE_FAILED:
    case CARD_PROMPT_AUTOSAVE_WARNING:
    case CARD_PROMPT_AUTOSAVE_FAILED:
    case CARD_PROMPT_CARD_REMOVED:
    case CARD_PROMPT_LOAD_NEEDS_CARD:
#ifdef VERSION_EU
    case 109:
#endif
        return PROMPT_KIND_MESSAGE;
    case CARD_PROMPT_UNFORMATTED:
    case CARD_PROMPT_NO_SAVE_FILES:
    case CARD_PROMPT_CONFIRM_OVERWRITE:
    case CARD_PROMPT_CONFIRM_ERASE:
        return PROMPT_KIND_QUESTION;
    default:
        return 0;
    }
}
