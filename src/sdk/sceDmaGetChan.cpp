// SPDX-License-Identifier: GPL-3.0-or-later
#include "dmachannel.h"
extern "C" {
extern DMACHANNEL *D_002C6710[];
DMACHANNEL *sceDmaGetChan(unsigned int index) {
    if (index < 10U) {
        return D_002C6710[index];
    }
    return 0;
}
}
