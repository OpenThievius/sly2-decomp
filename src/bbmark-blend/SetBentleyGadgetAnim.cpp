// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
extern "C" void RetractSmaRef(struct SMA **ppsma);
extern "C" void ApplyAsegToHandle(void *, void *, int, void *, float, float);

static inline void ClearVectorXyz(VECTOR *pv)
{
    pv->z = 0.0f;
    pv->y = 0.0f;
    pv->x = 0.0f;
}

void SetBentleyGadgetAnim(BENTLEY *pbentley, int gadgets)
{
    if (gadgets == pbentley->field_0x16B0)
        return;
    pbentley->field_0x16B0 = gadgets;
    void *paseg = 0;
    int grfapl = 1;
    switch (gadgets) {
    case 0:
        paseg = pbentley->pasegGadget0;
        ClearVectorXyz((VECTOR *)&pbentley->velGoal);
        break;
    case 1:
        paseg = pbentley->pasegBlendB;
        grfapl = 9;
        break;
    case 2:
        paseg = pbentley->pasegGadget2;
        if (paseg == 0)
            paseg = pbentley->aentryBlendB[7].paseg;
        grfapl = 9;
        break;
    }
    RetractSmaRef((struct SMA **)&pbentley->field_0x1034);
    ApplyAsegToHandle(paseg, pbentley, grfapl, &pbentley->field_0x1030, 0.0f, 1.0f);
    pbentley->Slot90();
}
