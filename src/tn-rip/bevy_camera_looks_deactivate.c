/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cplcy.h"
struct ACT;

void DeactivateCplcy(struct CPLCY *policy, struct SO *pso, void *pv);
void SetResetFlag__FP2CM(struct CM *);
void ReleaseAct(struct ACT **ppact);
extern struct CM g_cm;

void bevy_camera_looks_deactivate(struct CPCLOSE *close, struct SO *pso, void *pv) {
    ReleaseAct((struct ACT **)&close->lookat);
    SetResetFlag__FP2CM(&g_cm);
    DeactivateCplcy((struct CPLCY *)close, pso, pv);
}
