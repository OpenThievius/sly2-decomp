/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "pausemenu.h"
extern "C" {
extern PAUSEITEM D_002BFEC8[];
extern PAUSEITEM B_002F6470[];
extern PAUSEMENU g_pausemenu;
extern char g_titlemenu;
extern PAUSELABELS D_002BFD38;
int CGc_FFindScreen(void *);
void PauseMenu_PushPage(PAUSEMENU *, int, PAUSEITEM *);
}
/* Copies the options that apply here (some only on the title screen, some only off it) and shows them: as a sub-page of the item
   that asked, else as a new page. */
extern "C" void OpenOptionsMenu(PAUSEITEM *caller)
{
    PAUSEITEM *source = D_002BFEC8;
    PAUSEITEM *dest = B_002F6470;
    for (unsigned index = 0; index < 11; index++, source++) {
        int show = 1;
        switch (source->kind) {
        case 0x3D:
            break;
        case 0x3C:
            show = CGc_FFindScreen(&g_titlemenu) != 0;
            break;
        case 0x3E:
            show = CGc_FFindScreen(&g_titlemenu) == 0;
            break;
        }
        if (show) {
            *dest = *source;
            dest++;
        }
    }
    if (caller) {
        PauseMenu_PushPage(&g_pausemenu, (int)(dest - B_002F6470), B_002F6470);
        caller->grf |= PAUSEITEMF_KeepOpen;
    } else {
        PauseMenu_Push(&g_pausemenu, (int)(dest - B_002F6470), B_002F6470, g_pausemenu.pblot, &D_002BFD38);
    }
}
