// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "jt.h"
#include "safept.h"
extern "C" char B_003DD490[];
extern "C" const float RO_002A66A0;
extern "C" int CploFindSwObjectsByClass(void *, int, int, int, int, void **);
extern "C" float ScoreSafePoint(SAFEPTLIST *, SAFEPT *, int, void **);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);

extern "C" void FindBestSafePoint(SAFEPTLIST *list, SAFEPT *out)
{
    void *aplo[16];
    int cplo = CploFindSwObjectsByClass(B_003DD490, 0x505, 0x33, 0, 16, aplo);
    float best = RO_002A66A0;
    for (int index = 0; index < list->count; index++) {
        SAFEPT *point = &list->items[index];
        float score = ScoreSafePoint(list, point, cplo, aplo);
        if (score < best) {
            best = score;
            *out = *point;
            if (score == 0.0f)
                return;
        }
    }
    if (best == RO_002A66A0) {
        memset(out, 0, sizeof(SAFEPT));
        QW pos = PosLoWorld(list->pjt);
        out->pos = VectorAdd(pos, list->pjt->posLocal);
    }
}
