#include "types.h"
#include "grfentry.h"
#include "laser.h"
struct SO;
extern "C" void InitLaserBase(SO *so);
extern "C" void InitLaser(LASER *self) {
    InitLaserBase(self);
    int grfSw = self->grfSw;
    self->dt = 1.0f;
    self->grfso = self->grfso & ~(1L << 35);
    if ((grfSw ^ 1) & 1) {
        self->pgrfentry->grf |= 8;
        return;
    }
    self->grfSw = grfSw | 8;
}
