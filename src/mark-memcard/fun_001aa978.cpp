#include "memcard.h"
#include "threadids.h"
struct JOBMGR;
extern "C" {
void InitSave(SAVE *psave, s32 port, s32 slot);
void JobMgr_Construct(JOBMGR *pjobmgr);
extern struct JOBMGR g_jobmgr;
extern SAVE g_save;
void func_001AA978(void) {
    JobMgr_Construct(&g_jobmgr);
    g_threadids.memcard = -1;
    InitSave(&g_save, 0, 0);
}
}
