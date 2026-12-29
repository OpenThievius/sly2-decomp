// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"

struct RTALO;
extern "C" void RtAlo_Hide(RTALO *alo);

extern "C" CRef RefCallRtAloHide(LO *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    RtAlo_Hide((RTALO *)object);
    return ref;
}
