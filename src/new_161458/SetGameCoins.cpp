// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"
#include "gamesave.h"
extern "C" {
void ShowCoinBlot(SW *);
extern SW g_sw;
}
/* Stores the coin count in the save ("loot/ccoin") and shows the coin counter. The first argument is unused: callers pass the game
   object (g_jobmgr). */
extern "C" void SetGameCoins(void *pgame, int ccoin)
{
    g_savedata.SetInt(g_sw.psavepathCcoin, ccoin);
    ShowCoinBlot(&g_sw);
}
