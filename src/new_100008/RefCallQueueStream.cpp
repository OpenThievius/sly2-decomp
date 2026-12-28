// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SNDSYSTEM;
struct STREAMAMB;
extern "C" STREAMAMB *QueueStream(SNDSYSTEM *snd, int id);

extern "C" CRef RefCallQueueStream(SNDSYSTEM *psnd, int count, CRef *args)
{
    int aotyp[1] = {0x13};
    int id;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &id);
    ref.SetBasic((BASIC *)QueueStream(psnd, id));
    return ref;
}
