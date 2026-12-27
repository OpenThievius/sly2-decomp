// SPDX-License-Identifier: GPL-3.0-or-later
#include "bis.h"

extern "C" {
extern int B_003E1C30;
extern int B_003E1C54;
extern int B_003E1C58;

void func_0020F5D0(int fLoad, BufferedStream *pbis) {
    int cb = pbis->ReadS32();
    int version = pbis->ReadS32();
    B_003E1C30 = cb;
    if (version != B_003E1C58)
        fLoad = 1;
    B_003E1C54 = fLoad;
    B_003E1C58 = version;
}
}
