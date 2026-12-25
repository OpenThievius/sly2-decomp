#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
struct CFrame;
extern "C" CRef RefEval(CPair *, CFrame *);

// The special form "or": evaluates its operands in turn up to the first that is not false, which is the value; false when all are.
extern "C" CRef RefEvalOr__FP5CPairP6CFrame(CPair *expression, CFrame *frame)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    CPair *operand = expression->ref.m_tag.m_ppair->next;
    while (operand != 0) {
        result = RefEval(operand, frame);
        if (result.m_tagk != TAGK_Bool || result.m_tag.m_bool != 0)
            return result;
        operand = operand->next;
    }
    result.SetBool(0);
    return result;
}
