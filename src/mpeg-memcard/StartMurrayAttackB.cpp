// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "so.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "murray.h"
#include "murray_attack.h"
extern "C" void SetMurrayState(MURRAY *, int);

void StartMurrayAttackB(MURRAY *pmurray)
{
    if (pmurray->apasegAttack[2] == 0 || pmurray->apasegAttack[3] == 0)
        return;
    SetMurrayState(pmurray, MURRAYS_Attack);
    SetMurrayAttackState(pmurray, ChooseMurrayAttack(pmurray, 2));
}
