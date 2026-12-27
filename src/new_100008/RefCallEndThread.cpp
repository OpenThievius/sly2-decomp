// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
#include "jsg.h"
struct JSG;

extern "C" CRef RefCallEndThread(JSG *jsg, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordEndThread(jsg);
    return ref;
}

