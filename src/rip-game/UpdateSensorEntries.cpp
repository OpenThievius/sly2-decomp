// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"
extern "C" int NNextSensorState(SENSOR *psensor, STEP *pobj, int state);
extern "C" void SetSensorEntryState(SENSOR *, SENSORENTRY *, int);

/* Moves every object the sensor watches to its next state. */
extern "C" void UpdateSensorEntries(SENSOR *sensor)
{
    for (int index = 0; index < sensor->centry; index++) {
        SENSORENTRY *entry = &sensor->aentry[index];
        SetSensorEntryState(sensor, entry, NNextSensorState(sensor, (STEP *)entry->plo, entry->state));
    }
}
