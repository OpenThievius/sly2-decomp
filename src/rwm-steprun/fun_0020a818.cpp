#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "cm.h"
#include "guard.h"
#include "stepguard.h"
extern "C" {
QW PosLoWorld(void *);
s32 FInsideCmFrustrum(CM *, QW, QW);
void ConvertOffsetToCylindrical(QW, float *, s32, s32);
float GetAlertPan(ALERT *);
float RadNormalize__Ff(float);
}

extern "C" s32 func_0020A818(ALERT *self, STEPGUARD *obj)
{
    float angle;
    float angleSecond;

    if (self->field_0x1C != 0) {
        return 0;
    }
    if (obj->field_0xF30 == 0) {
        s32 count = self->cguard;
        for (s32 index = 0; index < count; index++) {
            if (self->apguard[index]->fFlag != 0) {
                return 0;
            }
        }
    }
    switch (self->field_0x10) {
    case -1:
        break;
    case 0: {
        if (obj->field_0xF34 != 0) {
            return 1;
        }
        QW start = PosLoWorld(obj);
        union { QW q; float f[4]; } zero;
        zero.q = QuadFromFloat(0.0f);
        if (FInsideCmFrustrum(&B_002DDF40, VectorSub(start, B_002DDF40.mat.row[3]), zero.q) == 0) {
            return 0;
        }
        QW end = PosLoWorld(self->palo);
        ConvertOffsetToCylindrical(VectorSub(start, end), &angle, 0, 0);
        float turn = RadNormalize__Ff(angle - GetAlertPan(self));
        if (self->radCone < fabsf(turn)) {
            return 0;
        }
        break;
    }
    case 1: {
        QW start = PosLoWorld(obj);
        QW end = PosLoWorld(self->palo);
        ConvertOffsetToCylindrical(VectorSub(start, end), &angleSecond, 0, 0);
        float turn = RadNormalize__Ff(angleSecond - GetAlertPan(self));
        if (self->radCone < fabsf(turn)) {
            return 0;
        }
        break;
    }
    }
    return 1;
}
