// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lsg.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct SW;
struct SO;
struct GEOM;
extern SW B_003DD490;
struct CSTACKFRAME { u8 unknown_0x0[0x10]; };
extern "C" {
extern QW g_2a2dc0;
void *CStackFrame_Construct(CSTACKFRAME *);
void CStackFrame_Destructor(CSTACKFRAME *, int);
int FFilterHitTestDefault(void *, void *);
void bevy_camera_follow_push_out(SW *, QW, QW, void *, void *, int *, GEOM ***);
SO *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, GEOM **, LSG *);
}

/* Tests the segment along the up vector g_2a2dc0 from *ppos + sStart to *ppos + sEnd; moves *ppos to the first surface hit. A hit at the very
   start fails, and so does one on a slope whose normal has z under 0.7 unless fSteepOk. */
extern "C" int FFindSurfaceAlongUp(float sStart, float sEnd, QW *ppos, s64 fSteepOk, void *pfnFilter)
{
    CSTACKFRAME frame;
    CStackFrame_Construct(&frame);
    QW posStart = ScaleAddX(*ppos, g_2a2dc0, VectorHolderFromFloat(sStart).m_q);
    QW posEnd = ScaleAddX(*ppos, g_2a2dc0, VectorHolderFromFloat(sEnd).m_q);
    if (pfnFilter == 0)
        pfnFilter = (void *)FFilterHitTestDefault;
    LSG lsg;
    int cpso;
    GEOM **apgeom;
    bevy_camera_follow_push_out(&B_003DD490, posStart, posEnd, pfnFilter, 0, &cpso, &apgeom);
    SO *pso = PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(1, posStart, posEnd, cpso, apgeom, &lsg);
    if (pso == 0 || lsg.as[0] == 0.0f || (fSteepOk == 0 && ((VECTOR *)&lsg.anormal[0])->z < 0.7f)) {
        CStackFrame_Destructor(&frame, 2);
        return 0;
    }
    *ppos = lsg.apos[0];
    CStackFrame_Destructor(&frame, 2);
    return 1;
}
