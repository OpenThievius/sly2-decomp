// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<5> RO_002A3DE0;
struct JSG;
extern "C" void AddSeqRecordConfrontCamera(JSG *pjsg, QW position, QW degrees, int arg13, float radFov, float dt);
extern "C" CRef RefCallConfrontCamera(BASIC *object, int count, CRef *args)
{
    ARGTYPES<5> aotyp = RO_002A3DE0;
    VECTOR position, degrees;
    float field30, field40;
    int field44;
    RefSetArgsFromSplice(5, args, &aotyp, &position, &degrees, &field30, &field40, &field44);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordConfrontCamera((JSG *)object, *(QW *)&position, *(QW *)&degrees, field44, field30, field40);
    return ref;
}
