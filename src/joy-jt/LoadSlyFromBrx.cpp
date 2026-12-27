// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
#include "soproperty.h"
extern "C" {
void LoadStepFromBrx(STEP *step);
struct SO;
void SetSoProperties(SO *pso, int cproperty, const SOPROPERTY *aproperty);
extern SOPROPERTY D_002BE990[173];

void LoadSlyFromBrx(SLY *sly) {
    LoadStepFromBrx(sly);
    VECTOR *vec = &sly->vecLocal;
    vec->x = 0.0f;
    vec->y = 0.0f;
    vec->z = -75.0f;
    SetSoProperties(sly, sizeof(D_002BE990) / sizeof(D_002BE990[0]), D_002BE990);
}

}
