// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct RHYTHM;
extern "C" void ResetRhythmScore(void *game);

extern "C" CRef RefResetRhythmScore(RHYTHM *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ResetRhythmScore(object);
    return ref;
}
