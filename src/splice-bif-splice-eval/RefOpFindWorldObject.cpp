// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "sw.h"
extern SW B_003DD490;

extern "C" CRef RefOpFindWorldObject()
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    ref.SetBasic((BASIC *)&B_003DD490);
    return ref;
}
