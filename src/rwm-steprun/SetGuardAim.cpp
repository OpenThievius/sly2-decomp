// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "xf.h"
#include "stepguard.h"
extern "C" { extern QW g_2a2dd0; void ReleaseAct(void *); void *CreateXfAct1(void *, void *, int, int, int, QW); }
extern "C" void SetGuardAim(STEPGUARD *pguard, XF *paim, XF *pxfLookFrom, QW vecLook)
{
    if (pguard->paim != 0) {
        ReleaseAct(&pguard->pact);
        pguard->pact = 0;
        pguard->paim = 0;
    }
    pguard->paim = paim;
    if (paim != 0 && paim->pxfParent != 0) {
        void *pact = CreateXfAct1(pguard, paim->pxfParent, 5, 8, 3, g_2a2dd0);
        pguard->pact = pact;
        pguard->field_0xF10 = pxfLookFrom;
        pguard->vecLook = vecLook;
    }
}
