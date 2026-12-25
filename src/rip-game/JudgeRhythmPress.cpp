// SPDX-License-Identifier: GPL-3.0-or-later
#include "dancer.h"
#include "rhythm.h"
/* the steps of a dancer's move */
#define STEP_HIT 0
#define STEP_WRONG 1
#define STEP_MISSED 2
#define BUTTONS_FACE 0xF0
#define ANY_BUTTON -1
#define NO_OID -1
#define EVENT_RHYTHM_PRESS 0x35

extern "C" {
void AddRhythmScore(RHYTHM *, float);
int FFloatsNear__Ffff(float, float, float);
int FVjoyButtonPressed(JOY *, int);
float GAccuracyRhythmCue(RHYTHM *, RHYTHMNOTE *);
int GrfbtnVjoyPressedWithin(JOY *, int, float);
float MarkClockTickRealOnly__FP5CLOCK(void *);
void PlayDancerMove(DANCER *, int, int, int);
void bevy_camera_follow_activity(void *, int, void *);
float func_00153638(RHYTHM *, float);
extern char B_002DEB30[];
extern char B_003DD040[];

/* Judges a dancer's press against its first cue that is not over: too early, a second press, the wrong button, or a hit scored by how close it
   came, which also marks the beat on the track. */
void JudgeRhythmPress(RHYTHM *rhythm, DANCER *dancer) {
    JOY *controller = dancer->pjoy;
    int pressed = GrfbtnVjoyPressedWithin(controller, BUTTONS_FACE, 0.0f);
    rhythm->btnCue = pressed;
    if (pressed != 0) {
        for (int index = 0; index < rhythm->cnote; index++) {
            RHYTHMNOTE *cue = &rhythm->anote[index];
            if (cue->pdancer == dancer) {
                if (cue->fDone == 0) {
                    bevy_camera_follow_activity(B_002DEB30, EVENT_RHYTHM_PRESS, rhythm);
                    if (MarkClockTickRealOnly__FP5CLOCK(B_003DD040) < cue->time - rhythm->windowEarly) {
                        PlayDancerMove(dancer, ANY_BUTTON, NO_OID, STEP_WRONG);
                        AddRhythmScore(rhythm, rhythm->scoreTooEarly);
                        return;
                    }
                    if (cue->fHit != 0) {
                        PlayDancerMove(dancer, ANY_BUTTON, NO_OID, STEP_WRONG);
                        AddRhythmScore(rhythm, rhythm->scoreRepeat);
                        return;
                    }
                    cue->fHit = 1;
                    if (FVjoyButtonPressed(controller, cue->btn) != 0) {
                        int beatIndex = 0;
                        PlayDancerMove(dancer, cue->btn, cue->oid, STEP_HIT);
                        AddRhythmScore(rhythm, func_00153638(rhythm, GAccuracyRhythmCue(rhythm, cue)));
                        for (; beatIndex < rhythm->cbeat; beatIndex++) {
                            RHYTHMBEAT *beat = &rhythm->abeat[beatIndex];
                            if (FFloatsNear__Ffff(beat->time, cue->time, 0.1f) != 0) {
                                beat->hit = 1;
                                break;
                            }
                        }
                    } else {
                        PlayDancerMove(dancer, ANY_BUTTON, NO_OID, STEP_WRONG);
                        AddRhythmScore(rhythm, rhythm->scoreWrongButton);
                    }
                    return;
                }
            }
        }
    }
}
}
