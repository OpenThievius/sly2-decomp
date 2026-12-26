#include "goal.h"
#include "guardscriptbeh.h"
extern "C" {
int FGuardScriptWaiting(GUARDSCRIPTBEH *);
void func_001EEF98();
void UpdateGuardScriptBeh(GUARDSCRIPTBEH *self) {
    func_001EEF98();
    if (self->pcmd != 0) {
        do {
            if (FGuardScriptWaiting(self) != 0)
                break;
            PCMD *next = (PCMD *)((PCMDNODE *)self->pcmd)->pcmdNext;
            self->pcmd = next;
            if (next == 0)
                break;
            self->ExecuteCmd(next);
        } while (self->pcmd != 0);
    }
}
}
