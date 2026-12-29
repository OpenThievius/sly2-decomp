// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "acr.h"
extern QW g_2a2dd0;
#include "nearqw.h"
extern "C" void SetAcrblXfSegment(ACRBL *pacrb, XF *pxf)
{
    int index = IkeyFindAcrbl(pacrb, *pxf->ptMin);
    pxf->tMin = pacrb->akey[index - 1].t;
    *(VECTOR3 *)&pxf->posGoal = pacrb->akey[index - 1].pos;
    pxf->velGoal = pacrb->akey[index - 1].tan;
    pxf->tMax = pacrb->akey[index].t;
    *(VECTOR3 *)&pxf->field_0xE0 = pacrb->akey[index].pos;
    *(QW *)pxf->accel = pacrb->akey[index].tan;
    int ok = 0;
    if (Near3(pxf->posGoal, pxf->field_0xE0)) {
        if (Near3(g_2a2dd0, pxf->velGoal)) {
            ok = Near3(g_2a2dd0, *(QW *)pxf->accel);
        }
    }
    pxf->sub = ok ? 2 : 1;
}
