#include "cref.h"
#include "crefhelpers.h"
extern "C" CRef *RefOpIntEqual(CRef *pref, int carg, CRef *aref, void *pframe)
{
    return SetBoolRef(pref, aref[0].m_tag.m_n==aref[1].m_tag.m_n);
}
