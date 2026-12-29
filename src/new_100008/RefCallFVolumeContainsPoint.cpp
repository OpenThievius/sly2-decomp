// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct VOLUME;
struct BASIC;
extern "C" int FVolumeContainsPoint(VOLUME *, QW pos);
extern "C" CRef RefCallFVolumeContainsPoint(VOLUME *volume, int count, CRef *args)
{
    int aotyp[1] = {0x2};
    VECTOR pos;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &pos);
    ref.SetBool(FVolumeContainsPoint(volume, *(QW *)&pos) != 0);
    return ref;
}
