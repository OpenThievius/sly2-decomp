#include "sly2.h"
#include "bytes8.h"
#include "jt.h"
void func_00142310(JT *self, BYTES8 *src, QW r, QW q, float a, float b, float c, float d)
{
    self->field_0x11C4 = a;
    self->field_0x11C8 = b;
    *(BYTES8 *)&self->field_0x11CC = *src;
    self->field_0x11D4 = c;
    self->field_0x11D8 = d;
    self->vecCarryLaunch = r;
    self->omegaCarry = q;
}
