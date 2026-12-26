#include "goals.h"

extern "C" {
#include "goals.h"

void *memset(void *, int, unsigned int);
void *func_00205458(int, int);
void GoalBrain_SetCommand(void *, GOALCMD *);
void PostGuardStunCommand(int arg0, int arg1) {
    GOALCMD cmd;
    void *brain = func_00205458(arg0, 0x9C);
    memset(&cmd, 0, sizeof(cmd));
    cmd.type = 6;
    cmd.args.arg = (void *)arg1;
    GoalBrain_SetCommand(brain, &cmd);
}
}
