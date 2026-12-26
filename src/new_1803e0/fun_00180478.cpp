// SPDX-License-Identifier: GPL-3.0-or-later
#include "sohitturner.h"
#include "clock.h"
#include "oxa.h"

extern "C" {
void RecalcSwOxfFilterForObject(char *, SOHITTURNER *);
extern char B_003DD490[];
extern float g_2a5654;
}

extern "C" void func_00180478(SOHITTURNER *psohit, SO *psoIgnore)
{
    if (psoIgnore != psohit->psoIgnore) {
        psohit->psoIgnore = psoIgnore;
        if (psohit->poxa->owner == psohit) {
            RecalcSwOxfFilterForObject(B_003DD490, psohit);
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
