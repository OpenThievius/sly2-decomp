// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "sly2.h"
#include "cref.h"
#include "jt.h"
extern SW g_sw;
extern "C" {
CRef GetSaveValueByName(const char *first, ...);
extern char RO_002A4DB0[];
SAVEPATH *SaveJtBootyLoot(JT *self, int idLoot);
void GiveJtLoot(JT *pjt, int idLoot);
}
extern "C" void GiveJtSavedLoot(JT *jt)
{
    int id = GetSaveValueByName(jt->Slot103(), RO_002A4DB0, 0).m_tag.m_n;
    if (id != -1 && id != 0) {
        if (g_sw.loadreq.grf & 0x40)
            SaveJtBootyLoot(jt, id);
        else
            GiveJtLoot(jt, id);
    }
}
