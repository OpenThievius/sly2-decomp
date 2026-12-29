/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "slotheaps.h"
#include "sw.h"
extern SW g_sw;
extern "C" {
void FreeAct(void *pact) {
    FreeSlotheapPv(&g_sw.slotheapAct, pact);
}
}
