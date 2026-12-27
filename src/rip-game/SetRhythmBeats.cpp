// SPDX-License-Identifier: GPL-3.0-or-later
#include "rhythm.h"
#include "screen.h"
/* the track on the screen, and where the cursor waits before the first beat */
#define TRACK_LEFT 100.0f
#define TRACK_WIDTH 440.0f
#define TRACK_HEIGHT_ON_SCREEN (SCREEN_HEIGHT - 24.0f)
#define CURSOR_LEFT 10.0f

void CopyAb(void *, void *, unsigned int);
extern "C" void SetRhythmState(struct RHYTHM *rhythm, s32 mode);

/* Gives the game a list of beats, laid out along the track by their times, and changes its state. */
extern "C" void SetRhythmBeats(RHYTHM *rhythm, int state, int count, void *source)
{
    rhythm->cbeat = count;
    if (count != 0) {
        RHYTHMBEAT *beats = rhythm->abeat;
        CopyAb(beats, source, count * sizeof(RHYTHMBEAT));
        VECTOR *trackStart = &rhythm->posCursor;
        float first = rhythm->abeat[0].time;
        float last = rhythm->abeat[rhythm->cbeat - 1].time;
        float span = last - first;
        rhythm->posCursor.x = TRACK_LEFT;
        trackStart->y = TRACK_HEIGHT_ON_SCREEN;
        trackStart->z = 0.0f;
        float scale = TRACK_WIDTH / span;
        for (int index = 0; index < rhythm->cbeat; index++) {
            beats[index].pos = rhythm->posCursor;
            beats[index].hit = 0;
            beats[index].pos.x += scale * (beats[index].time - first);
        }
        VECTOR *cursor = &rhythm->posCursor;
        cursor->x = CURSOR_LEFT;
        cursor->y = TRACK_HEIGHT_ON_SCREEN;
        cursor->z = 0.0f;
        rhythm->cursorState = CURSOR_WAITING;
        rhythm->cursorBeat = 0;
    }
    SetRhythmState(rhythm, state);
}
