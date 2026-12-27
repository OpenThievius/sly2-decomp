/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jt.h"
#include "clock.h"
extern "C" {
float GRandInRange(float, float);
}
extern "C" void ScheduleJtGlance(JT *pjt)
{
    float t;
    if (pjt->fGlance) {
        t = g_2dded0.t;
        t += GRandInRange(pjt->dtGlanceMin, pjt->dtGlanceMax);
    } else {
        t = g_2dded0.t;
        t += GRandInRange(pjt->dtGlanceWaitMin, pjt->dtGlanceWaitMax);
    }
    pjt->tGlance = t;
}
