// SPDX-License-Identifier: GPL-3.0-or-later
#include "sohitturner.h"
#include "clock.h"
#include "oxa.h"
#include "sw.h"

extern "C" {
struct SO;
void RecalcSwOxfFilterForObject(SW *world, SO *object);
extern SW B_003DD490;
extern float g_2a5654;
}

/* Sets the object the turner passes through and starts its time limit again. */
extern "C" void func_00180478(SOHITTURNER *psohit, SO *psoIgnore)
{
    if (psoIgnore != psohit->psoIgnore) {
        psohit->psoIgnore = psoIgnore;
        if (psohit->poxa->owner == psohit) {
            RecalcSwOxfFilterForObject(&B_003DD490, psohit);
        }
    }
    float dtTouch = psohit->dtTouch;
    float tTouch;
    if (dtTouch != 0.0f) {
        tTouch = g_2dded0.t + dtTouch;
    } else {
        tTouch = g_2a5654;
    }
    psohit->tTouch = tTouch;
}
