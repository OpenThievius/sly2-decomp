// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct JSG;
extern "C" void AddSeqRecordRevokeConfrontCamera(JSG *, int);

extern "C" CRef RefCallRevokeConfrontCamera(JSG *object, int count, CRef *args)
{
    int aotyp[1] = {0};
    int arg0;
    RefSetArgsFromSplice(1, args, aotyp, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordRevokeConfrontCamera(object, arg0);
    return ref;
}
