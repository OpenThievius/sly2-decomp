// SPDX-License-Identifier: GPL-3.0-or-later
#include "sndsystem.h"
#include "rhythm.h"
#include "clq.h"
extern "C" {
extern SNDSYSTEM g_sndsystem;
extern LM g_2bbb60;
f32 MarkClockTickRealOnly__FP5CLOCK(SNDSYSTEM *psnd);
}

/* How close to a cue the music is now: 1 on it, 0 at the edge of the window before or after it. */
extern "C" float GAccuracyRhythmCue(RHYTHM *rhythm, RHYTHMNOTE *cue)
{
    float musicTime = MarkClockTickRealOnly__FP5CLOCK(&g_sndsystem);
    float cueTime = cue->time;
    float ratio;
    if (musicTime < cueTime) {
        ratio = (cueTime - musicTime) / rhythm->windowEarly;
    } else {
        ratio = (musicTime - cueTime) / rhythm->windowLate;
    }
    float accuracy = 1.0f - ratio;
    return (1.0f - accuracy) * g_2bbb60.gMin + accuracy * g_2bbb60.gMax;
}
