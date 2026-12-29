/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
extern "C" {
int WaitSema(int);
void func_00237AF8();
extern s32 g_idSemaSceFs;
s32 _sceFsWaitS(int request) {
    func_00237AF8();
    WaitSema(g_idSemaSceFs);
    return 0;
}
}
