#include "cref.h"
#include "crefhelpers.h"
extern "C" CRef *RefOpIsNum(CRef *pref, int carg, CRef *aref, void *pframe)
{
    return SetBoolRef(pref, (unsigned)(aref[0].m_tagk-0x15)<2);
}
