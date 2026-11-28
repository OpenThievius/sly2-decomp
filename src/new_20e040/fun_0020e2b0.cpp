// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "sw.h"
extern "C" int CploFindSwObjectsByClass(SW *, int, int, int, int, SO **);
extern "C" void SetLoGrfzon(SO *, int);

void func_0020E2B0(SW *psw)
{
    SO *apso[16];
    int count = CploFindSwObjectsByClass(psw, 5, 0x31, 0, 16, apso);
    int best = 0;
    SO *pbest = 0;
    int i;
    for (i = 0; i < count; i++) {
        SO *pso = apso[i];
        if (best < pso->field_0xB8) {
            best = pso->field_0xB8;
            pbest = pso;
        }
    }
    if (pbest) {
        psw->prtbRoot = (RTB *)pbest->field_0xC8;
        SetLoGrfzon(pbest, 0xFF);
    }
}
