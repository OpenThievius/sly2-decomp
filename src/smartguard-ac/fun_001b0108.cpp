// SPDX-License-Identifier: GPL-3.0-or-later
#include "pausemenu.h"
extern "C" {
s32 func_001B0078(PAUSEMENU *pmenu);

/* Whether the menu shows a slot page. */
s32 func_001B0108(PAUSEMENU *pmenu) {
    switch (func_001B0078(pmenu)) {
    case SLOTPAGE_Save:
    case SLOTPAGE_NewGame:
    case SLOTPAGE_Load:
        return 1;
    default:
        return 0;
    }
}
}
