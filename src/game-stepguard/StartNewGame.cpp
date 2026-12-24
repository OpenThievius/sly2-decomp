// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"
#include "gamesave.h"

struct JT;
extern "C" {
void bevy_player_p18_gadget_refill(JT *, int);
void StartGameFromSave(SAVEDATA *);
extern SW B_003DD490;
extern JT *g_2e1e40;
extern JT *g_2dd5bc;
extern JT *g_2f7900;
}

/* Starts a new game: clears the saved play time, refills the gadgets of the three players and starts from the save data. */
void StartNewGame(void *pmenu)
{
    B_003D4A60.SetFloat(B_003DD490.psavepathDt, 0.0f);
    if (g_2e1e40)
        bevy_player_p18_gadget_refill(g_2e1e40, 1);
    if (g_2dd5bc)
        bevy_player_p18_gadget_refill(g_2dd5bc, 1);
    if (g_2f7900)
        bevy_player_p18_gadget_refill(g_2f7900, 1);
    StartGameFromSave(&B_003D4A60);
}
