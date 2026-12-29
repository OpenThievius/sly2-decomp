#include "cref.h"
#include "crefhelpers.h"
extern "C" CRef *RefOpIsFloat(CRef *pref, int carg, CRef *aref, void *pframe)
{
    return SetBoolRef(pref, aref[0].m_tagk==TAGK_F32);
}
