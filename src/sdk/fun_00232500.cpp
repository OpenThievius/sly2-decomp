#include "types.h"
// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" {
typedef void (*SndCommandCallback)(int, u64);
void func_00232520(int, int, int, int, int, int, SndCommandCallback, u64);
void func_00232500(int a0, int a1, int a2, int a3, int a4, int a5) {
    func_00232520(a0, a1, a2, a3, a4, a5, 0, 0);
}
}
