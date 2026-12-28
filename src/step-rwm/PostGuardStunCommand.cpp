#include "goals.h"
#include "stepguard.h"

extern "C" {
void *memset(void *, int, unsigned int);
struct GOAL *FindStepGoal(struct STEPGUARD *pguard, s32 type);
void GoalBrain_SetCommand(GOALBRAIN *goal, GOALCMD *pcmd);
void PostGuardStunCommand(STEPGUARD *pguard, void *ptarget) {
    GOALCMD cmd;
    void *brain = FindStepGoal(pguard, GOALCID_Brain);
    memset(&cmd, 0, sizeof(cmd));
    cmd.type = GOALCMDK_B0;
    cmd.args.arg = ptarget;
    GoalBrain_SetCommand((GOALBRAIN *)brain, &cmd);
}
}
