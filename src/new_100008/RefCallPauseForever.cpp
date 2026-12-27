// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct EMITTER;
void PauseEmitterIndefinite(EMITTER *);

extern "C" CRef RefCallPauseForever(EMITTER *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    PauseEmitterIndefinite(object);
    return ref;
}
