// SPDX-License-Identifier: GPL-3.0-or-later
#include "xf.h"
/* Sets the transform's range to 0 to 1, read from the transform itself. */
extern "C" void ResetXfTimeRange(void *palo, XF *pxf)
{
    pxf->tMin = 0;
    pxf->tMax = 1.0f;
    pxf->ptMin = &pxf->tMin;
    pxf->ptMax = &pxf->tMax;
}
