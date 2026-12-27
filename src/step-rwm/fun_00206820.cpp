// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alo.h"

extern "C" void func_00206820(ALO *palo)
{
    s32 value = 0;
    s32 *argv[1];
    argv[0] = &value;
    palo->Slot27(0);
    palo->HandleSpliceEvent(0xF, 0, 1, (sptr)argv, 0);
    palo->Slot26(0);
    palo->HandleSpliceEvent(0xE, 0, 1, (sptr)argv, 0);
}
