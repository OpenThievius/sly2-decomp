// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "stepguard.h"
#include "goals.h"
#include "dl.h"
extern SW g_sw;
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
struct SO;
void AddSoHierarchy(SO *self);
extern f32 RO_002A8868;

void AddStepguardHierarchy(STEPGUARD *pguard) {
    AddSoHierarchy(pguard);
    AppendDlEntry(&g_sw.dlStepguard, pguard);
    pguard->field_0xFF8 = RO_002A8868;
}

}
