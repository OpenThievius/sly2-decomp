// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "sw.h"
#include "laser.h"
#include "xp.h"
#include "step.h"
#include "oxa.h"
struct SO;
extern "C" void QueueSoContactCallback(SO *pso);
extern "C" void FreeSwMqList__FP2SWP2MQ(SW *, XP *);
extern "C" SW g_sw;
#define UNBOUNDED 3.4028235e38f /* the largest float */
extern "C" void AdjustStepXps(STEP *step)
{
    QueueSoContactCallback(step);
    float lowestScale = UNBOUNDED;
    XP *best = 0;
    OX *link = step->poxa->first;
    for (;;) {
        XP *node = link ? link->pxp : step->poxa->own;
        for (; node; node = node->pxpNext) {
            if (node->kind == 0xE && node->gScale < lowestScale) {
                lowestScale = node->gScale;
                best = node;
            }
        }
        if (!link)
            break;
        link = link->next;
    }
    step->psoSurface = (SO *)best;
    if (best) {
        step->tJump = g_2dded0.t;
        step->posWorld = best->axpd[1].pos;
    }
    XP *removed = 0;
    link = step->poxa->first;
    for (;;) {
        XP **slot = link ? &link->pxp : &step->poxa->own;
        XP *node = *slot;
        while (node) {
            int fOther = step != node->axpd[0].psoRoot;
            if (node->axpd[fOther].pso == step && node->kind == 0xE && node != best) {
                *slot = node->pxpNext;
                node->pxpNext = removed;
                removed = node;
            } else
                slot = &node->pxpNext;
            node = *slot;
        }
        if (!link)
            break;
        link->pair->pxp = link->pxp;
        link = link->next;
    }
    FreeSwMqList__FP2SWP2MQ(&g_sw, removed);
}
