// SPDX-License-Identifier: GPL-3.0-or-later
#include "goalpost.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" QW PosLoWorld(LO *);
extern int g_2bdc50;
extern const float g_2a5130;

extern "C" POSTPAIR *func_00155868(GOALPOSTRUN *goal)
{
    QW target = PosLoWorld(goal->ptarget);
    float best = g_2a5130;
    POSTPAIR *selected = 0;
    STEPGUARDPOSTS *guard = (STEPGUARDPOSTS *)goal->pstep;
    for (int i = 0; i < guard->cpost; i++) {
        POSTPAIR *post = &guard->apost[i];
        if (g_2bdc50 || !post->used) {
            QW a = PosLoWorld(post->ploA);
            QW b = PosLoWorld(post->ploB);
            float da = LaneX(SqrtX(SquaredLength(VectorSub(a, target))));
            float db = LaneX(SqrtX(SquaredLength(VectorSub(b, target))));
            float distance = da < db ? da : db;
            if (best < distance) {
                best = distance;
                selected = post;
            }
        }
    }
    return selected;
}
