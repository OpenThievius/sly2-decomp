// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "gamesave.h"
#include "jobmgr.h"

struct DIFFICULTY;

void OnDifficultyGameLoad(DIFFICULTY *);
extern "C" {
void ResetSaveKeepingOptions(SAVEDATA *, s32);
extern DIFFICULTY g_difficulty;
extern s32 g_2e1e00;

void JobMgr_Construct(JOBMGR *pjobmgr) {
    memset(pjobmgr, 0, sizeof(JOBMGR));
    pjobmgr->oidJob = -1;
    pjobmgr->oidTask = -1;
    pjobmgr->oidRestart = -1;
    ResetSaveKeepingOptions(&g_savedata, 0);
    OnDifficultyGameLoad(&g_difficulty);
    g_2e1e00 = 0;
}

}
