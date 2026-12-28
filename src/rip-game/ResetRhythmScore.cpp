// SPDX-License-Identifier: GPL-3.0-or-later
#include "rhythm.h"

/* Forgets every score: the history, its mean and the smoothed mean. */
extern "C" void ResetRhythmScore(void *game)
{
    RHYTHM *rhythm = (RHYTHM *)game;
    rhythm->cscore = 0;
    rhythm->mean = 0;
    rhythm->smooth = 0;
}
