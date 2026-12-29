#include "sly2.h"
#include "button.h"
extern char g_jobmgr[];
extern "C" int FAppendTaskRequest(char *, u8 *, int, s32 *, int, int);
/* queues a task state request on the button */
extern "C" void AddBtnTaskRequest(BTN *pbtn, int oid, int state)
{
    FAppendTaskRequest(g_jobmgr, pbtn->ataskreq, 4, &pbtn->ctaskreq, oid, state);
}
