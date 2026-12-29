/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "soview.h"
struct SW;

void RecalcSwOxfFilterForObject(struct SW *world, struct SOVIEW *object);
struct SOVIEW *PsoFindMergeRoot(struct SOVIEW *);
extern char g_sw;

void EnsureSoOxa(struct SOVIEW *pso) {
    struct SOVIEW *psoRoot;
    const struct SOVT *vt;

    if (pso->poxa == 0) {
        psoRoot = PsoFindMergeRoot(pso);
        if (psoRoot->poxa == 0) {
            vt = psoRoot->vt;
            psoRoot->poxa = vt->pfnPoxaAlloc((char *)psoRoot + vt->deltaPoxaAlloc);
            RecalcSwOxfFilterForObject(&g_sw, psoRoot);
        }
        pso->poxa = psoRoot->poxa;
    }
}
