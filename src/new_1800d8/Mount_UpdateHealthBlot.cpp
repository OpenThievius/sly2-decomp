#include "mount.h"
struct BLOT;
extern "C" void SeekBlotLabel(float fraction, BLOT *blot, int label);
extern "C" void Mount_UpdateHealthBlot(MOUNT* self)
{
    if (self->pblot) {
        int hp = self->hp;
        if (hp < 1) hp = 0;
        float lost = 1.0f - (float)hp / (float)self->hpMax;
        if (lost < 0.0f) lost = 0.0f;
        else if (lost > 1.0f) lost = 1.0f;
        SeekBlotLabel(lost, (BLOT *)self->pblot, 0x34F);
    }
}
