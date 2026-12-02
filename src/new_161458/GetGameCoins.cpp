#include "cref.h"
#include "gamesave.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" {
CRef RefGetGameSaveValue(int, void *);
#ifdef __mips__
extern int B_003E0FB0;
#else
#define B_003E0FB0 (*(int *)&B_003DD490.psavepathCcoin)
#endif
}
extern "C" s32 GetGameCoins(void)
{
    return RefGetGameSaveValue(B_003E0FB0, &B_003D4A60).m_tag.m_n;
}
