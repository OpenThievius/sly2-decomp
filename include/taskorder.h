/* SPDX-License-Identifier: GPL-3.0-or-later */
/* TASKFRAME, the stack scope (stackframe.h: the constructor saves into its first word) and the array of tasks OrderTasks allocates in it:
   FindBinocHudTask and JobMenu_BuildList sort the array and walk it before the scope closes. C++ only. */
#ifndef SLY2_TASKORDER_H
#define SLY2_TASKORDER_H
#include "types.h"

struct TASK;

struct TASKFRAME {
    /* 0x0 */ s32 frame;
    /* 0x4 */ s32 count;
    /* 0x8 */ TASK **tasks;
};

extern "C" void OrderTasks(s32 *pctask, TASK ***papptask);
#endif
