#include "types.h"
#include "wkr.h"
#include "goal.h"
#include "step.h"
extern "C" {
struct SO *PaloAbsorbWkr(WKR *);
void *memset(void *, int, unsigned);
void GoalBrain_AbsorbDamage(GOAL *goal, int damage, sptr source) {
    WKR wkr __attribute__((aligned(16)));
    memset(&wkr, 0, sizeof(WKR));
    wkr.psoSource = (SO *)source;
    wkr.damage = damage;
    wkr.grftak = 0x40000;
    wkr.ploTarget = goal->pstep;
    PaloAbsorbWkr(&wkr);
}
}
