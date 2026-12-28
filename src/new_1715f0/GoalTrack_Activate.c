/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "guardview.h"
struct GOALANIM;

void GoalAnim_Activate(struct GOALANIM *goal);

void GoalTrack_Activate(struct GOALTRACK *goal) {
    struct ANIMREF *panimref;

    ((struct STEPGUARDVIEW *)goal->pstep)->fFlag = 1;
    GoalAnim_Activate(goal);
    panimref = goal->panimref;
    if (panimref->kind == 2) {
        ((struct JUMPER *)panimref->pinst)->fTrackTarget = 1;
        ((struct JUMPER *)goal->panimref->pinst)->fFar = 1;
        goal->fTrackTarget = 1;
    }
}
