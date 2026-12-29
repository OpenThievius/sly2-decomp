// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct EMITTER;
extern "C" void AddSwFocusFollower_thunk(EMITTER *emitter);

extern "C" CRef RefCallAddSwFocusFollower(BASIC *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSwFocusFollower_thunk((EMITTER *)object);
    return ref;
}

