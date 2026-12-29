// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "splicenodes.h"
/* From a frame with one parent, climbs through first parents to the top frame of the splice block entry (CFrame::fBlockEntry,
   RunSpliceBlockEntry) and looks the symbol up from that frame's parent. */
extern "C" CRef RefOpFindCallerBinding(int carg, CRef *aref, CFrame *pframe)
{
    if (pframe != 0 && pframe->cpframeParent == 1) {
        CFrame *pframeCur = pframe;
        while (pframeCur->fBlockEntry == 0) {
            pframeCur = pframeCur->apframeParent[0];
            if (pframeCur == 0 || pframeCur->cpframeParent != 1)
                goto fail;
        }
        CRef *pref = pframeCur->apframeParent[0]->PrefFindBinding(aref[0].m_tag.m_symid, 1);
        if (pref != 0)
            return *pref;
    }
fail:
    return CRef(0x86, TAGK_Bifk);
}
