#include "sly2.h"
#include "clock.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
struct SW;
#define SCRIPT_FORM_QUOTE 0x12 /* heads an expression that gives its operand unevaluated */
extern "C" {
CPair *PpairNew(void);
CRef *SetScriptValueChain(CRef *, CPair *);
CRef *SetScriptValueFunction(CRef *, void *);
CRef *SetScriptValueInt(CRef *, int);
CRef CRef_RefCoerceF32(CRef *);
void SetTag__4CRef4TAGK(CRef *, int);
TIMEDCALL *AddSwTimedCall(SW *, void *, CPair *, float);
extern SW B_003DD490;
}

// Script built-in: has the world call the procedure arguments[1] arguments[0] seconds from now, on the values of the list arguments[2]. Returns
// the call's id, which CancelScriptCall takes.
extern "C" CRef ScheduleScriptCall(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.m_tag.m_n = -1;
    result.m_tagk = TAGK_S32;
    void *procedure = (void *)arguments[1].m_tag.m_n;
    PairHandle call(PpairNew());
    SetScriptValueChain(&call.p->ref, PpairNew());
    CPair *expression = call.p->ref.m_tag.m_ppair;
    SetScriptValueFunction(&expression->ref, procedure);
    if (count > 2) {
        CPair *tail = expression;
        for (CPair *argument = arguments[2].m_tag.m_ppair; argument != 0; argument = argument->next) {
            CPair *added = PpairNew();
            PairHandle_Assign(&tail->next, added);
            tail = tail->next;
            CRef *operand = &tail->ref;
            SetScriptValueChain(operand, PpairNew());
            CPair *quote = operand->m_tag.m_ppair;
            CRef *quoteHead = &quote->ref;
            quoteHead->Decref();
            SetTag__4CRef4TAGK(quoteHead, SCRIPT_FORM_QUOTE);
            added = PpairNew();
            PairHandle_Assign(&quote->next, added);
            quote->next->ref = argument->ref;
        }
    }
    SW *world = &B_003DD490;
    float now = g_2dded0.t;
    TIMEDCALL *timedCall = AddSwTimedCall(world, 0, call.p, now + CRef_RefCoerceF32(&arguments[0]).m_tag.m_g);
    SetScriptValueInt(&result, timedCall->idCall);
    return result;
}
