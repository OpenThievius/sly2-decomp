/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jobmenu.h"
extern "C" {
extern float g_2ddf0c;
#ifdef __mips__
/* Retail's order keeps the load of g_2ddf0c between the stores; members let gcc 2.95 hoist it (8 words off typed), so the MIPS build keeps the offsets. */
#define FIELD(expr, type_ptr, offset) (*(type_ptr)((char *)(expr) + (offset)))
void JobMenu_InitPage(char *menu) {
    FIELD(menu, int *, 0x40) = -1;
    FIELD(menu, float *, 0x44) = g_2ddf0c;
    FIELD(menu, int *, 0x11C) = -1;
    FIELD(menu, int *, 0x120) = -1;
    FIELD(menu, int *, 0x124) = -1;
}
#else
void JobMenu_InitPage(JOBMENU *menu) {
    menu->page = -1;
    menu->tPage = g_2ddf0c;
    menu->labelHolder0 = -1;
    menu->labelHolder1 = -1;
    menu->labelHolder2 = -1;
}
#endif
}
