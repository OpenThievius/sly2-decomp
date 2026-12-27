// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "timedcall.h"
extern "C" CRef *CopyScriptValue(CRef *, CRef *);
extern "C" CRef *SubscribeLoStruct__FP2LOPFPv5MSGIDPv_vPv(CRef *prefReturn, int carg, CRef *aref)
{
    CopyScriptValue(prefReturn, &aref->m_tag.m_ppair->ref);
    return prefReturn;
}
