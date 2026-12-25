// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
#define SCRIPT_FORM_QUOTE 0x12 /* heads an expression that gives its operand unevaluated */
extern "C" {
CPair *PpairNew(void);
CRef *bevy_splice_value_list_ref(CRef *, CPair *);
void SetTag__4CRef4TAGK(CRef *, int);
}

// Builds the call expression ((quote callee) (quote argument)) that RefOpMap, RefOpFilter and RefOpForEach evaluate once per element. The two
// quoted values are left for the caller to fill, through the addresses it gets.
extern "C" PairHandle *func_00121578(PairHandle *result, CRef **calleeOut, CRef **argumentOut)
{
    PairHandle outer(PpairNew());
    CPair *added;
    CRef *outerValue = &outer.p->ref;
    bevy_splice_value_list_ref(outerValue, PpairNew());
    CPair *call = outer.p->ref.m_tag.m_ppair;
    CRef *calleeForm = &call->ref;
    bevy_splice_value_list_ref(calleeForm, PpairNew());
    added = PpairNew();
    PairHandle_Assign(&call->next, added);
    CPair *calleeQuote = calleeForm->m_tag.m_ppair;
    CRef *calleeQuoteHead = &calleeQuote->ref;
    calleeQuoteHead->Decref();
    SetTag__4CRef4TAGK(calleeQuoteHead, SCRIPT_FORM_QUOTE);
    added = PpairNew();
    PairHandle_Assign(&calleeQuote->next, added);
    *calleeOut = &calleeQuote->next->ref;
    CRef *argumentForm = &call->next->ref;
    bevy_splice_value_list_ref(argumentForm, PpairNew());
    CPair *argumentQuote = argumentForm->m_tag.m_ppair;
    CRef *argumentQuoteHead = &argumentQuote->ref;
    argumentQuoteHead->Decref();
    SetTag__4CRef4TAGK(argumentQuoteHead, SCRIPT_FORM_QUOTE);
    added = PpairNew();
    PairHandle_Assign(&argumentQuote->next, added);
    *argumentOut = &argumentQuote->next->ref;
    PairHandle_Init(result, outer.p);
    return result;
}
