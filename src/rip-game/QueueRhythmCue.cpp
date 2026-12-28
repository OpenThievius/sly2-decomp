// SPDX-License-Identifier: GPL-3.0-or-later
#include "rhythm.h"
#define RHYTHM_CUES_MAX 3


extern "C" {
void *memmove(void *, const void *, unsigned int);
extern char g_sndsystem;
float MarkClockTickRealOnly__FP5CLOCK(void *);

/* Queues a cue for a dancer: the move for `button` at `time`. A full queue drops its oldest cue. */
void QueueRhythmCue(RHYTHM *rhythm, DANCER *dancer, int button, int oid, float time)
{
    int cueCount = rhythm->cnote;
    RHYTHMNOTE *cue;
    if (cueCount == RHYTHM_CUES_MAX) {
        int cueSize = sizeof(RHYTHMNOTE);
        memmove(&rhythm->anote[0], &rhythm->anote[1], (RHYTHM_CUES_MAX - 1) * sizeof(RHYTHMNOTE));
        cue = (RHYTHMNOTE *)((char *)&rhythm->anote[-1] + rhythm->cnote * cueSize);
    } else {
        rhythm->cnote = cueCount + 1;
        cue = &rhythm->anote[cueCount];
    }
    cue->pdancer = dancer;
    cue->btn = button;
    cue->oid = oid;
    cue->time = time;
    cue->tQueued = MarkClockTickRealOnly__FP5CLOCK(&g_sndsystem);
    cue->fPlayed = 0;
    cue->fAnnounced = 0;
    cue->fHit = 0;
    cue->fDone = 0;
}
}
