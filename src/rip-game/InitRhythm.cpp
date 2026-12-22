// SPDX-License-Identifier: GPL-3.0-or-later
#include "rhythm.h"
#include "grfentry.h"

struct SMP {
    f32 svFast;
    f32 svSlow;
    f32 dtFast;
};

extern RHYTHM *B_002DE570;
extern "C" void InitLo(LO *);
extern "C" void func_001A6CA8(LO *, int);

static inline void SetLm(LM *plm, float gMin, float gMax)
{
    plm->gMin = gMin;
    plm->gMax = gMax;
}

static inline void SetSmp(SMP *psmp, float gMin, float gMax)
{
    psmp->svFast = __builtin_fabsf(gMax - gMin) * 0.33333334f;
    psmp->svSlow = 0.0f;
    psmp->dtFast = 5.0f;
}

extern "C" void InitRhythm(RHYTHM *p)
{
    InitLo(p);
    B_002DE570 = p;
    p->windowEarly = 0.4f;
    p->windowLate = 0.4f;
    p->cscoreMean = 8;
    SetLm(&p->lmScore, -1.5f, 1.0f);
    SetSmp((SMP *)p->smoothState, p->lmScore.gMin, p->lmScore.gMax);
    p->scoreWrongButton = -0.8f;
    p->scoreRepeat = -0.2f;
    p->scoreTooEarly = -1.5f;
    p->scoreMissed = -1.5f;
    func_001A6CA8(p, 1);
    u32 grf = p->grfSw;
    if ((grf ^ 1) & 1)
        p->pgrfentry->grf |= 0xA;
    else
        p->grfSw = grf | 0xA;
}
