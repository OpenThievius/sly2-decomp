#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
struct VT { char pad[0x108]; short delta; short index; QW (*fn)(void *); };
struct MURRAY { char pad0[0xC]; VT *vt; char pad1[0xE8 - 0x10]; char *pphys; char pad2[0x190 - 0xEC]; QW goal; char pad3[0x13D8 - 0x1A0]; int flops; };
extern "C" void AddSoAcceleration(void *, QW);
extern QW g_2a2dc0;
extern int D_002C09A4;

void func_001B6CC0(MURRAY *self)
{
    union VU_SCALE { QW q; VECTOR v; } scale;
    int flops = self->flops;
    if (flops != 1) {
        if (flops >= 2)
            return;
        if (flops != 0)
            return;
        QW pathVector = *(QW *)(self->pphys + 0x80);
        scale.q = VectorFromFloat(-1.0f);
        QW arg = VectorScaleX(pathVector, scale.q);
        AddSoAcceleration(self, arg);
    }
    QW current = self->vt->fn((unsigned int *)self + self->vt->delta);
    scale.q = VectorFromFloat(-1.0f);
    QW away = VectorSub(VectorScaleX(self->goal, scale.q), current);
    QW up = g_2a2dc0;
    QW along = VectorScaleX(up, DotProduct(away, up));
    QW damp = VectorFromWord(D_002C09A4);
    QW tangent = VectorSub(away, along);
    QW arg2 = VectorScaleX(tangent, damp);
    AddSoAcceleration(self, arg2);
}
