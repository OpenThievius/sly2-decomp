// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "jt.h"
#include "refsplice.h"

extern "C" const ARGTYPES<2> RO_002A3EF8;
struct JTPIPE;
extern "C" void SetJtPipeHandFoot(JTPIPE *ppipe, QW foot, QW hand);

extern "C" CRef RefSetJtPipeHandFoot(JT *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3EF8;
    VECTOR foot, hand;
    RefSetArgsFromSplice(2, args, &aotyp, &foot, &hand);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetJtPipeHandFoot((JTPIPE *)object->PvPipe(), *(QW *)&foot, *(QW *)&hand);
    return ref;
}
