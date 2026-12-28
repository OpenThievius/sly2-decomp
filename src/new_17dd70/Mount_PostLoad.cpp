// SPDX-License-Identifier: GPL-3.0-or-later
#include "mount.h"
#include "xf.h"
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
struct SOHIT;
void SoHit_PostLoad(SOHIT *psohit);
struct LO;
struct ANIMENTRY;
void ResolveAnimEntryOids(struct LO *ploContext, s32 centry, struct ANIMENTRY *aentry);
void Mount_BindRecords(MOUNT *pmount);

void Mount_PostLoad(MOUNT *pmount) {
    SoHit_PostLoad(pmount);
    pmount->SetPlayable(0);
    SetXfKind(pmount, pmount->pxfLinear, 2);
    SetXfKind(pmount, pmount->pxfAngular, 2);
    Mount_BindRecords(pmount);
    ResolveAnimEntryOids(pmount, 5, pmount->aentry);
}
}
