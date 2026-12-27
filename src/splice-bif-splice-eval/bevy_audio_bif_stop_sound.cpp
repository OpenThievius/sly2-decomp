// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "sly2.h"
#include "gamesave.h"
#include "cref.h"
#include "cstackframe.h"
#include "savevars.h"
extern SW B_003DD490;
struct CFrame;
struct CPair;
extern "C" void ConvertListToSavePath(CPair *plist, SAVEPATH *ppath);
extern "C" CRef RefGetSaveValue(SAVEVARS *, SAVEPATH *, SAVEDATA *);

extern "C" CRef bevy_audio_bif_stop_sound(int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    refResult.m_tagk = TAGK_Nil;
    CStackFrame frame;
    SAVEPATH path;
    ConvertListToSavePath(aref[0].m_tag.m_ppair, &path);
    refResult = RefGetSaveValue(&B_003DD490.savevars, &path, &B_003D4A60);
    return refResult;
}
