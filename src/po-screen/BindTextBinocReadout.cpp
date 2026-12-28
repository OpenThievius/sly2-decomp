/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "sw.h"
#include "jt.h"
#include "sly.h"
#include "murray.h"
#include "bentley.h"
extern "C" {
extern SW B_003DD490;
extern const char RO_STR_002A8AB8[];
extern const char RO_STR_002A8AC0[];
extern const char RO_STR_002A8AC8[];
extern const char RO_STR_002A8AD0[];
extern const char RO_STR_002A8AD8[];
extern float g_2de3b8;
extern float g_2de514;
struct PO;
PO *PpoSwFocusBase(SW *psw);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int sprintf(char *, const char *, ...);
double fptodp(float);
}

extern "C" void BindTextBinocReadout(char *pchzDest)
{
    JT *pjt = (JT *)PpoSwFocusBase(&B_003DD490);
    if (pjt == 0)
        return;
    if (FIsBasicDerivedFrom(pjt, CID_JT) == 0)
        return;
    float gZoom;
    switch (pjt->binocPhase) {
    case 0:
        gZoom = g_2de3b8 * pjt->field_0xF3C;
        break;
    case 1:
        gZoom = g_2de514 * pjt->field_0xF3C;
        break;
    }
    if (FIsBasicDerivedFrom(pjt, CID_SLY) != 0) {
        sprintf(pchzDest, RO_STR_002A8AB8, (int)gZoom);
    } else if (FIsBasicDerivedFrom(pjt, CID_BENTLEY) != 0) {
        sprintf(pchzDest, RO_STR_002A8AC0, fptodp(gZoom));
    } else if (FIsBasicDerivedFrom(pjt, CID_MURRAY) != 0) {
        int nZoom = (int)gZoom;
        if (nZoom < 4)
            sprintf(pchzDest, RO_STR_002A8AC8);
        else if (nZoom < 8)
            sprintf(pchzDest, RO_STR_002A8AD0);
        else
            sprintf(pchzDest, RO_STR_002A8AD8);
    }
}
