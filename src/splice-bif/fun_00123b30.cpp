// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"

extern SW B_003DD490;
extern "C" CRef *CRef_ConstructBasic(CRef *, BASIC *);
extern "C" CRef *func_00123B30(CRef *pref)
{
    CRef_ConstructBasic(pref, (BASIC *)B_003DD490.ptaskRestart);
    return pref;
}
