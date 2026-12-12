// SPDX-License-Identifier: GPL-3.0-or-later
struct SAVEPATH { int c; short *as; };
#include "alloc.h"
#include "timedcall.h"
extern "C" void *PvAllocStackImpl__Fi(ALLOCREQ *);
extern "C" void ConvertListToSavePath(CPair *plist, SAVEPATH *ppath)
{
    ppath->c = 0;
    ppath->as = 0;
    CPair *ppair = plist;
    for (; ppair != 0; ppair = ppair->next) {
        ppath->c = ppath->c + 1;
    }
    ALLOCREQ req;
    if (ppath->c == 0) {
        return;
    }
    req.cb = ppath->c << 1;
    req.cbAlign = 0x10;
    ppath->as = (short *)PvAllocStackImpl__Fi(&req);
    int index = 0;
    for (ppair = plist; ppair != 0; ppair = ppair->next) {
        if (ppair->ref.m_tagk == 0x15 || ppair->ref.m_tagk == 0x18) {
            int value = ppair->ref.m_tag.m_n;
            ppath->as[index] = value;
        }
        index++;
    }
}
