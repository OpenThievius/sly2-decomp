/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct GAME; /* the game-state object at 0x2DEB30: its coin count is read and written through these two functions */
s32 GetGameCoins(struct GAME *pgame);            /* extern */
void SetGameCoins(struct GAME *pgame, s32 ccoin); /* extern */
extern struct GAME g_jobmgr;

/* CollectDprizeCoinDirect: SetDprizeCoinDprizes calls it with the prize and 0 when no RIP is free; neither is read */
void CollectDprizeCoinDirect(void *pdprize, s32 unused) {
    SetGameCoins(&g_jobmgr, GetGameCoins(&g_jobmgr) + 1);
}
