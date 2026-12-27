// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct WR;
extern "C" void AddOscillatorWave(WR *);

extern "C" CRef RefAddWrCircleWarp(WR *wr, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddOscillatorWave(wr);
    return ref;
}

