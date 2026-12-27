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
extern SW B_003DD490;
extern SAVE B_002E65E0;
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
CRef RefGetGameSaveValue(SAVEPATH *path, SAVEDATA *data);
void RequestTransition(SW *sw, void *level, int spawnId, int spawnParentId, unsigned flags, int blotId);
void SetSwCurrentJob(SW *psw, JOB *pjob);
void SetSwCurrentTask(SW *psw, TASK *ptask);
void SetSwRestartTask(SW *psw, TASK *ptask);
void StartJob(JOB *);
SAVEPATH *func_00143AF0(JT *self, int idLoot);
void func_00165280(JOBMGR *);
void func_001AB630(SAVE *);
}
static inline float GetSaveFloat(void *root, void *path)
{
    return RefGetGameSaveValue((SAVEPATH *)root, (SAVEDATA *)path).m_tag.m_g;
}
extern "C" void bevy_game_app_job_level_loaded(JOBMGR *pjobmgr, int msg)
{
    switch (msg) {
    case 1:
        if (FSameLevel(&B_003DD490.loadreq.level, &RO_002A37E8)) {
            JT *apjt[3];
            int cjt = CploFindSwObjectsByClass(&B_003DD490, 5, CID_JT, 0, 3, (LO **)apjt);
            for (int index = 0; index < cjt; index++) {
                JT *pjt = apjt[index];
                if (pjt->plootHeld != 0)
                    func_00143AF0(pjt, LootId(pjt->plootHeld));
            }
        }
        break;
    case 3:
        if (B_003DD490.loadreq.grf & 1) {
            JobMgr_Construct(pjobmgr);
            B_002E65E0.pslotCur = 0;
        } else if (B_003DD490.loadreq.grf & 0x40) {
            ApplyPendingSave();
        }
#ifndef VERSION_EU /* PAL does this from LoadSwFromBrx */
        func_001AB630(&B_002E65E0);
        if (IEpisodeCurrent() == 0 && B_002E65E0.state == 6 && B_002E65E0.pslotCur == 0 && B_002E65E0.pslotNewest != 0) {
            if (GetSaveFloat(B_003DD490.psavepathDt, &B_003D4A60) == 0.0f) {
                if (GetSaveFloat(B_003DD490.psavepathDt, B_002E65E0.pslotNewest) != 0.0f)
                    ApplyOptionsFromSave((SAVEDATA *)B_002E65E0.pslotNewest);
            }
        }
#endif
        break;
    case 4:
        func_00165280(pjobmgr);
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
        SetSwCurrentJob(&B_003DD490, (JOB *)(PloFindSwObject_thunk(&B_003DD490, 0x105, pjobmgr->oidJob, 0)));
        SetSwCurrentTask(&B_003DD490, (TASK *)(PloFindSwObject_thunk(&B_003DD490, 0x105, pjobmgr->oidTask, 0)));
        SetSwRestartTask(&B_003DD490, (TASK *)(PloFindSwObject_thunk(&B_003DD490, 0x105, pjobmgr->oidRestart, 0)));
        if (B_003DD490.pjobCurrent != 0)
            StartJob(B_003DD490.pjobCurrent);
        if (B_003DD490.ptaskCurrent != 0)
            EnterTask(B_003DD490.ptaskCurrent);
        if (B_003DD490.loadreq.grf & 4) {
            if (B_003DD490.ptaskRestart != 0)
                PostTaskJobEvent(B_003DD490.ptaskRestart);
            else if (B_003DD490.pjobCurrent != 0)
                PostTaskJobEvent(B_003DD490.pjobCurrent->ptaskStart);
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
        if (B_003DD490.pjobCurrent == 0)
            RequestTransition(&B_003DD490, 0, B_003DD490.field_0x3C88, B_003DD490.field_0x3C8C, B_003DD490.field_0x3E38 != 0 ? 0x20 : 0, 0x30A);
        break;
    }
}
