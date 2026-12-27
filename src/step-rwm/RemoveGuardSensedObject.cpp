// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
extern "C" {
void CopyAb__FPvT0Ui(void *, void *, unsigned int);
SENSORENTRY *PentryFindSensorLo(SENSOR *, LO *);
void RemoveGuardSensedObject(STEPGUARD *guard, LO *plo) {
    SENSORENTRY *entry = PentryFindSensorLo(guard->psensor, plo);
    SENSOR *sensor = guard->psensor;
    int centry = sensor->centry;
    SENSORENTRY *ptail = &sensor->aentry[centry - guard->csensed];
    if ((entry != 0) && (entry < ptail)) {
        sensor->centry = centry - 1;
        CopyAb__FPvT0Ui(entry, entry + 1, (unsigned int)((guard->psensor->centry - (entry - sensor->aentry)) * sizeof(SENSORENTRY)));
    }
}
}
