// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "clock.h"
#include "cm.h"
#include "tn.h"
#include "tnfn.h"


extern "C" {
void ActivateCplcy(CPLCY *pcplcy, SO *pso, void *pv); /* CPLCY::Activate (slot 2); the base does not read pv */
void UpdateStepXfWorld__FP4STEP(TNFN *ptnfn);
void GetCmCpdefi__FP2CMP2SOfP6CPDEFI(CM *pcm, SO *pso, CPDEFI *pcpdefi);
void GetTnfnNose__FP4TNFNP6CPDEFIP6VECTORP2TN(TNFN *ptnfn, CPDEFI *pcpdefi, QW *pposNose, TN *ptn);
int FIsBasicDerivedFrom(void *pbasic, int cid);
int FIsCidDerivedFrom(int cid, int cidBase);
void FindCrvClosestPointAll(void *pcrv, QW pos, int arg2, QW *pposClosest, int arg4, int arg5, float *psClosest);
void UpdateCameraZoneRailPosition(CPTN *pcptn, CPDEFI *pcpdefi);
void ConvertOffsetToSpherical(QW vector, float *pradPan, float *pradTilt, float *psRadius);
QW ComputeDirectionFromAngles(float radPan, float radTilt, float sRadius);
void SetResetFlag__FP2CM(CM *pcm);
extern TNFN D_002C4120; /* the steering used without a tunnel */
extern float D_FLT_002C41DC;
}

/* Makes the tunnel policy current (CPLCY slot 2): picks the camera step of the most derived class that fits the focus, places the
   closest point of the tunnel, then derives the eye from the camera's position about the nose. */
extern "C" void ActivateFollowCameraController(CPTN *pcptn, SO *pso, TN *ptn)
{
    CPDEFI cpdefi;
    QW posNose;
    QW posClosest;
    ActivateCplcy(pcptn, pso, ptn);
    pcptn->ptn = ptn;
    if (ptn == 0) {
        pcptn->ptnfn = &D_002C4120;
    } else {
        TNFN *ptnfnBest = (TNFN *)ptn->pstep;
        for (int itnfn = 1; itnfn < pcptn->ptn->cstep; itnfn++) {
            TNFN *ptnfn = &((TNFN *)pcptn->ptn->pstep)[itnfn];
            if (FIsBasicDerivedFrom(pso, ptnfn->cid)) {
                if (FIsCidDerivedFrom(ptnfn->cid, ptnfnBest->cid))
                    ptnfnBest = ptnfn;
            }
        }
        pcptn->ptnfn = ptnfnBest;
    }
    pcptn->fReset = 1;
    UpdateStepXfWorld__FP4STEP(pcptn->ptnfn);
    GetCmCpdefi__FP2CMP2SOfP6CPDEFI(&B_002DDF40, pso, &cpdefi);
    GetTnfnNose__FP4TNFNP6CPDEFIP6VECTORP2TN(pcptn->ptnfn, &cpdefi, &posNose, 0);
    TN *ptnNow = pcptn->ptn;
    if (ptnNow) {
        if (ptnNow->pcrv) {
            FindCrvClosestPointAll(ptnNow->pcrv, posNose, 0, &posClosest, 0, 0, &ptnNow->sClosest);
        } else if (ptnNow->fFakeCylinder) {
            UpdateCameraZoneRailPosition(pcptn, &cpdefi);
        }
        GetTnfnNose__FP4TNFNP6CPDEFIP6VECTORP2TN(pcptn->ptnfn, &cpdefi, &posNose, pcptn->ptn);
    }
    const QW &dposNose = B_002DDF40.field_0x2E0;
    const QW &posCamera = B_002DDF40.mat.row[3];
    QW posCenter = VectorAdd(posNose, dposNose);
    ConvertOffsetToSpherical(VectorSub(posCamera, posCenter), &pcptn->pan, &pcptn->tilt, &pcptn->rad);
    pcptn->rad -= B_002DDF40.sNearClip;
    pcptn->posEye = VectorAdd(posCenter, ComputeDirectionFromAngles(pcptn->pan, pcptn->tilt, pcptn->rad));
    pcptn->dradSpring = pcptn->ptnfn->panLook;
    pcptn->ftnd = 0;
    if (pcptn->ptn) {
        if (pcptn->ptn->fCut)
            SetResetFlag__FP2CM(&B_002DDF40);
    }
    pcptn->tClear = g_2dded0.t;
    TN *ptnview = pcptn->ptn;
    pcptn->tCut = g_2dded0.t;
    pcptn->tManual = g_2dded0.t - D_FLT_002C41DC;
    pcptn->fLocked = 0;
    if (ptnview) {
        float radFov = ptnview->radFov;
        if (radFov != 0.0f)
            B_002DDF40.radFovTarget = radFov;
    }
}
