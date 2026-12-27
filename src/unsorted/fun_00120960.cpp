// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "splicebuiltins.h"
struct CFrame;
extern "C" CRef func_00120960(int carg, CRef *aref, CFrame *pframe)
{
    return CRef(aref->m_tagk == TAGK_Pair || aref->m_tagk == SCRIPT_TAG_EMPTY_LIST, TAGK_Bool);
}
