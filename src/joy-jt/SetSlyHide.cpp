// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
#include "slypart.h"
#include "step_rwm_api.h"
extern "C" void SetSlyHide(SLY *pjt, int fHide)
{
    func_00205D10();
    if (fHide != 0) {
        pjt->apartHide[0]->Slot21(0);
        pjt->apartHide[1]->Slot21(0);
        pjt->apartHide[2]->Slot21(0);
    } else {
        pjt->apartHide[0]->Slot21(1);
        pjt->apartHide[1]->Slot21(1);
        pjt->apartHide[2]->Slot21(1);
    }
}
