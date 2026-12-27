#include "cref.h"
#include "game_stepguard_api.h"
struct CFrame;
extern "C" CRef RefOpSetPukAcquired(int carg, CRef *aref, CFrame *pframe)
{
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetGadgetAcquired(aref[0].m_tag.m_n, aref[1].m_tag.m_n);
    return ref;
}
