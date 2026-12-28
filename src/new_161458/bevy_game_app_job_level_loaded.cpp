#include "sly2.h"
#include "gamesave.h"
#include "jt.h"
#include "sw.h"
#include "job.h"
#include "jobmgr.h"
#include "memcard.h"
#include "stackframe.h"
#include "causescope.h"
#include "cref.h"
extern "C" {
extern SW g_sw;
extern SAVE g_save;
extern const LEVELID RO_002A37E8;
void ApplyOptionsFromSave(SAVEDATA *psave);
void ApplyPendingSave();
int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
int IEpisodeCurrent();
void JobMgr_Construct(JOBMGR *);
int LootId(LOOT *);
void OrderTasks(int *, TASK ***);
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
void PostTaskJobEvent(struct TASK *task);
struct SAVEPATH;
void RequestTransition(SW *sw, void *level, int spawnId, int spawnParentId, unsigned flags, int blotId);
void SetSwCurrentJob(SW *psw, JOB *pjob);
void SetSwCurrentTask(SW *psw, TASK *ptask);
void SetSwRestartTask(SW *psw, TASK *ptask);
void StartJob(JOB *);
SAVEPATH *SaveJtBootyLoot(JT *self, int idLoot);
void ApplySavedTaskStates(JOBMGR *);
void CompleteSaveScan(SAVE *);
}
static inline float GetSaveFloat(void *root, void *path)
{
    return RefGetGameSaveValue((SAVEPATH *)root, (SAVEDATA *)path).m_tag.m_g;
}
extern "C" void bevy_game_app_job_level_loaded(JOBMGR *pjobmgr, int msg, void *arg)
{
    switch (msg) {
    case 1:
        if (FSameLevel(&g_sw.loadreq.level, &RO_002A37E8)) {
            JT *apjt[3];
            int cjt = CploFindSwObjectsByClass(&g_sw, 5, CID_JT, 0, 3, (LO **)apjt);
            for (int index = 0; index < cjt; index++) {
                JT *pjt = apjt[index];
                if (pjt->plootHeld != 0)
                    SaveJtBootyLoot(pjt, LootId(pjt->plootHeld));
            }
        }
        break;
    case 3:
        if (g_sw.loadreq.grf & 1) {
            JobMgr_Construct(pjobmgr);
            g_save.pslotCur = 0;
        } else if (g_sw.loadreq.grf & 0x40) {
            ApplyPendingSave();
        }
#ifndef VERSION_EU /* PAL does this from LoadSwFromBrx */
        CompleteSaveScan(&g_save);
        if (IEpisodeCurrent() == 0 && g_save.state == 6 && g_save.pslotCur == 0 && g_save.pslotNewest != 0) {
            if (GetSaveFloat(g_sw.psavepathDt, &g_savedata) == 0.0f) {
                if (GetSaveFloat(g_sw.psavepathDt, g_save.pslotNewest) != 0.0f)
                    ApplyOptionsFromSave((SAVEDATA *)g_save.pslotNewest);
            }
        }
#endif
        break;
    case 4:
        ApplySavedTaskStates(pjobmgr);
        break;
    case 5: {
#ifdef VERSION_EU
        char frame[16]; /* the CStackFrame's storage (stackframe.h) */
#else
        int frame;
#endif
        int ctask;
        TASK **aptask;
        CStackFrame_Construct(&frame);
        OrderTasks(&ctask, &aptask);
        for (int index = 0; index < ctask; index++) {
            TASK *ptask = aptask[index];
            CAUSESCOPE scope(ptask, 1, 0);
            RestoreTaskStateFromSave(ptask);
        }
        SetSwCurrentJob(&g_sw, (JOB *)(PloFindSwObject_thunk(&g_sw, 0x105, pjobmgr->oidJob, 0)));
        SetSwCurrentTask(&g_sw, (TASK *)(PloFindSwObject_thunk(&g_sw, 0x105, pjobmgr->oidTask, 0)));
        SetSwRestartTask(&g_sw, (TASK *)(PloFindSwObject_thunk(&g_sw, 0x105, pjobmgr->oidRestart, 0)));
        if (g_sw.pjobCurrent != 0)
            StartJob(g_sw.pjobCurrent);
        if (g_sw.ptaskCurrent != 0)
            EnterTask(g_sw.ptaskCurrent);
        if (g_sw.loadreq.grf & 4) {
            if (g_sw.ptaskRestart != 0)
                PostTaskJobEvent(g_sw.ptaskRestart);
            else if (g_sw.pjobCurrent != 0)
                PostTaskJobEvent(g_sw.pjobCurrent->ptaskStart);
        }
        for (int index = 0; index < ctask; index++) {
            TASK *ptask = aptask[index];
            CAUSESCOPE scope(ptask, 0, 0);
            SaveTaskVariables(ptask);
        }
        CStackFrame_Destructor(&frame, 2);
        break;
    }
    case 16:
        if (g_sw.pjobCurrent == 0)
            RequestTransition(&g_sw, 0, g_sw.field_0x3C88, g_sw.field_0x3C8C, g_sw.field_0x3E38 != 0 ? 0x20 : 0, 0x30A);
        break;
    }
}
