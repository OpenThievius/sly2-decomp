/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct JOBMGR;
void bevy_camera_follow_activity(struct JOBMGR *mgr, int event, void *arg);
extern char g_jobmgr[];

void func_00140EB0(void *pvArgument) {
    bevy_camera_follow_activity((struct JOBMGR *)g_jobmgr, 0x10, pvArgument);
}
