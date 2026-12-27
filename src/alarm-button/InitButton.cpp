// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "button.h"

extern "C" {
void InitBtn(BTN *);
void InitSo(SO *pso);

void InitButton(BUTTON *pbutton)
{
    InitSo(pbutton);
    InitBtn(&pbutton->btn);
    /* the object's flags, kept in its world table entry once it has one */
    if ((pbutton->grfSw ^ 1) & 1) {
        pbutton->pgrfentry->grf |= 2;
        return;
    }
    pbutton->grfSw |= 2;
}
}
