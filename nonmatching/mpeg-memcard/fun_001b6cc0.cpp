#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
struct VT { char pad[0x108]; short delta; short index; QW (*fn)(void *); };
struct MURRAY { char pad0[0xC]; VT *vt; char pad1[0xE8 - 0x10]; char *pphys; char pad2[0x190 - 0xEC]; QW goal; char pad3[0x13D8 - 0x1A0]; int flops; };
extern "C" void AddSoAcceleration(void *, QW);
extern QW g_2a2dc0;
extern float D_002C09A4;

void func_001B6CC0(MURRAY *self)
{
    VectorHolder scale;
    int flops = self->flops;
    if (flops != 1) {
        if (flops >= 2)
            return;
        if (flops != 0)
            return;
        QW pathVector = *(QW *)(self->pphys + 0x80);
        scale = VectorHolderFromFloat(-1.0f);
        QW arg = VectorScaleX(pathVector, scale.m_q);
        AddSoAcceleration(self, arg);
    }
    QW current = self->vt->fn((char *)self + self->vt->delta);
    scale = VectorHolderFromFloat(-1.0f);
    QW away = VectorSub(VectorScaleX(self->goal, scale.m_q), current);
    QW up = g_2a2dc0;
    QW along = VectorScaleX(up, DotProduct(away, up));
    VectorHolder damp = VectorHolderFromMemory(D_002C09A4); // retail: lw rX,off(rY); qmtc2.ni rX
    QW tangent = VectorSub(away, along);
    QW arg2 = VectorScaleX(tangent, damp.m_q);
    AddSoAcceleration(self, arg2);
}
