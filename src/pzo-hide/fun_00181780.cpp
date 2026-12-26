/* SPDX-License-Identifier: GPL-3.0-or-later */


#include "button.h"
extern "C" {
void TriggerRsmg(void *, int, void *, void *, int);
extern int B_003DD490;
}


extern "C" void func_00181780(BUTTON *pbutton)
{
    TriggerRsmg(&B_003DD490, pbutton->btn.crsmg, pbutton->btn.arsmg, pbutton, 1);
    pbutton->HandleSpliceEvent(5, 0, 0, 0, 0);
}
