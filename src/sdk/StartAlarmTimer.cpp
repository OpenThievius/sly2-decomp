// SPDX-License-Identifier: GPL-3.0-or-later
#include "ee.h"
#include "interrupts.h"
extern "C" {
void SetT2Mode(int value);
void SetNextTimerCompare(u64 now);
int func_0023A1D0(void);
int StartAlarmTimer(void) {
    int wasEnabled = DIntr();
    unsigned status = EE_REGISTER(volatile unsigned, 0x10001010);
    if (status & 0x80) {
        if (wasEnabled) {
            EIntr();
        }
        return 1;
    }
    SetT2Mode((status & 0xFFFFF3FF) | 0x80);
    SetNextTimerCompare(func_0023A1D0());
    if (wasEnabled) {
        EIntr();
    }
    return 0;
}
}
