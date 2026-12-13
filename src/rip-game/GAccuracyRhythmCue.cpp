// SPDX-License-Identifier: GPL-3.0-or-later
#include "rhythm.h"
#include "clq.h"
extern "C" {
extern char B_003DD040[];
extern LM g_2bbb60;
float MarkClockTickRealOnly__FP5CLOCK(void *);
}
extern "C" float GAccuracyRhythmCue(RHYTHM *prhythm, RHYTHMNOTE *pnote)
{
    float tMusic = MarkClockTickRealOnly__FP5CLOCK(B_003DD040);
    float tCue = pnote->time;
    float ratio;
    if (tMusic < tCue) {
        ratio = (tCue - tMusic) / prhythm->windowEarly;
    } else {
        ratio = (tMusic - tCue) / prhythm->windowLate;
    }
    float accuracy = 1.0f - ratio;
    return (1.0f - accuracy) * g_2bbb60.gMin + accuracy * g_2bbb60.gMax;
}
