// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "alo.h"
#include "xf.h"

extern "C" void ResetXfTimeRange(void *palo, XF *pxf);
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);

extern "C" void RefreshXfActSegment(ALO *palo, XF *pxf) {
    float value = *pxf->ptMin;
    if (value < pxf->tMin || pxf->tMax < value || pxf->sub >= 3) {
        ACT *pact = pxf->pactFirst;
        if (pact != 0) {
            CallActSlot4(pact);
            switch (pxf->kind) {
            case 10:
                if ((unsigned short)pxf->sub - 3U >= 2U) {
                    if (pxf->sub != 2)
                        SetXfKind(palo, pxf, 6);
                    break;
                }
                SetXfKind(palo, pxf, 7);
                break;
            case 6:
                if ((unsigned short)pxf->sub - 3U < 2U)
                    SetXfKind(palo, pxf, 7);
                break;
            case 19:
                if (pxf->sub != 2)
                    SetXfKind(palo, pxf, 18);
                break;
            case 12:
                if (pxf->sub != 2)
                    SetXfKind(palo, pxf, 11);
                break;
            }
        } else {
            pxf->sub = 0;
            ResetXfTimeRange(palo, pxf);
            SetXfKind(palo, pxf, 0);
        }
    }
}
