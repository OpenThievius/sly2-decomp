/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"


struct BQ;
u8 sceScfGetLanguage(void);
void bevy_camera_follow_activity(void *, int, void *);
void func_001A2C20(int);
void func_001A2DA0(int);
void StartBootQueue(struct BQ *);
extern char g_jobmgr;
extern struct BQ B_002E1E88;

void func_001613A8(void) {
#ifdef VERSION_EU
    func_001A2C20(4);
#else
    func_001A2C20(0);
#endif
    func_001A2DA0(sceScfGetLanguage());
    bevy_camera_follow_activity(&g_jobmgr, 0, 0);
    StartBootQueue(&B_002E1E88);
}
