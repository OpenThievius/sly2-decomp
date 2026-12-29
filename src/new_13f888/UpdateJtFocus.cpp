// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sw.h"
#include "sly2.h"
#include "stepguard.h"
#include "jt.h"
extern SW g_sw;
extern "C" int GetGuardAlertOfJt(STEPGUARD *, JT *, float *);
extern "C" const float RO_FLT_002A4D18;

extern "C" void UpdateJtFocus(JT *pjt)
{
    if (pjt->fFocusBusy != 0) return;
    float scoreBest = RO_FLT_002A4D18;
    STEPGUARD *pguardBest = 0;
    STEPGUARD *pguardNear = 0;
    int prioBest = -1;
    int prioNear = -1;
    float scoreNear = scoreBest;
    CListWalk walk(&g_sw.dlStepguard);
    for (STEPGUARD *pguard = (STEPGUARD *)g_sw.dlStepguard.head; pguard != 0; pguard = pguard->pnext) {
        float score;
        int prio = GetGuardAlertOfJt(pguard, pjt, &score);
        if (score < scoreNear) {
            scoreNear = score;
            prioNear = prio;
            pguardNear = pguard;
        }
        if (prioBest < prio || (prio == prioBest && score < scoreBest)) {
            scoreBest = score;
            prioBest = prio;
            pguardBest = pguard;
        }
    }
    pjt->SetFocus(prioNear, pguardNear, prioBest, pguardBest);
}
