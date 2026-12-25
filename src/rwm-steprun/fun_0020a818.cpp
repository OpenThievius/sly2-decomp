#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "cm.h"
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
s32 FInsideCmFrustrum(CM *, QW, QW);
void ConvertOffsetToCylindrical(QW, float *, s32, s32);
float GetAlertPan(Alert20A818 *);
float RadNormalize__Ff(float);
}

extern "C" s32 func_0020A818(Alert20A818 *self, Obj20A818 *obj)
{
    float angle;
    float angleSecond;

    if (self->field1C != 0) {
        return 0;
    }
    if (obj->field_F30 == 0) {
        s32 count = self->field28;
        for (s32 index = 0; index < count; index++) {
            if (self->elements[index]->field_F3C != 0) {
                return 0;
            }
        }
    }
    switch (self->field10) {
    case -1:
        break;
    case 0: {
        if (obj->field_F34 != 0) {
            return 1;
        }
        QW start = PosLoWorld(obj);
        union { QW q; float f[4]; } zero;
        zero.q = QuadFromFloat(0.0f);
        if (FInsideCmFrustrum(&B_002DDF40, VectorSub(start, B_002DDF40.mat.row[3]), zero.q) == 0) {
            return 0;
        }
        QW end = PosLoWorld(self->obj);
        ConvertOffsetToCylindrical(VectorSub(start, end), &angle, 0, 0);
        float turn = RadNormalize__Ff(angle - GetAlertPan(self));
        if (self->field18 < fabsf(turn)) {
            return 0;
        }
        break;
    }
    case 1: {
        QW start = PosLoWorld(obj);
        QW end = PosLoWorld(self->obj);
        ConvertOffsetToCylindrical(VectorSub(start, end), &angleSecond, 0, 0);
        float turn = RadNormalize__Ff(angleSecond - GetAlertPan(self));
        if (self->field18 < fabsf(turn)) {
            return 0;
        }
        break;
    }
    }
    return 1;
}
