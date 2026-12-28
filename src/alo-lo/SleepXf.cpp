/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
struct ALO;
#include "xf.h"
struct SO;
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" void SleepXf(ALO *palo, XF *pxf)
{
    switch (pxf->kind) {
    case 7:
    case 9:
        if (pxf->sub == 2)
            SetXfKind((SO *)palo, pxf, 10);
        else if (pxf->sub == 1)
            SetXfKind((SO *)palo, pxf, 6);
        break;
    case 11:
        if (pxf->sub == 2)
            SetXfKind((SO *)palo, pxf, 12);
        break;
    case 18:
        if (pxf->sub == 2)
            SetXfKind((SO *)palo, pxf, 19);
        break;
    case 1:
        SetXfKind((SO *)palo, pxf, 3);
        break;
    }
}
