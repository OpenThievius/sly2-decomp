/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "pausemenu.h"
extern "C" {
extern PAUSEITEM D_002BFEC8[];
extern PAUSEITEM B_002F6470[];
extern PAUSEMENU B_003D9ED0;
extern char B_003DA530;
extern PAUSELABELS D_002BFD38;
int CGc_FFindScreen(void *);
void PauseMenu_Push(PAUSEMENU *, int, PAUSEITEM *, BLOT *, PAUSELABELS *);
void func_001AF390(PAUSEMENU *, int, PAUSEITEM *);
}
/* Copies the options that apply here (some only on the title screen, some only off it) and shows them: as a sub-page of the item
   that asked, else as a new page. */
void OpenOptionsMenu(PAUSEITEM *caller)
{
    PAUSEITEM *source = D_002BFEC8;
    PAUSEITEM *dest = B_002F6470;
    for (unsigned index = 0; index < 11; index++, source++) {
        int show = 1;
        switch (source->kind) {
        case 0x3D:
            break;
        case 0x3C:
            show = CGc_FFindScreen(&B_003DA530) != 0;
            break;
        case 0x3E:
            show = CGc_FFindScreen(&B_003DA530) == 0;
            break;
        }
        if (show) {
            *dest = *source;
            dest++;
        }
    }
    if (caller) {
        func_001AF390(&B_003D9ED0, (int)(dest - B_002F6470), B_002F6470);
        caller->grf |= PAUSEITEMF_KeepOpen;
    } else {
        PauseMenu_Push(&B_003D9ED0, (int)(dest - B_002F6470), B_002F6470, B_003D9ED0.pblot, &D_002BFD38);
    }
}
