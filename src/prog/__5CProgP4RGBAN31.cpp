// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "rgba.h"
#include "cprog.h"
extern "C" {
CPROG *__5CProgP4RGBAN31(CPROG *prog, const RGBA *rgba0, const RGBA *rgba1, const RGBA *rgba2, const RGBA *rgba3)
{
    prog->rgbaDone = *rgba0;
    prog->rgbaMode0 = *rgba1;
    prog->rgbaMode1 = *rgba2;
    prog->rgbaMode2 = *rgba3;
    prog->field_0x0 = 0;
    prog->mode = 0;
    prog->remaining = 0;
    prog->total = 0;
    prog->max = 0;
    prog->field_0x10 = 0;
    return prog;
}
}
