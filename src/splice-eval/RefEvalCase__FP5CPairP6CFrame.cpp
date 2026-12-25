#include "cref.h"
#include "timedcall.h"
struct CFrame;
#define SCRIPT_FORM_ELSE 0xB /* the head of a clause that always matches */
struct NilRef : CRef { NilRef() { m_tagk = TAGK_Nil; } };
extern "C" CRef RefEval(CPair *, CFrame *);
extern "C" CRef bevy_splice_bif_ref_op_eqv(int count, CRef *arguments, CFrame *frame);

// The special form "case": evaluates a key, finds the first clause that lists an identical value (or starts with "else") and evaluates the rest of
// that clause; the last value is the result, no value when no clause matches.
extern "C" CRef RefEvalCase__FP5CPairP6CFrame(CPair *expression, CFrame *frame)
{
    NilRef result;
    NilRef compared[2]; /* the key and the clause's value */
    NilRef isIdentical;
    result.Decref();
    result.SetTag(TAGK_Void);
    CPair *key = expression->ref.m_tag.m_ppair->next;
    static_cast<CRef &>(compared[0]) = RefEval(key, frame);
    CPair *clause = key->next;
    while (clause != 0) {
        CPair *body = clause->ref.m_tag.m_ppair;
        int isMatch;
        if (body->ref.m_tagk == SCRIPT_FORM_ELSE) {
            isMatch = 1;
        } else {
            isMatch = 0;
            CPair *listed = body->ref.m_tag.m_ppair;
            while (listed != 0) {
                static_cast<CRef &>(compared[1]) = listed->ref;
                static_cast<CRef &>(isIdentical) = bevy_splice_bif_ref_op_eqv(2, compared, frame);
                if (isIdentical.m_tagk == TAGK_Bool && isIdentical.m_tag.m_bool != 0) {
                    isMatch = 1;
                    listed = 0;
                } else {
                    listed = listed->next;
                }
            }
        }
        if (isMatch != 0) {
            for (body = body->next; body != 0; body = body->next)
                static_cast<CRef &>(result) = RefEval(body, frame);
            clause = 0;
        } else {
            clause = clause->next;
        }
    }
    return result;
}
