// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"
extern "C" int NNextSensorState(SENSOR *, LO *, int);
extern "C" void SetSensorEntryState(SENSOR *, SENSORENTRY *, int);

/* Moves every object the sensor watches to its next state. */
extern "C" void func_00153DE0(SENSOR *sensor)
{
    for (int index = 0; index < sensor->centry; index++) {
        SENSORENTRY *entry = &sensor->aentry[index];
        SetSensorEntryState(sensor, entry, NNextSensorState(sensor, entry->plo, entry->state));
    }
}
