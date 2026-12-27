/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
extern SW B_003DD490;
extern "C" {
struct SLOTHEAP;

void FreeSlotheapPv(struct SLOTHEAP *, void *);

void FreeAct(void *pact) {
    FreeSlotheapPv(&B_003DD490.slotheapAct, pact);
}
}
