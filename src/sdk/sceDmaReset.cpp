// SPDX-License-Identifier: GPL-3.0-or-later
#include "ee.h"
#include "dmaenv.h"
extern "C" {
void memclr(void* destination, int size);
int sceDmaPutEnv(DmaEnvironment* environment);
extern const int D_002AB380[10];
extern volatile int* g_apdmachanRegisters[]; // volatile-ok: DMA channel register blocks (0x10008000-0x1000D400)

int sceDmaReset(int mode) {
    DmaEnvironment environment;
    int previousEnable = EE_REGISTER(volatile int, 0x1000E000) & 1;

    for (int channelIndex = 0; channelIndex < 10; channelIndex++) {
        if (D_002AB380[channelIndex] != 0) {
            volatile int* channel = g_apdmachanRegisters[channelIndex]; // volatile-ok: one DMA channel register block
            channel[0x80 / 4] = 0;
            channel[0x00 / 4] = 0;
            channel[0x30 / 4] = 0;
            channel[0x10 / 4] = 0;
            channel[0x50 / 4] = 0;
            channel[0x40 / 4] = 0;
        }
    }
    EE_REGISTER(volatile int, 0x1000E010) = 0xFF1F;
    EE_REGISTER(int, 0x1000E010) = EE_REGISTER(volatile int, 0x1000E010) & 0xFF1F0000;
    memclr(&environment, sizeof(DmaEnvironment));
    sceDmaPutEnv(&environment);
    if (mode == 1) {
        EE_REGISTER(volatile int, 0x1000E000) |= 1;
    }
    return previousEnable;
}
}
