#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
struct CFrame;
extern "C" CRef RefEval(CPair *, CFrame *);

// The special form "if": evaluates its test, then the first branch when that is 1 and the second otherwise. No value when there is no second.
extern "C" CRef RefEvalIf__FP5CPairP6CFrame(CPair *expression, CFrame *frame)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    CPair *test = expression->ref.m_tag.m_ppair->next;
    CPair *thenBranch = test->next;
    CPair *elseBranch = thenBranch->next;
    result = RefEval(test, frame);
    if (result.m_tag.m_n == 1) {
        result = RefEval(thenBranch, frame);
    } else if (elseBranch != 0) {
        result = RefEval(elseBranch, frame);
    } else {
        result.Decref();
        result.SetTag(TAGK_Void);
    }
    return result;
}
