// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"
#include "step.h"
#include "xf.h"
struct SW;
extern SW g_sw;
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
void RecalcSwOxfFilterForObject(SW *, SO *);
void ReleaseAct(LOOKATGOAL **pplookat);

void EndJumperFlight(JUMPER *pjumper) {
    if (pjumper->fTrackTarget != 0) {
        pjumper->fTrackTarget = 0;
        if (pjumper->plookat != 0) {
            ReleaseAct(&pjumper->plookat);
            STEP *psoXf = pjumper->pso;
            SetXfKind(psoXf, psoXf->pxfLinear, 2);
            STEP *psoFilter = pjumper->pso;
            psoFilter->grfso &= ~(u64)0x4000000;
            RecalcSwOxfFilterForObject(&g_sw, pjumper->pso);
        }
    }
}
}
