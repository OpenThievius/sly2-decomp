// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct SCRIPT;
struct BYTES8;
extern "C" void func_00170BA0(SCRIPT *pscript, const BYTES8 *payload);
extern "C" CRef func_00105E70(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0xA};
    VECTOR payload;
    RefSetArgsFromSplice(1, args, aotyp, &payload);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00170BA0((SCRIPT *)object, (BYTES8 *)&payload);
    return ref;
}
