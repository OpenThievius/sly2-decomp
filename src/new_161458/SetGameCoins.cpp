// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"
#include "gamesave.h"
extern "C" {
void ShowCoinBlot(SW *);
extern SW B_003DD490;
}
/* Stores the coin count in the save ("loot/ccoin") and shows the coin counter. The first argument is unused: callers pass the game
   object (B_002DEB30). */
extern "C" void SetGameCoins(void *pgame, int ccoin)
{
    B_003D4A60.SetInt(B_003DD490.psavepathCcoin, ccoin);
    ShowCoinBlot(&B_003DD490);
}
