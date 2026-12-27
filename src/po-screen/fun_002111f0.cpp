// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "jt.h"
#include "gadgetlist.h"

extern "C" {
extern SW B_003DD490;
PO *PpoSwFocusBase(SW *);
s32 FIsBasicDerivedFrom(BASIC *, s32);
const char *PchzStringFromId(SW *, s32);
char *strcpy(char *, const char *);
}

void func_002111F0(char *pchzDest, int igadget) {
    JT *pjt = (JT *)PpoSwFocusBase(&B_003DD490);
    if (pjt == 0 || FIsBasicDerivedFrom(pjt, CID_JT) == 0)
        return;
    GADGETLIST *pgadgets = pjt->pgadgetlist;
    if (pgadgets == 0 || igadget >= pgadgets->count)
        return;
    strcpy(pchzDest, PchzStringFromId(&B_003DD490, pgadgets->apentry[igadget]->stringId));
}
