// SPDX-License-Identifier: GPL-3.0-or-later
#include "subtitle.h"

extern "C" Color4 func_002275B8(int colorKind);
extern "C" void func_00227788(SUBTITLE *psubtitle);

// Retail resets the psubtitle through func_00227788 (this still in $a0), then
// stores the selector, calls func_002275B8 with a stack temporary as the
// hidden return pointer and copies the four bytes into the psubtitle with
// lwl/lwr + swl/swr: the struct-return assignment below in source order.
extern "C" void func_00227728(SUBTITLE *psubtitle, int sid, int colorKind) {
    func_00227788(psubtitle);
    psubtitle->sid = sid;
    psubtitle->color = func_002275B8(colorKind);
}
