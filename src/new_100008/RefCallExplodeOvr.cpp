// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct EXPL;
struct ALO;
extern "C" void SendTwoVectorMessage(EXPL *target, unsigned given, ALO *reference, QW direction, QW pos, float scale, float percent);
extern const ARGTYPES<6> RO_002A3C38;

extern "C" CRef RefCallExplodeOvr(EXPL *expl, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A3C38;
    int grfexpl;
    ALO *reference;
    VECTOR direction;
    VECTOR position;
    float scale;
    float percent;
    RefSetArgsFromSplice(6, args, &aotyp, &grfexpl, &reference, &direction, &position, &scale, &percent);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SendTwoVectorMessage(expl, grfexpl, reference, *(QW *)&direction, *(QW *)&position, scale, percent);
    return ref;
}
