// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<3> RO_002A3E20;
extern "C" void AddSeqRecordBinocPos(BASIC *, QW, QW, float);
CRef RefCallBinocPos(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3E20;
    VECTOR a, b;
    float c;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordBinocPos(object, *(QW *)&a, *(QW *)&b, c);
    return refResult;
}
