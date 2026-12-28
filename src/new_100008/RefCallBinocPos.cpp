// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<3> RO_002A3E20;
struct JSG;
extern "C" void AddSeqRecordBinocPos(JSG *jsg, QW pos, QW rot, float radFov);
extern "C" CRef RefCallBinocPos(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3E20;
    VECTOR position, degrees;
    float arg2;
    RefSetArgsFromSplice(3, args, &aotyp, &position, &degrees, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordBinocPos((JSG *)object, *(QW *)&position, *(QW *)&degrees, arg2);
    return ref;
}
