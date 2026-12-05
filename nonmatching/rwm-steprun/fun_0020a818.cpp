#include "sly2.h"
#include "vu0inline.h"
struct Obj20A818 { char unknown_0x0[0xF30]; s32 field_F30; s32 field_F34; };
struct Elem20A818 { char unknown_0x0[0xF3C]; s32 field_F3C; };
struct Alert20A818 {
    char unknown_0x0[0xC];
    Obj20A818 *obj;
    s32 field10;
    s32 field14;
    float field18;
    s32 field1C;
    s32 field20;
    s32 field24;
    s32 field28;
    Elem20A818 *elements[1];
};
extern "C" {
QW PosLoWorld(void *);
s32 FInsideCmFrustrum(void *, QW, QW, s32);
void DecomposeCylind(QW, float *, s32, s32);
float GetAlertPan(Alert20A818 *);
float RadNormalize__Ff(float);
}
extern char B_002DDF40[];

extern "C" s32 func_0020A818(Alert20A818 *self, Obj20A818 *obj)
{
    s32 index;
    s32 count;
    s32 mode;
    QW start;
    QW end;
    QW diff;
    QW zero = VectorFromFloat(0.0f);
    float angle;
    float magnitude;

    if (self->field1C != 0) {
        return 0;
    }
    if (obj->field_F30 == 0) {
        count = self->field28;
        for (index = 0; index < count; index++) {
            if (self->elements[index]->field_F3C != 0) {
                return 0;
            }
        }
    }
    mode = self->field10;
    if (mode == 0) {
        if (obj->field_F34 != 0) {
            return 1;
        }
        start = PosLoWorld(obj);
        diff = VectorSub(start, *(QW *)(B_002DDF40 + 0x90));
        if (FInsideCmFrustrum(B_002DDF40, diff, zero, 0) == 0) {
            return 0;
        }
        end = PosLoWorld(self->obj);
        diff = VectorSub(start, end);
        DecomposeCylind(diff, &angle, 0, 0);
        angle = RadNormalize__Ff(angle - GetAlertPan(self));
        magnitude = fabsf(angle);
        return (self->field18 < magnitude) ? 0 : 1;
    } else if (mode == 1) {
        start = PosLoWorld(obj);
        end = PosLoWorld(self->obj);
        diff = VectorSub(start, end);
        DecomposeCylind(diff, &angle, 0, 0);
        angle = RadNormalize__Ff(angle - GetAlertPan(self));
        magnitude = fabsf(angle);
        return (self->field18 < magnitude) ? 0 : 1;
    }
    return 1;
}
