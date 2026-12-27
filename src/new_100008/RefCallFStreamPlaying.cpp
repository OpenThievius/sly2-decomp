// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SNDSYSTEM;
extern "C" int FStreamPlaying(SNDSYSTEM *, int id);

extern "C" CRef RefCallFStreamPlaying(SNDSYSTEM *psnd, int count, CRef *args)
{
    int aotyp[1] = {0x10};
    int id;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &id);
    ref.SetBool(FStreamPlaying(psnd, id) != 0);
    return ref;
}
