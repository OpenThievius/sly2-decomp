// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
extern "C" {
PairHandle *BuildScriptElementCall(PairHandle *, CRef **, CRef **);
CRef RefEval(CPair *, CFrame *);
}

// Script built-in: calls the procedure arguments[0] on each element of the list arguments[1], for its effect.
extern "C" CRef *ForEachScriptListItem(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    if (arguments[1].m_tagk == TAGK_Pair) {
        PairHandle call;
        CRef *callee;
        CRef *argument;
        BuildScriptElementCall(&call, &callee, &argument);
        *callee = arguments[0];
        for (CPair *element = arguments[1].m_tag.m_ppair; element; ) {
            *argument = element->ref;
            CRef ignored = RefEval(call.p, frame);
            element = element->next;
        }
    }
    result->SetTag(TAGK_Void);
    return result;
}
