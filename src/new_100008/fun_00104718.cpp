// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct VOLUME;
struct BASIC;
extern "C" int func_00227C90(VOLUME *, QW pos);
extern "C" CRef func_00104718(VOLUME *volume, int count, CRef *args)
{
    int aotyp[1] = {0x2};
    VECTOR pos;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &pos);
    ref.SetBool(func_00227C90(volume, *(QW *)&pos) != 0);
    return ref;
}
