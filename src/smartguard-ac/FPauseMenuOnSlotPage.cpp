// SPDX-License-Identifier: GPL-3.0-or-later
#include "pausemenu.h"
extern "C" {
s32 PauseMenu_SlotPage(PAUSEMENU *pmenu);

/* Whether the menu shows a slot page. */
s32 FPauseMenuOnSlotPage(PAUSEMENU *pmenu) {
    switch (PauseMenu_SlotPage(pmenu)) {
    case SLOTPAGE_Save:
    case SLOTPAGE_NewGame:
    case SLOTPAGE_Load:
        return 1;
    default:
        return 0;
    }
}
}
