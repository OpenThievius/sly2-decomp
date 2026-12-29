// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "acr.h"
extern QW g_2a2dd0;
#include "nearqw.h"
extern "C" void SetAcrblAxisXfSegment(ACRAXIS *pacr, XF *pxf) {
    int index;
    if (pacr->ckey != 0) {
        index = IkeyFindAcrblAxis(pacr, *pxf->ptMin);
        pxf->tMin = pacr->atime[index - 1];
        pxf->tMax = pacr->atime[index];
    } else {
        pxf->ptMin = &pxf->tMin;
        pxf->tMax = 1.0f;
        pxf->ptMax = &pxf->tMax;
        pxf->tMin = 0;
    }
    unsigned int axis = 0;
    int ib = index * 8;
    int ibPrev = ib - 8;
    float *pslope1 = (float *)pxf->accel;
    float *pvalue1 = (float *)&pxf->field_0xE0;
    float *pslope0 = (float *)&pxf->velGoal;
    float *pvalue0 = (float *)&pxf->posGoal;
    do {
        float *apg = pacr->aaxis[axis];
        if (apg != 0) {
            float *prev = (float *)((char *)apg + ibPrev);
            float *key = (float *)((char *)apg + ib);
            *pvalue0 = prev[0];
            *pslope0 = prev[1];
            *pvalue1 = key[0];
            *pslope1 = key[1];
        } else {
            *pvalue0 = pacr->adefault[axis];
            *(int *)pslope0 = 0;
            *pvalue1 = pacr->adefault[axis];
            *(int *)pslope1 = 0;
        }
        pslope1++;
        pvalue1++;
        pslope0++;
        pvalue0++;
        axis++;
    } while (axis < 3U);
    int ok = 0;
    if (Near3(pxf->posGoal, pxf->field_0xE0)) {
        if (Near3(g_2a2dd0, pxf->velGoal)) {
            ok = Near3(g_2a2dd0, *(QW *)pxf->accel);
        }
    }
    pxf->sub = ok ? 2 : 1;
}
