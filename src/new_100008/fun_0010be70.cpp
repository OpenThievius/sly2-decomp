// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct COIN;
extern "C" void ClearCoinLootDef(struct COIN *coin);

extern "C" CRef func_0010BE70(COIN *coin, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ClearCoinLootDef(coin);
    return ref;
}

