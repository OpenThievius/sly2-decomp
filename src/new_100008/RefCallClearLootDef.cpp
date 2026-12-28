// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct LOOT;
extern "C" void ClearLootDefSelection(struct LOOT *loot);

extern "C" CRef RefCallClearLootDef(LOOT *loot, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ClearLootDefSelection(loot);
    return ref;
}

