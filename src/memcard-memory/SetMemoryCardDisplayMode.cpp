// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "memcardmenu.h"
#include "memcard.h"

/* the card menu's phase (SetMemoryCardDisplayMode) */
enum {
    CARD_MENU_PHASE_DISMISSED = 2,
    CARD_MENU_PHASE_FAILED = 3
};

extern "C" {
extern SAVE B_002E65E0;

/* Changes the card menu's phase and notes the time; once the player dismissed it, or saving failed, no slot is in use any more. */
void SetMemoryCardDisplayMode(MEMCARDMENU *menu, s32 phase) {
    if (phase != menu->phase) {
        if (phase <= CARD_MENU_PHASE_FAILED) {
            if (phase >= CARD_MENU_PHASE_DISMISSED) {
                B_002E65E0.pslotCur = 0;
            }
        }
        menu->phase = phase;
        menu->tPhase = g_2dded0.tReal;
    }
}

}
