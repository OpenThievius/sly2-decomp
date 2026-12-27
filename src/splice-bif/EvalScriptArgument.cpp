// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
extern "C" {
CPair *PpairNew(void);
struct CPair;
CRef *RefEval(CRef *pref, CPair *ppair, CFrame *pframe);
}

// Script built-in: evaluates its argument as an expression in the caller's frame.
extern "C" CRef *EvalScriptArgument(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    PairHandle expression(PpairNew());
    expression.p->ref = arguments[0];
    RefEval(result, expression.p, frame);
    return result;
}
