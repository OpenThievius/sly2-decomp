// SPDX-License-Identifier: GPL-3.0-or-later
#include "subtitle.h"

extern "C" Color4 func_002275B8(int colorKind);
extern "C" void func_00227788(SUBTITLE *psubtitle);

extern "C" void func_00227728(SUBTITLE *psubtitle, int sid, int colorKind) {
    func_00227788(psubtitle);
    psubtitle->sid = sid;
    psubtitle->color = func_002275B8(colorKind);
}
