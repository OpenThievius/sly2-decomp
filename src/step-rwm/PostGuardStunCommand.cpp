#include "goals.h"

extern "C" {
void *memset(void *, int, unsigned int);
void *func_00205458(void *, int);
void GoalBrain_SetCommand(void *, GOALCMD *);
void PostGuardStunCommand(void *pguard, void *ptarget) {
    GOALCMD cmd;
    void *brain = func_00205458(pguard, GOALCID_Brain);
    memset(&cmd, 0, sizeof(cmd));
    cmd.type = GOALCMDK_B0;
    cmd.args.arg = ptarget;
    GoalBrain_SetCommand(brain, &cmd);
}
}
