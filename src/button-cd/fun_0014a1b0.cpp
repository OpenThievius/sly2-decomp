#include "goalpatrol.h"
extern "C" {
void AddGuardSgs(STEP *, int);
void func_001EEF68();
void func_001FEE90(void *);
extern char B_003DD040;
}
extern "C" void func_0014A1B0(GOALPATROL *self) {
    func_001EEF68();
    func_001FEE90(&B_003DD040);
    AddGuardSgs(self->pstep, 0x24);
    self->state = -1;
    self->inodeTarget = -1;
    self->inodeCur = -1;
}
