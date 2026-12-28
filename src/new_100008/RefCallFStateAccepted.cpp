// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct ATTACHPT;
extern "C" int AttachPt_FStateAccepted(ATTACHPT *, BASIC *jt);

extern "C" CRef RefCallFStateAccepted(ATTACHPT *attach, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    BASIC *jt;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &jt);
    ref.SetBool(AttachPt_FStateAccepted(attach, jt) != 0);
    return ref;
}

