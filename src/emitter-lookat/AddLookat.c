/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "lookat.h"
struct LOOKAT;

struct ALO;
struct XF;
struct ACT;

int FLookatInList(struct LOOKAT *plookat);
void InsertXfAct(struct ALO *palo, struct XF *pxf, struct ACT *pact);

void AddLookat(struct LOOKAT *plookat) {
    if (FLookatInList(plookat) == 0) {
        InsertXfAct(plookat->palo, plookat->pxf, (struct ACT *)plookat);
    }
}
