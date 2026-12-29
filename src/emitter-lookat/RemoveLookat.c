/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "lookat.h"

struct ALO;
struct XF;
struct ACT;

int FLookatInList(struct LOOKAT *plookat);
void RemoveXfAct(struct ALO *palo, struct XF *pxf, struct ACT *pact);

void RemoveLookat(struct LOOKAT *plookat) {
    if (FLookatInList(plookat) != 0) {
        RemoveXfAct(plookat->palo, plookat->pxf, (struct ACT *)plookat);
    }
}
