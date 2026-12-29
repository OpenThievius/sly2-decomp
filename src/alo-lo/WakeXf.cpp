// SPDX-License-Identifier: GPL-3.0-or-later
#include "alo.h"
#include "xf.h"

extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" void WakeXf(SO *pso, XF *pxf)
{
    switch (pxf->kind) {
    case 6:
    case 10:
        SetXfKind(pso, pxf, 7);
        break;
    case 12:
        SetXfKind(pso, pxf, 11);
        break;
    case 19:
        SetXfKind(pso, pxf, 18);
        break;
    case 3:
        SetXfKind(pso, pxf, 1);
        break;
    }
}
