#include "cref.h"
#include "timedcall.h"
struct CFrame;
#define SCRIPT_FORM_ELSE 0xB /* the head of a clause that always matches */
extern "C" CRef RefEval(CPair *, CFrame *);

// The special form "cond": finds the first clause whose test is not false (or that starts with "else") and evaluates the rest of it. The last value
// is the result: the test's own when the clause holds nothing else, no value when no clause matches.
extern "C" CRef RefEvalCond__FP5CPairP6CFrame(CPair *expression, CFrame *frame)
{
    CRef result;
    CRef test;
    result.m_tagk = TAGK_Nil;
    test.m_tagk = TAGK_Nil;
    result.Decref();
    result.SetTag(TAGK_Void);
    CPair *clause = expression->ref.m_tag.m_ppair->next;
    while (clause != 0) {
        CPair *body = clause->ref.m_tag.m_ppair;
        int isMatch;
        if (body->ref.m_tagk == SCRIPT_FORM_ELSE) {
            isMatch = 1;
        } else {
            test = RefEval(body, frame);
            isMatch = 0;
            if (test.m_tagk != TAGK_Bool || test.m_tag.m_bool != 0)
                isMatch = 1;
            if (isMatch != 0 && body->next == 0)
                result = test;
        }
        if (isMatch != 0) {
            for (body = body->next; body != 0; body = body->next)
                result = RefEval(body, frame);
            clause = 0;
        } else {
            clause = clause->next;
        }
    }
    return result;
}
