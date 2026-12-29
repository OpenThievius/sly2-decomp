/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "loot.h"
struct SO;

struct LOOT;

void PostSoLoad(struct SO *pso);
void SetLootState(struct LOOT *ploot, int state);

void PostLootLoad(void *loot) {
    PostSoLoad(loot);
    SetLootState(loot, LOOTS_GONE);
}
