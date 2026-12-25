// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "guard.h"
#define SENSOR_STATE_NOT_SENSED 0

extern "C" {
SENSORENTRY *PentryFindSensorLo(SENSOR *, LO *);
void SetSensorEntryState(SENSOR *, SENSORENTRY *, s32);
void *memmove(void *, void *, s32);

/* Has the sensor stop watching an object; the entries after it move up. */
void RemoveSensorLo(SENSOR *sensor, LO *object) {
    SENSORENTRY *entry = PentryFindSensorLo(sensor, object);
    if (entry != 0) {
        SetSensorEntryState(sensor, entry, SENSOR_STATE_NOT_SENSED);
        sensor->centry = sensor->centry - 1;
        memmove(entry, entry + 1, (int)(sensor->aentry + sensor->centry - entry) * sizeof(SENSORENTRY));
    }
}

}
