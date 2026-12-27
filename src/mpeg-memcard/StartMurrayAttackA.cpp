// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "so.h"
#include "sly2.h"
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "murray.h"
#include "murray_attack.h"

extern "C" void SetMurrayState(MURRAY *, int);

void StartMurrayAttackA(MURRAY *pmurray)
{
    SetMurrayState(pmurray, MURRAYS_Attack);
    SetMurrayAttackState(pmurray, ChooseMurrayAttack(pmurray, 0));
}
