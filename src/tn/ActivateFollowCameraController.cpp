// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "clock.h"
#include "cm.h"
#include "tn.h"
#include "tnfn.h"
#include "cplcy.h"
#include "emitter_font_api.h"

extern "C" {
void ActivateCplcy(CPLCY *pcplcy, SO *pso, void *pv); // the base policy does not read pv
void UpdateStepXfWorld__FP4STEP(TNFN *ptnfn);
void GetCmCpdefi__FP2CMP2SOfP6CPDEFI(CM *pcm, SO *pso, CPDEFI *pcpdefi);
void GetTnfnNose__FP4TNFNP6CPDEFIP6VECTORP2TN(TNFN *ptnfn, CPDEFI *pcpdefi, QW *pposNose, TN *ptn);
int FIsBasicDerivedFrom(void *pbasic, int cid);
void FindCrvClosestPointAll(void *pcrv, QW pos, int arg2, QW *pposClosest, int arg4, int arg5, float *psClosest);
void ConvertOffsetToSpherical(QW vector, float *pradPan, float *pradTilt, float *psRadius);
QW ComputeDirectionFromAngles(float radPan, float radTilt, float sRadius);
void SetResetFlag__FP2CM(CM *pcm);
extern TNFN D_002C4120; /* the steering used without a tunnel */
extern float D_FLT_002C41DC;
}

/* Makes the tunnel policy current: picks the camera step of the most derived class that fits the focus, places the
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
        TNFN *pstepBest = (TNFN *)ptn->pstep;
        for (int istep = 1; istep < pcptn->ptn->cstep; istep++) {
            TNFN *pstep = &((TNFN *)pcptn->ptn->pstep)[istep];
            if (FIsBasicDerivedFrom(pso, pstep->cid)) {
                if (FIsCidDerivedFrom(pstep->cid, pstepBest->cid))
                    pstepBest = pstep;
            }
        }
        pcptn->ptnfn = pstepBest;
    }
    pcptn->fReset = 1;
    UpdateStepXfWorld__FP4STEP(pcptn->ptnfn);
    GetCmCpdefi__FP2CMP2SOfP6CPDEFI(&B_002DDF40, pso, &cpdefi);
    GetTnfnNose__FP4TNFNP6CPDEFIP6VECTORP2TN(pcptn->ptnfn, &cpdefi, &posNose, 0);
    if (pcptn->ptn) {
        if (pcptn->ptn->pcrv) {
            FindCrvClosestPointAll(pcptn->ptn->pcrv, posNose, 0, &posClosest, 0, 0, &pcptn->ptn->sClosest);
        } else if (pcptn->ptn->fFakeCylinder) {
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
    pcptn->ftnd = FTND_NONE;
    if (pcptn->ptn && pcptn->ptn->fCut)
        SetResetFlag__FP2CM(&B_002DDF40);
    pcptn->tClear = g_2dded0.t;
    pcptn->tCut = g_2dded0.t;
    pcptn->tManual = g_2dded0.t - D_FLT_002C41DC;
    pcptn->fLocked = 0;
    if (pcptn->ptn) {
        float radFov = pcptn->ptn->radFov;
        if (radFov != 0.0f)
            B_002DDF40.radFovTarget = radFov;
    }
}
