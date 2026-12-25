// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "clock.h"
#include "rhythm.h"
/* RHYTHM::mode */
#define RHYTHM_IDLE 0
#define RHYTHM_DEMONSTRATING 1
#define RHYTHM_JUDGING 2
/* the steps of a dancer's move */
#define STEP_HIT 0
#define STEP_WRONG 1
#define STEP_MISSED 2
#define EVENT_RHYTHM_CUE 0x34

extern "C" {
void AddRhythmScore(RHYTHM *, f32);
f32 GSmooth__FfffP3SMPPf(void *, s32, f32, f32, f32);
f32 MarkClockTickRealOnly__FP5CLOCK(void *);
void PlayDancerMove(DANCER *, s32, s32, s32);
void UpdateLo();
void UpdateRhythmCrowd(RHYTHM *);
void bevy_camera_follow_activity(void *, s32, RHYTHM *);
extern char B_002DEB30;
extern char B_003DD040;

/* Plays each cue's move when it is due while the game demonstrates; while it judges, announces each cue and counts the ones whose window
   passed without a press as missed. Then follows the score with the crowd. */
void UpdateRhythm(RHYTHM *rhythm) {
    UpdateLo();
    f32 now = MarkClockTickRealOnly__FP5CLOCK(&B_003DD040);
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
                bevy_camera_follow_activity(&B_002DEB30, EVENT_RHYTHM_CUE, rhythm);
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
    rhythm->smooth = GSmooth__FfffP3SMPPf(rhythm->smoothState, 0, rhythm->smooth, rhythm->mean, dt);
    UpdateRhythmCrowd(rhythm);
}
}
