// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "job.h"
#include "cref.h"
#include "gamesave.h"
struct CLOCKTICK { float a; float dt; };
extern "C" {
extern SW B_003DD490;
extern char B_002DE578[];
extern int B_FLT_002E0C20;
extern CLOCKTICK g_2dded0;
CRef RefGetGameSaveValue(void *, SAVEDATA *);
CRef RefSetGameSaveValue(void *, const CRef &, SAVEDATA *);
unsigned IEpisodeCurrent(void);
void AddSuck(void *, float);
}
/* Adds the frame's time to a play time kept in the save data (a CRef float at path) */
static inline void AddSaveTime(void *path, float dt)
{
    float time = RefGetGameSaveValue(path, &B_003D4A60).m_tag.m_g;
    CRef value;
    value.m_tagk = TAGK_F32;
    CRef copy(value);
    value.m_tag.m_g = dt + time;
    RefSetGameSaveValue(path, copy, &B_003D4A60);
}
extern "C" void UpdatePlayTime(void)
{
    SW *psw = &B_003DD490;
    if (psw->psavepathDt == 0)
        return;
    AddSaveTime(psw->psavepathDt, g_2dded0.dt);
    unsigned episode = IEpisodeCurrent();
    if (episode < 9) {
        void *path = psw->apsavepathEpisodeDt[episode];
        if (path != 0)
            AddSaveTime(path, g_2dded0.dt);
    }
    JOB *pjob = psw->pjobCurrent;
    if (pjob != 0 && (float)B_FLT_002E0C20 < 10.0f) {
        float tJob = pjob->tJob + g_2dded0.dt;
        float tRamp = pjob->tRampStart;
        pjob->tJob = tJob;
        if (tRamp < tJob)
            AddSuck(B_002DE578, g_2dded0.dt / (pjob->tRampEnd - tRamp));
    }
}
