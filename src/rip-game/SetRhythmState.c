/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "clock.h"

#define RHYTHM_DEMONSTRATING 1 /* the dancers show the moves (UpdateRhythm) */
#define HANDS_OFF_ALL 3

/* a C view of rhythm.h's RHYTHM (C++ only) */
struct RHYTHM {
    u8 unknown_0x0[0x50];
    s32 mode;
    f32 modeTime;
    u8 unknown_0x58[0x168];
    s32 cueCount;
};

void ClearHandsOff(void *, s32);
void SetHandsOff(void *, s32);
extern char B_003DD490[];

/* Changes what the game is doing and drops its cues; the player has no control while it demonstrates. */
void SetRhythmState(struct RHYTHM *rhythm, s32 mode) {
    s32 previousMode;

    previousMode = rhythm->mode;
    if (previousMode != mode) {
        if (previousMode == RHYTHM_DEMONSTRATING) {
            ClearHandsOff(B_003DD490, HANDS_OFF_ALL);
        }
        rhythm->mode = mode;
        rhythm->modeTime = g_2dded0.t;
        rhythm->cueCount = 0;
        if (mode == RHYTHM_DEMONSTRATING) {
            SetHandsOff(B_003DD490, HANDS_OFF_ALL);
        }
    }
}
