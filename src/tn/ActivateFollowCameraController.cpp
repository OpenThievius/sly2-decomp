// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "clock.h"
#include "cm.h"
#include "tn.h"

/* one 0x90-byte camera step of the tunnel: the object class it applies to and the word copied to the policy */
struct TNFN {
    /* 0x0 */ s32 cid;
    u8 unknown_0x4[0x58];
    /* 0x5C */ f32 field_0x5C;
    u8 unknown_0x60[0x30];
};

/* CPTN (cplcy.h) with the words of its unknown_0x18 that this function sets */
struct CPTNVIEW : CPLCY {
    /* 0x10 */ TN *ptn;
    /* 0x14 */ TNFN *ptnfn;
    /* 0x18 */ f32 radPan;    /* the spherical coordinates of the camera about the nose */
    /* 0x1C */ f32 radTilt;
    /* 0x20 */ f32 sRadius;
    /* 0x24 */ f32 dradSpring;
    u8 unknown_0x28[0xC];
    /* 0x34 */ s32 ftnd;      /* the view the camera took, 0 for none yet (UpdateCptn) */
    /* 0x38 */ s32 fReset;
    /* 0x3C */ s32 fLocked;
    u8 unknown_0x40[0x8];
    /* 0x48 */ f32 tManual;   /* the last time the player turned the camera */
    u8 unknown_0x4C[0x14];
    /* 0x60 */ f32 tCut;
    u8 unknown_0x64[0xC];
    /* 0x70 */ QW posEye;
    /* 0x80 */ f32 tClear;    /* the last time the focus was in sight (CheckFollowCameraTargetInSight) */
};

/* the words of TN's unknown_0x184 (tn.h) that this function reads */
struct TNVIEW {
    u8 unknown_0x0[0x184];
    /* 0x184 */ s32 fCut;   /* the camera cuts when the tunnel takes over */
    /* 0x188 */ f32 radFov; /* the camera's field of view in this tunnel, 0 for no change */
};

extern "C" {
void ActivateCplcy(CPLCY *pcplcy, SO *pso, void *pv); /* CPLCY::Activate (slot 2); the base does not read pv */
void UpdateStepXfWorld__FP4STEP(TNFN *ptnfn);
void GetCmCpdefi__FP2CMP2SOfP6CPDEFI(CM *pcm, SO *pso, CPDEFI *pcpdefi);
void GetTnfnNose__FP4TNFNP6CPDEFIP6VECTORP2TN(TNFN *ptnfn, CPDEFI *pcpdefi, QW *pposNose, TN *ptn);
int FIsBasicDerivedFrom(void *pbasic, int cid);
int FIsCidDerivedFrom(int cid, int cidBase);
void FindCrvClosestPointAll(void *pcrv, QW pos, int arg2, QW *pposClosest, int arg4, int arg5, float *psClosest);
void UpdateCameraZoneRailPosition(CPTNVIEW *pcptn, CPDEFI *pcpdefi);
void ConvertOffsetToSpherical(QW vector, float *pradPan, float *pradTilt, float *psRadius);
QW ComputeDirectionFromAngles(float radPan, float radTilt, float sRadius);
void SetResetFlag__FP2CM(CM *pcm);
extern TNFN D_002C4120; /* the steering used without a tunnel */
extern float D_FLT_002C41DC;
}

/* Makes the tunnel policy current (CPLCY slot 2): picks the camera step of the most derived class that fits the focus, places the
   closest point of the tunnel, then derives the eye from the camera's position about the nose. */
extern "C" void ActivateFollowCameraController(CPTNVIEW *pcptn, SO *pso, TN *ptn)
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
    ConvertOffsetToSpherical(VectorSub(posCamera, posCenter), &pcptn->radPan, &pcptn->radTilt, &pcptn->sRadius);
    pcptn->sRadius = pcptn->sRadius - B_002DDF40.sNearClip;
    pcptn->posEye = VectorAdd(posCenter, ComputeDirectionFromAngles(pcptn->radPan, pcptn->radTilt, pcptn->sRadius));
    pcptn->dradSpring = pcptn->ptnfn->field_0x5C;
    pcptn->ftnd = 0;
    if (pcptn->ptn) {
        if (((TNVIEW *)pcptn->ptn)->fCut)
            SetResetFlag__FP2CM(&B_002DDF40);
    }
    pcptn->tClear = g_2dded0.t;
    TNVIEW *ptnview = (TNVIEW *)pcptn->ptn;
    pcptn->tCut = g_2dded0.t;
    pcptn->tManual = g_2dded0.t - D_FLT_002C41DC;
    pcptn->fLocked = 0;
    if (ptnview) {
        float radFov = ptnview->radFov;
        if (radFov != 0.0f)
            B_002DDF40.radFovTarget = radFov;
    }
}
