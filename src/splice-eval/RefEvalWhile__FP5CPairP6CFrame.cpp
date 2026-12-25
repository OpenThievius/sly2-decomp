#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
struct CFrame;
extern "C" CRef RefEval(CPair *, CFrame *);

// The special form "while": evaluates its body as long as its test is not false. No value.
extern "C" CRef RefEvalWhile__FP5CPairP6CFrame(CPair *expression, CFrame *frame)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    CPair *test = expression->ref.m_tag.m_ppair->next;
    CPair *body = test->next;
    while (1) {
        result = RefEval(test, frame);
        if (result.m_tagk == TAGK_Bool && result.m_tag.m_bool == 0)
            break;
        result = RefEval(body, frame);
    }
    result.Decref();
    result.SetTag(TAGK_Void);
    return result;
}
