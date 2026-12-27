// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
#include "splicebuiltins.h"
extern "C" {
CPair *PpairNew(void);
CRef *SetScriptValueChain(CRef *, CPair *);
}

// Makes the pair `quote` the two-element form (quote operand) and returns the operand's value, for the caller to fill.
static inline CRef *FillQuoteForm(CPair *quote)
{
    CRef *head = &quote->ref;
    head->Decref();
    head->SetTag(SCRIPT_FORM_QUOTE);
    CPair *added = PpairNew();
    PairHandle_Assign(&quote->next, added);
    return &quote->next->ref;
}

// Builds the call expression ((quote callee) (quote argument)) that MapScriptList, FilterScriptList and ForEachScriptListItem evaluate once per element. The two
// quoted values are left for the caller to fill, through the addresses it gets.
extern "C" PairHandle *BuildScriptElementCall(PairHandle *result, CRef **calleeOut, CRef **argumentOut)
{
    PairHandle outer(PpairNew());
    CRef *outerValue = &outer.p->ref;
    SetScriptValueChain(outerValue, PpairNew());
    CPair *call = outer.p->ref.m_tag.m_ppair;
    CRef *calleeForm = &call->ref;
    SetScriptValueChain(calleeForm, PpairNew());
    CPair *added = PpairNew();
    PairHandle_Assign(&call->next, added);
    *calleeOut = FillQuoteForm(calleeForm->m_tag.m_ppair);
    CRef *argumentForm = &call->next->ref;
    SetScriptValueChain(argumentForm, PpairNew());
    *argumentOut = FillQuoteForm(argumentForm->m_tag.m_ppair);
    PairHandle_Init(result, outer.p);
    return result;
}
