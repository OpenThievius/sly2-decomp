#include "sly2.h"
#include "pzo_hide.h"
extern char g_jobmgr[];
extern "C" int func_00161F10(void *, void *, int, s32 *, int, int);
extern "C" void AttachPt_FAddTaskStateRequest(ATTACHPT *pattach, int oid, int state)
{
    func_00161F10(g_jobmgr, pattach->ataskreq, 4, &pattach->ctaskreq, oid, state);
}
