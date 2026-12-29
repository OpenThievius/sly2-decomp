// SPDX-License-Identifier: GPL-3.0-or-later
#include "dmachannel.h"
extern "C" {
extern DMACHANNEL *g_apdmachanRegisters[];
DMACHANNEL *sceDmaGetChan(unsigned int index) {
    if (index < 10U) {
        return g_apdmachanRegisters[index];
    }
    return 0;
}
}
