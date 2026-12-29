// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct HITFX;
struct HITFXDEF;
struct LO;
extern "C" HITFX *PhitfxSpawn(HITFXDEF *pdef, QW pos, LO *ploTarget);
extern const ARGTYPES<2> RO_002A3F68;
extern "C" CRef RefCallPhitfxSpawn(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F68;
    VECTOR position;
    LO *arg;
    CRef ref = RefSetArgsFromSplice(2, args, &aotyp, &position, &arg);
    ref.SetBasic((BASIC *)PhitfxSpawn((HITFXDEF *)object, *(QW *)&position, arg));
    return ref;
}
