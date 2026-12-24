// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cm.h"
#include "sw.h"
#include "lsg.h"
#include "geom.h"
#include "recon.h"
#include "ps2inline.h"
#include "vu0inline.h"

QW PosLoWorld(LO *);
extern "C" {
void *CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void bevy_camera_follow_push_out(SW *, QW, QW, void *, void *, int *, GEOM ***);
SO *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, GEOM **, LSG *);
int func_00202350(void *, void *);
extern SW B_003DD490;
}

/* Casts lines from the eye to the target's near side and to three points around it (above, below and to one side, as the camera sees them)
   and records how many something blocks: vis 1 when none, 2 when all four, 3 when some */
extern "C" void ProbeReconTargetVisibility(BINOCRECON *pbinoc, RECON *precon)
{
    char frame[0x10];
    QW apos[4];
    int cgeom;
    GEOM **apgeom;
    int chit = 0;
    CStackFrame_Construct(frame);
    QW posTarget = PosLoWorld(precon);
    float radius = precon->radiusDefault;
    bevy_camera_follow_push_out(&B_003DD490, posTarget, pbinoc->posEye, (void *)func_00202350, 0, &cgeom, &apgeom);
    QW dpos = VectorSub(pbinoc->posEye, posTarget);
    QW normal = ScaleByReciprocalX(dpos, SqrtX(DotProduct(dpos, dpos)));
    const MATRIX4 *pmat = &B_002DDF40.mat;
    QW up = pmat->row[1];
    QW side = CrossProduct(up, normal);
    side = ScaleByReciprocalX(side, SqrtX(DotProduct(side, side)));
    QW posNear = VectorAdd(posTarget, VectorScaleX(normal, VectorHolderFromFloat(radius).m_q));
    QW *ppos = apos;
    *ppos++ = posNear;
    *ppos++ = VectorAdd(posNear, VectorScaleX(up, VectorHolderFromFloat(radius).m_q));
    *ppos++ = VectorSub(posNear, VectorScaleX(up, VectorHolderFromFloat(radius).m_q));
    *ppos++ = VectorAdd(posNear, VectorScaleX(side, VectorHolderFromFloat(radius).m_q));
    for (u32 ipos = 0; ipos < 4; ipos++) {
        ppos = &apos[ipos];
        if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, pbinoc->posEye, *ppos, cgeom, apgeom, 0))
            chit++;
    }
    switch (chit) {
    case 0:
        precon->vis = 1;
        break;
    case 4:
        precon->vis = 2;
        break;
    case 1:
    case 2:
    case 3:
        precon->vis = 3;
        break;
    }
    CStackFrame_Destructor(frame, 2);
}
