// SPDX-License-Identifier: GPL-3.0-or-later
#include "rhythm.h"
#include "grfentry.h"

/* a smoothing block: the fastest and slowest change, and the time to close in */
struct SMP {
    f32 svFast;
    f32 svSlow;
    f32 dtFast;
};

extern RHYTHM *B_002DE570;
extern "C" void InitLo(LO *);
extern "C" void func_001A6CA8(LO *, int);

static inline void SetLm(LM *range, float gMin, float gMax)
{
    range->gMin = gMin;
    range->gMax = gMax;
}

static inline void SetSmp(SMP *smoothing, float gMin, float gMax)
{
    smoothing->svFast = __builtin_fabsf(gMax - gMin) * 0.33333334f;
    smoothing->svSlow = 0.0f;
    smoothing->dtFast = 5.0f;
}

#define LO_FLAGS_IN_PLACE 1 /* grfSw holds the flags itself; else pgrfentry points at them */
#define LO_FLAGS_RHYTHM 0xA

extern "C" void InitRhythm(RHYTHM *rhythm)
{
    InitLo(rhythm);
    B_002DE570 = rhythm;
    rhythm->windowEarly = 0.4f;
    rhythm->windowLate = 0.4f;
    rhythm->cscoreMean = 8;
    SetLm(&rhythm->lmScore, -1.5f, 1.0f);
    SetSmp((SMP *)rhythm->smoothState, rhythm->lmScore.gMin, rhythm->lmScore.gMax);
    rhythm->scoreWrongButton = -0.8f;
    rhythm->scoreRepeat = -0.2f;
    rhythm->scoreTooEarly = -1.5f;
    rhythm->scoreMissed = -1.5f;
    func_001A6CA8(rhythm, 1);
    u32 flags = rhythm->grfSw;
    if ((flags ^ LO_FLAGS_IN_PLACE) & LO_FLAGS_IN_PLACE)
        rhythm->pgrfentry->grf |= LO_FLAGS_RHYTHM;
    else
        rhythm->grfSw = flags | LO_FLAGS_RHYTHM;
}
