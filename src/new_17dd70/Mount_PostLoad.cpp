// SPDX-License-Identifier: GPL-3.0-or-later
#include "mount.h"
#include "xf.h"
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
struct SOHIT;
void func_0017F138(SOHIT *psohit);
struct LO;
struct ANIMENTRY;
void func_0017F408(struct LO *ploContext, s32 centry, struct ANIMENTRY *aentry);
void func_0017F770(MOUNT *pmount);

void Mount_PostLoad(MOUNT *pmount) {
    func_0017F138(pmount);
    pmount->SetPlayable(0);
    SetXfKind(pmount, pmount->pxfLinear, 2);
    SetXfKind(pmount, pmount->pxfAngular, 2);
    func_0017F770(pmount);
    func_0017F408(pmount, 5, pmount->aentry);
}
}
