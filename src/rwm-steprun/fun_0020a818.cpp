#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "cm.h"
#include "guard.h"
#include "stepguard.h"
#include "vectorquad.h"
extern "C" {
QW PosLoWorld(void *);
s32 FInsideCmFrustrum(CM *, QW, QW);
void ConvertOffsetToCylindrical(QW, float *, s32, s32);
float RadNormalize__Ff(float);
}

extern "C" s32 func_0020A818(ALERT *alert, STEPGUARD *guard)
{
    float radGuard;
    float radGuardCone;

    if (alert->field_0x1C != 0) {
        return 0;
    }
    if (guard->field_0xF30 == 0) {
        s32 count = alert->cguard;
        for (s32 iguard = 0; iguard < count; iguard++) {
            if (alert->apguard[iguard]->fFlag != 0) {
                return 0;
            }
        }
    }
    switch (alert->field_0x10) {
    case -1:
        break;
    case 0: {
        if (guard->field_0xF34 != 0) {
            return 1;
        }
        QW posGuard = PosLoWorld(guard);
        VECTORQUAD zero;
        zero.q = QuadFromFloat(0.0f);
        if (FInsideCmFrustrum(&B_002DDF40, VectorSub(posGuard, B_002DDF40.mat.row[3]), zero.q) == 0) {
            return 0;
        }
        QW posAlert = PosLoWorld(alert->palo);
        ConvertOffsetToCylindrical(VectorSub(posGuard, posAlert), &radGuard, 0, 0);
        float radOffset = RadNormalize__Ff(radGuard - GetAlertPan(alert));
        if (alert->radCone < fabsf(radOffset)) {
            return 0;
        }
        break;
    }
    case 1: {
        QW posGuard = PosLoWorld(guard);
        QW posAlert = PosLoWorld(alert->palo);
        ConvertOffsetToCylindrical(VectorSub(posGuard, posAlert), &radGuardCone, 0, 0);
        float radOffset = RadNormalize__Ff(radGuardCone - GetAlertPan(alert));
        if (alert->radCone < fabsf(radOffset)) {
            return 0;
        }
        break;
    }
    }
    return 1;
}
