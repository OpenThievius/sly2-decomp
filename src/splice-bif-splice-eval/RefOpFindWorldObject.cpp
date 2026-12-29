// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "sw.h"
extern SW g_sw;

extern "C" CRef RefOpFindWorldObject()
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    ref.SetBasic((BASIC *)&g_sw);
    return ref;
}
