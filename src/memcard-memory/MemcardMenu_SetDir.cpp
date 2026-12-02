#include "clock.h"
#include "memcardmenu.h"


extern "C" void MemcardMenu_SetDir(MEMCARDMENU *pmenu, s32 dir) {
    if (dir != pmenu->direction) {
        pmenu->direction = dir;
        pmenu->tDirection = g_2dded0.tReal;
    }
}
