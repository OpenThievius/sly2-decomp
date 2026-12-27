/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "clock.h"
#include "jobmenu.h"
extern "C" {
#ifdef __mips__
void JobMenu_InitPage(JOBMENU *menu) {
    menu->page = JOBPAGE_None;
    menu->tPage = g_2dded0.tReal;
    menu->labelHolder0 = -1;
    menu->labelHolder1 = -1;
    menu->labelHolder2 = -1;
}
#else
void JobMenu_InitPage(JOBMENU *menu) {
    menu->page = JOBPAGE_None;
    menu->tPage = g_2dded0.tReal;
    menu->labelHolder0 = -1;
    menu->labelHolder1 = -1;
    menu->labelHolder2 = -1;
}
#endif
}
