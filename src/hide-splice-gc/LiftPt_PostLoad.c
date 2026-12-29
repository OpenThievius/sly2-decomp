/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"


void *PloFindSwObject_thunk(void *, int, int, void *);
void AttachPt_PostLoad(struct LIFTPT *);
extern char g_sw[];

void LiftPt_PostLoad(struct LIFTPT *lift) {
    AttachPt_PostLoad(lift);
    lift->aref[0].plo = PloFindSwObject_thunk(g_sw, 4, lift->aref[0].oid, lift);
    lift->aref[1].plo = PloFindSwObject_thunk(g_sw, 4, lift->aref[1].oid, lift);
    lift->aref[2].plo = PloFindSwObject_thunk(g_sw, 4, lift->aref[2].oid, lift);
}
