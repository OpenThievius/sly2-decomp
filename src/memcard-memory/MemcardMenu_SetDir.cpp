#include "memcardmenu.h"

extern "C" f32 g_2ddf0c;

extern "C" void MemcardMenu_SetDir(MEMCARDMENU *pmenu, s32 dir) {
    if (dir != pmenu->direction) {
        pmenu->direction = dir;
        pmenu->tDirection = g_2ddf0c;
    }
}
