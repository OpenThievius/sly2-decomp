// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "stepguard.h"
#include "goals.h"
#include "dl.h"
#include "clock.h"
extern SW B_003DD490;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
struct SO;
void func_001F3E00(SO *palo);

void RemoveStepguardHierarchy(STEPGUARD *pguard) {
    func_001F3E00(pguard);
    RemoveDlEntry(&B_003DD490.dlStepguard, pguard);
    pguard->field_0xFF8 = g_2dded0.t;
}

}
