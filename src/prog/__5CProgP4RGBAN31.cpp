// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "rgba.h"
#include "cprog.h"
extern "C" {
CPROG *__5CProgP4RGBAN31(CPROG *prog, const RGBA *rgbaDone, const RGBA *rgbaMode0, const RGBA *rgbaMode1, const RGBA *rgbaMode2)
{
    prog->rgbaDone = *rgbaDone;
    prog->rgbaMode0 = *rgbaMode0;
    prog->rgbaMode1 = *rgbaMode1;
    prog->rgbaMode2 = *rgbaMode2;
    ClearProgress(prog);
    return prog;
}
}
