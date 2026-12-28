// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "po.h"
#include "cm.h"
extern "C" void SetCameraZoneForcedState(TN *, int);
void SetCmPolicy(CM *, CPP, CPLCY *, SO *, void *);
void RevokeCmPolicy(CM *, int, CPP, CPLCY *, SO *, void *);
extern "C" void OnPoActive(PO *ppo, int fActive)
{
    if (fActive != 0) {
        if (ppo->ptn != 0) {
            SetCameraZoneForcedState(ppo->ptn, 1);
        } else {
            SetCmPolicy(&g_cm, CPP_DEFAULT, &g_cm.cptn, ppo, 0);
        }
    } else {
        if (ppo->ptn != 0) {
            SetCameraZoneForcedState(ppo->ptn, 0);
        } else {
            RevokeCmPolicy(&g_cm, 0xf, CPP_DEFAULT, &g_cm.cptn, ppo, 0);
        }
    }
}
