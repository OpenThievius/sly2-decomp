#include "cref.h"
#include "timedcall.h"
#include "pairhandle.h"
#include "splicenodes.h"
#define SCRIPT_TAG_EMPTY_LIST ((TAGK)0)
struct NilRef : CRef {
    NilRef() { m_tagk = TAGK_Nil; }
    void SetEmptyList() { Decref(); SetTag(SCRIPT_TAG_EMPTY_LIST); }
};
extern "C" {
void CFrame_DeletingDestructor(CFrame *, int);
CPair *PpairNew(void);
void func_00257058(CFrame **, CFrame *);
CRef *SetScriptValueChain(CRef *, CPair *);
CFrame *PframeNew(void);
void bevy_splice_frame_set_parent(CFrame *, CFrame *);
}
struct FrameHandle {
    CFrame *p;
    FrameHandle(CFrame *frame) { func_00257058(&p, frame); }
    FrameHandle(const FrameHandle &);
    ~FrameHandle()
    {
        CFrame *held = p;
        if (held) {
            if (--held->node.cref == 0)
                CFrame_DeletingDestructor(held, 3);
        }
    }
};
struct ENTRY { CRef (*fn)(int, CRef *, CFrame *); int count; int hasRest; };
typedef CRef (*METHODFUNCTION)(BASIC *, int, CRef *);
extern "C" {
CRef RefEval(CPair *, CFrame *);
CRef RefEvalProcBody(CProc *, CFrame *);
CRef CFrame_RefAddBinding(CFrame *, int, CRef *);
extern ENTRY D_002BBB90[];
}

extern "C" CRef RefEvalApply(CPair *expr, CFrame *env)
{
    NilRef result;
    ENTRY *entry = 0;
    CProc *proc = 0;
    CMethod *callee = 0;
    CPair *call = expr->ref.m_tag.m_ppair;
    CRef kind = RefEval(call, env);
    int fixedCount;
    int hasRest;
    if (kind.m_tagk == TAGK_Bifk) {
        entry = &D_002BBB90[kind.m_tag.m_bifk];
        fixedCount = entry->count;
        hasRest = entry->hasRest;
    } else if (kind.m_tagk == TAGK_Method) {
        callee = kind.m_tag.m_pmethod;
        hasRest = 0;
        fixedCount = callee->cArg;
    } else {
        proc = kind.m_tag.m_pproc;
        fixedCount = proc->crefReq;
        hasRest = proc->fVarArg;
    }
    int total = fixedCount + (hasRest != 0);
    NilRef args[32];
    CPair *cursor = call->next;
    int count = fixedCount;
    int index;
    for (index = 0; index < fixedCount; index++) {
        static_cast<CRef &>(result) = RefEval(cursor, env);
        static_cast<CRef &>(args[index]) = result;
        cursor = cursor->next;
    }
    if (hasRest) {
        PairHandle rest(cursor);
        PairHandle tail;
        PairHandle head;
        tail.p = 0;
        head.p = 0;
        while (rest.p) {
            PairHandle item(PpairNew());
            item.p->ref = RefEval(rest.p, env);
            if (tail.p) {
                PairHandle_Assign(&tail.p->next, item.p);
                PairHandle_Assign(&tail.p, item.p);
            } else {
                PairHandle_Assign(&tail.p, item.p);
                PairHandle_Assign(&head.p, tail.p);
            }
            count++;
            rest = rest.p->next;
        }
        if (head.p) {
            SetScriptValueChain(&args[index], head.p);
        } else {
            args[index].SetEmptyList();
        }
    }
    switch (kind.m_tagk) {
    case TAGK_Bifk:
        static_cast<CRef &>(result) = entry->fn(count, args, env);
        break;
    case TAGK_Proc: {
        FrameHandle frame(PframeNew());
        bevy_splice_frame_set_parent(frame.p, proc->pframe);
        cursor = proc->ppairFormals;
        for (index = 0; index < total; index++) {
            if (cursor->ref.m_tagk == 0x14)
                cursor = cursor->next;
            CRef binding = CFrame_RefAddBinding(frame.p, cursor->ref.m_tag.m_symid, &args[index]);
            cursor = cursor->next;
        }
        static_cast<CRef &>(result) = RefEvalProcBody(proc, frame.p);
        break;
    }
    case TAGK_Method:
        static_cast<CRef &>(result) = ((METHODFUNCTION)callee->pfnMethod)(callee->pbasic, count, args);
        break;
    }
    return result;
}
