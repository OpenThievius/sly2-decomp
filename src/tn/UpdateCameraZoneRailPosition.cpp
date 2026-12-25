// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cplcy.h"
#include "tn.h"
#include "ps2inline.h"
#include "vu0inline.h"

#define TWO_PI 6.2831855f

struct CPDEFI;
struct TNFN;
void GetTnfnNose__FP4TNFNP6CPDEFIP6VECTORP2TN(TNFN *, CPDEFI *, VECTOR *, TN *);
extern "C" void FindCrvClosestPointFromS(void *, QW, float, int, int, int, int, float *);
extern "C" QW ConvertAloPos(void *, TN *, QW);
extern "C" float atan2f(float, float);

// Finds the point of the tunnel closest to the camera's nose: along its curve, or around the fake cylinder.
extern "C" void UpdateCameraZoneRailPosition(CPTN *pcptn, CPDEFI *pcpdefi)
{
    TN *ptn = pcptn->ptn;
    if (ptn) {
        if (ptn->pcrv || ptn->fFakeCylinder) {
            VECTOR posNose;
            GetTnfnNose__FP4TNFNP6CPDEFIP6VECTORP2TN(pcptn->ptnfn, pcpdefi, &posNose, 0);
            if (ptn->pcrv) {
                float *psClosest = &ptn->sClosest;
                float sClosest = ptn->sClosest;
                FindCrvClosestPointFromS(ptn->pcrv, *(QW *)&posNose, sClosest, 0, 0, 0, 0, psClosest);
            } else {
                QW local = ConvertAloPos(0, ptn, *(QW *)&posNose);
                QW delta = VectorSub(local, ptn->posFake);
                float angle = atan2f(LaneYInGeneralRegister(delta), LaneX(delta));
                if (angle < 0.0f)
                    angle += TWO_PI;
                ptn->sClosest = angle * ptn->sRadFake;
            }
        }
    }
}
