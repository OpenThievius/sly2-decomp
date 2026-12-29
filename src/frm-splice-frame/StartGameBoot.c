/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"


struct BQ;
u8 sceScfGetLanguage(void);
void bevy_camera_follow_activity(void *, int, void *);
void SetRegion(int);
void SetLanguageFromScf(int);
void StartBootQueue(struct BQ *);
extern char g_jobmgr;
extern struct BQ B_002E1E88;

void StartGameBoot(void) {
#ifdef VERSION_EU
    SetRegion(4);
#else
    SetRegion(0);
#endif
    SetLanguageFromScf(sceScfGetLanguage());
    bevy_camera_follow_activity(&g_jobmgr, 0, 0);
    StartBootQueue(&B_002E1E88);
}
