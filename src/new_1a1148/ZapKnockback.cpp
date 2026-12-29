// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "jtzap.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorquad.h"
#include "util_splice_bif_api.h"
#include "murray.h"
#include "vectorops.h"

extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
s128 PosLoWorld(LO *plo);
struct LO;
MATRIX4 *PmatLoWorld(LO *plo);
void SetJtZapState(JTZAP *, int);
extern float D_002BFACC;
extern float g_svZapKnockUpMin;
extern float g_svZapKnockMax;
extern float D_002BFB00;
extern float D_002BFB04;
extern QW D_002BFAE0;
extern QW D_002BFAF0;
extern QW g_2a2da0;
extern QW g_2a2dc0;
}
extern "C" QW bevy_camera_follow_track_heading_weight(LO *from, LO *to, QW vector);

extern "C" void ZapKnockback(JTZAP *pzap)
{
    VECTORQUAD knock;
    knock.q = pzap->vecKnock;
    switch (pzap->grftak) {
    case 0x200:
    case 0x8000:
        if (FIsBasicDerivedFrom(pzap->ptarget, 0x33)) {
            VectorHolder scale = VectorHolderFromFloat(D_002BFACC + 1.0f);
            knock.q = VectorScaleX(pzap->vecKnock, scale.m_q);
            knock.q = ClampVectorLength(knock.q, g_svZapKnockMax);
            knock.v.z = knock.v.z > g_svZapKnockUpMin ? knock.v.z : g_svZapKnockUpMin;
        }
        break;
    case 0x40:
        if (FIsBasicDerivedFrom(pzap->ptarget, CID_MURRAY)) {
            SO *ptarget = pzap->ptarget;
            QW posJt = PosLoWorld(pzap->pjt);
            QW posTarget = PosLoWorld(ptarget);
            VectorHolder scale = VectorHolderMoveFloat(-150.0f);
            QW pos = ScaleAddX(posTarget, PmatLoWorld(ptarget)->row[0], scale.m_q);
            QW local = bevy_camera_follow_track_heading_weight(0, ptarget, VectorSub(posJt, pos));
            if (LaneYInGeneralRegister(local) > 0.0f)
                knock.q = bevy_camera_follow_track_heading_weight(ptarget, 0, D_002BFAE0);
            else
                knock.q = bevy_camera_follow_track_heading_weight(ptarget, 0, D_002BFAF0);
        }
        break;
    case 0x100:
        if (FIsBasicDerivedFrom(pzap->ptarget, 0x4F)) {
            SO *ptarget = pzap->ptarget;
            VECTORQUAD dir;
            if (FIsBasicDerivedFrom(ptarget, 0x51)) {
                dir.q = ptarget->PmatWorld()->row[0];
            } else {
                QW posJt = PosLoWorld(pzap->pjt);
                dir.q = VectorSub(posJt, PosLoWorld(ptarget));
            }
            dir.v.z = 0.0f;
            dir.q = UnitVectorOr(dir.q, g_2a2da0);
            VectorHolder scaleOut = VectorHolderFromMemory(D_002BFB00);
            VectorHolder scaleUp = VectorHolderFromMemory(D_002BFB04);
            knock.q = BlendX(scaleOut.m_q, dir.q, scaleUp.m_q, g_2a2dc0);
        }
        break;
    }
    pzap->pjt->Slot35(knock.q);
    SetJtZapState(pzap, 7);
}
