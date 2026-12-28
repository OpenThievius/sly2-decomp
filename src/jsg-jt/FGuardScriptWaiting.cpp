#include "sly2.h"
#include "clock.h"
#include "goal.h"
#include "stepguard.h"
#include "guardscriptbeh.h"
extern "C" {
int func_0017EE78(void *, PCMD *);
int func_0017CE30(void *, PCMD *);
int func_0017D188(void *, PCMD *);
int GoalGoto_FArrived(void *, PCMD *);
int FGoalAnimDone(void *, PCMD *);
struct GUARDHEADING;
void SetGuardHeadingRad(struct GUARDHEADING *pheading, f32 radTarget);
struct GOAL;
void Goal_Pop(GOAL **ppgoal);
}
/* whether the guard is still busy with its current command; when it is done, its goal is popped */
extern "C" int FGuardScriptWaiting(GUARDSCRIPTBEH *pbeh)
{
    if (pbeh->fWaiting == 0)
        return 0;
    switch (pbeh->pcmd->type) {
    case PCMDK_Run: {
        PCMD *pcmd = pbeh->pcmd;
        switch (((STEPGUARD *)pbeh->pstep)->modePath) {
        case -1:
            if (func_0017EE78(pbeh->pgoalChild, pcmd))
                pbeh->fWaiting = 0;
            break;
        case 0:
            if (func_0017CE30(pbeh->pgoalChild, pcmd))
                pbeh->fWaiting = 0;
            break;
        case 1:
            if (func_0017D188(pbeh->pgoalChild, pcmd))
                pbeh->fWaiting = 0;
            break;
        }
        break;
    }
    case PCMDK_Goto: {
        PCMD *pcmd = pbeh->pcmd;
        if (GoalGoto_FArrived(pbeh->pgoalChild, pcmd)) {
            pbeh->fWaiting = 0;
            SetGuardHeadingRad(&((STEPGUARD *)pbeh->pstep)->heading, pbeh->radGoto);
        }
        break;
    }
    case PCMDK_Pause:
        if (((PCMDPAUSE *)pbeh->pcmd)->dtPause < g_2dded0.t - pbeh->tPause)
            pbeh->fWaiting = 0;
        break;
    case PCMDK_Leap:
    case PCMDK_Anim: {
        PCMD *pcmd = pbeh->pcmd;
        if (FGoalAnimDone(pbeh->pgoalChild, pcmd))
            pbeh->fWaiting = 0;
        break;
    }
    }
    if (pbeh->fWaiting == 0)
        Goal_Pop(&pbeh->pgoalChild);
    return pbeh->fWaiting;
}
