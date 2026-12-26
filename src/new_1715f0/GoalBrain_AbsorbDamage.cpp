#include "types.h"
#include "wkr.h"
#include "goal.h"
#include "step.h"
extern "C" {
struct SO *PaloAbsorbWkr(WKR *);
void *memset(void *, int, unsigned);
void GoalBrain_AbsorbDamage(GOAL *self, int arg1, sptr arg2) {
    WKR request __attribute__((aligned(16)));
    memset(&request, 0, 0x60);
    request.psoSource = (SO *)arg2;
    request.damage = arg1;
    request.grftak = 0x40000;
    request.ploTarget = self->pstep;
    PaloAbsorbWkr(&request);
}
}
