#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
#include "splicenodes.h"
struct CFrame;
extern "C" CRef RefEval(CPair *, CFrame *);

extern "C" CRef RefEvalProcBody(CProc *pproc, CFrame *pframe)
{
    CRef refResult;
    refResult.m_tagk = TAGK_Nil;
    CPair *ppair = pproc->ppairCode;
    do {
        refResult = RefEval(ppair, pframe);
        ppair = ppair->next;
    } while (ppair != 0);
    return refResult;
}
