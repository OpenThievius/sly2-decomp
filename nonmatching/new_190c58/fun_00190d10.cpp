// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
struct Pin2 { char pad0[0x30]; QW pos; char pad1[0x4]; };
struct PinP;
struct PinP { char pad0[0x30]; QW pos; MATRIX4 world; char pad1[0x20]; PinP *pparent; int gen; int unk; };
struct JTV { char pad[0x90]; short delta; short idx; void (*fn)(void *); };
struct JT { char pad0[0xC]; JTV *vt; char pad1[0x1960-0x10]; QW grip; char pad2[0x19A4-0x1970]; void *part; char pad3[0x19C4-0x19A8]; PinP *pin; char pad4[4]; PinP *pin2; };
extern "C" {
QW PosJtHangGrip(JT *);
QW PosLoWorld(void *);
QW ConvertXfVec(int, void *, QW);
void SolveIkLimb(JT *, void *);
void __as__6VECTORG9VU_VECTOR(void *, QW);
}
MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);
#include "sw.h"
extern SW B_003DD490;
extern "C" void func_00190D10(JT *self)
{
    QW grip = PosJtHangGrip(self);
    QW sum = VectorAdd(grip, self->grip);
    void *part = self->part;
    QW world = PosLoWorld(part);
    PinP *pinA = self->pin;
    QW diff = VectorSub(sum, world);
    QW off = ConvertXfVec(0, pinA->pparent, diff);
    PinP *pin = self->pin;
    QW newpos = VectorAdd(pin->pos, off);
    __as__6VECTORG9VU_VECTOR(&pin->pos, newpos);
    ((float *)&pin->pos)[3] = 1.0f;
    int gen = B_003DD490.generation + 1;
    B_003DD490.generation = gen;
    self->pin->gen = gen;
    PinP *pinB = self->pin;
    MATRIX4 result = *(MATRIX4 *)((char *)pinB->pparent + 0x40) * *(MATRIX4 *)pinB;
    pinB->world = result;
    SolveIkLimb(self, *(void **)((char *)self->pin2 + 0xA8));
    self->vt->fn((char *)self + self->vt->delta);
}
