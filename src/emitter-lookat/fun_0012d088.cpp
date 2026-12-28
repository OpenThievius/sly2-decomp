// SPDX-License-Identifier: GPL-3.0-or-later
#include "lookat.h"
#include "xf.h"

extern "C" {
void ResetXfTimeRange(void *palo, XF *pxf);
extern QW g_2a2dd0;

/* sets the goal of the transform from the look-at: its target, at rest */
void func_0012D088(LOOKATGOAL *plookat) {
    XF *pxf = plookat->pxf;
    pxf->posGoal = plookat->posTarget;
    plookat->pxf->velGoal = g_2a2dd0;
    plookat->pxf->sub = plookat->xfSub;
    ResetXfTimeRange(plookat->palo, plookat->pxf);
}

}
