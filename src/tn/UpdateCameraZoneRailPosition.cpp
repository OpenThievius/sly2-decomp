// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cplcy.h"
#include "tn.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CONSTR;
struct CRV;

#define TWO_PI 6.2831855f

struct CPDEFI;
struct TNFN;
void GetTnfnNose__FP4TNFNP6CPDEFIP6VECTORP2TN(TNFN *, CPDEFI *, VECTOR *, TN *);
extern "C" void FindCrvClosestPointFromS(CRV *pcrv, QW pos, float s, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
struct LO;
extern "C" QW ConvertAloPos(LO *from, LO *to, QW position);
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
                FindCrvClosestPointFromS(ptn->pcrv, *(QW *)&posNose, ptn->sClosest, 0, 0, 0, 0, &ptn->sClosest);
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
