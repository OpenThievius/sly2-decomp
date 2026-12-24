#include "cref.h"
#include "timedcall.h"
extern "C" CRef *CRef_CopyConstruct(CRef *, CRef *);
extern "C" CRef *SubscribeLoStruct__FP2LOPFPv5MSGIDPv_vPv(CRef *prefReturn, int carg, CRef *aref)
{
    CRef_CopyConstruct(prefReturn, &aref->m_tag.m_ppair->ref);
    return prefReturn;
}
