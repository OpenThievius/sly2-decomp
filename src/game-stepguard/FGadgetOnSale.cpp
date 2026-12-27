// SPDX-License-Identifier: GPL-3.0-or-later
#include "shopmenu.h"
extern "C" {
int NEpisodeBest(void);
extern GADGETDEF D_002BCD00[];

int FGadgetOnSale(int gadget) {
    GADGETDEF *pgadgetdef = &D_002BCD00[gadget];
    if (pgadgetdef->episodeMin == -1) {
        return 0;
    }
    return NEpisodeBest() >= pgadgetdef->episodeMin;
}
}
