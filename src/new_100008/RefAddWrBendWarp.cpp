// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct WR;
extern "C" void AddOscillatorWobble(WR *);

extern "C" CRef RefAddWrBendWarp(WR *wr, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddOscillatorWobble(wr);
    return ref;
}

