/* SPDX-License-Identifier: GPL-3.0-or-later */


#include "button.h"
extern "C" {
void TriggerRsmg(void *, int, void *, void *, int);
extern int g_sw;
}


extern "C" void func_00181780(BUTTON *pbutton)
{
    TriggerRsmg(&g_sw, pbutton->btn.crsmg, pbutton->btn.arsmg, pbutton, 1);
    pbutton->HandleSpliceEvent(5, 0, 0, 0, 0);
}
