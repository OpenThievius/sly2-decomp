#include "cref.h"
#include "gamesave.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
extern "C" {
#ifdef __mips__
extern SAVEPATH *B_003E0FB0;
#else
#define B_003E0FB0 (g_sw.psavepathCcoin)
#endif
}
extern "C" s32 GetGameCoins(void *pgame)
{
    return RefGetGameSaveValue(B_003E0FB0, &g_savedata).m_tag.m_n;
}
