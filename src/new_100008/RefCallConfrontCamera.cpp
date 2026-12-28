// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<5> RO_002A3DE0;
extern "C" void AddSeqRecordConfrontCamera(BASIC *, QW position, QW degrees, int field44, float field30, float field40);
extern "C" CRef RefCallConfrontCamera(BASIC *object, int count, CRef *args)
{
    ARGTYPES<5> aotyp = RO_002A3DE0;
    VECTOR position, degrees;
    float field30, field40;
    int field44;
    RefSetArgsFromSplice(5, args, &aotyp, &position, &degrees, &field30, &field40, &field44);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordConfrontCamera(object, *(QW *)&position, *(QW *)&degrees, field44, field30, field40);
    return ref;
}
