// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "jt.h"
#include "gadgetlist.h"

extern "C" {
extern SW B_003DD490;
PO *PpoSwFocusBase(SW *);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
char *func_002026F8(GADGETLIST *);
char *func_00202730(GADGETLIST *);
char *strcpy(char *, const char *);
}

extern "C" void func_00211148(char *pchzDest, int igadget) {
    JT *pjt = (JT *)PpoSwFocusBase(&B_003DD490);
    if (pjt == 0 || FIsBasicDerivedFrom(pjt, CID_JT) == 0)
        return;
    const char *name = 0;
    GADGETLIST *pgadgets = pjt->pgadgetlist;
    if (pgadgets != 0) {
        if (igadget != 0) {
            if (igadget == 1)
                name = func_002026F8(pgadgets);
        } else
            name = func_00202730(pgadgets);
    }
    if (name != 0)
        strcpy(pchzDest, name);
}
