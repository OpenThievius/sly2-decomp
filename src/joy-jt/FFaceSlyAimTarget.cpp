#include "sly.h"
extern "C" void TurnStepToLo(void *pstep, void *plo);
extern "C" int FFaceSlyAimTarget(SLY *self)
{
    TARGET *target = self->ptarget;
    if (target) {
        TurnStepToLo(self, target);
        return 1;
    }
    return 0;
}
