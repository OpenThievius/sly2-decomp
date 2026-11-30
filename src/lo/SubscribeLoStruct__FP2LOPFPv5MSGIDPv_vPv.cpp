#include "cref.h"
struct CPair { int pad0; int pad4; CRef ref; };
extern "C" void CRef_CopyConstruct(CRef *, CRef *);
extern "C" CRef *SubscribeLoStruct__FP2LOPFPv5MSGIDPv_vPv(CRef *prefReturn, int carg, CRef *aref)
{
    CRef_CopyConstruct(prefReturn, &aref->m_tag.m_ppair->ref);
    return prefReturn;
}
