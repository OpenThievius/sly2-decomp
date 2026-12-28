// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "lo.h"
#include "sly2.h"
struct LM;
extern "C" {
void StopAmb(AMB *, float);
}
extern "C" QW ConvertAloPos(LO *from, LO *to, QW position);
extern "C" void CalculateVolPan(AMB *pamb, QW pos, LM *plm, float *pvol, int *pdeg);
extern "C" void SetAmbPan(AMB *, int);
extern "C" void SetAmbGrf(AMB *, int, int);
extern "C" void UpdateAmbPositional(AMB *pamb)
{
    LO *palo = pamb->palo;
    if (palo != 0 && ((palo->grfo >> 60) & 1) == 0) {
        StopAmb(pamb, 0.0f);
        return;
    }
    QW world = ConvertAloPos(pamb->palo, 0, pamb->pos);
    float falloff;
    int degrees;
    CalculateVolPan(pamb, world, (LM *)&pamb->lmMin, &falloff, &degrees);
    float audible = pamb->volume * falloff;
    if ((int)(audible * AMB_VOLUME_STEPS) != (int)(pamb->volAudible * AMB_VOLUME_STEPS)) {
        if (pamb->volAudible == 0.0f) {
            pamb->Slot15(0);
        } else if (audible == 0.0f) {
            pamb->Slot15(1);
        }
        pamb->volAudible = audible;
        SetAmbGrf(pamb, AMB_GRF_VOLUME, AMB_GRF_VOLUME);
    }
    SetAmbPan(pamb, degrees);
}
