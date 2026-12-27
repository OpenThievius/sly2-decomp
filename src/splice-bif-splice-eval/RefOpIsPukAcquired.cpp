#include "cref.h"
struct CFrame;
extern "C" int FGadgetAcquired(int gadget);
extern "C" CRef *SetScriptValueBool(CRef *, int);
extern "C" CRef RefOpIsPukAcquired(int carg, CRef *aref, CFrame *pframe)
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    SetScriptValueBool(&ref, FGadgetAcquired(aref[0].m_tag.m_n) != 0);
    return ref;
}
