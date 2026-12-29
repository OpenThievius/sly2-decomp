// SPDX-License-Identifier: GPL-3.0-or-later
#include "rhythm.h"
#include "clq.h"
struct JOBMGR;
#define SCORES_MAX 16
#define EVENT_RHYTHM_SCORE 0x36

void *memmove(void *, const void *, unsigned int);
extern "C" {
struct DIFFICULTY;
extern DIFFICULTY g_difficulty;
extern JOBMGR g_jobmgr; /* the manager of the game's events */
extern CLQ g_clqRhythmScoreScale;  /* how much a bad score counts, by how badly the player does */
extern LM g_2bbb60;     /* 0 to 1 */
float GetSuck(DIFFICULTY *pdiff);
float GMeanRhythmScore(RHYTHM *);
void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
}
float GLimitLm(LM *, float);

/* Adds a score to the history, which drops its oldest when it is full. A bad score counts less for a player who does badly. */
extern "C" void AddRhythmScore(RHYTHM *rhythm, float score)
{
    if (score < 0.0f) {
        float suck = GetSuck(&g_difficulty);
        float scale = g_clqRhythmScoreScale.g0 + suck * (g_clqRhythmScoreScale.g1 + suck * g_clqRhythmScoreScale.g2);
        float low = g_2bbb60.gMin;
        float high = g_2bbb60.gMax;
        if (scale < low) {
            scale = low;
        } else if (high < scale) {
            scale = high;
        }
        score *= scale;
    }
    float *slot;
    int count = rhythm->cscore;
    if (count == SCORES_MAX) {
        memmove(&rhythm->ascore[0], &rhythm->ascore[1], (SCORES_MAX - 1) * sizeof(float));
        slot = &rhythm->ascore[rhythm->cscore - 1];
    } else {
        slot = &rhythm->ascore[count];
        rhythm->cscore = count + 1;
    }
    *slot = GLimitLm(&rhythm->lmScore, score);
    rhythm->mean = GMeanRhythmScore(rhythm);
    bevy_camera_follow_activity(&g_jobmgr, EVENT_RHYTHM_SCORE, rhythm);
}
