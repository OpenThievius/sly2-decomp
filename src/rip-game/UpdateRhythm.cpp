// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "clock.h"
#include "rhythm.h"
#include "smp.h"
#include "dancer.h"
#include "sndsystem.h"
#include "jobmgr.h"
#define EVENT_RHYTHM_CUE 0x34

extern "C" {
void AddRhythmScore(RHYTHM *, f32);
f32 GSmooth__FfffP3SMPPf(f32 value, f32 goal, f32 dt, SMP *psmp, f32 *pdvalue);
f32 MarkClockTickRealOnly__FP5CLOCK(SNDSYSTEM *psnd);
void PlayDancerMove(DANCER *, s32, s32, s32);
struct LO;
void UpdateLo(LO *plo);
void UpdateRhythmCrowd(RHYTHM *);
void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern JOBMGR g_jobmgr;
extern SNDSYSTEM g_sndsystem;

/* Plays each cue's move when it is due while the game demonstrates; while it judges, announces each cue and counts the ones whose window
   passed without a press as missed. Then follows the score with the crowd. */
void UpdateRhythm(RHYTHM *rhythm) {
    UpdateLo(rhythm);
    f32 now = MarkClockTickRealOnly__FP5CLOCK(&g_sndsystem);
    switch (rhythm->mode) {
    case RHYTHM_DEMONSTRATING:
        for (s32 index = 0; index < rhythm->cnote; index++) {
            RHYTHMNOTE *cue = &rhythm->anote[index];
            if (cue->fPlayed == 0 && cue->time < now) {
                PlayDancerMove(cue->pdancer, cue->btn, cue->oid, STEP_HIT);
                cue->fPlayed = 1;
                break;
            }
        }
        break;
    case RHYTHM_JUDGING:
        for (s32 index = 0; index < rhythm->cnote; index++) {
            RHYTHMNOTE *cue = &rhythm->anote[index];
            if (cue->fDone != 0) continue;
            if (cue->fAnnounced == 0 && cue->time < now) {
                rhythm->btnCue = cue->btn;
                bevy_camera_follow_activity(&g_jobmgr, EVENT_RHYTHM_CUE, rhythm);
                cue->fAnnounced = 1;
            }
            if (cue->time + rhythm->windowLate < now) {
                cue->fDone = 1;
                if (cue->fHit == 0) {
                    PlayDancerMove(cue->pdancer, cue->btn, cue->oid, STEP_MISSED);
                    AddRhythmScore(rhythm, rhythm->scoreMissed);
                }
                break;
            }
        }
        break;
    }
    f32 dt = g_2dded0.dt;
    rhythm->smooth = GSmooth__FfffP3SMPPf(rhythm->smooth, rhythm->mean, dt, (SMP *)rhythm->smoothState, 0);
    UpdateRhythmCrowd(rhythm);
}
}
