#include "cref.h"
#include "gamesave.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" {
CRef RefGetGameSaveValue(void *, void *);
#ifdef __mips__
extern void * B_003E0FB0;
#else
#define B_003E0FB0 (*(void * *)&B_003DD490.psavepathCcoin)
#endif
}
extern "C" s32 GetGameCoins(void *pgame)
{
    return RefGetGameSaveValue(B_003E0FB0, &B_003D4A60).m_tag.m_n;
}
