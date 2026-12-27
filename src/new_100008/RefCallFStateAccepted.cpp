// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct ATTACHPT;
extern "C" int func_001841F0(ATTACHPT *, BASIC *jt);

extern "C" CRef RefCallFStateAccepted(ATTACHPT *attach, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    BASIC *jt;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &jt);
    ref.SetBool(func_001841F0(attach, jt) != 0);
    return ref;
}

