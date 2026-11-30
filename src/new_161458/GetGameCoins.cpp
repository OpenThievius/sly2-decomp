#include "cref.h"
#include "gamesave.h"
extern "C" {
CRef RefGetGameSaveValue(int, void *);
extern int B_003E0FB0;
}
extern "C" s32 GetGameCoins(void)
{
    return RefGetGameSaveValue(B_003E0FB0, &B_003D4A60).m_tag.m_n;
}
