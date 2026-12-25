#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
#include "splicenodes.h"
extern "C" void CFrame_DeletingDestructor(CFrame *, int);
// A counted pointer to a frame.
struct CFramePtr {
    CFrame *p;
    ~CFramePtr() {
        CFrame *held = p;
        if (held != 0) {
            int referenceCount = held->node.cref - 1;
            held->node.cref = referenceCount;
            if (referenceCount == 0)
                CFrame_DeletingDestructor(held, 3);
        }
    }
};
extern "C" CRef RefEval(CPair *, CFrame *);
extern "C" CFrame *PframeNew();
extern "C" void CFramePtr_Assign(CFramePtr *, CFrame *);
extern "C" CRef CFrame_RefAddBinding(CFrame *, int, CRef *);
extern "C" void bevy_splice_frame_set_parent(CFrame *, CFrame *);

// The special form "let": evaluates its body, the last value being the result, in a new frame that binds each symbol of the first operand's list to
// its evaluated value; in the current frame when the first operand is not a list.
extern "C" CRef EvalScriptLet(CPair *expression, CFrame *frame)
{
    CRef result;
    CRef value;
    CRef ignored;
    CFramePtr letFrame;
    letFrame.p = 0;
    result.m_tagk = TAGK_Nil;
    value.m_tagk = TAGK_Nil;
    ignored.m_tagk = TAGK_Nil;
    CPair *bindings = expression->ref.m_tag.m_ppair->next;
    if (bindings->ref.m_tagk == TAGK_Pair) {
        CFrame *created = PframeNew();
        CFramePtr_Assign(&letFrame, created);
        for (CPair *binding = bindings->ref.m_tag.m_ppair; binding != 0; binding = binding->next) {
            CPair *symbol = binding->ref.m_tag.m_ppair;
            value = RefEval(symbol->next, frame);
            ignored = CFrame_RefAddBinding(letFrame.p, symbol->ref.m_tag.m_symid, &value);
        }
        bevy_splice_frame_set_parent(letFrame.p, frame);
    } else {
        CFramePtr_Assign(&letFrame, frame);
    }
    for (CPair *body = bindings->next; body != 0; body = body->next)
        result = RefEval(body, letFrame.p);
    return result;
}
