// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "stepguard.h"
#include "murray.h"
#include "lo.h"
extern "C" {
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
u64 GrfsgsFromSgs(int);
SENSORENTRY *PentryFindSensorLo(SENSOR *psensor, LO *plo);
extern float D_FLT_002C3DAC;
}
extern "C" int func_0020A298(STEPGUARD *pguard, LO *plo, u64 grfsgs)
{
    if (!pguard->blocked) {
        if (FIsBasicDerivedFrom((BASIC *)plo, CID_MURRAY) && !FIsBasicDerivedFrom(pguard, 0x3A) && (pguard->grfsgs & GrfsgsFromSgs(6)) == 0)
            return 1;
        SENSORENTRY *pentry = PentryFindSensorLo(pguard->psensor, plo);
        if (pentry == 0 || pentry->state == 0 || g_2dded0.t - pentry->tFirst < D_FLT_002C3DAC || (pguard->grfsgs & grfsgs) != 0)
            return 1;
    }
    return 0;
}
