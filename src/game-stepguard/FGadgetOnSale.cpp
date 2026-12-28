// SPDX-License-Identifier: GPL-3.0-or-later
#include "shopmenu.h"
extern "C" {
int NEpisodeBest(void);
extern GADGETDEF g_agadgetdef[];

int FGadgetOnSale(int gadget) {
    GADGETDEF *pgadgetdef = &g_agadgetdef[gadget];
    if (pgadgetdef->episodeMin == -1) {
        return 0;
    }
    return NEpisodeBest() >= pgadgetdef->episodeMin;
}
}
