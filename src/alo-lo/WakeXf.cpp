// SPDX-License-Identifier: GPL-3.0-or-later
#include "alo.h"
#include "xf.h"

extern "C" void SetXfKind(ALO *, XF *, int);
extern "C" void WakeXf(ALO *palo, XF *pxf)
{
    switch (pxf->kind) {
    case 6:
    case 10:
        SetXfKind(palo, pxf, 7);
        break;
    case 12:
        SetXfKind(palo, pxf, 11);
        break;
    case 19:
        SetXfKind(palo, pxf, 18);
        break;
    case 3:
        SetXfKind(palo, pxf, 1);
        break;
    }
}
