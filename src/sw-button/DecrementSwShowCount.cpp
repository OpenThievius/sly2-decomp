// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
struct Obj_1A30D0;
extern "C" void func_001A30D0(Obj_1A30D0 **holder);
extern "C" Obj_1A30D0 *B_002E1E60;
extern "C" void DecrementSwShowCount(SW *psw)
{
    s32 cshow = psw->cshow - 1;
    psw->cshow = cshow;
    if (cshow == 0) {
        func_001A30D0(&B_002E1E60);
    }
}
