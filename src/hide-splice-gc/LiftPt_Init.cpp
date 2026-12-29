// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"
extern "C" {
void AttachPt_Init(struct ATTACHPT *);

void LiftPt_Init(struct LIFTPT *lift) {
    AttachPt_Init(&lift->attachpt);
    lift->aref[0].oid = -1;
    lift->aref[1].oid = -1;
    lift->aref[2].oid = -1;
    lift->oidLast = -1;
    lift->attachpt.member.field_0x10 = -1;
    lift->attachpt.member.field_0x1C = 4;
}
}
