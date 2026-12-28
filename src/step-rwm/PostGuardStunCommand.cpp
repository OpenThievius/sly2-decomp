#include "goals.h"

extern "C" {
void *memset(void *, int, unsigned int);
void *FindStepGoal(void *, int);
void GoalBrain_SetCommand(void *, GOALCMD *);
void PostGuardStunCommand(void *pguard, void *ptarget) {
    GOALCMD cmd;
    void *brain = FindStepGoal(pguard, GOALCID_Brain);
    memset(&cmd, 0, sizeof(cmd));
    cmd.type = GOALCMDK_B0;
    cmd.args.arg = ptarget;
    GoalBrain_SetCommand(brain, &cmd);
}
}
