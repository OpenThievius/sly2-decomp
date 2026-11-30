// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
static inline CRef *SetIntRef(CRef *pref, int value)
{
    pref->m_tagk = TAGK_S32;
    pref->m_tag.m_n = value;
    return pref;
}
extern "C" CRef *func_00123688(CRef *pref, int carg, CRef *aref, void *pframe)
{
    return SetIntRef(pref, (int)(aref[0].m_tag.m_g + 1.0f));
}
