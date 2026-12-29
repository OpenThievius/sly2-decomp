/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "rhythm.h"
#include "clock.h"
struct SW;

#define RHYTHM_DEMONSTRATING 1 /* the dancers show the moves (UpdateRhythm) */
#define HANDS_OFF_ALL 3

void ClearHandsOff(struct SW *psw, int grf);
void SetHandsOff(struct SW *psw, int grf);
extern char g_sw[];

/* Changes what the game is doing and drops its cues; the player has no control while it demonstrates. */
void SetRhythmState(struct RHYTHM *rhythm, s32 mode) {
    s32 previousMode;

    previousMode = rhythm->mode;
    if (previousMode != mode) {
        if (previousMode == RHYTHM_DEMONSTRATING) {
            ClearHandsOff(g_sw, HANDS_OFF_ALL);
        }
        rhythm->mode = mode;
        rhythm->tMode = g_2dded0.t;
        rhythm->cnote = 0;
        if (mode == RHYTHM_DEMONSTRATING) {
            SetHandsOff(g_sw, HANDS_OFF_ALL);
        }
    }
}
