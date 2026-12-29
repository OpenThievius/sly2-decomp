// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"
extern "C" {

SENSORENTRY *PentryFindSensorLo(SENSOR *, LO *);
void SetSensorEntryState(SENSOR *, SENSORENTRY *, s32);

/* Sets the state of an object, if the sensor watches it. */
void SetSensorLoState(SENSOR *sensor, LO *object, s32 state) {
    SENSORENTRY *entry = PentryFindSensorLo(sensor, object);
    if (entry != 0) {
        SetSensorEntryState(sensor, entry, state);
    }
}
}
