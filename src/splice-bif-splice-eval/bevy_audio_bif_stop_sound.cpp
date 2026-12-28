// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "sly2.h"
#include "gamesave.h"
#include "cref.h"
#include "cstackframe.h"
#include "savevars.h"
#include "timedcall.h"
extern SW g_sw;
struct CFrame;
struct CPair;
extern "C" CRef bevy_audio_bif_stop_sound(int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    refResult.m_tagk = TAGK_Nil;
    CStackFrame frame;
    SAVEPATH path;
    ConvertListToSavePath(aref[0].m_tag.m_ppair, &path);
    refResult = RefGetSaveValue(&g_sw.savevars, &path, &g_savedata);
    return refResult;
}
