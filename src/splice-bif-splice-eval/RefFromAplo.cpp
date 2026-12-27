// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "timedcall.h"
#include "splicebuiltins.h"
extern "C" {
CRef *CopyScriptValue(CRef *, CRef *);
void PairHandle_Assign(CPair **, CPair *);
CPair *PpairNew();
CRef *SetScriptValueChain(CRef *, CPair *);
}
extern "C" CRef *RefFromAplo(CRef *pret, int cplo, LO **aplo)
{
    if (cplo == 0) {
        pret->SetTag(SCRIPT_TAG_EMPTY_LIST);
        return pret;
    }
    CRef refList;
    refList.m_tagk = TAGK_Nil;
    CPair *pprev = 0;
    for (int iplo = 0; iplo < cplo; iplo++) {
        CPair *ppair = PpairNew();
        if (pprev != 0) {
            PairHandle_Assign(&pprev->next, ppair);
        } else {
            SetScriptValueChain(&refList, ppair);
        }
        ppair->ref.SetBasic(aplo[iplo]);
        pprev = ppair;
    }
    CopyScriptValue(pret, &refList);
    return pret;
}
