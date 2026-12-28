// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "stepguard.h"
#include "goals.h"
#include "dl.h"
extern SW B_003DD490;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
struct SO;
void func_001F3EA8(SO *self);
extern f32 RO_002A8868;

void AddStepguardHierarchy(STEPGUARD *pguard) {
    func_001F3EA8(pguard);
    AppendDlEntry(&B_003DD490.dlStepguard, pguard);
    pguard->field_0xFF8 = RO_002A8868;
}

}
