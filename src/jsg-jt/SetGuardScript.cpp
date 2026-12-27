#include "goal.h"
#include "guardscriptbeh.h"
struct GOAL;
extern "C" void Goal_Pop(GOAL **ppgoal);
extern "C" void CFramePtr_Assign(struct CFrame **pptr, struct CFrame *frame);
extern "C" void SidebagPtr_Assign(void *, int);
extern "C" void SetGuardScript(GUARDSCRIPTBEH *beh, SCRIPT *script, int flag, SCRIPTRESUME *resume)
{
    if (script == beh->pscript)
        return;
    if (beh->pscript != 0) {
        Goal_Pop(&beh->pgoalChild);
        beh->HandleSpliceEvent(3, 0, 0, 0, 0);
        CFramePtr_Assign(&beh->pframe, 0);
        SidebagPtr_Assign(&beh->psidebag, 0);
        beh->context = 0;
        beh->pcmd = 0;
        beh->fWaiting = 0;
        beh->flag = 0;
    }
    beh->pscript = script;
    if (script == 0)
        return;
    CFramePtr_Assign(&beh->pframe, ((LO *)script)->pframe);
    beh->HandleSpliceEvent(2, 0, 0, 0, 0);
    beh->flag = flag;
    if (resume == 0 || resume->pcmd == 0) {
        SCRIPT *current = beh->pscript;
        PCMD *first = (PCMD *)current->slPcmd.pvFirst;
        beh->context = (sptr)current;
        beh->pcmd = first;
    } else {
        beh->pcmd = resume->pcmd;
        beh->presume = resume;
        beh->context = resume->context;
    }
    if (beh->pcmd != 0)
        beh->ExecuteCmd(beh->pcmd);
    beh->presume = 0;
}
