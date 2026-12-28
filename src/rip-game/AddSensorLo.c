/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "guard.h"

struct SENSOR;
struct SENSORENTRY;
struct SENSORENTRY;
struct SENSOR;
struct LO;
struct SENSORENTRY *PentryFindSensorLo(struct SENSOR *psensor, struct LO *plo);
void SetSensorEntryState(struct SENSOR *sensor, struct SENSORENTRY *entry, int stateNew);

#define SENSOR_ENTRIES_MAX 8U
#define SENSOR_STATE_NOT_SENSED 0

/* Has the sensor watch an object it does not watch yet. */
void AddSensorLo(struct SENSOR *sensor, struct LO *object) {
    struct SENSORENTRY *entry;
    u32 entryCount;

    if (PentryFindSensorLo(sensor, object) == 0) {
        entryCount = sensor->centry;
        if (entryCount < SENSOR_ENTRIES_MAX) {
            sensor->centry = entryCount + 1;
            entry = &sensor->aentry[entryCount];
            entry->plo = object;
            SetSensorEntryState(sensor, entry, SENSOR_STATE_NOT_SENSED);
        }
    }
}
