// SPDX-License-Identifier: GPL-3.0-or-later
#include "joy.h"
#include "clock.h"
#include "sw.h"
#include "blot.h"

extern "C" s32 FBlotNotShowing(BLOT *);
extern "C" void UpdateBlotMovie(BLOT *);
extern "C" s32 CGc_FFindScreen(void *);
extern "C" s32 FJoyButtonPressed(JOY *joy, s32 mask);
extern "C" void ClearHandsOff(SW *, s32);
struct JOB;
extern "C" void bevy_jobs_162df8(struct JOB *pjob);
extern "C" char g_memcardmenu[];
extern "C" char B_003DA4F0[];
extern "C" JOY g_joy;
extern "C" SW g_sw;
extern "C" s32 g_2dd318;

extern "C" void bevy_jobs_restart_current(RESTARTBLOT *blot) {
    if (FBlotNotShowing(blot) != 0)
        return;
    UpdateBlotMovie(blot);
    if (blot->blots == BLOT_STATE_VISIBLE && g_2dded0.tReal - blot->time > 0.5f && CGc_FFindScreen(g_memcardmenu) == 0
        && CGc_FFindScreen(B_003DA4F0) == 0 && FJoyButtonPressed(&g_joy, 0xF0) != 0) {
        ClearHandsOff(&g_sw, 0);
        if (blot->field_0x114 == 0 && g_sw.pjobCurrent != 0) {
            g_2dd318 += 1;
            bevy_jobs_162df8(g_sw.pjobCurrent);
        }
        blot->Hide();
    }
    blot->field_0x110 = 1;
}
