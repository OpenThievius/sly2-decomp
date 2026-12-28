// SPDX-License-Identifier: GPL-3.0-or-later
#include "ee.h"
#include "interrupts.h"
extern "C" {
void func_00239AC0(int value);
void func_00239CD8(u64 now);
int func_0023A1D0(void);
int func_00239C40(void) {
    int wasEnabled = DIntr();
    unsigned status = EE_REGISTER(volatile unsigned, 0x10001010);
    if (status & 0x80) {
        if (wasEnabled) {
            EIntr();
        }
        return 1;
    }
    func_00239AC0((status & 0xFFFFF3FF) | 0x80);
    func_00239CD8(func_0023A1D0());
    if (wasEnabled) {
        EIntr();
    }
    return 0;
}
}
