#include "sly2.h"
#include "cref.h"
#include "splicenodes.h"
extern "C" CRef RefEval(CPair *, CFrame *);
extern "C" CRef CFrame_RefAddBinding(CFrame *, int, CRef *);

extern "C" CRef RefEvalDefine(CPair *ppair, CFrame *pframe)
{
    CRef refResult;
    refResult.m_tagk = TAGK_Nil;
    CPair *ppairName = ppair->ref.m_tag.m_ppair->next;
    refResult = RefEval(ppairName->next, pframe);
    refResult = CFrame_RefAddBinding(pframe, ppairName->ref.m_tag.m_symid, &refResult);
    return refResult;
}
