// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct JT;
extern "C" void LaunchJtToTarget(float gravity, float gain, JT *pjt, QW target);
extern const ARGTYPES<3> RO_002A3EA0;
extern "C" CRef RefCallLaunchJtToTarget(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3EA0;
    VECTOR target;
    float gravity, gain;
    RefSetArgsFromSplice(3, args, &aotyp, &target, &gravity, &gain);
    CRef ref;
    ref.SetTag(TAGK_Void);
    LaunchJtToTarget(gravity, gain, (JT *)object, *(QW *)&target);
    return ref;
}
