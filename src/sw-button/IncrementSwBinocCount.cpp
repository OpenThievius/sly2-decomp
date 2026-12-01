// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" void IncrementSwBinocCount(SW *psw)
{
    psw->cbinoc = psw->cbinoc + 1;
}
