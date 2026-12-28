// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"

extern "C" void SetAmbGrf(AMB *pamb, int grfMask, int grfValue);

struct AMBHOLD {
    AMB *pamb;
    AMBHOLD(AMB *target) { pamb = target; pamb->AddRef(); }
    ~AMBHOLD() { pamb->Release(); }
};

extern "C" void UpdateAmb(AMB *pamb)
{
    AMBHOLD ref(pamb);
    if (pamb->grf & AMB_GRF_POSITIONAL)
        pamb->Slot16();
    else
        pamb->volAudible = pamb->volume;
    u16 grf = pamb->grf;
    if (grf & AMB_GRF_START) {
        pamb->Slot9();
        if (pamb->Slot8() == 1)
            SetAmbGrf(pamb, 0x400, 0x400);
    } else if (pamb->voice != 0) {
        if (grf & AMB_GRF_STOP) {
            pamb->Slot10();
            pamb->voice = 0;
            SetAmbGrf(pamb, AMB_GRF_ALL & ~AMB_GRF_POSITIONAL, 0);
        } else {
            if (grf & 0x1C00)
                pamb->Slot14();
            if (pamb->fPending != 0)
                return;
            if (pamb->grf & AMB_GRF_PARAMS) {
                pamb->Slot13();
                SetAmbGrf(pamb, AMB_GRF_PARAMS, 0);
            }
            grf = pamb->grf;
            if (grf & AMB_GRF_PAUSE) {
                pamb->Slot11();
                SetAmbGrf(pamb, AMB_GRF_PAUSE, 0);
            } else if (grf & AMB_GRF_CONTINUE) {
                pamb->Slot12();
                SetAmbGrf(pamb, AMB_GRF_CONTINUE, 0);
            }
        }
    } else if (pamb->fPending == 0 && !(grf & AMB_GRF_POSITIONAL)) {
        SetAmbGrf(pamb, AMB_GRF_ALL, 0);
    }
}
