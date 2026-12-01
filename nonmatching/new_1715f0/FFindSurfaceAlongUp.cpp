// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" char B_003DD490;
extern "C" QW g_2a2dc0;
extern "C" void CStackFrame_Construct(void *);
extern "C" void CStackFrame_Destructor(void *, int);
extern "C" int FFilterHitTestDefault(void *, void *);
extern "C" void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, int *);
extern "C" void *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, int, void *);
union VU_SCALE { QW q; VECTOR v; };
struct Locals { char frame[0x10]; VU_SCALE scale; char lsg[0x60]; int csoAso[2]; int pad[2]; VU_SCALE posStart; VU_SCALE posEnd; };
extern "C" int FFindSurfaceAlongUp(float sStart, float sEnd, QW *ppos, long fSteepOk, void *pfnFilter)
{
    Locals l;
    CStackFrame_Construct(l.frame);
    l.scale.q = VectorFromFloat(sStart);
    QW start = l.scale.q;
    QW up = g_2a2dc0;
    l.scale.q = VectorFromFloat(sEnd);
    QW end = l.scale.q;
    QW pos = *ppos;
    l.posEnd.q = ScaleAddX(pos, up, end);
    l.posStart.q = ScaleAddX(pos, up, start);
    if (pfnFilter == 0)
        pfnFilter = (void *)FFilterHitTestDefault;
    bevy_camera_follow_push_out(&B_003DD490, *(QW *)&l.posStart.v, *(QW *)&l.posEnd.v, pfnFilter, 0, &l.csoAso[0], &l.csoAso[1]);
    void *pso = PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(1, *(QW *)&l.posStart.v, *(QW *)&l.posEnd.v, l.csoAso[0], l.csoAso[1], l.lsg);
    if (pso == 0 || *(float *)(l.lsg + 0x40) == 0.0f || (fSteepOk == 0 && *(float *)(l.lsg + 0x28) < 0.7f)) {
        CStackFrame_Destructor(l.frame, 2);
        return 0;
    }
    *ppos = *(QW *)l.lsg;
    CStackFrame_Destructor(l.frame, 2);
    return 1;
}
