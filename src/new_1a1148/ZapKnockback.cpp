// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "jtzap.h"
#include "ps2inline.h"
#include "vu0inline.h"

union KNOCK { QW q; VECTOR v; };

extern "C" {
int FIsBasicDerivedFrom(void *, int);
QW LimitVectorLength__FP6VECTORfT0(QW, float);
QW PosLoWorld(void *);
MATRIX4 *PmatLoWorld(void *);
void SetJtZapState(JTZAP *, int);
extern float D_002BFACC;
extern float D_002BFAD0;
extern float D_002BFAD4;
extern float D_002BFB00;
extern float D_002BFB04;
extern QW D_002BFAE0;
extern QW D_002BFAF0;
extern QW g_2a2da0;
extern QW g_2a2dc0;
}
QW bevy_camera_follow_track_heading_weight(void *, void *, QW);

/* v scaled to unit length, or fallback when it is too short */
static inline QW NormalizeOr(QW v, QW fallback)
{
    QW length = SqrtX(SquaredLength(v));
    if (LaneX(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(v, length);
}

extern "C" void ZapKnockback(JTZAP *pzap)
{
    KNOCK knock;
    knock.q = pzap->vecKnock;
    switch (pzap->grftak) {
    case 0x200:
    case 0x8000:
        if (FIsBasicDerivedFrom(pzap->ptarget, 0x33)) {
            VectorHolder scale = VectorHolderFromFloat(D_002BFACC + 1.0f);
            knock.q = VectorScaleX(pzap->vecKnock, scale.m_q);
            knock.q = LimitVectorLength__FP6VECTORfT0(knock.q, D_002BFAD4);
            knock.v.z = knock.v.z > D_002BFAD0 ? knock.v.z : D_002BFAD0;
        }
        break;
    case 0x40:
        if (FIsBasicDerivedFrom(pzap->ptarget, 0x36)) {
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
            KNOCK dir;
            if (FIsBasicDerivedFrom(ptarget, 0x51)) {
                dir.q = ptarget->PmatWorld()->row[0];
            } else {
                QW posJt = PosLoWorld(pzap->pjt);
                dir.q = VectorSub(posJt, PosLoWorld(ptarget));
            }
            dir.v.z = 0.0f;
            dir.q = NormalizeOr(dir.q, g_2a2da0);
            VectorHolder scaleOut = VectorHolderFromMemory(D_002BFB00); // retail: lw rX,off(rX); qmtc2.ni rX
            VectorHolder scaleUp = VectorHolderFromMemory(D_002BFB04); // retail: lw rX,off(rX); qmtc2.ni rX
            knock.q = BlendX(scaleOut.m_q, dir.q, scaleUp.m_q, g_2a2dc0);
        }
        break;
    }
    pzap->pjt->Slot35(knock.q);
    SetJtZapState(pzap, 7);
}
