#include "types.h"
#include "grfentry.h"
#include "laser.h"
struct SO;
extern "C" void func_001DE2A0(SO *so);
extern "C" void InitLaser(LASER *self) {
    func_001DE2A0(self);
    int grfSw = self->grfSw;
    self->dt = 1.0f;
    self->grfso = self->grfso & ~(1L << 35);
    if ((grfSw ^ 1) & 1) {
        self->pgrfentry->grf |= 8;
        return;
    }
    self->grfSw = grfSw | 8;
}
