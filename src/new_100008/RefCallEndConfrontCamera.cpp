// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" const ARGTYPES<5> RO_002A3DF8;
extern "C" void AddSeqRecordEndConfrontCamera(JSG *, QW position, QW degrees, int field40, int field44, float field30);
extern "C" CRef RefCallEndConfrontCamera(JSG *jsg, int count, CRef *args)
{
    ARGTYPES<5> aotyp = RO_002A3DF8;
    VECTOR position, degrees;
    float field30;
    int field40, field44;
    RefSetArgsFromSplice(5, args, &aotyp, &position, &degrees, &field30, &field40, &field44);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordEndConfrontCamera(jsg, *(QW *)&position, *(QW *)&degrees, field40, field44, field30);
    return ref;
}
