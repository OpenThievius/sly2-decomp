// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "memcardmenu.h"

extern "C" void MemcardMenu_SetDir(MEMCARDMENU *menu, s32 direction) {
    if (direction != menu->direction) {
        menu->direction = direction;
        menu->tDirection = g_2dded0.tReal;
    }
}
