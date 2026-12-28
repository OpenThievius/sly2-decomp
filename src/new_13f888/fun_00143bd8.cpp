// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "sly2.h"
#include "cref.h"
#include "jt.h"
extern SW B_003DD490;
extern "C" {
CRef func_001D8A38(const char *first, ...);
extern char RO_002A4DB0[];
SAVEPATH *func_00143AF0(JT *self, int idLoot);
void GiveJtLoot(JT *pjt, int idLoot);
}
extern "C" void func_00143BD8(JT *jt)
{
    int id = func_001D8A38(jt->Slot103(), RO_002A4DB0, 0).m_tag.m_n;
    if (id != -1 && id != 0) {
        if (B_003DD490.loadreq.grf & 0x40)
            func_00143AF0(jt, id);
        else
            GiveJtLoot(jt, id);
    }
}
