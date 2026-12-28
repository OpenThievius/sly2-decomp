#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
#include "text_api.h"
struct CFrame;
extern "C" {
CRef RefEval(CPair *, CFrame *);
CRef *IgnoreScriptArgument(CRef *, int, CRef *, CFrame *);
}

// The special form "assert": evaluates its condition and, when that is 0, prints a line and its message. No value.
extern "C" CRef EvalScriptAssert(CPair *expression, CFrame *frame)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    CPair *condition = expression->ref.m_tag.m_ppair->next;
    CPair *message = condition->next;
    result = RefEval(condition, frame);
    if (result.m_tag.m_n == 0) {
        CPair *messageText = message->ref.m_tag.m_ppair->next;
        printf("Splice assert: ");
        CRef ignored;
        IgnoreScriptArgument(&ignored, 1, &messageText->ref, frame);
    }
    result.Decref();
    result.SetTag(TAGK_Void);
    return result;
}
