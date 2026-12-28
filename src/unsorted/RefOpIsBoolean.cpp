#include "cref.h"
#include "crefhelpers.h"
extern "C" CRef *RefOpIsBoolean(CRef *pref, int carg, CRef *aref, void *pframe)
{
    return SetBoolRef(pref, aref[0].m_tagk==TAGK_Bool);
}
