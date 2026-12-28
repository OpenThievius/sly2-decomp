// SPDX-License-Identifier: GPL-3.0-or-later
#include "gadgetmenu.h"
#include "sw.h"

extern "C" {
void GadgetMenu_SetPage(GADGETMENU *, s32);
struct PO;
PO *PpoSwFocusBase(SW *psw);
extern SW g_sw;
extern void *g_2dd5bc;
extern void *g_2e1e40;
extern void *g_2f7900;

void GadgetMenu_Open(GADGETMENU *menu) {
    void *focus = PpoSwFocusBase(&g_sw);
    if (focus != 0) {
        if (focus == g_2e1e40) {
            GadgetMenu_SetPage(menu, 0);
            return;
        }
        if (focus == g_2dd5bc) {
            GadgetMenu_SetPage(menu, 1);
            return;
        }
        if (focus == g_2f7900) {
            GadgetMenu_SetPage(menu, 2);
        }
    }
}
}
