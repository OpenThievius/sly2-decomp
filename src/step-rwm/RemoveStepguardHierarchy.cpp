// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "stepguard.h"
#include "goals.h"
#include "dl.h"
#include "clock.h"
extern SW g_sw;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
struct SO;
void RemoveSoHierarchy(SO *palo);

void RemoveStepguardHierarchy(STEPGUARD *pguard) {
    RemoveSoHierarchy(pguard);
    RemoveDlEntry(&g_sw.dlStepguard, pguard);
    pguard->field_0xFF8 = g_2dded0.t;
}

}
