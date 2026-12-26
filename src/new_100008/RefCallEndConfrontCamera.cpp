// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct JSG;
extern "C" const ARGTYPES<5> RO_002A3DF8;
extern "C" void AddSeqRecordEndConfrontCamera(JSG *, QW, QW, float, int, int);
CRef RefCallEndConfrontCamera(JSG *jsg, int count, CRef *args)
{
    ARGTYPES<5> aotyp = RO_002A3DF8;
    VECTOR v0, v1;
    float g;
    int f0, f1;
    RefSetArgsFromSplice(5, args, &aotyp, &v0, &v1, &g, &f0, &f1);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordEndConfrontCamera(jsg, *(QW *)&v0, *(QW *)&v1, g, f0, f1);
    return refResult;
}
