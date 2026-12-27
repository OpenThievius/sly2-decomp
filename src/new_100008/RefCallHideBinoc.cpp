// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void AddSeqRecordHideBinoc(JSG *, int fAsync);

extern "C" CRef RefCallHideBinoc(JSG *jsg, int count, CRef *args)
{
    int aotyp[1] = {0};
    int fAsync;
    RefSetArgsFromSplice(1, args, aotyp, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordHideBinoc(jsg, fAsync);
    return ref;
}

