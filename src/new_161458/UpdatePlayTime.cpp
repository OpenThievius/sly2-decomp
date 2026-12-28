// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "job.h"
#include "cref.h"
#include "gamesave.h"
#include "clock.h"
extern "C" {
extern SW g_sw;
struct DIFFICULTY;
extern DIFFICULTY g_difficulty;
extern int B_FLT_002E0C20;
s32 IEpisodeCurrent(void);
void AddSuck(DIFFICULTY *difficulty, f32 fparg0);
}
/* Adds the frame's time to a play time kept in the save data (a CRef float at path) */
extern "C" void UpdatePlayTime(void *pgame)
{
    if (g_sw.psavepathDt == 0)
        return;
    {
        float time = RefGetGameSaveValue(g_sw.psavepathDt, &g_savedata).m_tag.m_g;
        g_savedata.SetFloat(g_sw.psavepathDt, time + g_2dded0.dt);
    }
    unsigned episode = IEpisodeCurrent();
    if (episode < 9) {
        SAVEPATH *path = g_sw.apsavepathEpisodeDt[episode];
        if (path != 0)
        {
            float time = RefGetGameSaveValue(path, &g_savedata).m_tag.m_g;
            g_savedata.SetFloat(path, time + g_2dded0.dt);
        }
    }
    JOB *pjob = g_sw.pjobCurrent;
    if (pjob != 0 && (float)B_FLT_002E0C20 < 10.0f) {
        float tJob = pjob->tJob + g_2dded0.dt;
        float tRamp = pjob->tRampStart;
        pjob->tJob = tJob;
        if (tRamp < tJob)
            AddSuck(&g_difficulty, g_2dded0.dt / (pjob->tRampEnd - tRamp));
    }
}
