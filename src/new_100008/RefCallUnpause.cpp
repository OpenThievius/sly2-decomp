// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct EMITTER;
void UnpauseEmitter(EMITTER *);

extern "C" CRef RefCallUnpause(EMITTER *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    UnpauseEmitter(object);
    return refResult;
}
