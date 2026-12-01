#include "types.h"
#include "menu.h"
#include "clock.h"

extern "C" void TitleMenu_SetDirection(MENU *menu, s32 direction) {
    if (direction != menu->direction) {
        menu->direction = direction;
        menu->tDirection = g_2dded0.tReal;
    }
}
