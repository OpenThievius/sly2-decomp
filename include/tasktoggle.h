/* SPDX-License-Identifier: GPL-3.0-or-later */
/* TASKTOGGLE, an object a job or a task shows and hides with its state (JOB::atoggle, TASK::atoggle, 0x10 bytes): AddJobToggle appends one,
   ApplyTaskToggles goes through them when the state changes. C and C++. */
#ifndef SLY2_TASKTOGGLE_H
#define SLY2_TASKTOGGLE_H
#include "types.h"
struct TASKTOGGLE {
    /* 0x0 */ s32 oid;       /* the object */
    /* 0x4 */ s32 oidParent; /* the object it is looked for under */
    /* 0x8 */ u32 grfState;  /* the states it is shown in, as GrfOfState gives them */
    /* 0xC */ s32 levelRow;  /* the level it applies to (IdCurrentLevel), -1 for all */
};
#endif
