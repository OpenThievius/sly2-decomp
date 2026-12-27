// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
extern "C" CRef CRef_RefCoerceS32(CRef *pref) {
    if (pref->m_tagk == TAGK_S32)
        return *pref;
    return CRef((s32)pref->m_tag.m_g, TAGK_S32);
}
