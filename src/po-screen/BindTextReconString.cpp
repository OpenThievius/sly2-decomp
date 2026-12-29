// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "jt.h"
#include "recon.h"

extern "C" {
extern SW g_sw;
PO *PpoSwFocusBase(SW *);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
char *PchzReconPrompt(BINOCRECON *);
char *PchzReconName(BINOCRECON *);
char *strcpy(char *, const char *);
}

extern "C" void BindTextReconString(char *pchzDest, int istring) {
    JT *pjt = (JT *)PpoSwFocusBase(&g_sw);
    if (pjt == 0 || FIsBasicDerivedFrom(pjt, CID_JT) == 0)
        return;
    const char *name = 0;
    BINOCRECON *pbinocrecon = pjt->pbinocrecon;
    if (pbinocrecon != 0) {
        if (istring != 0) {
            if (istring == 1)
                name = PchzReconPrompt(pbinocrecon);
        } else
            name = PchzReconName(pbinocrecon);
    }
    if (name != 0)
        strcpy(pchzDest, name);
}
