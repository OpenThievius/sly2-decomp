// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "jt.h"
#include "gadgetlist.h"

extern "C" {
extern SW g_sw;
PO *PpoSwFocusBase(SW *);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
char *PchzReconPrompt(GADGETLIST *);
char *PchzReconName(GADGETLIST *);
char *strcpy(char *, const char *);
}

extern "C" void BindTextReconString(char *pchzDest, int igadget) {
    JT *pjt = (JT *)PpoSwFocusBase(&g_sw);
    if (pjt == 0 || FIsBasicDerivedFrom(pjt, CID_JT) == 0)
        return;
    const char *name = 0;
    GADGETLIST *pgadgets = pjt->pgadgetlist;
    if (pgadgets != 0) {
        if (igadget != 0) {
            if (igadget == 1)
                name = PchzReconPrompt(pgadgets);
        } else
            name = PchzReconName(pgadgets);
    }
    if (name != 0)
        strcpy(pchzDest, name);
}
