// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "crefhelpers.h"
extern "C" CRef *RefOpIsSmp(CRef *pref, int carg, CRef *aref, void *pframe)
{
    return SetBoolRef(pref, aref[0].m_tagk == TAGK_Smp);
}
