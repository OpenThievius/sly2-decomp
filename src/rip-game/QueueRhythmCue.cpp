// SPDX-License-Identifier: GPL-3.0-or-later
#include "rhythm.h"
#define RHYTHM_CUES_MAX 3

/* rhythm.h's RHYTHMNOTE with the time it was queued at 0x10 */
struct QUEUEDCUE {
    /* 0x0 */ DANCER *dancer;
    /* 0x4 */ int button;
    /* 0x8 */ int oid;
    /* 0xC */ float time;
    /* 0x10 */ float queuedTime;
    /* 0x14 */ int isPlayed;
    /* 0x18 */ int isAnnounced;
    /* 0x1C */ int isPressed;
    /* 0x20 */ int isDone;
};

/* rhythm.h's RHYTHM, its cues seen as QUEUEDCUE */
struct CUEQUEUE { u8 unknown_0x0[0x1C0]; int count; QUEUEDCUE cues[RHYTHM_CUES_MAX]; };
extern "C" {
void *memmove(void *, const void *, unsigned int);
extern char B_003DD040;
float MarkClockTickRealOnly__FP5CLOCK(void *);

/* Queues a cue for a dancer: the move for `button` at `time`. A full queue drops its oldest cue. */
void QueueRhythmCue(CUEQUEUE *rhythm, DANCER *dancer, int button, int oid, float time)
{
    int cueCount = rhythm->count;
    QUEUEDCUE *cue;
    if (cueCount == RHYTHM_CUES_MAX) {
        int cueSize = sizeof(QUEUEDCUE);
        memmove(&rhythm->cues[0], &rhythm->cues[1], (RHYTHM_CUES_MAX - 1) * sizeof(QUEUEDCUE));
        cue = (QUEUEDCUE *)((char *)&rhythm->cues[-1] + rhythm->count * cueSize);
    } else {
        rhythm->count = cueCount + 1;
        cue = &rhythm->cues[cueCount];
    }
    cue->dancer = dancer;
    cue->button = button;
    cue->oid = oid;
    cue->time = time;
    cue->queuedTime = MarkClockTickRealOnly__FP5CLOCK(&B_003DD040);
    cue->isPlayed = 0;
    cue->isAnnounced = 0;
    cue->isPressed = 0;
    cue->isDone = 0;
}
}
