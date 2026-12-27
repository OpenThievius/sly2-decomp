// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "timedcall.h"
#include "savevars.h"
extern "C" void *AllocateBackMemory(ALLOCREQ *);
extern "C" void ConvertListToSavePath(CPair *plist, SAVEPATH *ppath)
{
    ppath->csym = 0;
    ppath->asymid = 0;
    CPair *ppair = plist;
    for (; ppair != 0; ppair = ppair->next) {
        ppath->csym += 1;
    }
    ALLOCREQ req;
    if (ppath->csym == 0) {
        return;
    }
    req.cb = ppath->csym * sizeof(u16);
    req.cbAlign = 0x10;
    ppath->asymid = (u16 *)AllocateBackMemory(&req);
    int isym = 0;
    for (ppair = plist; ppair != 0; ppair = ppair->next) {
        if (ppair->ref.m_tagk == TAGK_S32 || ppair->ref.m_tagk == TAGK_Symid) {
            int symid = ppair->ref.m_tag.m_n;
            ppath->asymid[isym] = symid;
        }
        isym++;
    }
}
