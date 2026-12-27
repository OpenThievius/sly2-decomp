/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "slotheaps.h"
#include "sw.h"
extern SW B_003DD490;
extern "C" {
void FreeAct(void *pact) {
    FreeSlotheapPv(&B_003DD490.slotheapAct, pact);
}
}
