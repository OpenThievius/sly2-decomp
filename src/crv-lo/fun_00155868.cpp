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
    for (int i = 0; i < ((STEPGUARDPOSTS *)goal->pstep)->cpost; i++) {
        POSTPAIR *post = &((STEPGUARDPOSTS *)goal->pstep)->apost[i];
        if (g_2bdc50 || !post->used) {
            QW a = PosLoWorld(post->ploA);
            QW b = PosLoWorld(post->ploB);
            QW offsetA = VectorSub(a, target);
            QW offsetB = VectorSub(b, target);
            QW lengthA = DotProduct(offsetA, offsetA);
            QW lengthB = DotProduct(offsetB, offsetB);
            QW rootA = SqrtX(lengthA);
            QW rootB = SqrtX(lengthB);
            float da = LaneX(rootA);
            float db = LaneX(rootB);
            float distance = da < db ? da : db;
            if (best < distance) {
                best = distance;
                selected = post;
            }
        }
    }
    return selected;
}
