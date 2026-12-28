// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "jt.h"
#include "gadgetlist.h"

extern "C" {
extern SW g_sw;
PO *PpoSwFocusBase(SW *);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
char *PchzStringFromId(SW *psw, int id);
char *strcpy(char *destination, const char *source);
}

extern "C" void BindTextReconTargetName(char *pchzDest, int igadget) {
    JT *pjt = (JT *)PpoSwFocusBase(&g_sw);
    if (pjt == 0 || FIsBasicDerivedFrom(pjt, CID_JT) == 0)
        return;
    GADGETLIST *pgadgets = pjt->pgadgetlist;
    if (pgadgets == 0 || igadget >= pgadgets->count)
        return;
    strcpy(pchzDest, PchzStringFromId(&g_sw, pgadgets->apentry[igadget]->stringId));
}
