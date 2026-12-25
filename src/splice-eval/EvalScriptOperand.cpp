#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
struct CFrame;
extern "C" CRef RefEval(CPair *, CFrame *);

// A special form that evaluates its one operand and gives its value; no value without an operand.
extern "C" CRef EvalScriptOperand(CPair *expression, CFrame *frame)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    CPair *operand = expression->ref.m_tag.m_ppair->next;
    if (operand != 0) {
        result = RefEval(operand, frame);
    } else {
        result.Decref();
        result.SetTag(TAGK_Void);
    }
    return result;
}
