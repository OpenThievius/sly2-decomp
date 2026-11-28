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
        if (best < pso->globset.cglob) {
            best = pso->globset.cglob;
            pbest = pso;
        }
    }
    if (pbest) {
        psw->prtbRoot = (RTB *)pbest->globset.abndnode;
        SetLoGrfzon(pbest, 0xFF);
    }
}
