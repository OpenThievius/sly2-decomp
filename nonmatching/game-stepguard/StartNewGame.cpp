// SPDX-License-Identifier: GPL-3.0-or-later
#include "gamesave.h"

extern "C" SAVEPATH *B_003E0FAC;
extern "C" void *g_2e1e40;
extern "C" void *g_2dd5bc;
extern "C" void *g_2f7900;
extern "C" void bevy_player_p18_gadget_refill(void *, int);
extern "C" void StartGameFromSave(void *);

extern "C" void StartNewGame()
{
    {
        CRef value;
        value.m_tagk = TAGK_F32;
        value.m_tag.m_g = 0.0f;
        SetGameSaveValue(B_003E0FAC, value);
    }
    if (g_2e1e40)
        bevy_player_p18_gadget_refill(g_2e1e40, 1);
    if (g_2dd5bc)
        bevy_player_p18_gadget_refill(g_2dd5bc, 1);
    if (g_2f7900)
        bevy_player_p18_gadget_refill(g_2f7900, 1);
    StartGameFromSave(&B_003D4A60);
}
