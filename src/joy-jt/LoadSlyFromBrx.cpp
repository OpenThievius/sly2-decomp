// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
#include "soproperty.h"
extern "C" {
struct BufferedStream;
void LoadStepFromBrx(STEP *pstep, struct BufferedStream *pbis);
struct SO;
void SetSoProperties(SO *pso, int cproperty, const SOPROPERTY *aproperty);
extern SOPROPERTY g_asopropertySly[173];

void LoadSlyFromBrx(SLY *sly, BufferedStream *pbis) {
    LoadStepFromBrx(sly, pbis);
    VECTOR *vec = &sly->vecLocal;
    vec->x = 0.0f;
    vec->y = 0.0f;
    vec->z = -75.0f;
    SetSoProperties(sly, sizeof(g_asopropertySly) / sizeof(g_asopropertySly[0]), g_asopropertySly);
}

}
