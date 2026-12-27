#include "cref.h"
struct CFrame;
extern "C" void SetGadgetAcquired(int gadget, int acquired);
extern "C" CRef RefOpSetPukAcquired(int carg, CRef *aref, CFrame *pframe)
{
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetGadgetAcquired(aref[0].m_tag.m_n, aref[1].m_tag.m_n);
    return ref;
}
