/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "rogwindow.h"
extern SW B_003DD490;
extern "C" {

struct VIFS;
void func_0016E1A8(struct VIFS *pvifs, s32 arg1, s32 arg2);
void func_001BE6F0(struct ROGWINDOW *pwindow, struct VIFS *pvifs);

void func_001BE9E8(struct VIFS *pvifs, s32 arg1, s32 arg2) {
    func_001BE6F0(&B_003DD490.arogwindow[1], pvifs);
    func_0016E1A8(pvifs, arg1, arg2);
}
}
