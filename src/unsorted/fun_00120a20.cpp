// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" CRef func_00120A20(int carg, CRef *aref, CFrame *pframe)
{
    return CRef(aref->m_tagk == TAGK_Proc || aref->m_tagk == TAGK_Bifk, TAGK_Bool);
}
